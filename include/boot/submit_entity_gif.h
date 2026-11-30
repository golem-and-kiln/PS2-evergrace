#ifndef EG_BOOT_SUBMIT_ENTITY_GIF_H
#define EG_BOOT_SUBMIT_ENTITY_GIF_H

#include "common.h"

#define EGBOOT_W15_SUBDIV_RESERVE_QWC 15
#define EGBOOT_W15_SUBDIV_DEPTH 2
#define EGBOOT_W15_MODEL_FLAG_SKINNED 0x1U
#define EGBOOT_W15_ADC_BIT 0x8000U
#define EGBOOT_W15_TEX0_OVERRIDE_LO 0x68ULL
#define EGBOOT_W15_GS_REG_TEX0_1 0x6ULL
#define EGBOOT_W15_GS_REG_TEX1_1 0x14ULL
#define EGBOOT_W15_GS_REG_ALPHA_1 0x42ULL
#define EGBOOT_W15_GS_REG_TEST_1 0x47ULL
#define EGBOOT_W15_TEST_OVERRIDE_VAL 0x00073001ULL
#define EGBOOT_W15_GIF_PRIM_BASE 0x30004000U

typedef struct EgBootW15Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW15Vec4;

_Static_assert(sizeof(EgBootW15Vec4) == 0x10, "EgBootW15Vec4 must be 16 bytes");

typedef struct EgBootW15Mat44 {
    EgBootW15Vec4 cols[4];
} EgBootW15Mat44;

_Static_assert(sizeof(EgBootW15Mat44) == 0x40, "EgBootW15Mat44 must be 64 bytes");

typedef union EgBootW15Qword {
    u32 words[4];
    u64 dwords[2];
    s32 swords[4];
    f32 floats[4];
} EgBootW15Qword;

_Static_assert(sizeof(EgBootW15Qword) == 0x10, "EgBootW15Qword must be 16 bytes");

typedef struct EgBootW15EnvMatrices {
    EgBootW15Mat44 mat_00;
    EgBootW15Mat44 mat_40;
    EgBootW15Mat44 mat_80;
    EgBootW15Vec4 cam_pos;
    f32 pitch;
    f32 yaw;
    u32 pad_d8[2];
} EgBootW15EnvMatrices;

_Static_assert(sizeof(EgBootW15EnvMatrices) == 0xE0, "EgBootW15EnvMatrices must be 224 bytes");

typedef struct EgBootW15ModelHeader {
    u8 group_count;
    u8 flags_01;
    u8 pad_02[2];
} EgBootW15ModelHeader;

_Static_assert(sizeof(EgBootW15ModelHeader) == 0x04, "EgBootW15ModelHeader must be 4 bytes");

typedef struct EgBootW15SceneNode {
    EgBootW15Vec4 pos;
    u32 pad_10[4];
    EgBootW15Vec4 rot;
    EgBootW15Vec4 scale;
    EgBootW15Mat44 model_view_matrix;
    EgBootW15Mat44 local_matrix;
    EgBootW15Mat44 world_view_matrix;
    u32 pad_100[3];
    f32 alpha_10c;
    EgBootW15ModelHeader *skel_meta;
    u8 pad_114[0x2B];
    u8 flag_13f;
    u8 pad_140;
    u8 flag_141;
    u8 pad_142[0x0E];
} EgBootW15SceneNode;

typedef struct EgBootW15ParticleSlot {
    EgBootW15Vec4 pos;
    u32 pad_10[4];
    EgBootW15Vec4 rot;
    EgBootW15Vec4 scale;
    EgBootW15Mat44 model_view_matrix;
    EgBootW15Mat44 local_matrix;
} EgBootW15ParticleSlot;

_Static_assert(sizeof(EgBootW15ParticleSlot) == 0xC0, "EgBootW15ParticleSlot must be 192 bytes");

typedef struct EgBootW15StripHeader {
    u16 prim_00;
    u16 vtx_count_02;
    u32 pad_04;
    u64 dword_08;
    u64 dword_10;
    u64 dword_18;
    u64 pad_20;
    u64 dword_28;
} EgBootW15StripHeader;

_Static_assert(sizeof(EgBootW15StripHeader) == 0x30, "EgBootW15StripHeader must be 48 bytes");

typedef struct EgBootW15StripVertex {
    f32 u_00;
    f32 v_04;
    u32 pad_08;
    s16 pos_idx_0c;
    s16 color_idx_0e;
    EgBootW15Vec4 color_10;
} EgBootW15StripVertex;

_Static_assert(sizeof(EgBootW15StripVertex) == 0x20, "EgBootW15StripVertex must be 32 bytes");

