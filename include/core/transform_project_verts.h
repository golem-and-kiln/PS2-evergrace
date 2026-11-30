#ifndef EG_CORE_TRANSFORM_PROJECT_VERTS_H
#define EG_CORE_TRANSFORM_PROJECT_VERTS_H

#include <stddef.h>
#include "common.h"
#include "eg_vu0_state.h"

#define EGCORE_W18_MIP_LOD_COUNT         32
#define EGCORE_W18_SKY_HORIZON_VTX_LIMIT 24
#define EGCORE_W18_SKY_FIXED_Z           0x20
#define EGCORE_W18_SKY_HEIGHT_SCALE      1000.0f
#define EGCORE_W18_FIXED4_SCALE          16.0f
#define EGCORE_W18_GS_XY_OVERFLOW_MASK   0xFFFF0000U
#define EGCORE_W18_GS_ADC_BIT            0x8000U

#define EGCORE_W18_BATCH_SKIP_TYPE       0xFFU
#define EGCORE_W18_VERT_CULL_FLAG        0x8000U
#define EGCORE_W18_GIF_NLOOP_EOP         0x8000U
#define EGCORE_W18_GIF_REG_TEX0_1        0x6ULL
#define EGCORE_W18_GIF_REG_TEX1_1        0x14ULL
#define EGCORE_W18_GIF_TEX1_DEFAULT      0x60ULL
#define EGCORE_W18_GIF_TEX0_PRIMARY      0x0006200100001E40ULL
#define EGCORE_W18_DEFAULT_ALPHA         0x40U
#define EGCORE_W18_SUBDIV_RESERVE_QWC    15
#define EGCORE_W18_SUBDIV_DEPTH          2

#define EGCORE_W18_SCRATCHPAD_ADDR       0x70000000U
#define EGCORE_W18_VIEWPORT_MAX_COORD    256.0f

typedef struct EgCoreW18Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreW18Vec4;

_Static_assert(sizeof(EgCoreW18Vec4) == 0x10U, "EgCoreW18Vec4 must be 16 bytes");

typedef struct EgCoreW18IVec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EgCoreW18IVec4;

_Static_assert(sizeof(EgCoreW18IVec4) == 0x10U, "EgCoreW18IVec4 must be 16 bytes");

typedef struct EgCoreW18Mat44 {
    EgCoreW18Vec4 cols[4];
} EgCoreW18Mat44;

_Static_assert(sizeof(EgCoreW18Mat44) == 0x40U, "EgCoreW18Mat44 must be 64 bytes");

typedef union EgCoreW18Quadword {
    u64 dwords[2];
    u32 words[4];
    s32 swords[4];
    f32 floats[4];
} EgCoreW18Quadword;

_Static_assert(sizeof(EgCoreW18Quadword) == 0x10U, "EgCoreW18Quadword must be 16 bytes");

typedef struct EgCoreW18EnvMatrices {
    EgCoreW18Mat44 mat_00;
    EgCoreW18Mat44 mat_40;
    EgCoreW18Mat44 mat_80;
    EgCoreW18Vec4 cam_pos;
    f32 pitch;
    f32 yaw;
    u32 pad_d8[2];
} EgCoreW18EnvMatrices;

_Static_assert(sizeof(EgCoreW18EnvMatrices) == 0xE0U, "EgCoreW18EnvMatrices must be 224 bytes");

typedef struct EgCoreW18MeshEntry {
    u32 lead_words[3];
    s16 vert_index;
    u16 pad_0e;
    u32 tail_words[4];
} EgCoreW18MeshEntry;

_Static_assert(sizeof(EgCoreW18MeshEntry) == 0x20U, "EgCoreW18MeshEntry must be 32 bytes");

typedef struct EgCoreW18MeshBatch {
    u16 flags_00;
    u16 nloop;
    u32 pad_04[4];
    u8 batch_type;
    u8 pad_15[0x1B];
    EgCoreW18MeshEntry entries[1];
} EgCoreW18MeshBatch;

typedef struct EgCoreW18MeshDrawHeader {
    u8 pad_00[0x30];
    u16 batch_count;
    u16 pad_32;
    const EgCoreW18MeshBatch *first_batch;
    u32 pad_38;
    const EgCoreW18Vec4 *vert_pos_3c;
} EgCoreW18MeshDrawHeader;

typedef struct EgCoreW18CullBox {
    u8 reserved_00[2];
    u8 vertex_count;
    u8 reserved_03;
    u16 vec_offset_words;
    u16 reserved_06;
} EgCoreW18CullBox;

_Static_assert(sizeof(EgCoreW18CullBox) == 8U, "EgCoreW18CullBox must be 8 bytes");

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern EgCoreW18Vec4 g_egboot_vif_init_block_c;
extern EgCoreW18EnvMatrices g_egfield_env_matrices;
extern f32 g_egcore_compass_height_scale;
extern s32 g_egboot_w8_mip_lod_int_table[EGCORE_W18_MIP_LOD_COUNT];
extern const EgCoreW18Vec4 g_egcore_w15_uv_stq_scale;
extern u32 *g_egcore_gif_buffers[2];
extern u32 *g_egboot_w15_gif_buffer_ends[2];
extern u32 g_egcore_gif_buffer_index;

