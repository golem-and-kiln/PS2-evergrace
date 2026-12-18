#ifndef EG_BOOT_SUBMIT_ENTITY_CULL_H
#define EG_BOOT_SUBMIT_ENTITY_CULL_H

#include "common.h"
#include <math.h>

#define EGBOOT_W9_OT_MIN_BUCKET 0x78
#define EGBOOT_W9_OT_SPLIT_BUCKET 0x79
#define EGBOOT_W9_OT_MAX_BUCKET 0xC0
#define EGBOOT_W9_OT_FALLBACK_IDX 0xBF
#define EGBOOT_W9_TASK_ENTITY_COUNT 350
#define EGBOOT_W9_MENU_ENTITY_COUNT 200
#define EGBOOT_W9_GIF_BUF_BYTES 0x1800

typedef void (*EgBootW9Callback)(void);

typedef struct EgBootW9Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW9Vec4;

typedef struct EgBootW9Mat44 {
    EgBootW9Vec4 cols[4];
} EgBootW9Mat44;

typedef union EgBootW9Qword {
    u32 words[4];
    u64 dwords[2];
    s32 swords[4];
    f32 floats[4];
} EgBootW9Qword;

typedef struct EgBootW9EnvMatrices {
    EgBootW9Mat44 mat_00;
    EgBootW9Mat44 mat_40;
    EgBootW9Mat44 mat_80;
    EgBootW9Vec4 cam_pos;
    f32 pitch;
    f32 yaw;
    u32 pad_d8[2];
} EgBootW9EnvMatrices;

typedef struct EgBootW9FrustumCone {
    s32 enable_cone_cull;
    f32 draw_dist;
    f32 origin_x;
    f32 origin_z;
    f32 left_sin;
    f32 left_cos;
    f32 right_sin;
    f32 right_cos;
} EgBootW9FrustumCone;

typedef struct EgBootW9EntityFlags24 {
    u8 pad_00;
    u8 force_ot_table_a_01;
    u8 skip_frustum_cull_02;
    u8 fallback_ot_or_dist_03;
    u8 pad_04[3];
    u8 alt_rot_wrap_07;
    u8 pad_08;
    u8 skip_bob_dist_cull_09;
    u8 pad_0a[2];
    u8 skip_cone_frustum_0c;
    u8 pad_0d;
    u8 force_ot_table_b_0e;
    u8 apply_bob_offset_0f;
    u8 pad_10;
    u8 split_ot_bucket_11;
    u8 pad_12[24];
    u8 split_ot_alt_2a;
} EgBootW9EntityFlags24;

typedef struct EgBootW9EntityExtra1C {
    u32 pad_00[2];
    f32 dist_sq_limit_08;
    u32 pad_0c[2];
    f32 y_offset_14;
} EgBootW9EntityExtra1C;

typedef struct EgBootW9EntityMeta {
    u8 pad_00;
    u8 has_skeleton_01;
    u8 pad_02[2];
    u8 flags_04;
    u8 pad_05[11];
    void *flags_10;
    u32 pad_14;
    const void *cull_box;
    const EgBootW9EntityExtra1C *extra_1c;
    u32 pad_20;
    const EgBootW9EntityFlags24 *flags_24;
} EgBootW9EntityMeta;

typedef struct EgBootW9UserData11C {
    f32 scale_00;
    u32 pad_04[3];
    u32 *shadow_active_ptr_10;
    u32 pad_14;
    const void *shadow_light_dir_18;
} EgBootW9UserData11C;

typedef struct EgBootW9TexHeader {
    u64 dwords[6];
} EgBootW9TexHeader;

typedef struct EgBootW9TexFrameEntry {
    const EgBootW9Vec4 *uv_ptrs[3];
    const EgBootW9TexHeader *tex_hdr;
} EgBootW9TexFrameEntry;

typedef struct EgBootW9TexTable160 {
    u32 pad_00[14];
    const EgBootW9TexFrameEntry *frames;
} EgBootW9TexTable160;

