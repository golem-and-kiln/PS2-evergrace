#ifndef EG_COMBAT_LOOP_WRAP_BODY_H
#define EG_COMBAT_LOOP_WRAP_BODY_H

#include "common.h"
#include "combat/effect_task_cancel.h"
#include "combat/prompt_slot_queue.h"

#define EGCOMBAT_DMAC_CHCR_STR 0x100U
#define EGCOMBAT_TRANSITION_VRAM_OFFSET 0x00400000U
#define EGCOMBAT_TRANSITION_VRAM_STRIDE 0x00D00000U
#define EGCOMBAT_CAMERA_FLAG_LOCKED 0x40000000U
#define EGCOMBAT_SCRIPT_SENTINEL 0xFFFFFFFFU
#define EGCOMBAT_OVERLAY_POS_X 0x18
#define EGCOMBAT_OVERLAY_POS_Y 0x50
#define EGCOMBAT_OVERLAY_WIDTH 0xF4
#define EGCOMBAT_OVERLAY_ALPHA 0xFEU

typedef struct EgCombatVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCombatVec4;

typedef struct EgCombatMotionBody {
    u32 lead_words[8];
    EgCombatVec4 pos;
    EgCombatVec4 vel;
} EgCombatMotionBody;

typedef struct EgCombatOverlayBuffer {
    u32 words[4];
} EgCombatOverlayBuffer;

typedef struct EgCombatOverlayPayload {
    u32 words[12];
} EgCombatOverlayPayload;

typedef struct EgCombatTitleOverlay {
    u8 active;
    u8 sub_state;
    s16 pos_x;
    s16 pos_y;
    s16 width;
    u16 reserved_half;
    u8 alpha;
    u8 reserved_byte;
    const char *label;
    EgCombatOverlayBuffer buf_a;
    EgCombatOverlayBuffer buf_b;
    EgCombatOverlayPayload payload;
    u8 running;
    u8 init_flag;
    u8 reserved_pad;
    u8 tail_flag;
    u32 saved_frame_counter;
    u8 saved_mode;
    u8 tail_pad[3];
} EgCombatTitleOverlay;

typedef struct EgCombatSceneState {
    u32 words[4];
} EgCombatSceneState;

typedef struct EgCombatStageConfig {
    u8 lead_bytes[0x40];
    u16 pair_values[2];
} EgCombatStageConfig;

typedef struct EgCombatCameraConfig {
    u32 flags;
    u32 lead_words[3];
    u8 enabled;
    u8 pad_bytes[7];
    s64 mode;
    u32 vec_a[4];
    u32 vec_b[3];
    f32 scale_b;
    u32 vec_c[3];
    f32 scale_a;
} EgCombatCameraConfig;

typedef struct EgCombatSubMenuState {
    u8 lead_bytes[0x391];
    u8 phase;
    u8 pad_a[6];
    u8 flag_398;
    u8 pad_b[7];
    s16 field_3a0;
    u8 pad_c;
    u8 flag_3a3;
    u8 pad_d[4];
    u8 flag_3a8;
    u8 pad_e[7];
    s16 field_3b0;
    u8 pad_f;
    u8 flag_3b3;
    u8 pad_g[0x47];
    u8 lock_flag;
} EgCombatSubMenuState;

typedef struct EgCombatGsDispEnv {
    u8 lead_bytes[0x70];
    u64 dispfb1;
    u8 mid_bytes[0x168];
    u64 dispfb2;
} EgCombatGsDispEnv;

typedef struct EgCombatVramSlotTable {
    u32 lead_words[3];
    s32 slot_a;
    s32 slot_b;
    s32 slot_c;
} EgCombatVramSlotTable;

typedef struct EgCombatScriptPacket {
    u16 frame_id;
    u16 reserved_half;
    u8 count_a;
    u8 count_b;
    u8 count_c;
    u8 reserved_byte;
} EgCombatScriptPacket;

typedef union EgCombatScriptPtr {
    s16 *offsets;
    u32 *words;
    EgCombatScriptPacket *packet;
} EgCombatScriptPtr;

typedef struct EgCombatScriptStream {
    EgCombatScriptPtr base;
    EgCombatScriptPacket *cursor;
} EgCombatScriptStream;

extern volatile u32 g_egcombat_dmac_d2_chcr;

