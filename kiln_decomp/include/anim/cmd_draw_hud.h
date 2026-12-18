#ifndef EG_ANIM_CMD_DRAW_HUD_H
#define EG_ANIM_CMD_DRAW_HUD_H

#include <math.h>
#include "common.h"

typedef union EgAnimW12SpriteQword {
    u64 u64x2[2];
    u32 u32x4[4];
} EgAnimW12SpriteQword;

typedef struct EgAnimW12Rgba {
    u32 r;
    u32 g;
    u32 b;
    u32 a;
} EgAnimW12Rgba;

typedef struct EgAnimW12SpriteDesc {
    u8 header[8];
    s32 width_08;
    s32 height_0c;
    u8 payload[16];
} EgAnimW12SpriteDesc;

typedef struct EgAnimW12Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgAnimW12Vec4;

typedef struct EgAnimW12CoordPair {
    f32 coords[2];
} EgAnimW12CoordPair;

typedef struct EgAnimW12HudMenuLayout {
    u8 pad_00000[0x40001];
    u8 state_40001;
    u8 prev_state_40002;
    s8 selected_slot_40003;
    s8 confirm_cursor_40004;
    s8 confirm_target_40005;
    s8 max_confirm_idx_40006;
    u8 input_ready_40007;
    u8 pad_40008[0x0C];
    s32 frame_counter_40014;
    f32 pos_x_40018;
    f32 pos_y_4001c;
    u32 cursor_alpha_40020;
    s32 pad_hold_frames_40024[4];
    s32 confirm_alpha_a_40034;
    s32 confirm_alpha_b_40038;
    u8 pad_4003c[0x08];
    EgAnimW12CoordPair x_coords_40044[12];
    EgAnimW12CoordPair y_coords_400a4[12];
} EgAnimW12HudMenuLayout;

typedef struct EgAnimW12TexWorkBuf {
    u8 pad_00[0x40001];
    u8 state_01;
    s8 target_idx_02;
    s8 next_idx_03;
    s8 max_idx_04;
    u8 pad_05[11];
    u32 frame_counter_10;
    s32 fade_alpha_14;
    u8 pad_18[8];
    s32 slot_alphas_20[8];
} EgAnimW12TexWorkBuf;

typedef struct EgAnimW12RenderRig {
    u8 pad_00[0x34];
    s32 *sound_handle_ptr_34;
} EgAnimW12RenderRig;

typedef struct EgAnimW12RenderActor {
    u8 pad_000[0x110];
    EgAnimW12RenderRig *rig_110;
    u8 pad_114[0x2D];
    u8 state_141;
} EgAnimW12RenderActor;

typedef struct EgAnimW12EquipSlot {
    u8 pad_000[0x110];
    EgAnimW12RenderRig *rig_110;
    u8 pad_114[0x3C];
} EgAnimW12EquipSlot;

typedef struct EgAnimW12PartyStatus {
    u32 flags_00;
    u8 pad_04[0x20];
    s16 stat_24;
    u8 pad_26[0x3A];
    u16 timers_60[4][2];
    u8 rate_70;
    u8 rate_71;
    u8 rate_72;
    u8 pad_73[9];
} EgAnimW12PartyStatus;

typedef struct EgAnimW12SpawnPos {
    u8 pad_00[0x2A0];
    s16 stat_2a0;
    u8 pad_2a2[4];
    s16 stat_2a6;
} EgAnimW12SpawnPos;

typedef struct EgAnimW12EffectSlotPair {
    s32 slot_id;
    s32 slot_param;
} EgAnimW12EffectSlotPair;

typedef struct EgAnimW12BoxRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgAnimW12BoxRect;

typedef struct EgAnimW12BoxPreset {
    EgAnimW12BoxRect rect;
    u32 color_a;
    u32 color_b;
    u32 color_c;
    s32 layer_z;
} EgAnimW12BoxPreset;

typedef struct EgAnimW12TaskHeader {
    void *callback;
    s8 type_id;
    s8 pause_flag;
    u8 done_flag;
    u8 visible_flag;
    s32 reserved_08;
    s32 reserved_0c;
} EgAnimW12TaskHeader;

typedef struct EgAnimW12CommandWaitBody {
    void *panel;
    u32 wait_state_04;
    u8 fade_active_08;
    u8 pad_09[3];
} EgAnimW12CommandWaitBody;

typedef struct EgAnimW12CommandWaitWidget {
    EgAnimW12TaskHeader header;
    EgAnimW12CommandWaitBody body;
} EgAnimW12CommandWaitWidget;