typedef struct EgBootW9RenderEntity {
    EgBootW9Vec4 pos;
    u32 pad_10[4];
    EgBootW9Vec4 rot;
    EgBootW9Vec4 scale;
    EgBootW9Mat44 model_view_matrix;
    EgBootW9Mat44 local_matrix;
    EgBootW9Mat44 world_view_matrix;
    u32 pad_100[3];
    f32 alpha_10c;
    EgBootW9EntityMeta *skel_meta;
    u32 pad_114[2];
    EgBootW9UserData11C *user_data;
    void *probe_120;
    EgBootW9Callback cb_124;
    EgBootW9Callback cb_128;
    EgBootW9Callback cb_12c;
    EgBootW9Callback cb_130;
    s32 ot_bucket;
    u32 pad_138;
    s16 bob_index_13c;
    u8 ot_split_mode_13e;
    u8 gif_render_mode_13f;
    u8 pad_140;
    u8 cull_render_mode_141;
    u8 culled_flag_142;
    u8 inactive_flag;
    u8 needs_subdiv_144;
    u8 vis_stage;
    u8 pad_146[6];
    void *ot_next;
    u32 pad_150[4];
    EgBootW9TexTable160 *tex_table_160;
    u32 pad_164[19];
} EgBootW9RenderEntity;

typedef struct EgBootW9RenderEntity200 {
    EgBootW9RenderEntity base;
    u32 pad_1b0[20];
} EgBootW9RenderEntity200;

typedef struct EgBootW9RenderEntity220 {
    EgBootW9RenderEntity base;
    u32 pad_1b0[28];
} EgBootW9RenderEntity220;

typedef struct EgBootW9MenuTaskSlot {
    u8 pad_000[0x341];
    s8 disabled_341;
    u8 pad_342[14];
} EgBootW9MenuTaskSlot;

typedef struct EgBootW9CombatEffectSlot {
    u32 pad_00[4];
    f32 val_10;
} EgBootW9CombatEffectSlot;

typedef struct EgBootW9StripHeader {
    u16 prim_00;
    u16 vtx_count_02;
    u32 pad_04;
    u64 dword_08;
    u64 dword_10;
    u64 dword_18;
    u64 pad_20;
    u64 dword_28;
} EgBootW9StripHeader;

typedef struct EgBootW9StripVertex {
    f32 u_00;
    f32 v_04;
    u32 pad_08;
    s16 pos_idx_0c;
    s16 color_idx_0e;
    EgBootW9Vec4 color_10;
} EgBootW9StripVertex;

typedef struct EgBootW9MeshDesc {
    u32 pad_00[12];
    u16 strip_count_30;
    u16 pad_32;
    const EgBootW9StripHeader *strips_34;
} EgBootW9MeshDesc;

typedef struct EgBootW9OtBucket {
    u32 words[4];
} EgBootW9OtBucket;

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern const EgBootW9Mat44 g_egfield_identity_matrix;
extern EgBootW9EnvMatrices g_egfield_env_matrices;
extern EgBootW9Vec4 g_egfield_w8_cam_pos;
extern EgBootW9CombatEffectSlot g_egscript_combat_effect_slots[4];
extern EgBootW9RenderEntity g_egmenu_task_entities[EGBOOT_W9_TASK_ENTITY_COUNT];
extern EgBootW9RenderEntity g_egmenu_entities[EGBOOT_W9_MENU_ENTITY_COUNT];
extern EgBootW9MenuTaskSlot g_egmenu_tasks[EGBOOT_W9_TASK_ENTITY_COUNT];
extern EgBootW9MenuTaskSlot g_egmenu_render_slots[EGBOOT_W9_MENU_ENTITY_COUNT];
extern void *g_egboot_slot_id_table_a[EGBOOT_W9_OT_MAX_BUCKET];
extern void *g_egboot_slot_id_table_b[EGBOOT_W9_OT_MAX_BUCKET];
extern EgBootW9OtBucket g_egboot_vif_main_tags[EGBOOT_W9_OT_MAX_BUCKET];
extern EgBootW9Qword *g_egboot_vif_main_packet_cursor;
extern EgBootW9RenderEntity220 *g_egboot_entity_a_list;
extern s32 g_egboot_entity_a_count;
extern EgBootW9RenderEntity200 *g_egboot_entity_b_list;
extern s32 g_egboot_entity_b_count;
extern f32 g_egboot_cull_draw_distance;
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;