/* New Wave 18 global */
extern f32 g_egcore_w18_sky_probe_radius;

/* External callees */
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern void *memset(void *dst, s32 c, size_t n);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern EgCoreW18Quadword *EgCore_SubdivideEnvTexturedTri(
    EgCoreW18Quadword *pkt_end,
    const EgCoreW18Vec4 *obj_v0,
    const EgCoreW18Vec4 *obj_v1,
    const EgCoreW18Vec4 *obj_v2,
    const EgCoreW18Quadword *pos_v0,
    const EgCoreW18Quadword *pos_v1,
    const EgCoreW18Quadword *pos_v2,
    const EgCoreW18MeshEntry *strip_v0,
    const EgCoreW18MeshEntry *strip_v1,
    const EgCoreW18MeshEntry *strip_v2,
    const EgCoreW18Vec4 *uv_v0,
    const EgCoreW18Vec4 *uv_v1,
    const EgCoreW18Vec4 *uv_v2,
    const EgCoreW18Quadword *pkt_v0,
    const EgCoreW18Quadword *pkt_v1,
    const EgCoreW18Quadword *pkt_v2,
    u32 prim_flags,
    s32 subdiv_depth
);

/* Static inline helpers to keep .c free of raw pointer casts/arithmetic */
static inline EgCoreW18Quadword *egcore_w18_gif_buf(u32 buf_idx) {
    return (EgCoreW18Quadword *)(void *)g_egcore_gif_buffers[buf_idx];
}

static inline s32 egcore_w18_has_subdiv_space(u32 buf_idx, const EgCoreW18Quadword *pkt_end) {
    uintptr_t end_addr = (uintptr_t)g_egboot_w15_gif_buffer_ends[buf_idx];
    uintptr_t need_addr = (uintptr_t)(pkt_end + EGCORE_W18_SUBDIV_RESERVE_QWC);
    return (end_addr >= need_addr) ? 1 : 0;
}

static inline u32 egcore_w18_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 egcore_w18_qwc_diff(const EgCoreW18Quadword *end_ptr, const EgCoreW18Quadword *base_ptr) {
    return (u32)(end_ptr - base_ptr);
}

static inline s32 egcore_w18_added_verts(const EgCoreW18Quadword *pkt_end, const EgCoreW18Quadword *pkt) {
    u32 byte_diff = (u32)(pkt_end - pkt) << 4;
    return ((s32)(byte_diff * 0xAAAAAAABU)) >> 4;
}

static inline const EgCoreW18MeshBatch *egcore_w18_batch_end(const EgCoreW18MeshEntry *entries_end) {
    return (const EgCoreW18MeshBatch *)(const void *)entries_end;
}

static inline EgCoreW18Vec4 *egcore_w18_scratchpad_vec4s(void) {
    return (EgCoreW18Vec4 *)(uintptr_t)EGCORE_W18_SCRATCHPAD_ADDR;
}

static inline const EgCoreW18Vec4 *egcore_w18_cull_box_verts(const EgCoreW18CullBox *cull_box) {
    const u8 *base = (const u8 *)(const void *)cull_box;
    u32 byte_offset = (u32)cull_box->vec_offset_words << 2;
    return (const EgCoreW18Vec4 *)(const void *)(base + byte_offset);
}

static inline void egcore_w18_write_gif_ad(EgCoreW18Quadword *dst, u64 value, u64 reg) {
    dst->dwords[0] = value;
    dst->dwords[1] = reg;
}

static inline s32 egcore_w18_ftoi0_lane(f32 val) {
    if (val <= -2147483648.0f) {
        return (s32)0x80000000U;
    }
    if (val >= 2147483648.0f) {
        return 0x7FFFFFFF;
    }
    return (s32)val;
}

static inline s32 egcore_w18_ftoi4_lane(f32 val) {
    return egcore_w18_ftoi0_lane(val * EGCORE_W18_FIXED4_SCALE);
}

/* Lifted Wave 18 functions */
void EgCore_TransformProjectVertsSkyHorizonFog(
    const EgCoreW18Vec4 *src_positions,
    EgCoreW18IVec4 *dst_positions,
    EgCoreW18Vec4 *unused_proj,
    s32 vtx_count
);

void EgCore_EmitStqMeshBatchSubdiv(
    EgCoreW18Quadword *gif_tag_scratch,
    const EgCoreW18Quadword *hdr_quad,
    const EgCoreW18MeshDrawHeader *mesh,
    const EgCoreW18Quadword *vert_table,
    const EgCoreW18Quadword *unused_aux,
    const EgCoreW18Quadword *uv_q_table,
    const EgCoreW18Vec4 *proj_coords
);

s32 EgCore_IsCullBoxInViewport(const EgCoreW18CullBox *cull_box);

#endif /* EG_CORE_TRANSFORM_PROJECT_VERTS_H */
