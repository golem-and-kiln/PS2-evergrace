#ifndef EG_BOOT_TEXTURED_SUBDIVIDE_TRI_H
#define EG_BOOT_TEXTURED_SUBDIVIDE_TRI_H

#include "common.h"
#include "eg_vu0_state.h"

#define EGBOOT_W18_SUBDIV_RESERVE_QWC 15
#define EGBOOT_W18_SUBDIV_DEPTH 2
#define EGBOOT_W18_ADC_BIT 0x8000U
#define EGBOOT_W18_PRIM_FOG_BIT 0x20U
#define EGBOOT_W18_TEX0_OVERRIDE_LO 0x68ULL
#define EGBOOT_W18_GS_REG_TEX0_1 0x6ULL
#define EGBOOT_W18_GS_REG_TEX1_1 0x14ULL
#define EGBOOT_W18_GS_REG_ALPHA_1 0x42ULL
#define EGBOOT_W18_GS_REG_TEST_1 0x47ULL
#define EGBOOT_W18_TEST_OVERRIDE_VAL 0x00073001ULL
#define EGBOOT_W18_GIF_PRIM_BASE 0x30004000U

typedef struct EgBootW18Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW18Vec4;

_Static_assert(sizeof(EgBootW18Vec4) == 0x10U, "EgBootW18Vec4 must be 16 bytes");

typedef union EgBootW18Qword {
    u32 words[4];
    u64 dwords[2];
    s32 swords[4];
    f32 floats[4];
} EgBootW18Qword;

_Static_assert(sizeof(EgBootW18Qword) == 0x10U, "EgBootW18Qword must be 16 bytes");

typedef struct EgBootW18StripHeader {
    u16 prim_00;
    u16 vtx_count_02;
    u32 pad_04;
    u64 dword_08;
    u64 dword_10;
    u64 dword_18;
    u64 pad_20;
    u64 dword_28;
} EgBootW18StripHeader;

_Static_assert(sizeof(EgBootW18StripHeader) == 0x30U, "EgBootW18StripHeader must be 48 bytes");

typedef struct EgBootW18StripVertex {
    f32 u_00;
    f32 v_04;
    u32 pad_08;
    s16 pos_idx_0c;
    s16 color_idx_0e;
    EgBootW18Vec4 color_10;
} EgBootW18StripVertex;

_Static_assert(sizeof(EgBootW18StripVertex) == 0x20U, "EgBootW18StripVertex must be 32 bytes");

typedef struct EgBootW18MeshDesc {
    u32 pad_00[12];
    u16 strip_count_30;
    u16 pad_32;
    const EgBootW18StripHeader *strips_34;
    u32 pad_38;
    const EgBootW18Vec4 *vtx_positions_3c;
} EgBootW18MeshDesc;

typedef struct EgBootW18SceneNode {
    u8 pad_00[0x10C];
    f32 alpha_10c;
    u8 pad_110[0x2F];
    u8 flag_13f;
    u8 pad_140;
    u8 flag_141;
    u8 pad_142[0x0E];
} EgBootW18SceneNode;

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern u32 *g_egcore_gif_buffers[2];
extern u32 *g_egboot_w15_gif_buffer_ends[2];
extern u32 g_egcore_gif_buffer_index;
extern u32 g_egboot_w9_cull_mode_table[12];

/* External callees */
extern u64 CRT____fixunssfdi(f32 value);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);

/* Static inline helpers to keep .c free of raw pointer casts */
static inline EgBootW18Qword *egboot_w18_gif_buf(u32 buf_idx) {
    return (EgBootW18Qword *)(void *)g_egcore_gif_buffers[buf_idx];
}

static inline s32 egboot_w18_has_subdiv_space(u32 buf_idx, const EgBootW18Qword *pkt_end) {
    uintptr_t end_addr = (uintptr_t)g_egboot_w15_gif_buffer_ends[buf_idx];
    uintptr_t need_addr = (uintptr_t)(pkt_end + EGBOOT_W18_SUBDIV_RESERVE_QWC);
    return (end_addr >= need_addr) ? 1 : 0;
}

static inline u32 egboot_w18_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 egboot_w18_qwc_diff(const EgBootW18Qword *end_ptr, const EgBootW18Qword *base_ptr) {
    return (u32)(end_ptr - base_ptr);
}

static inline s32 egboot_w18_added_verts(const EgBootW18Qword *pkt_end, const EgBootW18Qword *pkt) {
    u32 byte_diff = (u32)(pkt_end - pkt) << 4;
    return ((s32)(byte_diff * 0xAAAAAAABU)) >> 4;
}

