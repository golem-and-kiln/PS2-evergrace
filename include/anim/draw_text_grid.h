#ifndef EG_ANIM_DRAW_TEXT_GRID_H
#define EG_ANIM_DRAW_TEXT_GRID_H

#include "common.h"

typedef union EgAnimW9SpriteQword {
    u64 u64x2[2];
    u32 u32x4[4];
} EgAnimW9SpriteQword;

typedef struct EgAnimW9SpriteDesc {
    u8 header[8];
    s32 width_08;
    s32 height_0c;
    u8 payload[16];
} EgAnimW9SpriteDesc;

typedef struct EgAnimW9HudMenuLayout {
    u8 pad_00[0x40018];
    f32 pos_x_18;
    f32 pos_y_1c;
} EgAnimW9HudMenuLayout;

/* Existing canonical globals */
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern u64 g_egcore_zbuf_base_page;
extern EgAnimW9HudMenuLayout *g_eganim_hud_menu_layout;
extern EgAnimW9SpriteQword g_eganim_w7_equip_rgba_qword;

/* New globals in Band 0x19 Wave 9 */
extern const EgAnimW9SpriteQword g_eganim_w9_glyph_colors[2];
extern const EgAnimW9SpriteQword g_eganim_w9_glyph_gif_header[3];
extern const EgAnimW9SpriteDesc g_eganim_w9_hud_banner_descs[14];
extern const EgAnimW9SpriteQword g_eganim_w9_hud_banner_rgba_pairs[2];

/* Existing canonical callees */
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern void *EgAnim_InitGridSpritesB(u16 packed_id, void *dst);
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern EgAnimW9SpriteQword *EgBoot_AppendSpriteGifQuad(
    EgAnimW9SpriteQword *out_pkt,
    const EgAnimW9SpriteQword *uv_pair,
    const EgAnimW9SpriteQword *rgba_qword,
    s32 x0,
    s32 y0,
    s32 width,
    s32 height);

/* Wave 9 lifted functions */
extern void EgAnim_DrawTextGrid(
    const u16 *glyph_buf,
    const u8 *attr_buf,
    s32 box_x,
    s32 box_y,
    s32 cols,
    s32 rows,
    s32 max_count);
extern void EgAnim_DrawHudBanner(void);

/* Inline helpers (casts and scratchpad addresses kept out of .c) */
static inline u8 *eganim_w9_scratchpad_base(void) {
    return (u8 *)(uintptr_t)0x70000000U;
}

static inline u32 *eganim_w9_scratchpad_words(u32 byte_offset) {
    return (u32 *)(uintptr_t)(0x70000000U + byte_offset);
}

static inline EgAnimW9SpriteQword *eganim_w9_gif_qword_buf(u32 idx) {
    return (EgAnimW9SpriteQword *)(void *)g_egcore_gif_buffers[idx];
}

static inline void eganim_w9_write_qword_u64(EgAnimW9SpriteQword *qword, u64 lo, u64 hi) {
    qword->u64x2[0] = lo;
    qword->u64x2[1] = hi;
}

static inline void eganim_w9_write_qword_u32(EgAnimW9SpriteQword *qword, u32 w0, u32 w1, u32 w2, u32 w3) {
    qword->u32x4[0] = w0;
    qword->u32x4[1] = w1;
    qword->u32x4[2] = w2;
    qword->u32x4[3] = w3;
}

static inline const EgAnimW9SpriteQword *eganim_w9_desc_as_qwords(const EgAnimW9SpriteDesc *desc) {
    return (const EgAnimW9SpriteQword *)(const void *)desc;
}

static inline void eganim_w9_send_scratchpad(const EgAnimW9SpriteQword *base, const EgAnimW9SpriteQword *end) {
    u32 qwc = (u32)(((uintptr_t)end - (uintptr_t)base) >> 4);
    GifDma_SendScratchpadChain((u32)(uintptr_t)base, qwc);
}

static inline void eganim_w9_toggle_gif_buffer(void) {
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
}

#endif /* EG_ANIM_DRAW_TEXT_GRID_H */
