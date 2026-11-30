#ifndef EG_BOOT_PROJECT_WATER_REFLECT_H
#define EG_BOOT_PROJECT_WATER_REFLECT_H

#include <math.h>
#include "common.h"
#include "eg_vu0_state.h"

#define EGBOOT_W19_GIF_BUF_BYTES 0x1800
#define EGBOOT_W19_REFLECT_PROBE_Y_SCALE 1000.0f
#define EGBOOT_W19_REFLECT_Z_FIXED 0x20U
#define EGBOOT_W19_REFLECT_PROBE_VERT_LIMIT 24
#define EGBOOT_W19_SUBDIV_EMIT_COUNT 5
#define EGBOOT_W19_CLIP_XY_MASK 0xFFFF0000U
#define EGBOOT_W19_CLIP_Z_MAX 0x00FFFFFFU
#define EGBOOT_W19_ADC_BIT 0x8000U
#define EGBOOT_W19_PRIM_FOG_BIT 0x20U
#define EGBOOT_W19_TEX0_OVERRIDE_LO 0x68ULL
#define EGBOOT_W19_GS_REG_TEX0_1 0x6ULL
#define EGBOOT_W19_GS_REG_TEX1_1 0x14ULL
#define EGBOOT_W19_GS_REG_ALPHA_1 0x42ULL
#define EGBOOT_W19_GS_REG_TEST_1 0x47ULL
#define EGBOOT_W19_TEST_OVERRIDE_VAL 0x00073001ULL
#define EGBOOT_W19_GIF_PRIM_BASE 0x30004000U
#define EGBOOT_W19_MIP_LOD_COUNT 32

typedef struct EgBootW19Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW19Vec4;

_Static_assert(sizeof(EgBootW19Vec4) == 0x10, "EgBootW19Vec4 must be 16 bytes");

typedef struct EgBootW19Mat44 {
    EgBootW19Vec4 cols[4];
} EgBootW19Mat44;

_Static_assert(sizeof(EgBootW19Mat44) == 0x40, "EgBootW19Mat44 must be 64 bytes");

typedef union EgBootW19Qword {
    u32 words[4];
    u64 dwords[2];
    s32 swords[4];
    f32 floats[4];
} EgBootW19Qword;

_Static_assert(sizeof(EgBootW19Qword) == 0x10, "EgBootW19Qword must be 16 bytes");

typedef struct EgBootW19EnvMatrices {
    EgBootW19Mat44 mat_00;
    EgBootW19Mat44 mat_40;
    EgBootW19Mat44 mat_80;
    EgBootW19Vec4 cam_pos;
    f32 pitch;
    f32 yaw;
    u32 pad_d8[2];
} EgBootW19EnvMatrices;

_Static_assert(sizeof(EgBootW19EnvMatrices) == 0xE0, "EgBootW19EnvMatrices must be 224 bytes");

typedef struct EgBootW19SceneNode {
    u8 pad_00[0x10C];
    f32 alpha_10c;
    u8 pad_110[0x2F];
    u8 flag_13f;
    u8 pad_140;
    u8 flag_141;
    u8 pad_142[0x0E];
} EgBootW19SceneNode;

typedef struct EgBootW19StripHeader {
    u16 prim_00;
    u16 vtx_count_02;
    u32 pad_04;
    u64 dword_08;
    u64 dword_10;
    u64 dword_18;
    u64 pad_20;
    u64 dword_28;
} EgBootW19StripHeader;

_Static_assert(sizeof(EgBootW19StripHeader) == 0x30, "EgBootW19StripHeader must be 48 bytes");

typedef struct EgBootW19StripVertex {
    f32 u_00;
    f32 v_04;
    u32 pad_08;
    s16 pos_idx_0c;
    s16 color_idx_0e;
    EgBootW19Vec4 color_10;
} EgBootW19StripVertex;

_Static_assert(sizeof(EgBootW19StripVertex) == 0x20, "EgBootW19StripVertex must be 32 bytes");

