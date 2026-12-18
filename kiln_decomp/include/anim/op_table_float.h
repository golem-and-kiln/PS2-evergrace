#ifndef EG_ANIM_OP_TABLE_FLOAT_H
#define EG_ANIM_OP_TABLE_FLOAT_H

#include <stdint.h>
#include "common.h"

typedef struct EgAnimW6Vec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgAnimW6Vec4f;

typedef struct EgAnimW6TargetBody {
    u8 reserved00[0x30];
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    f32 scale_w;
} EgAnimW6TargetBody;

typedef struct EgAnimW6Vec2Op {
    u32 target_kind;
    u32 target_id;
    f32 val_08;
    f32 val_0c;
    u8 reserved10[0x30];
    s32 active;
} EgAnimW6Vec2Op;

typedef struct EgAnimW6CamTrackOp {
    u32 target_kind;
    u32 target_id;
    f32 f08;
    f32 f0c;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1c;
    f32 f20;
    u8 reserved24[0x1C];
    s32 active;
} EgAnimW6CamTrackOp;

typedef struct EgAnimW6StageWorkB {
    u8 reserved00;
    u8 state_01;
    u8 stream_ready_02;
    u8 reserved03[0x0D];
    void *target;
    u8 reserved14[0x04];
    f32 f18;
    f32 f1c;
    u8 reserved20[0x04];
    f32 f24;
    f32 f28;
    u8 reserved2c[0x34];
    f32 f60;
    f32 f64;
    f32 f68;
} EgAnimW6StageWorkB;

typedef struct EgAnimW6WordOp {
    s32 value;
    u8 reserved04[0x3C];
    s32 active;
} EgAnimW6WordOp;

typedef struct EgAnimW6TableOp {
    s32 row;
    s32 col;
    s32 dst_reg;
    u8 reserved0c[0x34];
    s32 active;
} EgAnimW6TableOp;

typedef struct EgAnimW6TableStoreOp {
    s32 row;
    s32 col;
    s32 value;
    u8 reserved0c[0x34];
    s32 active;
} EgAnimW6TableStoreOp;

typedef struct EgAnimW6ScriptCtx {
    u8 header[0x20];
    s32 regs[16];
    f32 float_regs[16];
} EgAnimW6ScriptCtx;

typedef struct EgAnimW6ChannelSlot {
    s32 channel_owner_00;
    u8 active_04;
    u8 mode_05;
    s16 val_06;
    void *target_08;
    u8 reserved0c[0x04];
} EgAnimW6ChannelSlot;

typedef struct EgAnimW6SlotIndexOp {
    s32 slot_index;
    u8 reserved04[0x3C];
    s32 active;
} EgAnimW6SlotIndexOp;

typedef struct EgAnimW6FloatRegOp {
    f32 value;
    s32 reg_index;
    u8 reserved08[0x38];
    s32 active;
} EgAnimW6FloatRegOp;

typedef struct EgAnimW6IntRegOp {
    s32 value;
    s32 reg_index;
    u8 reserved08[0x38];
    s32 active;
} EgAnimW6IntRegOp;

typedef struct EgAnimW6StreamMonitor {
    u8 flags; /* byte 0x00 of flags word (matches PS2 RDRAM 0x00317EE8 layout) */
    u8 param_01;
    u8 anim_state_02;
    u8 anim_substate_03;
    u8 param_04;
    u8 param_05;
    u8 reserved06;
    u8 cursor_mode_07;
    u8 pending_mode_08;
    u8 current_mode_09;
    u8 reserved0a[0x02];
    u8 anim_period_0c;
    u8 anim_step_0d;
    u8 anim_phase_0e;
    u8 reserved0f;
    const u8 *text_ptr;
    s32 text_scroll_14;
    u8 reserved18[0x0C];
    u32 zero_words[3];
    s16 box_x;
    s16 box_y;
    s16 box_w;
    s16 box_h;
} EgAnimW6StreamMonitor;

typedef struct EgAnimW6GridASlot {
    u8 header_00[0x02];
    u8 payload_02[9];
    u8 slot_flags_0b;
    u8 slot_state_0c;
    u8 reserved0d[0x03];
} EgAnimW6GridASlot;

typedef struct EgAnimW6GridA {
    u8 header_00[0x10];
    u32 words_10[16];
    u8 reserved50[0x110];
    u32 words_160[16];
} EgAnimW6GridA;

typedef struct EgAnimW6GridBSlot {
    u8 header_00[0x02];
    u8 payload_02[12];
    u8 reserved0e[0x02];
} EgAnimW6GridBSlot;

typedef struct EgAnimW6WidgetHeader {
    u8 reserved00[0x06];
    u8 dismiss_06;
    u8 reserved07[0x39];
    s32 state_40;
} EgAnimW6WidgetHeader;

typedef struct EgAnimW6WidgetLink {
    u8 reserved00[0x06];
    u8 dismiss_06;
    u8 reserved07[0x09];
    EgAnimW6WidgetHeader *panel;
} EgAnimW6WidgetLink;

