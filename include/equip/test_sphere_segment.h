#ifndef EG_EQUIP_TEST_SPHERE_SEGMENT_H
#define EG_EQUIP_TEST_SPHERE_SEGMENT_H

#include "common.h"
#include <math.h>
#include <stddef.h>

#define EGEQUIP_W8_PUSH_CAP 32

typedef struct EgEquipW8Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgEquipW8Vec4;

typedef struct EgEquipW8Matrix4 {
    EgEquipW8Vec4 rows[4];
} EgEquipW8Matrix4;

typedef struct EgFieldVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgFieldVec4;

typedef struct EgEquipW8MeshPrim {
    u8 flag_a;
    u8 flag_b;
    u8 reserved_02;
    u8 normal_idx;
    u8 vert_idx[4];
} EgEquipW8MeshPrim;

typedef struct EgEquipW8MeshHeader {
    u8 tri_count;
    u8 quad_count;
    u8 vertex_count;
    u8 reserved_03;
    u16 vertex_word_offset;
    u16 normal_word_offset;
    EgEquipW8MeshPrim prims[1];
} EgEquipW8MeshHeader;

typedef struct EgFieldMeshHost {
    u8 reserved_00[0x18];
    EgEquipW8MeshHeader *mesh;
} EgFieldMeshHost;

typedef struct EgEquipW8RigBounds {
    f32 radius_xz;
    f32 reserved_04[2];
    f32 min_y;
    f32 max_y;
} EgEquipW8RigBounds;

typedef struct EgEquipW8Rig {
    u8 reserved_00[0x18];
    EgEquipW8MeshHeader *mesh;
    EgEquipW8RigBounds *bounds;
    u32 reserved_20;
    u8 *flags_24;
} EgEquipW8Rig;

typedef struct EgEquipW8Actor {
    EgEquipW8Vec4 pos;
    u8 reserved_10[0x14];
    f32 angle;
    u8 reserved_28[0x08];
    EgEquipW8Vec4 scale;
    u8 reserved_40[0xD0];
    EgEquipW8Rig *rig;
    u8 reserved_114[0x2D];
    u8 faction_kind_141;
    u8 inactive_142;
    u8 hidden_143;
    u8 reserved_144[0xDC];
} EgEquipW8Actor;

typedef struct EgEquipW8EntityB {
    EgEquipW8Vec4 pos;
    u8 reserved_10[0x14];
    f32 angle;
    u8 reserved_28[0x08];
    EgEquipW8Vec4 scale;
    u8 reserved_40[0xD0];
    EgEquipW8Rig *rig;
    u8 reserved_114[0x2E];
    u8 inactive_142;
    u8 hidden_143;
    u8 reserved_144[0xBC];
} EgEquipW8EntityB;

typedef struct EgEquipW8PushImpulses {
    u8 count_00;
    u8 reserved_01[0x0F];
    f32 push_dist[EGEQUIP_W8_PUSH_CAP];
    f32 push_angle[EGEQUIP_W8_PUSH_CAP];
    u8 reserved_110[0x100];
    u8 push_tag[EGEQUIP_W8_PUSH_CAP];
} EgEquipW8PushImpulses;

typedef struct EgEquipW8StageWorkA {
    EgEquipW8Vec4 target_pos;
    u8 reserved_10[0x24];
    f32 cam_target_y_offset;
} EgEquipW8StageWorkA;

extern EgEquipW8Matrix4 g_egfield_identity_matrix;
extern EgEquipW8Vec4 g_egfield_w8_cam_pos;
extern EgEquipW8StageWorkA g_egfield_stage_work_a;
extern EgEquipW8PushImpulses g_egfield_push_impulses;
extern EgEquipW8Vec4 *g_egfield_active_vertex_ptr;
extern EgEquipW8Actor *g_egboot_entity_a_list;
extern s32 g_egboot_entity_a_count;
extern EgEquipW8EntityB *g_egboot_entity_b_list;
extern s32 g_egboot_entity_b_count;

extern f32 g_egfield_push_radius_x;
extern f32 g_egfield_push_radius_z;
extern f32 g_egfield_push_radius_sq;

extern s32 g_egequip_w8_push_tri_next[3];
extern s32 g_egequip_w8_push_quad_next[4];
extern s32 g_egequip_w8_hit_quad_next[4];
extern s32 g_egequip_w8_hit_tri_next[3];
extern s32 g_egequip_w8_probe_hit_init[4];
extern f64 g_egequip_w8_pi_f64;
extern s32 g_egequip_w8_cam_quad_next[4];

extern f32 g_egequip_w8_push_y_offset;
extern f32 g_egequip_w8_push_tri_min_y_init;
extern f32 g_egequip_w8_push_tri_max_y_init;
extern f32 g_egequip_w8_push_quad_min_y_init;
extern f32 g_egequip_w8_push_quad_max_y_init;

extern f32 g_egequip_w8_probe_yaw_offset_a;
extern f32 g_egequip_w8_probe_yaw_offset_b;
extern f32 g_egequip_w8_probe_pitch_offset_a;
extern f32 g_egequip_w8_probe_pitch_offset_b;
extern f32 g_egequip_w8_probe_dist_bias_sq;
extern f32 g_egequip_w8_cam_ray_fov_limit_tri;
extern f32 g_egequip_w8_cam_ray_fov_limit_quad;