static inline const EgBootW18StripVertex *egboot_w18_strip_vertices(const EgBootW18StripHeader *strip) {
    return (const EgBootW18StripVertex *)(const void *)(strip + 1);
}

static inline const EgBootW18StripHeader *egboot_w18_next_strip(const EgBootW18StripVertex *vtx_end) {
    return (const EgBootW18StripHeader *)(const void *)vtx_end;
}

static inline EgVu0Vec4 egboot_w18_vec4_to_vu0(EgBootW18Vec4 v) {
    EgVu0Vec4 out;
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
    out.w = v.w;
    return out;
}

static inline EgBootW18Vec4 egboot_w18_vu0_to_vec4(EgVu0Vec4 v) {
    EgBootW18Vec4 out;
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
    out.w = v.w;
    return out;
}

static inline EgBootW18Qword egboot_w18_vu0_store_qword(s32 idx) {
    EgBootW18Qword out;
    eg_vu0_store_vec4(&out, idx);
    return out;
}

static inline s32 egboot_w18_ftoi0_lane(f32 val) {
    if (val <= -2147483648.0f) {
        return (s32)0x80000000U;
    }
    if (val >= 2147483648.0f) {
        return 0x7FFFFFFF;
    }
    return (s32)val;
}

static inline s32 egboot_w18_ftoi4_lane(f32 val) {
    return egboot_w18_ftoi0_lane(val * 16.0f);
}

static inline f32 egboot_w18_itof4_lane(s32 val) {
    return (f32)val * 0.0625f;
}

static inline EgBootW18Qword egboot_w18_vu0_ftoi4_qword(EgVu0Vec4 v) {
    EgBootW18Qword out;
    out.swords[0] = egboot_w18_ftoi4_lane(v.x);
    out.swords[1] = egboot_w18_ftoi4_lane(v.y);
    out.swords[2] = egboot_w18_ftoi4_lane(v.z);
    out.swords[3] = egboot_w18_ftoi4_lane(v.w);
    return out;
}

static inline EgBootW18Qword egboot_w18_vu0_avg_rgba_qword(
    const EgBootW18Qword *a,
    const EgBootW18Qword *b) {
    EgBootW18Qword out;
    f32 x = (egboot_w18_itof4_lane(a->swords[0]) + egboot_w18_itof4_lane(b->swords[0])) * 0.5f;
    f32 y = (egboot_w18_itof4_lane(a->swords[1]) + egboot_w18_itof4_lane(b->swords[1])) * 0.5f;
    f32 z = (egboot_w18_itof4_lane(a->swords[2]) + egboot_w18_itof4_lane(b->swords[2])) * 0.5f;
    f32 w = (egboot_w18_itof4_lane(a->swords[3]) + egboot_w18_itof4_lane(b->swords[3])) * 0.5f;
    out.swords[0] = egboot_w18_ftoi4_lane(x);
    out.swords[1] = egboot_w18_ftoi4_lane(y);
    out.swords[2] = egboot_w18_ftoi4_lane(z);
    out.swords[3] = egboot_w18_ftoi4_lane(w);
    return out;
}

/* Lifted Wave 18 functions */
EgBootW18Qword *EgBoot_SubdivideTexturedTri(
    EgBootW18Qword *pkt_end,
    const EgBootW18Vec4 *obj_v0,
    const EgBootW18Vec4 *obj_v1,
    const EgBootW18Vec4 *obj_v2,
    const EgBootW18Qword *pos_v0,
    const EgBootW18Qword *pos_v1,
    const EgBootW18Qword *pos_v2,
    const EgBootW18StripVertex *strip_v0,
    const EgBootW18StripVertex *strip_v1,
    const EgBootW18StripVertex *strip_v2,
    const EgBootW18Qword *pkt_v0,
    const EgBootW18Qword *pkt_v1,
    const EgBootW18Qword *pkt_v2,
    u32 prim_flags,
    s32 subdiv_depth);

void EgBoot_SubmitEntityGifTexturedLitSpecSubdiv(
    const EgBootW18SceneNode *entity,
    EgBootW18Qword *gif_tag_buf,
    const EgBootW18Qword *prim_gif_tag,
    const EgBootW18MeshDesc *mesh_desc,
    const EgBootW18Qword *vtx_positions,
    const EgBootW18Vec4 *vtx_colors,
    const EgBootW18Vec4 *vtx_proj,
    const EgBootW18Vec4 *vtx_spec_weights);

#endif /* EG_BOOT_TEXTURED_SUBDIVIDE_TRI_H */
