#ifndef EG_FIELD_UPLOAD_TEX_CLUT_H
#define EG_FIELD_UPLOAD_TEX_CLUT_H

#include "common.h"
#include <math.h>

#define EGFIELD_DMAC_D2_CHCR (*(volatile u32 *)0x1000A000)
#define EGFIELD_GIF_STAT     (*(volatile u32 *)0x10003020)

#define EGFIELD_W8_STATIC_NODE_COUNT 32
#define EGFIELD_W8_PUSH_CAP          64

typedef struct UploadTexClutEgCoreQuadword {
    u64 low;
    u64 high;
} UploadTexClutEgCoreQuadword;

typedef struct EgFieldW8Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgFieldW8Vec4;

typedef struct EgFieldW8Matrix4 {
    EgFieldW8Vec4 rows[4];
} EgFieldW8Matrix4;

typedef struct UploadTexClutEgFieldGsLoadImage {
    u32 raw[16];
} UploadTexClutEgFieldGsLoadImage;

typedef struct EgFieldW8TexHeader {
    u32 end_offset;
    u32 clut_offset;
    u64 reserved_08;
    u64 tex0;
    u64 clut_info;
    u8 data[1];
} EgFieldW8TexHeader;

typedef struct EgFieldW8AnimClip {
    u8 anim_id;
    u8 reserved_01[7];
    f32 step_ratio;
    f32 step_min;
    f32 step_max;
    u8 *track_data;
} EgFieldW8AnimClip;

typedef struct EgFieldW8AnimCtrl {
    u8 clip_count;
    u8 bone_count;
    u8 reserved_02;
    u8 root_bone;
    EgFieldW8AnimClip *clips;
} EgFieldW8AnimCtrl;

typedef struct EgFieldW8MeshPrim {
    u8 flag_a;
    u8 flag_b;
    u8 reserved_02;
    u8 normal_idx;
    u8 vert_idx[4];
} EgFieldW8MeshPrim;

typedef struct EgFieldW8MeshHeader {
    u8 tri_count;
    u8 quad_count;
    u8 vertex_count;
    u8 reserved_03;
    u16 vertex_word_offset;
    u16 normal_word_offset;
    EgFieldW8MeshPrim prims[1];
} EgFieldW8MeshHeader;

typedef struct EgFieldW8Rig {
    u8 reserved_00[0x18];
    EgFieldW8MeshHeader *mesh;
    u32 reserved_1c;
    EgFieldW8AnimCtrl *anim_ctrl;
} EgFieldW8Rig;

typedef struct EgFieldW8AnimBone {
    u8 reserved_00[0x80];
    EgFieldW8Vec4 pos;
    EgFieldW8Vec4 rot;
    struct EgFieldW8AnimBone *parent;
    struct EgFieldW8AnimBone *child;
    struct EgFieldW8AnimBone *sibling;
    u8 reserved_ac[4];
    u8 reserved_b0[0x10];
} EgFieldW8AnimBone;

typedef struct EgFieldW8BoneTail {
    EgFieldW8Vec4 rot;
    u8 reserved_10[8];
    union {
        u64 flags_18;
        struct EgFieldW8BoneTail *target_tail;
    } link;
    u8 tail_active_1c;
    u8 reserved_1d[3];
    EgFieldW8Vec4 extra_angles;
} EgFieldW8BoneTail;

typedef struct EgFieldW8BoneNode {
    u8 body[0x80];
    EgFieldW8Vec4 pos;
    EgFieldW8BoneTail tail;
    EgFieldW8Vec4 delta;
} EgFieldW8BoneNode;

typedef struct EgFieldW8AnimTrackNode {
    u8 reserved_00[8];
    u32 bone_offset;
    u32 reserved_0c;
    EgFieldW8Vec4 pos;
    u8 reserved_20[0x20];
    EgFieldW8Vec4 rot;
} EgFieldW8AnimTrackNode;

typedef struct EgFieldW8RootMotion {
    EgFieldW8Vec4 pos;
    f32 reserved_10;
    f32 extra_y;
    u8 reserved_18[8];
    EgFieldW8Vec4 delta;
} EgFieldW8RootMotion;

