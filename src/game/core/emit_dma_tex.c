#include "core/emit_dma_tex.h"

static u32 *egcore_w13_begin_tex0_prim(u64 tex0_val, u32 nloop, u32 prim_word) {
    u32 *cur = g_egcore_gif_cursor;

    cur[0] = 1U;
    cur[1] = 0x10000000U;
    cur[2] = 0xEU;
    cur[3] = 0U;
    egcore_w13_write_u64_words(&cur[4], tex0_val);
    egcore_w13_write_u64_words(&cur[6], 6ULL);

    cur[8] = nloop;
    cur[9] = prim_word;
    cur[10] = EGCORE_W13_GIF_REGS_ST_RGBAQ_XYZ2;
    cur[11] = 0U;

    cur += 12;
    g_egcore_gif_cursor = cur;
    return cur;
}

static u32 *egcore_w13_write_tex_vertex(
    u32 *cur,
    f32 s,
    f32 t,
    s32 alpha,
    s32 color,
    s32 sx,
    s32 sy,
    s32 z_val) {
    cur[0] = egcore_w13_f32_to_bits(s);
    cur[1] = egcore_w13_f32_to_bits(t);
    cur[2] = egcore_w13_f32_to_bits(1.0f);
    cur[3] = 0U;

    if (color < 0x100) {
        cur[4] = (u32)color;
        cur[5] = (u32)color;
        cur[6] = (u32)color;
    } else {
        cur[4] = (u32)color >> 16;
        cur[5] = ((u32)color >> 8) & 0xFFU;
        cur[6] = (u32)color & 0xFFU;
    }
    cur[7] = (u32)alpha;

    cur[8] = (u32)sx << 4;
    cur[9] = (u32)sy << 3;
    cur[10] = (u32)z_val;
    cur[11] = 0U;

    cur += 12;
    g_egcore_gif_cursor = cur;
    return cur;
}

void EgCore_EmitDmaTexSprite(
    const u64 *tex0_data,
    const EgCoreW13BoxSpec *box,
    s32 x,
    s32 y,
    s32 alpha,
    s32 color,
    s32 z_val) {
    u32 prim_word = (alpha == EGCORE_W13_ALPHA_OPAQUE)
        ? EGCORE_W13_GIF_PRIM_SPRITE
        : EGCORE_W13_GIF_PRIM_SPRITE_ABE;
    u32 *cur = egcore_w13_begin_tex0_prim(*tex0_data, 2U, prim_word);
    s32 cur_x = x + EGCORE_W13_SCREEN_X_BASE;
    s32 cur_y = y + EGCORE_W13_SCREEN_Y_BASE;
    s32 width = (s32)box->width;
    s32 height = (s32)box->height;
    s32 idx;

    for (idx = 0; idx < 2; idx++) {
        f32 s = (idx == 0) ? box->u0 : box->u1;
        f32 t = (idx == 0) ? box->v0 : box->v1;
        cur = egcore_w13_write_tex_vertex(cur, s, t, alpha, color, cur_x, cur_y, z_val);
        cur_x += width;
        cur_y += height;
    }
}

void EgCore_EmitDmaRotatedTexQuad(
    const u64 *tex0_data,
    const EgCoreW13BoxSpec *box,
    s32 x,
    s32 y,
    s32 alpha,
    s32 color,
    s32 z_val) {
    u32 prim_word = (alpha == EGCORE_W13_ALPHA_OPAQUE)
        ? EGCORE_W13_GIF_PRIM_STRIP
        : EGCORE_W13_GIF_PRIM_STRIP_ABE;
    u32 *cur = egcore_w13_begin_tex0_prim(*tex0_data, 4U, prim_word);
    s32 width = (s32)box->width;
    s32 height = (s32)box->height;
    s32 idx;

    for (idx = 0; idx < 4; idx++) {
        s32 col = idx / 2;
        s32 row = idx & 1;
        s32 sx = x + col * width + EGCORE_W13_SCREEN_X_BASE;
        s32 sy = y + row * height + EGCORE_W13_SCREEN_Y_BASE;
        f32 s = (row != 0) ? box->u0 : box->u1;
        f32 t = (col != 0) ? box->v1 : box->v0;
        cur = egcore_w13_write_tex_vertex(cur, s, t, alpha, color, sx, sy, z_val);
    }
}
