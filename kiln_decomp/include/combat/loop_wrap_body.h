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
    u8 primary_box_state_398;
    u8 pad_b[7];
    s16 primary_box_param_3a0;
    u8 pad_c;
    u8 primary_box_done_3a3;
    u8 pad_d[4];
    u8 secondary_box_state_3a8;
    u8 pad_e[7];
    s16 secondary_box_param_3b0;
    u8 pad_f;
    u8 secondary_box_done_3b3;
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

#define EGCOMBAT_DMAC_D2_CHCR (*(volatile u32 *)0x1000A000)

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
extern EgCombatSceneState g_egfield_spawn_pos;
extern u8 g_egcombat_display_mode;
extern u32 g_egequip_default_state_id;
extern s32 g_egequip_reward_table;
extern s32 g_egcombat_prev_menu_state;
extern EgCombatStageConfig g_egcore_hud_overlay;
extern u16 g_egcore_overlay_timer;
extern EgCombatCameraConfig g_egscript_overlay_config;
extern EgCombatSubMenuState g_egcombat_submenu;
extern EgCombatGsDispEnv g_egcore_display_env;
extern EgCombatVramSlotTable g_egscript_vram_texture_handles;
extern s32 g_egcore_display_env_flag;
extern u32 g_egcore_draw_slice_cursor;

extern void EgScript_RebuildEquipSlotList(EgCombatOverlayPayload *payload);
extern void EgWorld_AdvanceAllActiveChannelFlags(void);
extern void EgCore_ClearHudTempBuffer(void);
extern void EgBoot_SyncAndSwapDisplayBuffers(s32 port);
extern void EgWorld_PollPadInputsAndSyncSlots(void);
extern void EgCombat_UpdateEquipSlotMenu(EgCombatTitleOverlay *overlay);
extern void EgUtil_NextCounter(void);
extern void EgBoot_StepAndRenderFrame(s32 mode);
extern void EgMenu_UpdateTitleEquipOverlay(void);
extern void EgCombat_UpdateAndDrawTextBox(EgCombatOverlayBuffer *buffer, s32 mode);
extern void EgAnim_ResetDrawQueueCount(void);
extern void FlushCache(s32 mode);
extern void EgWorld_UpdateSoundChannels(void);
extern void sceGsSyncPath(s32 mode, s32 timeout);
extern void EgRender_ClearObjectSlots(EgCombatSceneState *scene);
extern void EgRender_AssignObjectSlots(EgCombatSceneState *scene);

extern void EgWorld_LoadCdArchive(s32 mode, u32 dst_addr, u32 size);
extern void EgMenu_UploadVramTextures(s32 mode);
extern void EgMenu_UpdateMemCardDialog(EgCombatSubMenuState *submenu, s32 flag_a, s32 flag_b);
extern void EgBoot_DispatchOverlayCmd(void);

extern void *Memory_AlignUp(u32 size, s32 align);
extern void EgRender_ProcessScriptSlots(void);
extern void EgBoot_UpdateFogMipAndOverlayState(void);
extern void EgField_UpdateEntityAnim(EgCombatSceneState *scene, s32 flag_a, s32 flag_b);
extern void EgEquip_UpdateAllActors(void);
extern void EgAnim_StepStreamMonitor(void);
extern void EgWorld_StepStageAudioSync(void);
extern void EgCore_ClearTransientTaskSlots(void);
extern void EgMenu_ProcessDrawPackets(void);
extern void EgEquip_SyncAttachedEffectActors(void);
extern void EgEquip_UpdateTargetsAndEffects(void);
extern void EgMenu_UpdateAllTasks(void);
extern void EgAnim_ProcessDrawQueue(void);
extern void EgBoot_SetGsTest(s32 arg0_id, s32 arg1_flag, s32 arg2_mode, s32 arg3_alpha, s32 arg4_enable, s32 arg5_x, s32 arg6_y, s32 arg7_scale, s32 arg8_priority);
extern void EgBoot_WriteGsRegPacked24(s32 slot_id, s32 fb_base, s32 psm, s32 mode);
extern void EgBoot_UploadGsTexture(s32 slot_id, s32 vram_addr, s32 param_a, s32 param_b, s32 width, s32 height, s32 mode);
extern void EgMenu_UpdateAndDrawSlotPool(void);
extern void EgAnim_RenderStreamOverlay(void);

extern s32 EgMenu_LoadEquipSlotModel(EgCombatRenderSlot *slot, s32 param);
extern void EgCore_UpdateModelMatrixAndQuad(EgCombatUnit *unit);
extern void EgField_CancelActiveEntityAction(EgCombatUnit *unit, s32 delta);

void EgCombat_StepAndWrapBodyVec(EgCombatMotionBody *body);
s32 EgCombat_RunTitleOverlayLoop(void);
s32 EgCombat_RunCameraPreviewLoop(void);
void EgCombat_RunPromptModalLoop(s32 panel_type);
s32 EgCombat_UpdateAllRenderSlots(s32 param);
void EgCombat_AdvanceUnitScript(EgCombatUnit *unit, s32 slot_index, s32 step_count, EgCombatScriptStream *stream);

#endif /* EG_COMBAT_LOOP_WRAP_BODY_H */
