#ifndef EG_CORE_SUBDIVIDE_ENV_TRI_H
#define EG_CORE_SUBDIVIDE_ENV_TRI_H

#include <string.h>
#include "common.h"
#include "eg_vu0_state.h"

#define EGCORE_W17_SUBDIV_RESERVE_QWC 15
#define EGCORE_W17_SUBDIV_EMIT_COUNT  5
#define EGCORE_W17_ADC_BIT            0x8000U
#define EGCORE_W17_PRIM_FOG_BIT       0x20U
#define EGCORE_W17_CLIP_XY_MASK       0xFFFF0000U
#define EGCORE_W17_CLIP_Z_MAX         0x00FFFFFFU
#define EGCORE_W17_DEFAULT_ALPHA      0x40U

typedef struct EgCoreW17Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreW17Vec4;

_Static_assert(sizeof(EgCoreW17Vec4) == 0x10U, "EgCoreW17Vec4 must be 16 bytes");

typedef union EgCoreW17Qword {
    u32 words[4];
    u64 dwords[2];
    s32 swords[4];
    f32 floats[4];
} EgCoreW17Qword;

_Static_assert(sizeof(EgCoreW17Qword) == 0x10U, "EgCoreW17Qword must be 16 bytes");

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern u32 *g_egboot_w15_gif_buffer_ends[2];
extern u32 g_egcore_gif_buffer_index;
extern const EgCoreW17Vec4 g_egcore_w15_uv_stq_scale;

/* Static inline helpers to keep .c clean and free of raw pointer casts */
static inline s32 egcore_w17_has_subdiv_space(u32 buf_idx, const EgCoreW17Qword *sub_pkt_end) {
    uintptr_t end_addr = (uintptr_t)g_egboot_w15_gif_buffer_ends[buf_idx];
    uintptr_t need_addr = (uintptr_t)(sub_pkt_end + EGCORE_W17_SUBDIV_RESERVE_QWC);

    return (end_addr >= need_addr) ? 1 : 0;
}

static inline s32 egcore_w17_ftoi0_lane(f32 val) {
    if (val <= -2147483648.0f) {
        return (s32)0x80000000U;
    }
    if (val >= 2147483648.0f) {
        return 0x7FFFFFFF;
    }
    return (s32)val;
}

static inline s32 egcore_w17_ftoi4_lane(f32 val) {
    return egcore_w17_ftoi0_lane(val * 16.0f);
}

static inline EgCoreW17Qword egcore_w17_vu0_ftoi4_qword(EgVu0Vec4 v) {
    EgCoreW17Qword out;

    out.swords[0] = egcore_w17_ftoi4_lane(v.x);
    out.swords[1] = egcore_w17_ftoi4_lane(v.y);
    out.swords[2] = egcore_w17_ftoi4_lane(v.z);
    out.swords[3] = egcore_w17_ftoi4_lane(v.w);
    return out;
}

static inline EgVu0Vec4 egcore_w17_vec4_to_vu0(EgCoreW17Vec4 v) {
    EgVu0Vec4 out;

    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
    out.w = v.w;
    return out;
}

static inline EgCoreW17Vec4 egcore_w17_vu0_to_vec4(EgVu0Vec4 v) {
    EgCoreW17Vec4 out;

    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
    out.w = v.w;
    return out;
}

static inline EgVu0Vec4 egcore_w17_qword_to_vu0(EgCoreW17Qword q) {
    EgVu0Vec4 out;

    out.x = q.floats[0];
    out.y = q.floats[1];
    out.z = q.floats[2];
    out.w = q.floats[3];
    return out;
}

static inline EgCoreW17Qword egcore_w17_vu0_to_qword(EgVu0Vec4 v) {
    EgCoreW17Qword out;

    out.floats[0] = v.x;
    out.floats[1] = v.y;
    out.floats[2] = v.z;
    out.floats[3] = v.w;
    return out;
}

static inline EgCoreW17Vec4 egcore_w17_avg_vec4(
    const EgCoreW17Vec4 *a,
    const EgCoreW17Vec4 *b,
    f32 half_q) {
    EgCoreW17Vec4 out;

    out.x = (a->x + b->x) * half_q;
    out.y = (a->y + b->y) * half_q;
    out.z = (a->z + b->z) * half_q;
    out.w = (a->w + b->w) * half_q;
    return out;
}

static inline EgCoreW17Vec4 egcore_w17_avg_xy_vec4(
    const EgCoreW17Vec4 *a,
    const EgCoreW17Vec4 *b,
    f32 half_q) {
    EgCoreW17Vec4 out;

    out.x = (a->x + b->x) * half_q;
    out.y = (a->y + b->y) * half_q;
    out.z = 0.0f;
    out.w = 0.0f;
    return out;
}

/* Lifted Wave 17 functions */
EgCoreW17Qword *EgCore_SubdivideEnvTriOnce(
    EgCoreW17Qword *pkt_end,
    const EgCoreW17Vec4 *obj_v0,
    const EgCoreW17Vec4 *obj_v1,
    const EgCoreW17Vec4 *obj_v2,
    const EgCoreW17Qword *pos_v0,
    const EgCoreW17Qword *pos_v1,
    const EgCoreW17Qword *pos_v2,
    const EgCoreW17Vec4 *strip_v0,
    const EgCoreW17Vec4 *strip_v1,
    const EgCoreW17Vec4 *strip_v2,
    const EgCoreW17Vec4 *env_uv_v0,
    const EgCoreW17Vec4 *env_uv_v1,
    const EgCoreW17Vec4 *env_uv_v2,
    const EgCoreW17Qword *pkt_v0,
    const EgCoreW17Qword *pkt_v1,
    const EgCoreW17Qword *pkt_v2,
    u32 prim_flags);

EgCoreW17Qword *EgCore_SubdivideEnvTexturedTri(
    EgCoreW17Qword *pkt_end,
    const EgCoreW17Vec4 *obj_v0,
    const EgCoreW17Vec4 *obj_v1,
    const EgCoreW17Vec4 *obj_v2,
    const EgCoreW17Qword *pos_v0,
    const EgCoreW17Qword *pos_v1,
    const EgCoreW17Qword *pos_v2,
    const EgCoreW17Vec4 *strip_v0,
    const EgCoreW17Vec4 *strip_v1,
    const EgCoreW17Vec4 *strip_v2,
    const EgCoreW17Vec4 *env_uv_v0,
    const EgCoreW17Vec4 *env_uv_v1,
    const EgCoreW17Vec4 *env_uv_v2,
    const EgCoreW17Qword *pkt_v0,
    const EgCoreW17Qword *pkt_v1,
    const EgCoreW17Qword *pkt_v2,
    u32 prim_flags,
    s32 subdiv_depth);

#endif /* EG_CORE_SUBDIVIDE_ENV_TRI_H */