extern f32 g_egcombat_wrap_min_x;
extern f32 g_egcombat_wrap_pos_step_x;
extern f32 g_egcombat_wrap_max_x;
extern f32 g_egcombat_wrap_neg_step_x;
extern f32 g_egcombat_wrap_min_y;
extern f32 g_egcombat_wrap_pos_step_y;
extern f32 g_egcombat_wrap_max_y;
extern f32 g_egcombat_wrap_neg_step_y;
extern f32 g_egcombat_wrap_min_z;
extern f32 g_egcombat_wrap_pos_step_z;
extern f32 g_egcombat_wrap_max_z;
extern f32 g_egcombat_wrap_neg_step_z;
extern EgCombatTitleOverlay g_egcombat_title_overlay;
extern const u8 *g_egcombat_overlay_enable_ptr;
extern const char g_egcombat_overlay_label[];
extern EgCombatSceneState g_egcombat_scene_state;
extern u8 g_egcombat_display_mode;
extern u32 g_egcombat_frame_counter;
extern s32 g_egcombat_menu_state;
extern s32 g_egcombat_prev_menu_state;
extern EgCombatStageConfig g_egcombat_stage_config;
extern u16 g_egcombat_selected_stage_code;
extern EgCombatCameraConfig g_egcombat_camera_cfg;
extern EgCombatSubMenuState g_egcombat_submenu;
extern EgCombatGsDispEnv g_egcombat_gs_dispenv;
extern EgCombatVramSlotTable g_egcombat_vram_slots;
extern s32 g_egcombat_buffer_index;
extern u32 g_egcombat_screen_offset_y;

extern void EgCombat_InitOverlayPayload(EgCombatOverlayPayload *payload);
extern void EgCombat_BeginScenePass(void);
extern void EgCombat_ResetEffects(void);
extern void EgCombat_PollInput(s32 port);
extern void EgCombat_StepAudio(void);
extern void EgCombat_StepTitleOverlay(EgCombatTitleOverlay *overlay);
extern void EgCombat_BeginDisplayList(void);
extern void EgCombat_ClearViewport(s32 mode);
extern void EgCombat_SubmitOverlaySprites(void);
extern void EgCombat_FlushOverlayBuffer(EgCombatOverlayBuffer *buffer, s32 mode);
extern void EgCombat_RenderOverlayParticles(void);
extern void FlushCache(s32 mode);
extern void EgCombat_KickDmaTransfer(void);
extern void sceGsSyncPath(s32 mode, s32 timeout);
extern void EgCombat_CleanupSceneBuffer(EgCombatSceneState *scene);
extern void EgCombat_ReleaseSceneTextures(EgCombatSceneState *scene);

extern void EgCombat_FadeScreenTransition(s32 mode, u32 dst_addr, u32 size);
extern void EgCombat_SetMenuMode(s32 mode);
extern void EgCombat_UpdateCameraPreview(EgCombatSubMenuState *submenu, s32 flag_a, s32 flag_b);
extern void EgCombat_RenderPreviewPass(void);

extern EgCombatSlotRecord *EgCombat_AllocAlignedBuffer(u32 size, s32 align);
extern void EgCombat_ResetAudioStreams(void);
extern void EgCombat_SyncSceneState(void);
extern void EgCombat_PrepareMenuResources(EgCombatSceneState *scene, s32 flag_a, s32 flag_b);
extern void EgCombat_InitMenuGraphics(void);
extern void EgCombat_LoadMenuSprites(void);
extern void EgCombat_ResetSpriteQueue(void);
extern void EgCombat_ClearParticleBuffers(void);
extern void EgCombat_InitMenuCamera(void);
extern void EgCombat_UpdateMenuTextures(void);
extern void EgCombat_PrepareRenderPass(void);
extern void EgCombat_ResetRenderQueue(void);
extern void EgCombat_SubmitHudGeometry(void);
extern void EgCombat_DispatchDrawList(s32 arg0_id, s32 arg1_flag, s32 arg2_mode, s32 arg3_alpha, s32 arg4_enable, s32 arg5_x, s32 arg6_y, s32 arg7_scale, s32 arg8_priority);
extern void EgCombat_SetupFrameBuffer(s32 slot_id, s32 fb_base, s32 psm, s32 mode);
extern void EgCombat_CopyVramRect(s32 slot_id, s32 vram_addr, s32 param_a, s32 param_b, s32 width, s32 height, s32 mode);
extern void EgCombat_FlushModalDraws(void);
extern void EgCombat_CommitSceneFrame(void);

extern s32 EgCombat_UpdateRenderSlot(EgCombatRenderSlot *slot, s32 param);
extern void EgCombat_PrepareUnitAction(EgCombatUnit *unit);
extern void EgCombat_StepUnitAction(EgCombatUnit *unit, s32 delta);

void EgCombat_StepAndWrapBodyVec(EgCombatMotionBody *body);
s32 EgCombat_RunTitleOverlayLoop(void);
s32 EgCombat_RunCameraPreviewLoop(void);
void EgCombat_RunPromptModalLoop(s32 panel_type);
s32 EgCombat_UpdateAllRenderSlots(s32 param);
void EgCombat_AdvanceUnitScript(EgCombatUnit *unit, s32 slot_index, s32 step_count, EgCombatScriptStream *stream);

#endif /* EG_COMBAT_LOOP_WRAP_BODY_H */