extern EgAnimW6StageWorkB g_egfield_stage_work_b;
extern u8 g_egequip_global_action_mode;
extern u8 g_egfield_spawn_slots_e[];
extern s32 g_eganim_w6_area_flag_value;
extern s32 g_egactor_slot_masks_a[40][16];
extern f32 g_egactor_slot_masks_b[40][16];
extern EgAnimW6ChannelSlot g_eganim_w6_channel_slots[16];
extern EgAnimW6StreamMonitor g_eganim_stream_monitor;
extern s32 g_eganim_frame_limit;
extern s32 g_eganim_stream_box_x;
extern s32 g_eganim_stream_box_y;
extern s32 g_eganim_stream_pos_x;
extern s32 g_eganim_stream_pos_y;
extern s32 g_eganim_w6_dialog_x;
extern s32 g_eganim_w6_dialog_y;
extern s32 g_eganim_w6_dialog_w;
extern s32 g_eganim_w6_dialog_h;
extern u8 *g_eganim_w6_grid_sprite_bank;
extern u32 *g_egcore_draw_pool_cursor;
extern void *g_egscript_vram_texture_handles[7];
extern void *g_eganim_tex_slots;
extern void *g_eganim_tex_work_buf;
extern void *g_eganim_w6_tex_pool_base;
extern void *g_eganim_bg_tex_arena;
extern void *g_eganim_w6_arena_cursor;
extern void *g_eganim_hud_menu_layout;

extern void *EgRender_ResolveTarget(u32 target_kind, u32 target_id, void *ctx);
extern void EgAnim_MeasureTextLayout(const u8 *text, s32 *out_max_cols, s32 *out_lines);
extern void EgAnim_LayoutHudMenuGrid(void);
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern s32 EgBoot_DownloadGsTexture(void *dst, s32 sbp, s32 ssax, s32 ssay, s32 width, s32 height, s32 psm);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern void Memory_CopyBytes(u8 *dst, const u8 *src, u32 byte_count);
extern u32 Memory_AlignUp(u32 value, u32 alignment);
extern void sceGsSyncPath(s32 mode, s32 timeout);

static inline u32 *eganim_w6_align_u32_ptr16(u32 *ptr) {
    uintptr_t raw = (uintptr_t)ptr;
    u32 low = (u32)(raw & 0xFU);
    u32 aligned_low = Memory_AlignUp(low, 16U);
    return (u32 *)(raw + (uintptr_t)(aligned_low - low));
}

static inline u8 *eganim_w6_offset_bytes(void *base, u32 offset) {
    return (u8 *)base + offset;
}

static inline u32 *eganim_w6_offset_u32(void *base, u32 offset) {
    return (u32 *)(void *)((u8 *)base + offset);
}

static inline void eganim_w6_write_s32_at(u8 *base, u32 offset, s32 val) {
    *(s32 *)(void *)(base + offset) = val;
}

static inline void eganim_w6_write_f32_at(u8 *base, u32 offset, f32 val) {
    *(f32 *)(void *)(base + offset) = val;
}

static inline void eganim_w6_zero_words(void *dst, u32 word_count) {
    Memory_ZeroWords((u32 *)dst, word_count);
}

static inline EgAnimW6GridASlot *eganim_w6_grid_a_slot(EgAnimW6GridA *grid, s32 idx) {
    u8 *base = (u8 *)grid;
    return (EgAnimW6GridASlot *)(void *)(base + 0x40U + (u32)idx * 16U);
}

static inline EgAnimW6GridBSlot *eganim_w6_grid_b_slot(void *dst, s32 idx) {
    u8 *base = (u8 *)dst;
    return (EgAnimW6GridBSlot *)(void *)(base + (u32)idx * 16U);
}

s32 EgAnim_OpSetTargetScaleXZ(void *script_ctx, EgAnimW6Vec2Op *node);
s32 EgAnim_OpTriggerCameraTrack(void *script_ctx, EgAnimW6CamTrackOp *node);
s32 EgAnim_OpSetFlagIfAreaActive(void *unused_ctx, EgAnimW6WordOp *node);
s32 EgAnim_OpLoadTableWord(EgAnimW6ScriptCtx *script_ctx, EgAnimW6TableOp *node);
s32 EgAnim_OpStoreTableWord(void *unused_ctx, EgAnimW6TableStoreOp *node);
s32 EgAnim_OpLoadTableFloat(EgAnimW6ScriptCtx *script_ctx, EgAnimW6TableOp *node);
s32 EgAnim_OpFreeChannelSlot(void *unused_ctx, EgAnimW6SlotIndexOp *node);
s32 EgAnim_OpFloatToIntRegister(EgAnimW6ScriptCtx *script_ctx, EgAnimW6FloatRegOp *node);
s32 EgAnim_OpAbsIntRegister(EgAnimW6ScriptCtx *script_ctx, EgAnimW6IntRegOp *node);
s32 EgAnim_OpAbsFloatRegister(EgAnimW6ScriptCtx *script_ctx, EgAnimW6FloatRegOp *node);
void EgAnim_InitStreamDialogBox(const u8 *text, u8 param_a, u8 param_b, u8 param_c, u32 flag_bit);
void *EgAnim_InitGridSpritesA(u16 packed_id, EgAnimW6GridA *dst);
void *EgAnim_InitGridSpritesB(u16 packed_id, void *dst);
void EgAnim_AllocAndDownloadGsTexture(u32 **out_ptr, s32 sbp, s32 ssax, s32 ssay, s32 width, s32 height);
void EgAnim_UploadFontTexturePages(void);
void EgAnim_InitHudTexWorkAndClear(void);
void EgAnim_InitHudMenuArena(void);
void EgAnim_DismissLinkedWidgets(EgAnimW6WidgetLink *widget);

#endif /* EG_ANIM_OP_TABLE_FLOAT_H */
