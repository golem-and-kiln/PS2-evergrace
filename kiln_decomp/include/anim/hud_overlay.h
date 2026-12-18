#ifndef EG_ANIM_HUD_OVERLAY_H
#define EG_ANIM_HUD_OVERLAY_H

#include <string.h>
#include "common.h"

typedef struct EgAnimW10Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgAnimW10Vec4;

typedef struct EgAnimW10SpriteUvDesc {
    u16 w;
    u16 h;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgAnimW10SpriteUvDesc;

typedef struct EgAnimW10RenderSlot {
    EgAnimW10Vec4 pos;
    u8 pad_10[0x10];
    EgAnimW10Vec4 rot;
    u8 pad_30[0xF4];
    void (*cb_124)(void);
    u32 pad_128;
    void (*cb_12c)(void);
    void (*cb_130)(void);
    u8 pad_134[0x1C];
} EgAnimW10RenderSlot;

typedef struct EgAnimW10InputLatch {
    EgAnimW10RenderSlot slot_0;
    EgAnimW10RenderSlot slot_1;
    EgAnimW10RenderSlot slot_2;
    EgAnimW10Vec4 vecs_3f0[256];
    f32 rot_x_13f0[256];
    f32 rot_y_17f0[256];
    u32 *tex_ptrs_1bf0[5];
    u32 *fill_buf_1c04;
    u8 save_tier_1c08;
    u8 pad_1c09;
    u8 result_1c0a;
    u8 pad_1c0b;
    u8 state_1c0c;
    u8 mode_1c0d;
    u8 cursor_index_1c0e;
    u8 pad_1c0f;
    u8 alpha_1c10;
    u8 alpha_1c11;
    u8 overlay_alpha_1c12;
    u8 card_alpha_1c13;
    u8 pulse_alpha_1c14;
    u8 sub_arrow_alpha_1c15;
    u8 backdrop_alpha_1c16;
    u8 lr_blend_weight_1c17;
    u8 crossfade_t_1c18;
    u8 submenu_alpha_1c19;
    u8 fade_1c1a;
    u8 highlight_wipe_1c1b;
    u8 tex_wipe_row_1c1c;
    u8 pad_1c1d[5];
    s16 s16_1c22;
    s16 s16_1c24;
    s16 s16_1c26;
    s16 s16_1c28;
    s16 s16_1c2a;
    s16 s16_1c2c;
    s16 s16_1c2e;
    s16 s16_1c30;
    s16 s16_1c32;
    s16 s16_1c34;
    s16 s16_1c36;
    s16 s16_1c38;
    s16 s16_1c3a;
    s16 s16_1c3c;
    s16 s16_1c3e;
    s16 s16_1c40;
    s16 s16_1c42;
    s16 s16_1c44;
    s16 s16_1c46;
    s16 s16_1c48;
    s16 s16_1c4a;
    s16 s16_1c4c;
    s16 s16_1c4e;
    s16 s16_1c50;
    s16 s16_1c52;
    s16 s16_1c54;
    u8 pad_1c56[4];
    s16 s16_1c5a;
    u8 pad_1c5c[4];
    s16 s16_1c60;
    s16 s16_1c62;
    s16 s16_1c64;
    s16 s16_1c66;
    s16 s16_1c68;
    s16 s16_1c6a;
    s16 s16_1c6c;
    s16 s16_1c6e;
    s16 s16_1c70;
    s16 s16_1c72;
    u8 pad_1c74[0xC];
} EgAnimW10InputLatch;

typedef struct EgAnimW10TextBoxState {
    u8 state;
    u8 pad_01[0x0F];
} EgAnimW10TextBoxState;

typedef struct EgAnimW10MenuOverlay {
    u8 pad_000[0x391];
    u8 state_391;
    u8 pad_392;
    u8 anim_phase_393;
    u8 pad_394[4];
    EgAnimW10TextBoxState text_box_398;
    EgAnimW10TextBoxState text_box_3a8;
    u8 pad_3b8[0xFC];
    EgAnimW10TextBoxState text_box_4b4;
    u8 pad_4c4[2];
    u8 cursor_4c6;
    u8 sub_val_4c7;
    u8 pad_4c8[0x28];
} EgAnimW10MenuOverlay;

typedef union EgAnimW10PartyStatus {
    u32 flags_00;
    struct {
        u8 pad_00;
        u8 pad_01;
        u8 pad_02;
        u8 digit_level_03;
    } bytes;
} EgAnimW10PartyStatus;

typedef struct EgAnimW10ColorSlots {
    u8 pad_00[0x40];
    u8 mode_40;
} EgAnimW10ColorSlots;

/* Existing canonical globals */
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_cursor;
extern EgAnimW10InputLatch *g_eganim_input_latch;
extern EgAnimW10MenuOverlay *g_eganim_menu_overlay;
extern EgAnimW10PartyStatus g_egcore_party_status;
extern EgAnimW10ColorSlots g_egcombat_color_slots;

/* New w10 globals */
extern const u64 g_eganim_w10_tex0_table[26];
extern const EgAnimW10SpriteUvDesc g_eganim_w10_uv_table[33];
extern const u8 g_eganim_w10_str_analog[];
extern const u8 g_eganim_w10_str_set[];
extern const u8 g_eganim_w10_str_test[];
extern const u8 g_eganim_w10_str_jp_on[];
extern const u8 g_eganim_w10_str_jp_off[];
extern const u8 g_eganim_w10_str_end[];

/* Existing canonical callees */
extern void EgAnim_DrawHudPanels(u32 alpha);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void EgBoot_SubmitGifTriplet(u32 reg0, u32 reg1, u32 shifted_val);
extern void EgCombat_UpdateAndDrawTextBox(EgAnimW10TextBoxState *box, s32 draw_mode);
extern void *EgCore_BeginGifTexPacket(const u64 *tex0_data);
extern void EgCore_DrawDigitString(s32 value, s32 flags, s32 x, s32 y, s32 color, s32 z_val);
extern void EgCore_DrawFormattedText(const u8 *text, s32 x, s32 y, s32 alpha, s32 color, s32 flags, s32 pulse_enable);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, u32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void EgCore_UpdateCompassStripQuads(void);

/* Unnamed callees */
extern void EgBoot_SetGsTest(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 sp0);
extern void EgBoot_DispatchNodeRender(void *node, s32 mode, void (*callback)(void *node));
extern void EgBoot_UpdateNodeTransformPiZXY(void *node);
extern void EgCore_EmitDmaShadedColorRect(s32 x, s32 y, s32 w, s32 h, s32 mode, s32 c0, s32 c1, s32 c2, s32 c3, s32 z_val);
extern void EgCore_EmitDmaTexSprite(const u64 *tex0, const EgAnimW10SpriteUvDesc *uv, s32 x, s32 y, u32 alpha, u32 color, s32 z_val);
extern void EgCore_EmitDmaShadedTexAlphaQuad(
    const u64 *tex0,
    const EgAnimW10SpriteUvDesc *uv,
    s32 x0,
    s32 y0,
    s32 x1,
    s32 y1,
    s32 x2,
    s32 y2,
    s32 x3,
    s32 y3,
    s32 c0,
    s32 c1,
    s32 c2,
    s32 c3,
    u32 color_mode,
    s32 z_val);

static inline void eganim_w10_reset_gif_cursor(void) {
    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
}

static inline s32 eganim_w10_scale_coord(s32 delta, s32 divisor) {
    return (delta * 127) / divisor;
}

void EgAnim_RenderMenuAndHudOverlay(void);

#endif /* EG_ANIM_HUD_OVERLAY_H */
