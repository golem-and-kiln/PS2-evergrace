#ifndef EG_BOOT_SUBMIT_GAME_LOOP_H
#define EG_BOOT_SUBMIT_GAME_LOOP_H

#include "common.h"
#include <stddef.h>

#define EGBOOT_W10_GIF_D2_CHCR ((volatile u32 *)(uintptr_t)0x1000A000U)
#define EGBOOT_W10_DMAC_CHCR_ACTIVE 0x100U
#define EGBOOT_W10_OT_BUCKET_COUNT 192
#define EGBOOT_W10_OT_SENTINEL ((EgBootW10SceneNode *)(uintptr_t)0xFFFFFFFFU)
#define EGBOOT_W10_SCREEN_W 640
#define EGBOOT_W10_SCREEN_OFF_X 0x6C0
#define EGBOOT_W10_SCREEN_OFF_Y 0x790
#define EGBOOT_W10_SLICE_COUNT 3

typedef struct EgBootW10Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW10Vec4;

_Static_assert(sizeof(EgBootW10Vec4) == 0x10, "EgBootW10Vec4 must be 16 bytes");

typedef union EgBootW10Qword {
    u32 words[4];
    u64 dwords[2];
    s32 swords[4];
    f32 floats[4];
} EgBootW10Qword;

_Static_assert(sizeof(EgBootW10Qword) == 0x10, "EgBootW10Qword must be 16 bytes");

typedef struct EgBootW10OverlayCmd {
    u64 pad_00;
    u64 alpha_reg_08;
    u32 pad_10[8];
    EgBootW10Vec4 rect_vec;
} EgBootW10OverlayCmd;

_Static_assert(sizeof(EgBootW10OverlayCmd) == 0x40, "EgBootW10OverlayCmd must be 64 bytes");

typedef struct EgBootW10DisplayEnv {
    u64 pad_00[12];
    u64 tex_reg_60;
    u64 pad_68;
    u64 dispfb2;
    u64 display2;
    u64 pad_80[45];
    u64 display_alt;
    u64 pad_1f0[2];
} EgBootW10DisplayEnv;

_Static_assert(sizeof(EgBootW10DisplayEnv) == 0x200, "EgBootW10DisplayEnv must be 512 bytes");

typedef struct EgBootW10PartyStatus {
    u32 flags_00;
} EgBootW10PartyStatus;

typedef struct EgBootW10HudOverlay {
    u8 pad_00[0x38];
    s16 area_ids[2];
} EgBootW10HudOverlay;

typedef struct EgBootW10GsPacketTable {
    s32 handles[16];
} EgBootW10GsPacketTable;

typedef struct EgBootW10MappedTableA {
    u32 words[8];
    const u8 *status_ptr_20;
    u32 tail_words[3];
} EgBootW10MappedTableA;

typedef struct EgBootW10ModelFlags24 {
    u8 width_shift_00;
    u8 pad_01[0x17];
    u8 width_shift_18;
    u8 pad_19[0x118];
    u8 width_shift_131;
} EgBootW10ModelFlags24;

typedef struct EgBootW10RigPart {
    u8 pad_00[0x24];
    const EgBootW10ModelFlags24 *flags_24;
    u32 pad_28[2];
    void *tex_ptr_30;
    u32 pad_34[3];
} EgBootW10RigPart;

typedef struct EgBootW10UserData11C {
    u8 pad_00[0x10];
    u32 *shadow_active_ptr_10;
} EgBootW10UserData11C;

typedef struct EgBootW10SceneNode EgBootW10SceneNode;

struct EgBootW10SceneNode {
    u8 pad_000[0x110];
    EgBootW10RigPart *skel_meta;
    u32 pad_114;
    void *anim_118;
    EgBootW10UserData11C *user_data;
    u8 pad_120[0x1E];
    u8 ot_split_mode_13e;
    u8 pad_13f[2];
    u8 vis_stage;
    u8 pad_142[0x0A];
    EgBootW10SceneNode *ot_next;
};

typedef struct EgBootW10SceneNode220 {
    EgBootW10SceneNode base;
    u8 pad_150[0xC9];
    u8 sub_mode_219;
    u8 pad_21a[6];
} EgBootW10SceneNode220;

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern u8 *g_egboot_main_heap_ptr;
extern u8 *g_egboot_sub_heap_ptr;
extern u32 *g_egcore_draw_pool_cursor;
extern void *g_egcore_draw_slice_cursor;
extern u32 *g_egboot_boot_status_arg;
extern u32 g_egequip_default_state_id;
extern s32 g_egequip_locked_target_id;
extern s32 g_eganim_default_area;
extern s32 g_egcombat_prev_menu_state;
extern s32 g_egequip_reward_table;
extern s32 g_eganim_scene_slot;
extern s32 g_egscript_gs_upload_pending;
extern s32 g_egfield_draw_dist_index;
extern s32 g_egai_w6_render_pipeline_ready;
extern s32 g_egmenu_w6_transition_scroll;
extern u32 g_egrender_active_command_id;
extern s32 g_egrender_command_pending;
extern u32 g_egboot_prev_layer_mask;
extern s32 g_egboot_scene_dirty_flag;
extern s32 g_eganim_w6_area_flag_value;
extern s32 g_egboot_visibility_mode;
extern u32 g_egboot_active_layer_mask;
extern s32 g_egfield_w10_action_idle_flag;
extern s32 g_egcore_overlay_locked;
extern s32 g_egboot_field_skip_count;
extern u32 g_egutil_counter;

