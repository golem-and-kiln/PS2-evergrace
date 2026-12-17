#ifndef EG_ANIM_STATUS_PREVIEW_FADE_H
#define EG_ANIM_STATUS_PREVIEW_FADE_H

#include <math.h>
#include <string.h>
#include "common.h"

#define EG_ANIM_W8_DMAC_D2_CHCR (*(volatile u32 *)0x1000A000)

typedef struct EgAnimW8Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgAnimW8Vec4;

typedef struct EgAnimW8Matrix4 {
    EgAnimW8Vec4 cols[4];
} EgAnimW8Matrix4;

typedef struct EgAnimW8BoundsPair {
    EgAnimW8Vec4 min_vec;
    EgAnimW8Vec4 max_vec;
} EgAnimW8BoundsPair;

typedef struct EgAnimW8BoxRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgAnimW8BoxRect;

typedef struct EgAnimW8SpriteUvDesc {
    u16 w;
    u16 h;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgAnimW8SpriteUvDesc;

typedef struct EgAnimW8MeshAnimEntry {
    u8 pad_00[0x38];
    u16 vertex_count_38;
    u8 pad_3a[2];
    const EgAnimW8Vec4 *vertices_3c;
    u8 pad_40[0x10];
} EgAnimW8MeshAnimEntry;

typedef struct EgAnimW8MeshAnimTable {
    EgAnimW8MeshAnimEntry entries[1];
} EgAnimW8MeshAnimTable;

typedef struct EgAnimW8MeshPartHeader {
    u8 pad_00;
    u8 count_01;
    u8 pad_02[2];
} EgAnimW8MeshPartHeader;

typedef struct EgAnimW8MeshRig {
    u8 pad_00[0x08];
    EgAnimW8MeshAnimTable *anim_table_08;
    u8 pad_0c[0x14];
    EgAnimW8MeshPartHeader *part_header_20;
} EgAnimW8MeshRig;

typedef struct EgAnimW8MeshPart {
    EgAnimW8Matrix4 world_mat_00;
    u8 pad_40[0x6D];
    u8 parent_idx_ad;
    u8 anim_slot_ae;
    u8 pad_af[0x11];
} EgAnimW8MeshPart;

typedef struct EgAnimW8MeshPartsHolder {
    EgAnimW8MeshPart *parts_00;
} EgAnimW8MeshPartsHolder;

typedef struct EgAnimW8MeshCtx {
    u8 pad_00[0x110];
    EgAnimW8MeshRig *rig_110;
    u8 pad_114[0x04];
    EgAnimW8MeshPartsHolder *parts_118;
    u8 pad_11c[0x04];
    EgAnimW8Matrix4 *mat_ptr_120;
} EgAnimW8MeshCtx;

typedef struct EgAnimW8PanelState {
    u8 pad_00[0x20];
    s32 x_20;
    s32 y_24;
    s32 w_28;
    s32 h_2c;
    u8 pad_30[0x10];
    s32 state_40;
} EgAnimW8PanelState;

typedef struct EgAnimW8CameraNode {
    u8 pad_00[0x10];
    EgAnimW8PanelState *panel_10;
    void *vel_ptr_14;
} EgAnimW8CameraNode;

typedef struct EgAnimW8DualFadeSubObj {
    void *ptrs_00[8];
    void *ptrs_20[8];
    void *extra_40[7];
    void *panel_5c[7];
    void *panels_78[4];
} EgAnimW8DualFadeSubObj;

typedef struct EgAnimW8DualFadeSubContainer {
    u8 pad_00[0x10];
    EgAnimW8DualFadeSubObj obj;
} EgAnimW8DualFadeSubContainer;

typedef struct EgAnimW8CharInfo {
    u8 name_00[0x11];
    s8 offense_count_11;
    u8 pad_12[2];
    s32 height_14;
    s32 offense_text_off_18;
    s32 desc_text_off_1c;
} EgAnimW8CharInfo;

typedef struct EgAnimW8CharStatsEntry {
    u8 pad_00[0x0E];
    u16 power_0e;
    u8 pad_10[6];
    u16 status_mask_16;
} EgAnimW8CharStatsEntry;

typedef struct EgAnimW8CharStats {
    u8 pad_00[2];
    s16 hp_02;
    u8 pad_04[0x7C];
    EgAnimW8CharStatsEntry offense_80[4];
    u8 pad_e0[0x10];
    u8 resist_f0[4];
    u8 pad_f4[4];
    s16 defense_f8[7];
} EgAnimW8CharStats;

typedef struct EgAnimW8DualFadeBody {
    f32 delta_00;
    f32 delta_04;
    f32 delta_08;
    u8 pad_0c[4];
    EgAnimW8Vec4 half_extent_10;
    u8 resist_buf_20[0x0F];
    u8 str_len_2f;
    void *child_30;
    EgAnimW8CameraNode *cam_node_34;
    EgAnimW8PanelState *fade_38;
    EgAnimW8PanelState *fade_3c;
    void *slots_40[12];
    EgAnimW8DualFadeSubContainer *sub_70;
    const u8 *text_blob_74;
    EgAnimW8CharInfo *info_78;
    EgAnimW8CharStats *stats_7c;
    u8 pad_80[4];
    s8 paused_84;
    u8 pad_85[3];
} EgAnimW8DualFadeBody;

typedef struct EgAnimW8DualFadeTask {
    void (*callback)(struct EgAnimW8DualFadeTask *task);
    u8 pad_04[0x0C];
    EgAnimW8DualFadeBody body;
    f32 limit_x_98;
    f32 limit_y_9c;
    f32 limit_z_a0;
} EgAnimW8DualFadeTask;

typedef struct EgAnimW8RenderSlot {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0c;
    u8 pad_10[0x10];
    f32 f20;
    f32 f24;
    u8 pad_28[0xFC];
    void (*cb_124)(void);
    u32 slot_flags_128;
    void (*cb_12c)(void);
    void (*cb_130)(void);
    u8 pad_134[0x1C];
} EgAnimW8RenderSlot;

typedef struct EgAnimW8InputLatch {
    EgAnimW8RenderSlot slot_0;
    EgAnimW8RenderSlot slot_1;
    EgAnimW8RenderSlot slot_2;
    u8 pad_3f0[0x1800];
    u32 *tex_ptrs_1bf0[5];
    u32 *fill_buf_1c04;
    u8 pad_1c08;
    u8 tex_bank_pending_1c09;
    u8 result_1c0a;
    u8 pad_1c0b;
    u8 state_1c0c;
    u8 mode_1c0d;
    u8 pad_1c0e[0x72];
} EgAnimW8InputLatch;

typedef struct EgAnimW8TextBoxState {
    u8 bytes[0x10];
} EgAnimW8TextBoxState;

typedef struct EgAnimW8MenuOverlay {
    u8 pad_000[0x391];
    u8 state_391;
    u8 pad_392;
    u8 anim_phase_393;
    u8 pad_394[4];
    EgAnimW8TextBoxState text_box_398;
    EgAnimW8TextBoxState text_box_3a8;
    u8 pad_3b8[0x138];
} EgAnimW8MenuOverlay;

typedef struct EgAnimW8TexWorkBuf {
    u8 pad_00000[0x40000];
    u8 ready_40000;
} EgAnimW8TexWorkBuf;

typedef struct EgAnimW8HudMenuLayout {
    u8 pad_00000[0x40000];
    u8 ready_40000;
} EgAnimW8HudMenuLayout;

typedef struct EgAnimW8PartyStatus {
    u8 pad_00[0x8C];
    u8 color_8c;
    u8 color_8d;
    u8 color_8e;
    u8 pad_8f;
} EgAnimW8PartyStatus;

typedef struct EgAnimW8HudOverlay {
    u32 flags_00;
    u32 tint_04;
} EgAnimW8HudOverlay;

typedef struct EgAnimW8EnvState {
    u8 bytes[0x120];
} EgAnimW8EnvState;

typedef struct EgAnimW8RenderContext {
    u8 bytes[0x40];
} EgAnimW8RenderContext;

/* Existing canonical globals */
extern EgAnimW8Matrix4 g_egboot_vif_init_block_a;
extern EgAnimW8Matrix4 g_egboot_vif_init_block_b;
extern EgAnimW8RenderContext g_egscript_render_ctx_a;
extern EgAnimW8RenderContext g_egscript_render_ctx_b;
extern EgAnimW8RenderContext g_egscript_render_ctx_c;
extern EgAnimW8HudOverlay g_egcore_hud_overlay;
extern EgAnimW8Vec4 g_egfield_w8_cam_pos;
extern EgAnimW8Vec4 g_egmenu_fx_zero_vec;
extern EgAnimW8EnvState g_egequip_env_state;
extern EgAnimW8MeshCtx g_egworld_w7_mesh_ctx;
extern EgAnimW8PartyStatus g_egcore_party_status;
extern u8 g_egscript_gs_packet_table;
extern s32 g_egfield_warp_sound_handle;
extern f32 g_eganim_shared_scalar;
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern u32 g_egequip_default_state_id;
extern u32 *g_egboot_main_heap_ptr;
extern u32 *g_egboot_sub_heap_ptr;
extern u32 *g_egcore_draw_pool_cursor;
extern u32 *g_egcore_draw_slice_cursor;
extern u32 g_egutil_counter;
extern u32 *g_egcore_gif_cursor;
extern EgAnimW8InputLatch *g_eganim_input_latch;
extern EgAnimW8MenuOverlay *g_eganim_menu_overlay;
extern EgAnimW8TexWorkBuf *g_eganim_tex_work_buf;
extern EgAnimW8HudMenuLayout *g_eganim_hud_menu_layout;

/* New w8 globals */
extern const u8 g_eganim_w8_str_name[];
extern const u8 g_eganim_w8_str_height[];
extern const u8 g_eganim_w8_str_cm[];
extern const u8 g_eganim_w8_str_hp[];
extern const u8 g_eganim_w8_str_offense_status[];
extern const u8 g_eganim_w8_str_defense_status[];
extern const u8 g_eganim_w8_str_resist_table[];
extern const u8 g_eganim_w8_str_bullet[];
extern const EgAnimW8SpriteUvDesc g_eganim_w8_status_icon_uvs[7];
extern const u16 g_eganim_w8_status_icon_masks[7];
extern const EgAnimW8Vec4 g_eganim_w8_default_rot_vec;
extern f32 g_eganim_w8_latch_f08;
extern f32 g_eganim_w8_latch_f24;
extern f32 g_eganim_w8_latch_f158;
extern f32 g_eganim_w8_bounds_init_min;
extern f32 g_eganim_w8_bounds_init_max;
extern u32 g_eganim_w8_state_flag_a;
extern u32 g_eganim_w8_state_flag_b;
extern u8 g_eganim_w8_confirm_pending;

/* Existing canonical callees */
extern void EgAnim_UpdateDualFadeTask(EgAnimW8DualFadeTask *task);
extern void EgAnim_InitHudTexWorkAndClear(void);
extern void EgAnim_InitHudMenuArena(void);
extern s32 EgAnim_RunMenuConfirmLoop(void);
extern void EgAnim_ProcessDrawQueue(void);
extern u32 EgAnim_UpdateTexWorkFadeState(void);
extern void EgAnim_AllocAndDownloadGsTexture(u32 **out_ptr, s32 sbp, s32 ssax, s32 ssay, s32 width, s32 height);
extern void EgBoot_FlushRenderPasses(s32 param_a, s32 param_b, s32 param_c);
extern s32 EgBoot_SyncAndSwapDisplayBuffers(s32 frame_cycles);
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void EgBoot_UpdateNodeTransformFlip(EgAnimW8MeshCtx *node);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void EgBoot_SetGsTex1(s32 reg, s32 lcm, s32 mxl, s32 mmag, s32 mmin, s32 mtba, s32 mip_l, s32 mip_k);
extern void EgCombat_UpdateLoadMenuOverlay(EgAnimW8MenuOverlay *menu_state);
extern void EgCombat_UpdateAndDrawTextBox(EgAnimW8TextBoxState *box, s32 draw_mode);
extern void EgCore_BuildHudStripQuads(void);
extern void EgCore_InitDrawSliceDisplayEnv(void);
extern void EgCore_InitDrawSliceTexEnv(void);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, u32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern s32 EgField_UpdateEntityAnimAlt(EgAnimW8MeshCtx *entity, s32 anim_id, s32 step_param);
extern void EgField_UpdateSkyMatrices(void);
extern void EgScript_InitRenderBuffers(u32 *cursor);
extern void EgUtil_FillWords(u32 *dst, u32 fill_value, u32 word_count);
extern void EgWorld_UpdateSoundChannels(void);
extern void EgWorld_FlushFadeOutChannels(void);
extern void EgWorld_StopPendingVoice(void);
extern void *EgWorld_CreateMenuArrowPairTask(s32 show_left, s32 show_right);
extern void *EgWorld_CreateParticleQuadTask(s32 slot_param, const EgAnimW8BoxRect *rect, const EgAnimW8BoundsPair *bounds, const EgAnimW8Vec4 *pos_a, const EgAnimW8Vec4 *pos_b, f32 scale);
extern void *EgWorld_CreateMenuBoxTask(s32 x, s32 y, const u8 *text, s32 alpha, u32 flags, s32 param_f, s32 param_g);
extern void *EgWorld_CreateMenuSpriteTask(const u64 *header_desc, const EgAnimW8SpriteUvDesc *uv_desc, s32 pos_x, s32 pos_y, s32 alpha, u32 tint_rgb, u32 layer_flags);
extern s32 Timer_GetTicks(void);
extern void FlushCache(s32 mode);
extern s32 sceGsSyncPath(s32 mode, s32 timeout);
extern void GifDma_SendDefaultChain(void);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern u32 Memory_AlignUp(u32 value, u32 alignment);

/* Unnamed callees & function pointers */
extern void EgBoot_SetGsTest(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 sp0);
extern void EgBoot_LightClampVerts(void);
extern void EgBoot_LightVertsFloat(void);
extern void EgBoot_SubmitMeshGifTextured(void);
extern void EgBoot_SubmitEntityGifTexturedLit(void);
extern void EgBoot_TransformProjectClipVerts(void);
extern void EgBoot_TransformProjectVerts(void);
extern void EgCore_InitEntitySlot(EgAnimW8RenderSlot *slot, const EgAnimW8RenderContext *ctx, s32 mode, const void *pos, const void *rot, const void *scale);
extern void EgStage_LoadAnimTextureBank(s32 mode);
extern s32 EgStage_StepEquipPreviewLoad(s32 mode);
extern void EgMenu_RenderConfigMenu(EgAnimW8MenuOverlay *menu_state);
extern void EgAnim_ResetDrawQueueCount(void);
extern void EgAnim_UpdateStatusPreviewMenu(void);
extern void EgAnim_RenderMenuAndHudOverlay(void);
extern void EgAnim_RenderTexWorkPass(void);
extern void EgAnim_StartTexSlotsStreamLoad(void);
extern u32 EgAnim_PollTexSlotsStream(void);
extern s32 EgAnim_UpdateHudMenuState(void);
extern void EgAnim_RenderHudMenu(void);
extern void EgAnim_StartBgTexStreamLoad(s32 mode);
extern u32 EgAnim_PollBgTexStream(void);
extern void *EgWorld_CreateDigitLabelTask(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, u32 t2, u32 t3, s32 sp0);
extern void *EgWorld_CreateStatBarTask(s32 mode, s32 x, s32 y, s32 param_3, s32 value, s32 max_val, s32 param_6, s32 param_7, s32 style, u32 flags);
extern void EgWorld_RestoreBanksAndStopSoundHandle(void *table_ptr);
extern void EgWorld_PlayEnvVoice(s32 voice_id, s32 bank_id);
extern s32 EgWorld_StopAndReleaseSoundHandle(s32 *handle);
extern void EgWorld_PollPadInputsAndSyncSlots(void);

/* Pure inline helpers (casts / MMIO / VU0 math live here) */
static inline void eganim_w8_wait_dmac_d2(void) {
    while ((EG_ANIM_W8_DMAC_D2_CHCR & 0x100U) != 0U) {
    }
}

static inline f32 eganim_w8_f32_from_bits(u32 bits) {
    f32 val = 0.0f;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline u32 *eganim_w8_align_u32_ptr16(u32 *ptr) {
    uintptr_t raw = (uintptr_t)ptr;
    u32 low = (u32)(raw & 0xFU);
    u32 aligned_low = Memory_AlignUp(low, 16U);
    return (u32 *)(raw + (uintptr_t)(aligned_low - low));
}

static inline EgAnimW8InputLatch *eganim_w8_alloc_input_latch(void) {
    u32 *aligned = eganim_w8_align_u32_ptr16(g_egcore_draw_pool_cursor);
    g_egcore_draw_pool_cursor = aligned + (0x1C80U / 4U);
    Memory_ZeroWords(aligned, 0x720U);
    return (EgAnimW8InputLatch *)(void *)aligned;
}

static inline EgAnimW8MenuOverlay *eganim_w8_alloc_menu_overlay(void) {
    u32 *aligned = eganim_w8_align_u32_ptr16(g_egcore_draw_pool_cursor);
    g_egcore_draw_pool_cursor = aligned + (0x4F0U / 4U);
    Memory_ZeroWords(aligned, 0x13CU);
    return (EgAnimW8MenuOverlay *)(void *)aligned;
}

static inline void eganim_w8_copy_chars(u8 *dst, const u8 *src, u32 count) {
    strncpy((char *)dst, (const char *)src, (size_t)count);
}

static inline void eganim_w8_normalize_vec3(EgAnimW8Vec4 *vec) {
    f32 len_sq = vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
    f32 len = sqrtf(len_sq);
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        vec->x *= inv;
        vec->y *= inv;
        vec->z *= inv;
    } else {
        vec->x = 0.0f;
        vec->y = 0.0f;
        vec->z = 0.0f;
    }
}

static inline EgAnimW8Vec4 eganim_w8_mul_mat_vec4(const EgAnimW8Matrix4 *mat, const EgAnimW8Vec4 *v) {
    EgAnimW8Vec4 out;
    out.x = mat->cols[0].x * v->x + mat->cols[1].x * v->y + mat->cols[2].x * v->z + mat->cols[3].x * v->w;
    out.y = mat->cols[0].y * v->x + mat->cols[1].y * v->y + mat->cols[2].y * v->z + mat->cols[3].y * v->w;
    out.z = mat->cols[0].z * v->x + mat->cols[1].z * v->y + mat->cols[2].z * v->z + mat->cols[3].z * v->w;
    out.w = mat->cols[0].w * v->x + mat->cols[1].w * v->y + mat->cols[2].w * v->z + mat->cols[3].w * v->w;
    return out;
}

static inline void eganim_w8_expand_bounds(EgAnimW8BoundsPair *bounds, const EgAnimW8Vec4 *pt) {
    if (pt->x < bounds->min_vec.x) {
        bounds->min_vec.x = pt->x;
    }
    if (pt->y < bounds->min_vec.y) {
        bounds->min_vec.y = pt->y;
    }
    if (pt->z < bounds->min_vec.z) {
        bounds->min_vec.z = pt->z;
    }
    if (pt->x > bounds->max_vec.x) {
        bounds->max_vec.x = pt->x;
    }
    if (pt->y > bounds->max_vec.y) {
        bounds->max_vec.y = pt->y;
    }
    if (pt->z > bounds->max_vec.z) {
        bounds->max_vec.z = pt->z;
    }
}

/* Lifted functions */
void EgAnim_InitStatusPreviewScene(void);
s32 EgAnim_RunStatusPreviewMenu(void);
void EgAnim_RunTexWorkFadeLoop(void);
void EgAnim_RunHudMenuArenaLoop(void);
void EgAnim_InitDualFadeTask(EgAnimW8DualFadeTask *task);

#endif /* EG_ANIM_STATUS_PREVIEW_FADE_H */