/* New Wave 9 globals */
extern f32 g_egboot_w9_cull_pitch_limit_b;
extern f32 g_egboot_w9_cull_fov_base_b;
extern f32 g_egboot_w9_cull_back_offset_b;
extern f32 g_egboot_w9_light_dist_sq_limit;
extern f32 g_egboot_w9_ot_depth_scale_c;
extern f32 g_egboot_w9_cull_pitch_limit_c;
extern f32 g_egboot_w9_cull_fov_base_c;
extern f32 g_egboot_w9_cull_back_offset_c;
extern f32 g_egboot_w9_ot_depth_scale_d;
extern f32 g_egboot_w9_cull_pitch_limit_a;
extern f32 g_egboot_w9_cull_fov_base_a;
extern f32 g_egboot_w9_cull_back_offset_a;
extern f32 g_egboot_w9_ot_depth_scale_a;
extern f32 g_egboot_w9_ot_depth_scale_b;
extern f32 g_egboot_w9_rot_yaw_offset;
extern f32 g_egboot_w9_bob_scale_a;
extern f32 g_egboot_w9_bob_scale_b;
extern u32 g_egboot_w9_cull_mode_table[12];

/* External callees */
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern u64 CRT____fixunssfdi(f32 value);
extern f32 EgUtil_WrapAngle(f32 angle);
extern void sceVu0RotMatrixY(EgBootW9Mat44 *dst, const EgBootW9Mat44 *src, f32 angle);
extern void EgBoot_UpdateNodeTransformModeC(EgBootW9RenderEntity *node);
extern void EgBoot_UpdateNodeSkeleton(void *node);
extern void EgBoot_BuildNodeShadowMatrixHeightOnly(EgBootW9RenderEntity *node, const void *origin_pos, f32 uniform_scale);
extern s32 EgBoot_HasActiveSiblingWithChildren(EgBootW9RenderEntity *node, void *first_candidate);
extern EgBootW9Qword *EgBoot_BuildActorVifChain(EgBootW9RenderEntity *node, EgBootW9OtBucket *ot_bucket, EgBootW9Qword *out_pkt, u32 tag_flags, s32 mode);
extern void EgBoot_ScaleVec4ByConst(const EgBootW9Vec4 *src, s32 unused_param, EgBootW9Vec4 *dst);
extern void EgCore_SetupEntityLights(EgBootW9RenderEntity *entity);
extern s32 Gs_AreScratchpadVerticesOutOfBounds(const void *primitive);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);

extern void EgBoot_DispatchNodeRender(EgBootW9RenderEntity *node, s32 mode, void (*callback)(void));
extern EgBootW9Qword *EgBoot_BuildNodeVifChainAlt(EgBootW9RenderEntity *node, EgBootW9OtBucket *ot_bucket, EgBootW9Qword *out_pkt);
extern EgBootW9Qword *EgBoot_BuildShadowGroupVifChain(EgBootW9RenderEntity *node, EgBootW9OtBucket *ot_bucket, EgBootW9Qword *out_pkt);
extern void EgBoot_UpdateNodeTransformYReflect(EgBootW9RenderEntity *node);
extern void EgBoot_UpdateNodeTransformFull(EgBootW9RenderEntity *node);
extern void EgBoot_SubmitEntityGifTexturedExtraLit(void);
extern void EgBoot_SubmitEntityGifTexturedLitSubdiv(void);
extern void EgBoot_SubmitEntityGifTexturedLitSpecSubdiv(void);
extern void EgBoot_SubmitEntityGifTexturedConstLitSubdiv(void);
extern void EgBoot_TransformProjectVerts(void);
extern s32 EgField_IsCullBoxVisible(const void *cull_box);

/* Inline helpers for pointer/callback/GIF buffer conversions and VU0 macro ops */
static inline EgBootW9Callback egboot_w9_as_cb_scale(void (*fn)(const EgBootW9Vec4 *, s32, EgBootW9Vec4 *)) {
    return (EgBootW9Callback)(void (*)(void))fn;
}

static inline EgBootW9Callback egboot_w9_as_cb_lit(
    void (*fn)(const EgBootW9RenderEntity *, EgBootW9Qword *, const EgBootW9Qword *, const EgBootW9MeshDesc *, const EgBootW9Qword *, const EgBootW9Vec4 *, const EgBootW9Vec4 *)) {
    return (EgBootW9Callback)(void (*)(void))fn;
}

static inline EgBootW9Qword *egboot_w9_gif_buf(u32 buf_idx) {
    return (EgBootW9Qword *)(void *)g_egcore_gif_buffers[buf_idx];
}

static inline u32 egboot_w9_qwc_diff(const EgBootW9Qword *end_ptr, const EgBootW9Qword *base_ptr) {
    return (u32)(end_ptr - base_ptr);
}