extern f32 g_egequip_w8_cam_probe_dists[4];
extern f32 g_egequip_w8_cam_probe_dist_center;
extern s32 g_egequip_w8_cam_probe_hit_types[4];
extern f32 g_egequip_w8_cam_probe_dist_a[4];
extern f32 g_egequip_w8_cam_probe_dist_b[4];

extern void FlushCache(s32 mode);
extern void sceVu0RotMatrixY(EgEquipW8Matrix4 *dst, const EgEquipW8Matrix4 *src, f32 angle);
extern f32 EgUtil_WrapAngle(f32 angle);
extern void EgField_ScaleMeshToScratchpad(EgFieldMeshHost *mesh_host, const EgFieldVec4 *scale);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);
extern f32 CRT__cosf(f32 angle);
extern f32 sinf(f32 angle);
extern f32 atan2f(f32 y, f32 x);
extern f32 sqrtf(f32 x);

static inline EgFieldMeshHost *eg_equip_w8_rig_to_mesh_host(EgEquipW8Rig *rig) {
    return (EgFieldMeshHost *)(void *)rig;
}

static inline const EgFieldVec4 *eg_equip_w8_vec4_to_field_vec4(const EgEquipW8Vec4 *v) {
    return (const EgFieldVec4 *)(const void *)v;
}

static inline EgEquipW8Actor *eg_equip_w8_entity_b_to_actor(EgEquipW8EntityB *entity) {
    return (EgEquipW8Actor *)(void *)entity;
}

static inline const EgEquipW8Vec4 *eg_equip_w8_mesh_normals(const EgEquipW8MeshHeader *mesh) {
    return (const EgEquipW8Vec4 *)(const void *)((const u8 *)(const void *)mesh + ((u32)mesh->normal_word_offset << 2));
}

static inline u8 eg_equip_w8_prim_flag_at(const EgEquipW8MeshPrim *prim, s32 offset) {
    return ((const u8 *)(const void *)prim)[offset];
}

static inline EgEquipW8Vec4 eg_equip_w8_vec_add_xyz(EgEquipW8Vec4 a, EgEquipW8Vec4 b) {
    EgEquipW8Vec4 out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

static inline EgEquipW8Vec4 eg_equip_w8_vec_sub_xyz(EgEquipW8Vec4 a, EgEquipW8Vec4 b) {
    EgEquipW8Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline EgEquipW8Vec4 eg_equip_w8_vec_mul_xyz(EgEquipW8Vec4 a, EgEquipW8Vec4 b) {
    EgEquipW8Vec4 out;
    out.x = a.x * b.x;
    out.y = a.y * b.y;
    out.z = a.z * b.z;
    out.w = a.w;
    return out;
}

static inline EgEquipW8Vec4 eg_equip_w8_mat_mul_vec3(const EgEquipW8Matrix4 *m, EgEquipW8Vec4 v) {
    EgEquipW8Vec4 out;
    out.x = m->rows[0].x * v.x + m->rows[1].x * v.y + m->rows[2].x * v.z;
    out.y = m->rows[0].y * v.x + m->rows[1].y * v.y + m->rows[2].y * v.z;
    out.z = m->rows[0].z * v.x + m->rows[1].z * v.y + m->rows[2].z * v.z;
    out.w = v.w;
    return out;
}

static inline EgEquipW8Vec4 eg_equip_w8_mat_mul_vec4(const EgEquipW8Matrix4 *m, EgEquipW8Vec4 v) {
    EgEquipW8Vec4 out;
    out.x = m->rows[0].x * v.x + m->rows[1].x * v.y + m->rows[2].x * v.z + m->rows[3].x * v.w;
    out.y = m->rows[0].y * v.x + m->rows[1].y * v.y + m->rows[2].y * v.z + m->rows[3].y * v.w;
    out.z = m->rows[0].z * v.x + m->rows[1].z * v.y + m->rows[2].z * v.z + m->rows[3].z * v.w;
    out.w = m->rows[0].w * v.x + m->rows[1].w * v.y + m->rows[2].w * v.z + m->rows[3].w * v.w;
    return out;
}

void EgEquip_CollectWallPushImpulses(EgEquipW8Actor *target_actor, EgEquipW8Actor *wall_actor, EgEquipW8Vec4 *probe_pos, f32 actor_height);
s32 EgEquip_TestSphereSegmentMeshA(EgEquipW8Actor *actor, EgEquipW8Vec4 *rel_end, EgEquipW8Vec4 *rel_start, EgEquipW8Vec4 *out_hit, f32 radius);
s32 EgEquip_TestSphereSegmentMeshB(EgEquipW8Actor *actor, EgEquipW8Vec4 *rel_end, EgEquipW8Vec4 *rel_start, EgEquipW8Vec4 *out_hit, f32 radius);
void EgEquip_UpdateCameraProbeDistances(void);
s32 EgEquip_TraceCameraRayAgainstActor(EgEquipW8Actor *actor, const EgEquipW8Vec4 *ray_start, const EgEquipW8Vec4 *ray_end, f32 *best_dist_sq, s32 flag_offset);

#endif /* EG_EQUIP_TEST_SPHERE_SEGMENT_H */