typedef struct EgBootW15MeshDesc {
    u32 pad_00[12];
    u16 strip_count_30;
    u16 pad_32;
    const EgBootW15StripHeader *strips_34;
    u32 pad_38;
    const EgBootW15Vec4 *vtx_positions_3c;
} EgBootW15MeshDesc;

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern const EgBootW15Mat44 g_egfield_identity_matrix;
extern EgBootW15Vec4 g_egfield_w8_cam_pos;
extern EgBootW15EnvMatrices g_egfield_env_matrices;
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern u32 g_egboot_w9_cull_mode_table[12];

/* New Wave 15 globals */
extern const f32 g_egboot_w15_pi;
extern u32 *g_egboot_w15_gif_buffer_ends[2];

/* External callees */
extern u64 CRT____fixunssfdi(f32 value);
extern f32 EgUtil_WrapAngle(f32 angle);
extern void sceVu0RotMatrixX(EgBootW15Mat44 *dst, const EgBootW15Mat44 *src, f32 angle);
extern void sceVu0RotMatrixY(EgBootW15Mat44 *dst, const EgBootW15Mat44 *src, f32 angle);
extern void sceVu0RotMatrixZ(EgBootW15Mat44 *dst, const EgBootW15Mat44 *src, f32 angle);
extern void EgBoot_UpdateNodeSkeleton(EgBootW15SceneNode *node);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern EgBootW15Qword *func_0010E820(
    EgBootW15Qword *pkt_end,
    const EgBootW15Vec4 *obj_v0,
    const EgBootW15Vec4 *obj_v1,
    const EgBootW15Vec4 *obj_v2,
    const EgBootW15Qword *pos_v0,
    const EgBootW15Qword *pos_v1,
    const EgBootW15Qword *pos_v2,
    const EgBootW15StripVertex *strip_v0,
    const EgBootW15StripVertex *strip_v1,
    const EgBootW15StripVertex *strip_v2,
    const EgBootW15Qword *pkt_v0,
    const EgBootW15Qword *pkt_v1,
    const EgBootW15Qword *pkt_v2,
    u32 prim_flags,
    s32 subdiv_depth);

/* Static inline helpers to keep .c free of raw pointer casts */
static inline EgBootW15Qword *egboot_w15_gif_buf(u32 buf_idx) {
    return (EgBootW15Qword *)(void *)g_egcore_gif_buffers[buf_idx];
}

static inline s32 egboot_w15_has_subdiv_space(u32 buf_idx, const EgBootW15Qword *pkt_end) {
    uintptr_t end_addr = (uintptr_t)g_egboot_w15_gif_buffer_ends[buf_idx];
    uintptr_t need_addr = (uintptr_t)(pkt_end + EGBOOT_W15_SUBDIV_RESERVE_QWC);
    return (end_addr >= need_addr) ? 1 : 0;
}

static inline u32 egboot_w15_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 egboot_w15_qwc_diff(const EgBootW15Qword *end_ptr, const EgBootW15Qword *base_ptr) {
    return (u32)(end_ptr - base_ptr);
}

static inline s32 egboot_w15_added_verts(const EgBootW15Qword *pkt_end, const EgBootW15Qword *pkt) {
    u32 byte_diff = (u32)(pkt_end - pkt) << 4;
    return ((s32)(byte_diff * 0xAAAAAAABU)) >> 4;
}

static inline const EgBootW15StripVertex *egboot_w15_strip_vertices(const EgBootW15StripHeader *strip) {
    return (const EgBootW15StripVertex *)(const void *)(strip + 1);
}

static inline const EgBootW15StripHeader *egboot_w15_next_strip(const EgBootW15StripVertex *vtx_end) {
    return (const EgBootW15StripHeader *)(const void *)vtx_end;
}