typedef struct EgAnimW12ItemListBody {
    void *slots_00[15];
    u32 list_state_3c;
    u32 scroll_offset_40;
    u32 cursor_row_44;
    u32 cursor_col_48;
    void *texture_bank_4c;
    s32 base_x_50;
    s32 base_y_54;
    s32 step_x_58;
    s32 step_y_5c;
    u32 anim_timer_60;
    u32 anim_phase_64;
    u32 color_68;
    u8 input_lock_6c;
    u8 ready_state_6d;
    u8 pad_6e[2];
} EgAnimW12ItemListBody;

typedef struct EgAnimW12ItemListWidget {
    EgAnimW12TaskHeader header;
    EgAnimW12ItemListBody body;
} EgAnimW12ItemListWidget;

typedef struct EgAnimW12ScriptCtx {
    u8 header[0x20];
    s32 regs[16];
    f32 float_regs[16];
} EgAnimW12ScriptCtx;

typedef struct EgAnimW12FlagOp {
    s32 cmd;
    s32 value;
    u8 pad_08[0x38];
    s32 active;
} EgAnimW12FlagOp;

typedef struct EgAnimW12EffectSlotOp {
    u32 target_kind;
    u32 target_id;
    s32 slot_id;
    s32 slot_param;
    u8 pad_10[0x30];
    s32 active;
} EgAnimW12EffectSlotOp;

typedef struct EgAnimW12Vec3DistOp {
    f32 x0;
    f32 y0;
    f32 z0;
    f32 x1;
    f32 y1;
    f32 z1;
    s32 dst_reg;
    u8 pad_1c[0x24];
    s32 active;
} EgAnimW12Vec3DistOp;

typedef struct EgAnimW12DrawPacketOp {
    u32 target_kind;
    u32 target_id;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    s32 kind;
    s32 flags;
    s32 lifetime;
    f32 radius;
    u8 pad_30[0x10];
    s32 active;
} EgAnimW12DrawPacketOp;

typedef struct EgAnimW12SoundPosOp {
    f32 x;
    f32 y;
    f32 z;
    s32 handle_idx;
    s32 bank_id;
    s32 vol;
    s32 param_4;
    s32 param_5;
    s32 param_6;
    u8 pad_24[0x1C];
    s32 active;
} EgAnimW12SoundPosOp;

typedef struct EgAnimW12SoundTargetOp {
    u32 target_kind;
    u32 target_id;
    s32 handle_idx;
    s32 bank_id;
    s32 vol;
    s32 param_4;
    s32 param_5;
    s32 param_6;
    u8 pad_20[0x20];
    s32 active;
} EgAnimW12SoundTargetOp;

typedef struct EgAnimW12OverlayTransformOp {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0c;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1c;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2c;
    s32 mode_30;
    s32 mode_34;
    s32 mode_38;
    s32 mode_3c;
    s32 active;
} EgAnimW12OverlayTransformOp;

STATIC_ASSERT(sizeof(EgAnimW12SpriteQword) == 0x10, "EgAnimW12SpriteQword size");
STATIC_ASSERT(sizeof(EgAnimW12Rgba) == 0x10, "EgAnimW12Rgba size");
STATIC_ASSERT(sizeof(EgAnimW12SpriteDesc) == 0x20, "EgAnimW12SpriteDesc size");
STATIC_ASSERT(sizeof(EgAnimW12Vec4) == 0x10, "EgAnimW12Vec4 size");
STATIC_ASSERT(offsetof(EgAnimW12HudMenuLayout, x_coords_40044) == 0x40044, "EgAnimW12HudMenuLayout x_coords offset");
STATIC_ASSERT(offsetof(EgAnimW12HudMenuLayout, y_coords_400a4) == 0x400A4, "EgAnimW12HudMenuLayout y_coords offset");
STATIC_ASSERT(offsetof(EgAnimW12PartyStatus, timers_60) == 0x60, "EgAnimW12PartyStatus timers_60 offset");
STATIC_ASSERT(offsetof(EgAnimW12PartyStatus, rate_72) == 0x72, "EgAnimW12PartyStatus rate_72 offset");
STATIC_ASSERT(sizeof(EgAnimW12EffectSlotPair) == 0x08, "EgAnimW12EffectSlotPair size");
STATIC_ASSERT(sizeof(EgAnimW12BoxPreset) == 0x20, "EgAnimW12BoxPreset size");
STATIC_ASSERT(offsetof(EgAnimW12FlagOp, active) == 0x40, "EgAnimW12FlagOp active offset");
STATIC_ASSERT(offsetof(EgAnimW12EffectSlotOp, active) == 0x40, "EgAnimW12EffectSlotOp active offset");
STATIC_ASSERT(offsetof(EgAnimW12Vec3DistOp, active) == 0x40, "EgAnimW12Vec3DistOp active offset");
STATIC_ASSERT(offsetof(EgAnimW12DrawPacketOp, active) == 0x40, "EgAnimW12DrawPacketOp active offset");
STATIC_ASSERT(offsetof(EgAnimW12SoundPosOp, active) == 0x40, "EgAnimW12SoundPosOp active offset");
STATIC_ASSERT(offsetof(EgAnimW12SoundTargetOp, active) == 0x40, "EgAnimW12SoundTargetOp active offset");
STATIC_ASSERT(offsetof(EgAnimW12OverlayTransformOp, active) == 0x40, "EgAnimW12OverlayTransformOp active offset");