typedef struct EgBootW19MeshDesc {
    u32 pad_00[12];
    u16 strip_count_30;
    u16 pad_32;
    const EgBootW19StripHeader *strips_34;
    u32 pad_38;
    const EgBootW19Vec4 *vtx_positions_3c;
} EgBootW19MeshDesc;

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern EgBootW19EnvMatrices g_egfield_env_matrices;
extern s32 g_egboot_w8_mip_lod_int_table[EGBOOT_W19_MIP_LOD_COUNT];
extern f32 g_egcore_compass_height_scale;
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern u32 g_egboot_w9_cull_mode_table[12];

/* New Wave 19 global */
extern const f32 g_egboot_w19_reflect_dist;

/* External callees */
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern u64 CRT____fixunssfdi(f32 value);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);

/* Static inline helpers to keep .c free of raw pointer casts */
static inline EgBootW19Qword *egboot_w19_gif_buf(u32 buf_idx) {
    return (EgBootW19Qword *)(void *)g_egcore_gif_buffers[buf_idx];
}

static inline u32 egboot_w19_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 egboot_w19_qwc_diff(const EgBootW19Qword *end_ptr, const EgBootW19Qword *base_ptr) {
    return (u32)(end_ptr - base_ptr);
}

static inline s32 egboot_w19_remaining_qwc(const EgBootW19Qword *base_ptr, const EgBootW19Qword *cur_ptr) {
    s32 used_qwc = (s32)(cur_ptr - base_ptr);
    return (EGBOOT_W19_GIF_BUF_BYTES >> 4) - used_qwc;
}

static inline const EgBootW19StripVertex *egboot_w19_strip_vertices(const EgBootW19StripHeader *strip) {
    return (const EgBootW19StripVertex *)(const void *)(strip + 1);
}

static inline const EgBootW19StripHeader *egboot_w19_next_strip(const EgBootW19StripVertex *vtx_end) {
    return (const EgBootW19StripHeader *)(const void *)vtx_end;
}

static inline s32 egboot_w19_ftoi0_lane(f32 val) {
    if (val <= -2147483648.0f) {
        return (s32)0x80000000U;
    }
    if (val >= 2147483648.0f) {
        return 0x7FFFFFFF;
    }
    return (s32)val;
}

static inline s32 egboot_w19_ftoi4_lane(f32 val) {
    return egboot_w19_ftoi0_lane(val * 16.0f);
}

static inline EgBootW19Qword egboot_w19_vu0_ftoi4_vec(EgVu0Vec4 v) {
    EgBootW19Qword out;
    out.swords[0] = egboot_w19_ftoi4_lane(v.x);
    out.swords[1] = egboot_w19_ftoi4_lane(v.y);
    out.swords[2] = egboot_w19_ftoi4_lane(v.z);
    out.swords[3] = egboot_w19_ftoi4_lane(v.w);
    return out;
}

static inline EgVu0Vec4 egboot_w19_vu0_mul_mat_vec(
    const EgVu0Vec4 cols[4],
    EgBootW19Vec4 v) {
    EgVu0Vec4 acc;
    EgVu0Vec4 out;

    acc.x = (cols[0].x * v.x) + (cols[1].x * v.y) + (cols[2].x * v.z);
    acc.y = (cols[0].y * v.x) + (cols[1].y * v.y) + (cols[2].y * v.z);
    acc.z = (cols[0].z * v.x) + (cols[1].z * v.y) + (cols[2].z * v.z);
    acc.w = (cols[0].w * v.x) + (cols[1].w * v.y) + (cols[2].w * v.z);
    g_eg_vu0.acc = acc;

    out.x = acc.x + (cols[3].x * v.w);
    out.y = acc.y + (cols[3].y * v.w);
    out.z = acc.z + (cols[3].z * v.w);
    out.w = acc.w + (cols[3].w * v.w);
    return out;
}

static inline void egboot_w19_vu0_load_mat44(EgVu0Vec4 dst[4], const EgBootW19Mat44 *src) {
    s32 i;
    for (i = 0; i < 4; i++) {
        dst[i].x = src->cols[i].x;
        dst[i].y = src->cols[i].y;
        dst[i].z = src->cols[i].z;
        dst[i].w = src->cols[i].w;
    }
}

