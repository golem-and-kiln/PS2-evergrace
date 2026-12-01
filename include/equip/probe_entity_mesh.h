#ifndef EG_EQUIP_PROBE_ENTITY_MESH_H
#define EG_EQUIP_PROBE_ENTITY_MESH_H

#include "common.h"
#include <math.h>
#include <stddef.h>

#define EGEQUIP_W11_PROBE_HIT_CAP 16

typedef struct EgEquipW11Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgEquipW11Vec4;

typedef struct EgEquipW11Matrix4 {
    EgEquipW11Vec4 rows[4];
} EgEquipW11Matrix4;

typedef struct EgEquipW11MeshPrim {
    u8 flag_a;
    u8 flag_b;
    u8 flag_c;
    u8 normal_idx;
    u8 vert_idx[4];
} EgEquipW11MeshPrim;

typedef struct EgEquipW11MeshHeader {
    u8 tri_count;
    u8 quad_count;
    u8 vertex_count;
    u8 reserved_03;
    u16 vertex_word_offset;
    u16 normal_word_offset;
    EgEquipW11MeshPrim prims[1];
} EgEquipW11MeshHeader;

typedef struct EgEquipW11AttachPhaseEntry {
    u8 bit_idx_00;
    u8 attach_id_01;
    u8 reserved_02[0x16];
} EgEquipW11AttachPhaseEntry;

typedef struct EgEquipW11ActorDescriptor {
    u8 reserved_00[0x6E];
    s8 attach_slot_6e;
    u8 reserved_6f[0x11];
    EgEquipW11AttachPhaseEntry phases_80[4];
    u8 reserved_e0[0x14];
    u16 attach_idx_f4;
    u8 reserved_f6[2];
} EgEquipW11ActorDescriptor;

typedef struct EgEquipW11Rig {
    u8 reserved_00[0x18];
    EgEquipW11MeshHeader *mesh;
    u32 reserved_1c;
    u32 reserved_20;
    EgEquipW11ActorDescriptor *descriptor;
} EgEquipW11Rig;

typedef struct EgEquipW11Actor {
    EgEquipW11Vec4 pos;
    EgEquipW11Vec4 prev_pos;
    EgEquipW11Vec4 rot;
    EgEquipW11Vec4 scale;
    u8 reserved_40[0xD0];
    EgEquipW11Rig *rig;
    u8 reserved_114[0x10C];
} EgEquipW11Actor;

typedef struct EgEquipW11TimeWindow {
    f32 min_time;
    f32 max_time;
} EgEquipW11TimeWindow;

typedef struct EgEquipW11TargetGeometry {
    u8 slot_00;
    u8 kind_01;
    u8 evade_valid_02;
    u8 evade_flag_03;
    f32 pitch_04;
    f32 yaw_08;
    f32 dist_xz_0c;
    f32 dist_3d_10;
    f32 evade_x_14;
    f32 evade_z_18;
} EgEquipW11TargetGeometry;

typedef struct EgEquipW11ActionState {
    u32 phase_mask_00;
    u8 reserved_04[4];
    u8 mode_08;
    u8 status_09;
    u8 reserved_0a[2];
    EgEquipW11TargetGeometry target_geom_0c;
    u8 reserved_28[0x58];
    EgEquipW11TimeWindow windows_80[4];
    u8 reserved_a0[0x14];
    u8 field_b4;
    u8 override_mode_b5;
    u8 attach_slot_b6;
    s8 move_dir_b7;
    f32 move_speed_b8;
    f32 move_dist_bc;
    f32 move_angle_c0;
    u8 reserved_c4[0x2C];
} EgEquipW11ActionState;

typedef struct EgEquipW11ProbeHits {
    EgEquipW11Vec4 hit_pos[EGEQUIP_W11_PROBE_HIT_CAP];
    EgEquipW11Vec4 hit_normal[EGEQUIP_W11_PROBE_HIT_CAP];
    u32 hit_prim_header[EGEQUIP_W11_PROBE_HIT_CAP];
    void *hit_actor[EGEQUIP_W11_PROBE_HIT_CAP];
    s32 hit_count;
} EgEquipW11ProbeHits;

STATIC_ASSERT(sizeof(EgEquipW11Vec4) == 16, "EgEquipW11Vec4 size");
STATIC_ASSERT(sizeof(EgEquipW11Matrix4) == 64, "EgEquipW11Matrix4 size");
STATIC_ASSERT(sizeof(EgEquipW11MeshPrim) == 8, "EgEquipW11MeshPrim size");
STATIC_ASSERT(sizeof(EgEquipW11AttachPhaseEntry) == 0x18, "EgEquipW11AttachPhaseEntry size");
STATIC_ASSERT(sizeof(EgEquipW11ActorDescriptor) == 0xF8, "EgEquipW11ActorDescriptor size");
STATIC_ASSERT(sizeof(EgEquipW11ActionState) == 0xF0, "EgEquipW11ActionState size");