extern EgBootW10SceneNode g_egfield_spawn_pos;
extern EgBootW10SceneNode g_egboot_root_scene_node;
extern EgBootW10SceneNode g_egfield_equip_slots[4];
extern EgBootW10SceneNode g_egmenu_alt_sub_entities[4];
extern EgBootW10RigPart g_egfield_player_rigs[4];
extern EgBootW10SceneNode *g_egboot_slot_id_table_a[EGBOOT_W10_OT_BUCKET_COUNT];

extern EgBootW10PartyStatus g_egcore_party_status;
extern EgBootW10HudOverlay g_egcore_hud_overlay;
extern EgBootW10GsPacketTable g_egscript_gs_packet_table;
extern EgBootW10MappedTableA g_egworld_mapped_table_a;
extern s32 g_egfield_w7_equip_slot_id_remaps[22];

extern void *g_egmenu_w6_equip_bg_tex;
extern void *g_egfield_w7_equip_tex_bank_b0;

extern u8 *g_eganim_copy_buffers[2];
extern s32 g_eganim_active_buffer;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern s32 g_egcore_display_env_flag;
extern EgBootW10DisplayEnv g_egcore_display_env;
extern u64 g_egcore_zbuf_base_page;
extern u64 g_eganim_zbuf_restore_b;

/* New Wave 10 globals */
extern u32 g_egboot_w10_rand_shift13;
extern u32 *g_egboot_w10_saved_draw_pool_cursor;
extern void *g_egboot_w10_saved_draw_slice_cursor;
extern void *g_egboot_w10_saved_boot_slice_cursor;
extern s32 g_egboot_w10_frame_repeat_count;
extern const s32 g_egboot_w10_slice_y_offsets[EGBOOT_W10_SLICE_COUNT];
extern const s32 g_egboot_w10_slice_heights[EGBOOT_W10_SLICE_COUNT];

/* External callees */
extern void *memset(void *dst, s32 c, size_t n);
extern s32 rand(void);
extern void atof(s32 sound_id);
extern void FlushCache(s32 mode);
extern s32 sceGsSyncV(s32 mode);
extern s32 sceGsSyncPath(s32 mode, s32 timeout);
extern u32 Timer_GetTicks(void);
extern void SCE__internal_sub_001DA840(u32 seed);
extern u32 EgUtil_NextCounter(void);

extern void EgBoot_FlushRenderPasses(s32 param_a, s32 param_b, s32 param_c);
extern void EgBoot_InitGraphicsState(void);
extern void EgBoot_ResetSlotTables(void);
extern void EgBoot_InitVif1MainChain(s32 setup_first_tag);
extern void EgBoot_RenderSceneFrame(s32 allow_stream_overlay);
extern s32 EgBoot_SyncAndSwapDisplayBuffers(s32 frame_cycles);
extern void EgBoot_UpdateViewScreenMatrices(s32 use_shake_offset);
extern s32 EgBoot_RunLoadOrExitMenu(void);
extern void EgBoot_RunMemoryCardBootCheck(void);
extern void EgBoot_UpdateSceneNodeVisibility(void);
extern void EgBoot_UpdateFogMipAndOverlayState(void);
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);

extern void EgCore_InitDrawSliceDisplayEnv(void);
extern void EgCore_InitDrawSliceTexEnv(void);
extern void EgCore_RefreshHudAndTriggerEffect(void);
extern void EgCore_BuildHudStripQuads(void);
extern void EgCore_ClearAllTaskSlots(void);
extern void EgCore_ClearTransientTaskSlots(void);
extern void EgCore_TriggerOverlaySlotCheck(void);
extern void EgCore_UpdateHudOverlay(s32 mode);

extern void EgField_InitPlayerSpawnAndScene(void);
extern void EgField_UpdateRootSceneVisibility(void);
extern void EgField_ResetStageVisualState(void);
extern void EgField_UpdatePlayerAndSceneFrame(void);
extern void EgField_UpdateCameraAndSky(s32 reset_mode);

extern void EgEquip_ResetActorPools(void);
extern void EgEquip_InitTargetActorsFrameState(void);
extern void EgEquip_SyncAttachedEffectActors(void);

extern void EgAi_LoadAndInitStageTables(void);
extern void EgAi_LoadPartyStageResources(void);
extern void EgAi_InitPartyRenderPipeline(s32 mode);
extern void EgAi_UpdateAllDynamicEntities(void);

extern void EgStage_LoadStageSceneData(s32 stage_id);
extern s32 EgStage_RunPauseMenuLoop(void);

extern void EgScript_UploadVramTextures(void);
extern void EgScript_UploadSceneVramResources(void);
extern void EgScript_FreeSlotTag(s32 tag);
extern void EgScript_InitRenderBuffers(s32 is_enabled);
extern void EgScript_UpdateCombatEffectSlots(void);
extern void EgScript_ResetCombatEffectSlots(void);