/* Existing canonical globals */
extern EgAnimW12HudMenuLayout *g_eganim_hud_menu_layout;
extern void *g_eganim_bg_tex_arena;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern const EgAnimW12SpriteDesc g_eganim_w9_hud_banner_descs[14];
extern u32 g_egscript_overlay_config;
extern void *g_eganim_texture_bank;
extern u8 g_eganim_list_entry_count;
extern EgAnimW12PartyStatus g_egcore_party_status;
extern EgAnimW12EquipSlot g_egfield_equip_slots[];
extern EgAnimW12SpawnPos g_egfield_spawn_pos;
extern s32 g_egfield_warp_sound_handle;
extern s32 g_egscript_gs_packet_table[];
extern s32 g_egrender_command_pending;
extern EgAnimW12TexWorkBuf *g_eganim_tex_work_buf;

/* New Wave 12 globals */
extern EgAnimW12EffectSlotPair g_eganim_w12_effect_slot_pair;
extern const EgAnimW12BoxPreset g_eganim_w12_wait_box_preset;

/* Existing canonical and unnamed callees */
extern void *EgField_UploadTexAndClut(void *tex_header);
extern EgAnimW12SpriteQword *EgBoot_AppendSpriteGifQuad(
    EgAnimW12SpriteQword *out_pkt,
    const EgAnimW12SpriteQword *uv_pair,
    const EgAnimW12SpriteQword *rgba_qword,
    s32 x0,
    s32 y0,
    s32 width,
    s32 height);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern void *PoolAlpha_AllocSlot(void);
extern void *EgAnim_CreateDetailSpriteWidget(
    s32 item_id,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    s32 init_now,
    u32 layer_z);
extern void GifDma_SendDefaultChain(void);
extern void EgWorld_InitItemSlotGridArrows(void *task);
extern void EgBoot_DrawCenterFadeOverlay(u32 r, u32 g, u32 b);
extern void EgAnim_DrawHudPanels(u32 alpha);
extern void EgAnim_DrawEquipSlotIcons(s32 slot_a, s32 slot_b);
extern void EgAnim_DrawHudBanner(void);
extern void EgAnim_DrawHudGaugeBar(void);
extern void EgAnim_RenderDualBgLayerPass(void);
extern void EgAnim_DrawHudCounterText(void);
extern EgAnimW12RenderActor *EgRender_ResolveTarget(u32 target_kind, u32 target_id, void *ctx);
extern s32 EgRender_DispatchEffectSlot(
    s32 mode,
    s32 param_a,
    s32 param_b,
    EgAnimW12EffectSlotPair *arg_a,
    EgAnimW12RenderActor *actor);
extern s32 EgWorld_PlaySoundEffectAtTarget(
    void *target,
    s32 sound_handle,
    s32 bank_id,
    s32 vol,
    s32 param_4,
    s32 param_5,
    s32 param_6,
    s32 param_7,
    s32 param_8);
extern s32 EgWorld_PlaySoundEffectAtPos(
    const EgAnimW12Vec4 *pos,
    s32 sound_handle,
    s32 bank_id,
    s32 vol,
    s32 param_4,
    s32 param_5,
    s32 param_6,
    s32 param_7,
    s32 param_8);
extern void *EgActor_AllocDrawPacket(
    EgAnimW12RenderActor *actor,
    s32 kind,
    s32 flags,
    s32 lifetime,
    const EgAnimW12Vec4 *pos,
    const EgAnimW12Vec4 *vel,
    void *callback,
    f32 radius);