typedef struct EgFieldW8AnimWork {
    EgFieldW8BoneNode *bones;
    u8 state_04;
    u8 prev_state_05;
    u16 state_06;
    u8 reserved_08[0x0C];
    EgFieldW8RootMotion *root_motion;
} EgFieldW8AnimWork;

typedef struct UploadTexClutEgCoreModelUnit {
    EgFieldW8Vec4 pos;
    u8 reserved_10[0x10];
    EgFieldW8Vec4 rot;
    EgFieldW8Vec4 scale;
    u8 reserved_40[0xD0];
    EgFieldW8Rig *rig;
    u32 reserved_114;
    EgFieldW8AnimWork *anim_work;
} UploadTexClutEgCoreModelUnit;

typedef struct EgFieldW8Actor {
    EgFieldW8Vec4 pos;
    u8 reserved_10[0x10];
    EgFieldW8Vec4 rot;
    EgFieldW8Vec4 scale;
    u8 reserved_40[0xD0];
    EgFieldW8Rig *rig;
    u32 reserved_114;
    EgFieldW8AnimWork *anim_work;
    u8 reserved_11c[0x25];
    u8 mode_141;
    u8 reserved_142[0xD7];
    u8 mirror_219;
} EgFieldW8Actor;

typedef struct EgFieldW8EntityInfo {
    u8 reserved_00[0x52];
    u16 detect_range;
} EgFieldW8EntityInfo;

typedef struct EgFieldW8EntitySub {
    u8 reserved_00[2];
    s16 kind_02;
    u8 reserved_04[0x20];
    EgFieldW8EntityInfo *info;
} EgFieldW8EntitySub;

typedef struct EgFieldW8StaticNode {
    EgFieldW8Vec4 pos;
    u8 reserved_10[0x100];
    EgFieldW8EntitySub *sub;
    u8 reserved_114[0x2C];
    u64 flags_140;
    u8 reserved_148[0x5A];
    u8 inactive_1a2;
    u8 reserved_1a3[0x0D];
} EgFieldW8StaticNode;

typedef struct EgFieldW8SpawnPos {
    EgFieldW8Vec4 pos;
    u8 reserved_10[0x14];
    f32 yaw;
    u8 reserved_28[0x280];
    f32 height;
} EgFieldW8SpawnPos;

typedef struct EgFieldW8PlayerStatus {
    u8 reserved_00[0x110];
    u8 target_mode;
    u8 reserved_111[3];
    f32 target_angle;
    EgFieldW8StaticNode *target_node;
    f32 target_dist;
} EgFieldW8PlayerStatus;

typedef struct EgFieldW8CameraWork {
    u8 mode_00;
    u8 state_01;
    u8 stream_ready_02;
    u8 reserved_03[0x0D];
    EgFieldW8Vec4 *target;
    f32 dist;
    f32 pos_ratio;
    f32 pos_step;
    f32 pos_step_cur;
    f32 rot_ratio;
    f32 rot_step;
    f32 rot_step_cur;
    EgFieldW8Vec4 offset;
    EgFieldW8Vec4 angles;
    EgFieldW8Vec4 pos;
    EgFieldW8Vec4 follow_offset;
} EgFieldW8CameraWork;

typedef struct EgFieldW8PushImpulses {
    u8 count_00;
    u8 contact_count;
    u8 reserved_02[0x2AE];
    f32 hit_y[EGFIELD_W8_PUSH_CAP];
    f32 hit_w[EGFIELD_W8_PUSH_CAP];
    u8 reserved_4b0[0x100];
    u8 tag_flags[0x80];
    EgFieldW8Actor *hit_actors[EGFIELD_W8_PUSH_CAP];
} EgFieldW8PushImpulses;

typedef struct UploadTexClutEgFieldMeshHost {
    u8 reserved_00[0x18];
    void *scaled_mesh;
} UploadTexClutEgFieldMeshHost;

typedef struct UploadTexClutEgFieldVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} UploadTexClutEgFieldVec4;

typedef struct UploadTexClutEgUtilVec3 {
    f32 x;
    f32 y;
    f32 z;
} UploadTexClutEgUtilVec3;