static inline EgBootW19Qword egboot_w19_vu0_pack_stq(f32 u, f32 v, f32 q) {
    EgBootW19Qword out;
    EgVu0Vec4 vf19 = g_eg_vu0.vf[19];

    vf19.x = u * q;
    vf19.y = v * q;
    vf19.z = eg_vu0_vf0().z + q;
    g_eg_vu0.vf[19] = vf19;

    out.floats[0] = vf19.x;
    out.floats[1] = vf19.y;
    out.floats[2] = vf19.z;
    out.floats[3] = vf19.w;
    return out;
}

static inline EgBootW19Qword egboot_w19_vu0_pack_extra_lit_rgbaq(
    EgBootW19Vec4 light_col,
    EgBootW19Vec4 vtx_col,
    EgBootW19Vec4 extra) {
    EgBootW19Qword out;
    EgVu0Vec4 vf22 = g_eg_vu0.vf[22];
    EgVu0Vec4 vf23 = g_eg_vu0.vf[23];
    EgVu0Vec4 acc;
    EgVu0Vec4 spec;
    EgVu0Vec4 sum;
    f32 cap = light_col.w;

    acc.x = vf22.x * extra.x;
    acc.y = vf22.y * extra.x;
    acc.z = vf22.z * extra.x;
    acc.w = g_eg_vu0.acc.w;
    g_eg_vu0.acc = acc;

    spec.x = acc.x + (vf23.x * extra.y);
    spec.y = acc.y + (vf23.y * extra.y);
    spec.z = acc.z + (vf23.z * extra.y);
    spec.w = vtx_col.w;

    sum.x = (light_col.x * vtx_col.x) + spec.x;
    sum.y = (light_col.y * vtx_col.y) + spec.y;
    sum.z = (light_col.z * vtx_col.z) + spec.z;
    if (cap < sum.x) {
        sum.x = cap;
    }
    if (cap < sum.y) {
        sum.y = cap;
    }
    if (cap < sum.z) {
        sum.z = cap;
    }
    sum.w = eg_vu0_vf0().w * spec.w;

    g_eg_vu0.vf[16] = sum;
    g_eg_vu0.vf[17] = spec;

    out.swords[0] = egboot_w19_ftoi0_lane(sum.x);
    out.swords[1] = egboot_w19_ftoi0_lane(sum.y);
    out.swords[2] = egboot_w19_ftoi0_lane(sum.z);
    out.swords[3] = egboot_w19_ftoi0_lane(sum.w);
    return out;
}

/* Lifted Wave 19 functions */
void EgBoot_ProjectWaterReflectVerts(
    const EgBootW19Vec4 *src_positions,
    EgBootW19Qword *dst_positions,
    EgBootW19Vec4 *dst_proj,
    s32 vtx_count);

EgBootW19Qword *EgBoot_SubdivideTriStripOnce(
    EgBootW19Qword *pkt_end,
    const EgBootW19Vec4 *obj_v0,
    const EgBootW19Vec4 *obj_v1,
    const EgBootW19Vec4 *obj_v2,
    const EgBootW19Qword *pos_v0,
    const EgBootW19Qword *pos_v1,
    const EgBootW19Qword *pos_v2,
    const EgBootW19StripVertex *strip_v0,
    const EgBootW19StripVertex *strip_v1,
    const EgBootW19StripVertex *strip_v2,
    const EgBootW19Qword *pkt_v0,
    const EgBootW19Qword *pkt_v1,
    const EgBootW19Qword *pkt_v2,
    u32 prim_flags);

void EgBoot_SubmitEntityGifTexturedExtraLit(
    const EgBootW19SceneNode *entity,
    EgBootW19Qword *gif_tag_buf,
    const EgBootW19Qword *prim_gif_tag,
    const EgBootW19MeshDesc *mesh_desc,
    const EgBootW19Qword *vtx_positions,
    const EgBootW19Vec4 *vtx_colors,
    const EgBootW19Vec4 *vtx_proj,
    const EgBootW19Vec4 *vtx_extra);

#endif /* EG_BOOT_PROJECT_WATER_REFLECT_H */
