#ifndef EG_CORE_EMIT_DMA_TEX_H
#define EG_CORE_EMIT_DMA_TEX_H

#include "common.h"
#include <string.h>

#define EGCORE_W13_SCREEN_X_BASE        0x6C0
#define EGCORE_W13_SCREEN_Y_BASE        0xF20
#define EGCORE_W13_ALPHA_OPAQUE         0x80
#define EGCORE_W13_GIF_PRIM_SPRITE      0x300B4000U
#define EGCORE_W13_GIF_PRIM_SPRITE_ABE  0x302B4000U
#define EGCORE_W13_GIF_PRIM_STRIP       0x300A4000U
#define EGCORE_W13_GIF_PRIM_STRIP_ABE   0x302A4000U
#define EGCORE_W13_GIF_REGS_ST_RGBAQ_XYZ2 0x512U

typedef struct EgCoreW13BoxSpec {
    s16 width;
    s16 height;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgCoreW13BoxSpec;

/* Existing canonical globals */
extern u32 *g_egcore_gif_cursor;

/* Bit-packing helpers */
static inline u32 egcore_w13_f32_to_bits(f32 value) {
    u32 bits;

    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static inline void egcore_w13_write_u64_words(u32 *dst, u64 value) {
    dst[0] = (u32)(value & 0xFFFFFFFFULL);
    dst[1] = (u32)(value >> 32);
}

/* Lifted functions */
void EgCore_EmitDmaTexSprite(
    const u64 *tex0_data,
    const EgCoreW13BoxSpec *box,
    s32 x,
    s32 y,
    s32 alpha,
    s32 color,
    s32 z_val);

void EgCore_EmitDmaRotatedTexQuad(
    const u64 *tex0_data,
    const EgCoreW13BoxSpec *box,
    s32 x,
    s32 y,
    s32 alpha,
    s32 color,
    s32 z_val);

#endif /* EG_CORE_EMIT_DMA_TEX_H */