extern EgEquipW11Matrix4 g_egfield_identity_matrix;
extern EgEquipW11Vec4 *g_egfield_active_vertex_ptr;
extern EgEquipW11Actor g_egfield_spawn_pos;
extern s32 g_egequip_w8_hit_quad_next[4];
extern EgEquipW11ProbeHits g_egequip_w9_probe_hits;

extern f32 g_egequip_w11_probe_fov_limit_tri;
extern f32 g_egequip_w11_probe_fov_limit_quad;
extern f32 g_egequip_w11_evade_probe_yaw_offset;
extern f32 g_egequip_w11_flank_lateral_offset;
extern f32 g_egequip_w11_flank_probe_dist_bias;
extern f32 g_egequip_w11_engage_angle_limit;
extern f32 g_egequip_w11_retreat_yaw_offset;

extern f32 EgUtil_WrapAngle(f32 angle);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);
extern void sceVu0RotMatrixY(EgEquipW11Matrix4 *dst, const EgEquipW11Matrix4 *src, f32 angle);
extern void EgField_ScaleMeshToScratchpad(EgEquipW11Rig *mesh_host, const EgEquipW11Vec4 *scale);
extern s32 EgEquip_ProbeSegmentAgainstWorld(
    const EgEquipW11Vec4 *origin_pos,
    const EgEquipW11Vec4 *probe_angles,
    EgEquipW11Vec4 *out_hit_pos,
    f32 max_dist
);
extern void EgCore_TriggerEntityAttachment(EgEquipW11Actor *actor, s32 attach_id);
extern f32 CRT__cosf(f32 angle);
extern f32 sinf(f32 angle);
extern f32 atan2f(f32 y, f32 x);
extern f32 sqrtf(f32 x);
extern s32 rand(void);

static inline const EgEquipW11Vec4 *eg_equip_w11_mesh_normals(const EgEquipW11MeshHeader *mesh) {
    return (const EgEquipW11Vec4 *)(const void *)((const u8 *)(const void *)mesh + ((u32)mesh->normal_word_offset << 2));
}

static inline u32 eg_equip_w11_prim_header_u32(const EgEquipW11MeshPrim *prim) {
    return (u32)prim->flag_a
         | ((u32)prim->flag_b << 8)
         | ((u32)prim->flag_c << 16)
         | ((u32)prim->normal_idx << 24);
}

static inline f32 eg_equip_w11_abs_f32(f32 x) {
    return (0.0f < x) ? x : -x;
}

static inline EgEquipW11Vec4 eg_equip_w11_vec_add_xyz(EgEquipW11Vec4 a, EgEquipW11Vec4 b) {
    EgEquipW11Vec4 out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

static inline EgEquipW11Vec4 eg_equip_w11_mat_mul_vec3(const EgEquipW11Matrix4 *m, EgEquipW11Vec4 v) {
    EgEquipW11Vec4 out;
    out.x = m->rows[0].x * v.x + m->rows[1].x * v.y + m->rows[2].x * v.z;
    out.y = m->rows[0].y * v.x + m->rows[1].y * v.y + m->rows[2].y * v.z;
    out.z = m->rows[0].z * v.x + m->rows[1].z * v.y + m->rows[2].z * v.z;
    out.w = v.w;
    return out;
}

static inline EgEquipW11Vec4 eg_equip_w11_mat_mul_vec4(const EgEquipW11Matrix4 *m, EgEquipW11Vec4 v) {
    EgEquipW11Vec4 out;
    out.x = m->rows[0].x * v.x + m->rows[1].x * v.y + m->rows[2].x * v.z + m->rows[3].x * v.w;
    out.y = m->rows[0].y * v.x + m->rows[1].y * v.y + m->rows[2].y * v.z + m->rows[3].y * v.w;
    out.z = m->rows[0].z * v.x + m->rows[1].z * v.y + m->rows[2].z * v.z + m->rows[3].z * v.w;
    out.w = m->rows[0].w * v.x + m->rows[1].w * v.y + m->rows[2].w * v.z + m->rows[3].w * v.w;
    return out;
}

s32 EgEquip_ProbeEntityMesh(
    EgEquipW11Actor *entity,
    const EgEquipW11Vec4 *origin_pos,
    EgEquipW11Vec4 *ray_delta,
    EgEquipW11Vec4 *rel_pos
);
s32 EgEquip_SetupActionMoveProbe(EgEquipW11Actor *actor, EgEquipW11ActionState *action, s32 mode);

#endif /* EG_EQUIP_PROBE_ENTITY_MESH_H */