typedef struct UploadTexClutEgAiEntity {
    u8 raw[0x220];
} UploadTexClutEgAiEntity;

typedef struct UploadTexClutEgFieldDialogEntity {
    u8 raw[0x200];
} UploadTexClutEgFieldDialogEntity;

extern UploadTexClutEgFieldGsLoadImage g_egfield_w8_gs_load_image_a;
extern UploadTexClutEgFieldGsLoadImage g_egfield_w8_gs_load_image_b;
extern UploadTexClutEgCoreQuadword g_egcore_default_quad;
extern EgFieldW8Matrix4 g_egfield_identity_matrix;
extern EgFieldW8Vec4 g_egfield_w8_bone_aim_axis_a;
extern EgFieldW8Vec4 g_egfield_w8_bone_aim_axis_b;
extern EgFieldW8StaticNode g_egboot_static_nodes_1b0[EGFIELD_W8_STATIC_NODE_COUNT];
extern EgFieldW8PlayerStatus g_egfield_player_status;
extern EgFieldW8SpawnPos g_egfield_spawn_pos;
extern EgFieldW8CameraWork g_egfield_stage_work_b;
extern EgFieldW8Vec4 g_egfield_w8_cam_pos;
extern EgFieldW8Vec4 g_egmenu_fx_zero_vec;
extern EgFieldW8PushImpulses g_egfield_push_impulses;
extern EgFieldW8Vec4 *g_egfield_active_vertex_ptr;

extern f32 g_egfield_w8_rot_step_min_a;
extern f32 g_egfield_w8_rot_step_min_b;
extern f32 g_egfield_w8_actor_yaw_bias_a;
extern f32 g_egfield_w8_actor_yaw_bias_b;
extern f32 g_egfield_w8_bone_pitch_limit_pos;
extern f32 g_egfield_w8_bone_pitch_limit_neg;
extern f32 g_egfield_w8_bone_yaw_offset;
extern f32 g_egfield_w8_target_angle_init;
extern f32 g_egfield_w8_target_dist_init;
extern f32 g_egfield_w8_target_angle_none;
extern f32 g_egfield_w8_cam_pos_step_min_a;
extern f32 g_egfield_w8_cam_rot_step_min_a;
extern f32 g_egfield_w8_cam_pos_step_min_b;
extern f32 g_egfield_w8_cam_rot_step_min_b;
extern f32 g_egfield_w8_cam_follow_pos_step;
extern f32 g_egfield_w8_cam_follow_rot_step;
extern s32 g_egfield_w8_tri_next_idx[3];
extern s32 g_egfield_w8_quad_next_idx[4];

extern s32 sceGsSyncPath(s32 mode, s32 timeout);
extern void sceGsSetDefLoadImage(UploadTexClutEgFieldGsLoadImage *lp, s16 dbp, s16 dbw, s16 dpsm, s16 x, s16 y, s16 w, s16 h);
extern void sceGsExecLoadImage(UploadTexClutEgFieldGsLoadImage *lp, u32 *src_addr);
extern void FlushCache(s32 mode);
extern void sceVu0RotMatrixX(EgFieldW8Matrix4 *dst, const EgFieldW8Matrix4 *src, f32 angle);
extern void sceVu0RotMatrixY(EgFieldW8Matrix4 *dst, const EgFieldW8Matrix4 *src, f32 angle);
extern void sceVu0RotMatrixZ(EgFieldW8Matrix4 *dst, const EgFieldW8Matrix4 *src, f32 angle);
extern void sceVu0TransMatrix(EgFieldW8Matrix4 *dst, const EgFieldW8Matrix4 *src, const EgFieldW8Vec4 *vec);

extern f32 sqrtf(f32 x);
extern f32 atan2f(f32 y, f32 x);
extern f32 sinf(f32 x);
extern f32 CRT__cosf(f32 x);

