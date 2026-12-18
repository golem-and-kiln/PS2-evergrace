#ifndef EG_CORE_EMIT_STQ_MESH_H
#define EG_CORE_EMIT_STQ_MESH_H

#include "common.h"
#include <stddef.h>

#define EGCORE_W15_BATCH_SKIP_TYPE      0xFFU
#define EGCORE_W15_VERT_CULL_FLAG       0x8000U
#define EGCORE_W15_GIF_NLOOP_EOP        0x8000U
#define EGCORE_W15_GIF_REG_TEX0_1       0x6ULL
#define EGCORE_W15_GIF_REG_TEX1_1       0x14ULL
#define EGCORE_W15_GIF_TEX1_DEFAULT     0x60ULL
#define EGCORE_W15_GIF_TEX0_BASE        0x0000000620010000ULL
#define EGCORE_W15_GS_TBP0_PRIMARY      0x1E40ULL
#define EGCORE_W15_GS_TBP0_ALT          0x1A40ULL
#define EGCORE_W15_DEFAULT_ALPHA        0x40U

typedef union EgCoreW15Quadword {
    u64 dwords[2];
    u32 words[4];
    s32 swords[4];
    f32 floats[4];
} EgCoreW15Quadword;

typedef struct EgCoreW15Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreW15Vec4;

typedef struct EgCoreW15MeshEntry {
    u32 lead_words[3];
    s16 vert_index;
    u16 pad_0e;
    u32 tail_words[4];
} EgCoreW15MeshEntry;

typedef struct EgCoreW15MeshBatch {
    u16 flags_00;
    u16 nloop;
    u32 pad_04[4];
    u8 batch_type;
    u8 pad_15[0x1B];
    EgCoreW15MeshEntry entries[1];
} EgCoreW15MeshBatch;

typedef struct EgCoreW15MeshDrawHeader {
    u8 pad_00[0x30];
    u16 batch_count;
    u16 pad_32;
    const EgCoreW15MeshBatch *first_batch;
} EgCoreW15MeshDrawHeader;

/* Existing canonical globals */
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern u32 g_egboot_vif_buffer_index;

/* Newly named Wave 15 globals */
extern const EgCoreW15Vec4 g_egcore_w15_uv_stq_scale;
extern const f32 g_egcore_w15_fog_alpha_scale;

/* External callees */
extern void *memset(void *dst, s32 c, size_t n);
extern s32 EgCore_IsIndexedQuadInViewport(
    const EgCoreW15MeshEntry *start,
    const EgCoreW15MeshEntry *end,
    const EgCoreW15Vec4 *coords);
extern void GifDma_SendScratchpadChain(const void *addr, s32 qwc);

/* Inline helpers */
static inline EgCoreW15Quadword *egcore_w15_gif_buf_quad(u32 idx) {
    return (EgCoreW15Quadword *)g_egcore_gif_buffers[idx];
}

static inline s32 egcore_w15_gif_quad_count(const EgCoreW15Quadword *end, const u32 *start) {
    return (s32)((const u8 *)end - (const u8 *)start) >> 4;
}

static inline const EgCoreW15MeshBatch *egcore_w15_batch_end(
    const EgCoreW15MeshEntry *entries,
    u32 count) {
    return (const EgCoreW15MeshBatch *)(entries + count);
}

static inline void egcore_w15_write_gif_ad(
    EgCoreW15Quadword *dst,
    u64 value,
    u64 reg) {
    dst->dwords[0] = value;
    dst->dwords[1] = reg;
}

static inline void egcore_w15_write_stq_vec(
    EgCoreW15Quadword *dst,
    const EgCoreW15Vec4 *coord,
    const EgCoreW15Vec4 *stq_scale,
    const EgCoreW15Quadword *uv_q) {
    f32 q = uv_q->floats[2];

    dst->floats[0] = coord->x * stq_scale->x * q;
    dst->floats[1] = coord->y * stq_scale->y * q;
    dst->floats[2] = stq_scale->z * q;
    dst->floats[3] = stq_scale->w;
}

static inline s32 egcore_w15_shift_left_4_s32(s32 value) {
    return (s32)((u32)value << 4);
}

/* Lifted functions */
void EgCore_EmitStqMeshBatchAtten(
    EgCoreW15Quadword *gif_tag_scratch,
    const EgCoreW15Quadword *hdr_quad,
    const EgCoreW15MeshDrawHeader *mesh,
    const EgCoreW15Quadword *vert_table,
    const EgCoreW15Quadword *unused_aux,
    const EgCoreW15Quadword *uv_q_table,
    const EgCoreW15Vec4 *proj_coords);

void EgCore_EmitStqMeshBatch(
    EgCoreW15Quadword *gif_tag_scratch,
    const EgCoreW15Quadword *hdr_quad,
    const EgCoreW15MeshDrawHeader *mesh,
    const EgCoreW15Quadword *vert_table,
    const EgCoreW15Quadword *unused_aux,
    const EgCoreW15Quadword *uv_q_table,
    const EgCoreW15Vec4 *proj_coords);

#endif /* EG_CORE_EMIT_STQ_MESH_H */