extern s32 EgCombat_RunCameraPreviewLoop(void);
extern s32 EgCombat_RunTitleOverlayLoop(void);
extern void EgCombat_RunPromptModalLoop(s32 panel_type);
extern void EgCombat_UpdateScreenMetrics(void);

extern void EgMenu_ProcessDrawPackets(void);
extern void EgMenu_ClearDrawPackets(void);
extern void EgMenu_ResetAllState(void);
extern void EgMenu_UpdateAllTasks(void);

extern void EgRender_AssignObjectSlots(void *render_host);
extern void EgRender_ResetSlotPool(void);
extern void EgRender_UpdateParticlePhysics(void);
extern void EgRender_InitParticlePool(void);
extern void EgRender_InitRenderState(void);
extern void EgRender_ResetEffectSlots(void);
extern void EgRender_UpdateEffectSlots(void);
extern void EgRender_ProcessScriptSlots(void);
extern void EgRender_ResetCommandSlots(void);

extern void EgAnim_InitDefaultStreamLayout(void);
extern void EgAnim_ProcessDrawQueue(void);
extern void EgAnim_ApplyDefaultOverlayStyle(void);
extern void EgAnim_InitEquipmentPreviewStats(void);
extern s32 EgAnim_RunStatusPreviewMenu(void);

extern void EgWorld_SetSoundModeFlag(s32 mode);
extern void EgWorld_StopPendingVoice(void);
extern void EgWorld_ClearActiveBgmState(void);
extern void EgWorld_ResetAllSoundState(void);
extern void EgWorld_UpdateSoundChannels(void);
extern void EgWorld_FlushFadeOutChannels(void);
extern void EgWorld_ResetChannelZero(void);
extern void EgWorld_PollPadInputsAndSyncSlots(void);
extern void EgWorld_ApplyRemappedTables(s32 mode);
extern void EgWorld_LoadCdArchive(s32 entry_index, void *buffer, s32 buffer_size);

extern void EgBoot_UpdateFrameScene(void);
extern void EgBoot_StepAndRenderFrame(s32 mode);
extern void EgBoot_DispatchNodeRender(EgBootW10SceneNode *node, s32 mode, void (*callback)(void));
extern void EgBoot_RenderNodeShadowPass(void *node, s32 mode);
extern void EgEquip_UpdateTargetsAndEffects(void);
extern void EgEquip_UpdateAllActors(void);
extern void EgStage_LoadHudTextures(s32 mode);
extern void EgStage_ClearSaveChunkB(void);
extern void EgStage_ResetMenuAndHudState(void);
extern void EgMenu_ClearTitleOverlay(void);
extern void EgRender_TickAmbientSlotPool(void);
extern void EgRender_UpdateAmbientParticles(void);
extern void EgAnim_StepStreamMonitor(void);
extern void EgAnim_ResetDrawQueueCount(void);
extern void EgWorld_RestoreBanksAndStopSoundHandle(void *table_ptr);
extern s32 EgWorld_StepStageAudioSync(void);
extern s32 EgWorld_StopAndReleaseSoundHandle(s32 *handle);
extern void EgWorld_InitPadPortsAndSync(void);
extern void EgWorld_ResetPadAndPendingState(void);
extern void EgWorld_EnsurePartyArchiveLoaded(void);
extern void EgUtil_StartSystemTimer(void);

/* Static inline helpers to keep .c free of raw pointer casts */
static inline u32 *egboot_w10_u8_to_u32_ptr(u8 *ptr) {
    return (u32 *)(void *)ptr;
}

static inline EgBootW10Qword *egboot_w10_gif_buf(u32 buf_idx) {
    return (EgBootW10Qword *)(void *)g_egcore_gif_buffers[buf_idx];
}

static inline u32 egboot_w10_qwc_diff(const EgBootW10Qword *end_ptr, const EgBootW10Qword *base_ptr) {
    return (u32)(end_ptr - base_ptr);
}

static inline u8 egboot_w10_node_sub_mode(const EgBootW10SceneNode *node) {
    return ((const EgBootW10SceneNode220 *)(const void *)node)->sub_mode_219;
}

static inline void egboot_w10_vftoi0_qword(EgBootW10Qword *dst, const EgBootW10Vec4 *src) {
    dst->swords[0] = (s32)src->x;
    dst->swords[1] = (s32)src->y;
    dst->swords[2] = (s32)src->z;
    dst->swords[3] = (s32)src->w;
}

static inline s32 egboot_w10_is_dmac_gif_busy(void) {
    return ((*EGBOOT_W10_GIF_D2_CHCR) & EGBOOT_W10_DMAC_CHCR_ACTIVE) != 0U;
}

/* Lifted Wave 10 functions */
void EgBoot_MainGameLoop(void);
void EgBoot_SubmitOtRenderBuckets(void);
void EgBoot_SubmitFadeBlendOverlay(const EgBootW10OverlayCmd *cmd);

#endif /* EG_BOOT_SUBMIT_GAME_LOOP_H */