static inline s32 egboot_w9_remaining_qwc(const EgBootW9Qword *base_ptr, const EgBootW9Qword *cur_ptr) {
    uintptr_t base_addr = (uintptr_t)base_ptr;
    uintptr_t cur_addr = (uintptr_t)cur_ptr;
    s32 byte_diff = (s32)(u32)(base_addr - (cur_addr - (uintptr_t)EGBOOT_W9_GIF_BUF_BYTES));
    return byte_diff >> 4;
}

static inline const EgBootW9StripVertex *egboot_w9_strip_vertices(const EgBootW9StripHeader *strip) {
    return (const EgBootW9StripVertex *)(const void *)(strip + 1);
}

static inline const EgBootW9StripHeader *egboot_w9_next_strip(const EgBootW9StripVertex *vtx_end) {
    return (const EgBootW9StripHeader *)(const void *)vtx_end;
}

static inline EgBootW9Vec4 egboot_w9_vu0_sub_xyz(EgBootW9Vec4 a, EgBootW9Vec4 b) {
    EgBootW9Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline EgBootW9Vec4 egboot_w9_vu0_abs_xyz(EgBootW9Vec4 v) {
    EgBootW9Vec4 out;
    out.x = (v.x < 0.0f) ? -v.x : v.x;
    out.y = (v.y < 0.0f) ? -v.y : v.y;
    out.z = (v.z < 0.0f) ? -v.z : v.z;
    out.w = v.w;
    return out;
}

static inline EgBootW9Vec4 egboot_w9_vu0_mul_xyz(EgBootW9Vec4 a, EgBootW9Vec4 b) {
    EgBootW9Vec4 out;
    out.x = a.x * b.x;
    out.y = a.y * b.y;
    out.z = a.z * b.z;
    out.w = a.w;
    return out;
}

static inline EgBootW9Mat44 egboot_w9_vu0_mul_mat44(const EgBootW9Mat44 *lhs, const EgBootW9Mat44 *rhs) {
    EgBootW9Mat44 out;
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

static inline s32 egboot_w9_ftoi0_lane(f32 val) {
    if (val <= -2147483648.0f) {
        return (s32)0x80000000U;
    }
    if (val >= 2147483648.0f) {
        return 0x7FFFFFFF;
    }
    return (s32)val;
}

static inline EgBootW9Qword egboot_w9_vu0_pack_lit_rgbaq(EgBootW9Vec4 light_col, EgBootW9Vec4 vtx_col) {
    EgBootW9Qword out;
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
    out.swords[0] = egboot_w9_ftoi0_lane(r);
    out.swords[1] = egboot_w9_ftoi0_lane(g);
    out.swords[2] = egboot_w9_ftoi0_lane(b);
    out.swords[3] = egboot_w9_ftoi0_lane(vtx_col.w);
    return out;
}

static inline EgBootW9Qword egboot_w9_vu0_pack_stq(f32 u, f32 v, f32 q) {
    EgBootW9Qword out;
    out.floats[0] = u * q;
    out.floats[1] = v * q;
    out.floats[2] = q;
    out.floats[3] = 0.0f;
    return out;
}

/* Lifted Wave 9 functions */
void EgBoot_CullAndSubmitEntityAList(void);
void EgBoot_CullAndSubmitEntityBList(void);
void EgBoot_CullAndSubmitMenuSceneNodes(void);
void EgBoot_UpdateNodeTransformWithBob(EgBootW9RenderEntity *node);
void EgBoot_SubmitEntityGifTexturedLitAlt(
    const EgBootW9RenderEntity *entity,
    EgBootW9Qword *gif_tag_buf,
    const EgBootW9Qword *prim_gif_tag,
    const EgBootW9MeshDesc *mesh_desc,
    const EgBootW9Qword *vtx_positions,
    const EgBootW9Vec4 *vtx_colors,
    const EgBootW9Vec4 *vtx_proj);
void EgBoot_SubmitEntityGifTexturedLit(
    const EgBootW9RenderEntity *entity,
    EgBootW9Qword *gif_tag_buf,
    const EgBootW9Qword *prim_gif_tag,
    const EgBootW9MeshDesc *mesh_desc,
    const EgBootW9Qword *vtx_positions,
    const EgBootW9Vec4 *vtx_colors,
    const EgBootW9Vec4 *vtx_proj);

#endif /* EG_BOOT_SUBMIT_ENTITY_CULL_H */