static inline EgBootW15Vec4 egboot_w15_vu0_sub_xyz(EgBootW15Vec4 a, EgBootW15Vec4 b) {
    EgBootW15Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline EgBootW15Vec4 egboot_w15_vu0_mul_xyz(EgBootW15Vec4 a, EgBootW15Vec4 b) {
    EgBootW15Vec4 out;
    out.x = a.x * b.x;
    out.y = a.y * b.y;
    out.z = a.z * b.z;
    out.w = a.w;
    return out;
}

static inline EgBootW15Mat44 egboot_w15_vu0_mul_mat44(const EgBootW15Mat44 *lhs, const EgBootW15Mat44 *rhs) {
    EgBootW15Mat44 out;
    s32 col;
    for (col = 0; col < 4; col++) {
        f32 rx = rhs->cols[col].x;
        f32 ry = rhs->cols[col].y;
        f32 rz = rhs->cols[col].z;
        f32 rw = rhs->cols[col].w;
        out.cols[col].x = (lhs->cols[0].x * rx) + (lhs->cols[1].x * ry) + (lhs->cols[2].x * rz) + (lhs->cols[3].x * rw);
        out.cols[col].y = (lhs->cols[0].y * rx) + (lhs->cols[1].y * ry) + (lhs->cols[2].y * rz) + (lhs->cols[3].y * rw);
        out.cols[col].z = (lhs->cols[0].z * rx) + (lhs->cols[1].z * ry) + (lhs->cols[2].z * rz) + (lhs->cols[3].z * rw);
        out.cols[col].w = (lhs->cols[0].w * rx) + (lhs->cols[1].w * ry) + (lhs->cols[2].w * rz) + (lhs->cols[3].w * rw);
    }
    return out;
}

static inline s32 egboot_w15_ftoi0_lane(f32 val) {
    if (val <= -2147483648.0f) {
        return (s32)0x80000000U;
    }
    if (val >= 2147483648.0f) {
        return 0x7FFFFFFF;
    }
    return (s32)val;
}

static inline EgBootW15Qword egboot_w15_vu0_pack_lit_rgbaq(EgBootW15Vec4 light_col, EgBootW15Vec4 vtx_col) {
    EgBootW15Qword out;
    f32 r = light_col.x * vtx_col.x;
    f32 g = light_col.y * vtx_col.y;
    f32 b = light_col.z * vtx_col.z;
    f32 cap = light_col.w;
    if (cap < r) {
        r = cap;
    }
    if (cap < g) {
        g = cap;
    }
    if (cap < b) {
        b = cap;
    }
    out.swords[0] = egboot_w15_ftoi0_lane(r);
    out.swords[1] = egboot_w15_ftoi0_lane(g);
    out.swords[2] = egboot_w15_ftoi0_lane(b);
    out.swords[3] = egboot_w15_ftoi0_lane(vtx_col.w);
    return out;
}

static inline EgBootW15Qword egboot_w15_vu0_pack_scaled_rgbaq(EgBootW15Vec4 color_scale, EgBootW15Vec4 vtx_col) {
    EgBootW15Qword out;
    out.swords[0] = egboot_w15_ftoi0_lane(color_scale.x * vtx_col.x);
    out.swords[1] = egboot_w15_ftoi0_lane(color_scale.y * vtx_col.y);
    out.swords[2] = egboot_w15_ftoi0_lane(color_scale.z * vtx_col.z);
    out.swords[3] = egboot_w15_ftoi0_lane(color_scale.w * vtx_col.w);
    return out;
}

static inline EgBootW15Qword egboot_w15_vu0_pack_stq(f32 u, f32 v, f32 q) {
    EgBootW15Qword out;
    out.floats[0] = u * q;
    out.floats[1] = v * q;
    out.floats[2] = q;
    out.floats[3] = 0.0f;
    return out;
}

/* Lifted Wave 15 functions */
void EgBoot_UpdateNodeTransformPiZXY(EgBootW15SceneNode *node);
void EgBoot_UpdateParticleTransformScaled(EgBootW15ParticleSlot *slot);
void EgBoot_SubmitEntityGifTexturedPreLitSubdiv(
    const EgBootW15SceneNode *entity,
    EgBootW15Qword *gif_tag_buf,
    const EgBootW15Qword *prim_gif_tag,
    const EgBootW15MeshDesc *mesh_desc,
    const EgBootW15Qword *vtx_positions,
    const EgBootW15Qword *vtx_colors,
    const EgBootW15Vec4 *vtx_proj);
void EgBoot_SubmitEntityGifTexturedLitSubdiv(
    const EgBootW15SceneNode *entity,
    EgBootW15Qword *gif_tag_buf,
    const EgBootW15Qword *prim_gif_tag,
    const EgBootW15MeshDesc *mesh_desc,
    const EgBootW15Qword *vtx_positions,
    const EgBootW15Vec4 *vtx_colors,
    const EgBootW15Vec4 *vtx_proj);
void EgBoot_SubmitEntityGifTexturedConstLitSubdiv(
    const EgBootW15SceneNode *entity,
    EgBootW15Qword *gif_tag_buf,
    const EgBootW15Qword *prim_gif_tag,
    const EgBootW15MeshDesc *mesh_desc,
    const EgBootW15Qword *vtx_positions,
    const EgBootW15Vec4 *color_scale,
    const EgBootW15Vec4 *vtx_proj);

#endif /* EG_BOOT_SUBMIT_ENTITY_GIF_H */