extern void EgAnim_DrawSpriteBufferPass(s32 slot_index);
extern void EgAnim_RenderHudSlotOverlay(void);
extern void EgBoot_SetOverlayTransform(
    u64 packed_flags,
    f32 f0,
    f32 f1,
    f32 f2,
    f32 f3,
    f32 f4,
    f32 f5,
    f32 f6,
    f32 f7,
    f32 f8,
    f32 f9,
    f32 f10,
    f32 f11);
extern void *EgWorld_CreateWindowRectTask(
    const EgAnimW12BoxRect *rect,
    u32 color_a,
    u32 color_b,
    u32 color_c,
    s32 layer_z);
extern void TaskNode_ResetTransform(void *task);
extern void EgAnim_BindCommandWaitStep(void *widget);

/* Wave 12 lifted functions */
extern void EgAnim_DrawHudMenuSlots(void);
extern s32 EgAnim_CmdSetOverlayFlag(void *ctx, EgAnimW12FlagOp *op);
extern EgAnimW12ItemListWidget *EgAnim_CreateItemListGridWidget(s32 x, s32 y, u32 color);
extern void EgAnim_ApplyStatusTimerMask(u32 flags);
extern void EgAnim_RenderHudMenu(void);
extern s32 EgAnim_CmdDispatchEffectSlot(void *ctx, EgAnimW12EffectSlotOp *op);
extern void EgAnim_HealPlayerPercent(s32 percent);
extern s32 EgAnim_CmdVec3Dist(EgAnimW12ScriptCtx *ctx, EgAnimW12Vec3DistOp *op);
extern s32 EgAnim_CmdAllocDrawPacket(void *ctx, EgAnimW12DrawPacketOp *op);
extern s32 EgAnim_CmdPlaySoundAtPos(void *ctx, EgAnimW12SoundPosOp *op);
extern s32 EgAnim_CmdPlaySoundOnTarget(void *ctx, EgAnimW12SoundTargetOp *op);
extern void EgAnim_RenderTexWorkPass(void);
extern s32 EgAnim_CmdSetOverlayTransform(void *ctx, EgAnimW12OverlayTransformOp *op);
extern EgAnimW12CommandWaitWidget *EgAnim_CreateCommandWaitWidget(void);

/* Pure inline helpers (keep raw casts out of .c) */
static inline EgAnimW12SpriteQword *eganim_w12_gif_qword_buf(u32 idx) {
    return (EgAnimW12SpriteQword *)(void *)g_egcore_gif_buffers[idx];
}

static inline void eganim_w12_write_qword_u64(EgAnimW12SpriteQword *qword, u64 lo, u64 hi) {
    qword->u64x2[0] = lo;
    qword->u64x2[1] = hi;
}

static inline void eganim_w12_write_qword_u32(
    EgAnimW12SpriteQword *qword,
    u32 w0,
    u32 w1,
    u32 w2,
    u32 w3) {
    qword->u32x4[0] = w0;
    qword->u32x4[1] = w1;
    qword->u32x4[2] = w2;
    qword->u32x4[3] = w3;
}

static inline const EgAnimW12SpriteQword *eganim_w12_desc_as_qwords(const EgAnimW12SpriteDesc *desc) {
    return (const EgAnimW12SpriteQword *)(const void *)desc;
}

static inline const EgAnimW12SpriteQword *eganim_w12_rgba_as_qword(const EgAnimW12Rgba *rgba) {
    return (const EgAnimW12SpriteQword *)(const void *)rgba;
}

static inline void eganim_w12_send_scratchpad(
    const EgAnimW12SpriteQword *base,
    const EgAnimW12SpriteQword *end) {
    u32 qwc = (u32)(((uintptr_t)end - (uintptr_t)base) >> 4);
    GifDma_SendScratchpadChain((u32)(uintptr_t)base, qwc);
}

static inline void eganim_w12_toggle_gif_buffer(void) {
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
}

static inline void *eganim_w12_fn_as_ptr_init_grid(void) {
    return (void *)EgWorld_InitItemSlotGridArrows;
}

static inline void *eganim_w12_fn_as_ptr_bind_wait(void) {
    return (void *)EgAnim_BindCommandWaitStep;
}

static inline u64 eganim_w12_pack_overlay_modes(s32 m0, s32 m1, s32 m2, s32 m3) {
    return ((u64)(s64)m0) | (((u64)(s64)m1) << 2) | (((u64)(s64)m2) << 4) | (((u64)(s64)m3) << 6);
}

#endif /* EG_ANIM_CMD_DRAW_HUD_H */