extern f32 EgUtil_WrapAngle(f32 angle);
extern s32 EgWorld_LerpStepFloatTowards(f32 *value, f32 target, f32 ratio, f32 min_step);
extern s32 EgUtil_StepAngleVec3Linear(UploadTexClutEgUtilVec3 *target, UploadTexClutEgUtilVec3 *current, f32 ratio, f32 min_step);
extern s32 EgUtil_StepAngleVec3Smooth(UploadTexClutEgUtilVec3 *target, UploadTexClutEgUtilVec3 *current, f32 ratio, f32 min_step, f32 max_step);
extern void EgCore_UpdateModelMatrixAndQuad(UploadTexClutEgCoreModelUnit *model_unit);
extern void EgAi_CollectDropReward(UploadTexClutEgAiEntity *entity);
extern void EgField_OpenEntityText(UploadTexClutEgFieldDialogEntity *entity);
extern void EgField_ScaleMeshToScratchpad(UploadTexClutEgFieldMeshHost *mesh_host, const UploadTexClutEgFieldVec4 *scale);
extern s32 EgWorld_ClampedLerpStepVec3Towards(void *target, void *current, f32 ratio, f32 min_step, f32 max_step);
extern f32 EgUtil_AngleAbsDiff(f32 a, f32 b);

static inline void eg_field_w8_wait_gif_dma(void) {
    while ((EGFIELD_DMAC_D2_CHCR & 0x100U) != 0U || (EGFIELD_GIF_STAT & 0xC00U) != 0U) {
    }
}

static inline u32 *eg_field_w8_u8_to_u32_ptr(u8 *ptr) {
    return (u32 *)(void *)ptr;
}

static inline u32 *eg_field_w8_tex_clut_bank(EgFieldW8TexHeader *tex_header, s32 byte_offset) {
    return (u32 *)(void *)(tex_header->data + tex_header->clut_offset + byte_offset);
}

static inline void *eg_field_w8_tex_end(EgFieldW8TexHeader *tex_header) {
    return (void *)((u8 *)tex_header + tex_header->end_offset);
}

static inline void eg_field_w8_write_quad_to_vec4(EgFieldW8Vec4 *dst, const UploadTexClutEgCoreQuadword *src) {
    *(UploadTexClutEgCoreQuadword *)(void *)dst = *src;
}

static inline void eg_field_w8_write_quad_to_root(EgFieldW8RootMotion *dst, const UploadTexClutEgCoreQuadword *src) {
    *(UploadTexClutEgCoreQuadword *)(void *)dst = *src;
}

static inline EgFieldW8Vec4 eg_field_w8_vec_add_xyz(EgFieldW8Vec4 a, EgFieldW8Vec4 b) {
    EgFieldW8Vec4 out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

static inline EgFieldW8Vec4 eg_field_w8_vec_sub_xyz(EgFieldW8Vec4 a, EgFieldW8Vec4 b) {
    EgFieldW8Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline EgFieldW8Vec4 eg_field_w8_vec_mul_xyz(EgFieldW8Vec4 a, EgFieldW8Vec4 b) {
    EgFieldW8Vec4 out;
    out.x = a.x * b.x;
    out.y = a.y * b.y;
    out.z = a.z * b.z;
    out.w = a.w;
    return out;
}

static inline EgFieldW8Vec4 eg_field_w8_mat_mul_vec4(const EgFieldW8Matrix4 *m, EgFieldW8Vec4 v) {
    EgFieldW8Vec4 out;
    out.x = m->rows[0].x * v.x + m->rows[1].x * v.y + m->rows[2].x * v.z + m->rows[3].x * v.w;
    out.y = m->rows[0].y * v.x + m->rows[1].y * v.y + m->rows[2].y * v.z + m->rows[3].y * v.w;
    out.z = m->rows[0].z * v.x + m->rows[1].z * v.y + m->rows[2].z * v.z + m->rows[3].z * v.w;
    out.w = m->rows[0].w * v.x + m->rows[1].w * v.y + m->rows[2].w * v.z + m->rows[3].w * v.w;
    return out;
}

static inline EgFieldW8Vec4 eg_field_w8_mat_mul_vec3(const EgFieldW8Matrix4 *m, EgFieldW8Vec4 v) {
    EgFieldW8Vec4 out;
    out.x = m->rows[0].x * v.x + m->rows[1].x * v.y + m->rows[2].x * v.z;
    out.y = m->rows[0].y * v.x + m->rows[1].y * v.y + m->rows[2].y * v.z;
    out.z = m->rows[0].z * v.x + m->rows[1].z * v.y + m->rows[2].z * v.z;
    out.w = v.w;
    return out;
}

static inline void eg_field_w8_mat_mul(EgFieldW8Matrix4 *dst, const EgFieldW8Matrix4 *lhs, const EgFieldW8Matrix4 *rhs) {
    EgFieldW8Matrix4 tmp;
    tmp.rows[0] = eg_field_w8_mat_mul_vec4(lhs, rhs->rows[0]);
    tmp.rows[1] = eg_field_w8_mat_mul_vec4(lhs, rhs->rows[1]);
    tmp.rows[2] = eg_field_w8_mat_mul_vec4(lhs, rhs->rows[2]);
    tmp.rows[3] = eg_field_w8_mat_mul_vec4(lhs, rhs->rows[3]);
    *dst = tmp;
}

static inline UploadTexClutEgUtilVec3 *eg_field_w8_vec4_to_util3(EgFieldW8Vec4 *v) {
    return (UploadTexClutEgUtilVec3 *)(void *)v;
}

static inline EgFieldW8Vec4 *eg_field_w8_bone_delta_vec(EgFieldW8BoneTail *tail) {
    return (EgFieldW8Vec4 *)((u8 *)tail + 0xB0);
}

static inline EgFieldW8Vec4 *eg_field_w8_bone_offset_vec(EgFieldW8BoneNode *bone) {
    return (EgFieldW8Vec4 *)(void *)(bone->body + 0x80);
}

static inline EgFieldW8AnimTrackNode *eg_field_w8_track_node(u8 *track_ptr, u32 extra_bytes) {
    return (EgFieldW8AnimTrackNode *)(void *)(track_ptr + extra_bytes);
}

static inline EgFieldW8Vec4 *eg_field_w8_mesh_normals(EgFieldW8MeshHeader *mesh) {
    return (EgFieldW8Vec4 *)(void *)((u8 *)mesh + ((u32)mesh->normal_word_offset << 2));
}

static inline UploadTexClutEgFieldMeshHost *eg_field_w8_rig_to_mesh_host(EgFieldW8Rig *rig) {
    return (UploadTexClutEgFieldMeshHost *)(void *)rig;
}

static inline const UploadTexClutEgFieldVec4 *eg_field_w8_vec4_to_field_vec4(const EgFieldW8Vec4 *v) {
    return (const UploadTexClutEgFieldVec4 *)(const void *)v;
}

static inline UploadTexClutEgAiEntity *eg_field_w8_node_to_ai(EgFieldW8StaticNode *node) {
    return (UploadTexClutEgAiEntity *)(void *)node;
}

static inline UploadTexClutEgFieldDialogEntity *eg_field_w8_node_to_dialog(EgFieldW8StaticNode *node) {
    return (UploadTexClutEgFieldDialogEntity *)(void *)node;
}

void *EgField_UploadTexAndClut(EgFieldW8TexHeader *tex_header);
void *EgField_UploadTexOnly(EgFieldW8TexHeader *tex_header);
void EgField_EvalHermiteVec4(EgFieldW8Vec4 *out_vec, const EgFieldW8Vec4 *p0, const EgFieldW8Vec4 *p1, const EgFieldW8Vec4 *m0, const EgFieldW8Vec4 *m1, f32 t);
s32 EgField_UpdateAnimAndModel(UploadTexClutEgCoreModelUnit *actor, s32 anim_id);
void EgField_FindTargetEntity(s32 mode);
void EgField_ComputeBoneWorldTransform(EgFieldW8Actor *actor, EgFieldW8AnimBone *bone, EgFieldW8Vec4 *out_pos, EgFieldW8Vec4 *out_angles);
void EgField_UpdateCameraRig(void);
void EgField_CollectSurfaceContacts(void *unused_ctx, EgFieldW8Actor *actor, EgFieldW8Vec4 *pos);

#endif /* EG_FIELD_UPLOAD_TEX_CLUT_H */
