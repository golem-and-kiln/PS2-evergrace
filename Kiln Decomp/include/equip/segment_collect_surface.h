#ifndef EG_EQUIP_SEGMENT_COLLECT_SURFACE_H
#define EG_EQUIP_SEGMENT_COLLECT_SURFACE_H

#include "common.h"
#include <math.h>
#include <stddef.h>

#define EGEQUIP_W9_PROBE_HIT_CAP 16
#define EGEQUIP_W9_CONTACT_CAP   64

typedef struct EgEquipW9Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgEquipW9Vec4;

typedef struct EgEquipW9Matrix4 {
    EgEquipW9Vec4 rows[4];
} EgEquipW9Matrix4;

typedef struct EgEquipW9MeshPrim {
    u8 flag_a;
    u8 flag_b;
    u8 flag_c;
    u8 normal_idx;
    u8 vert_idx[4];
} EgEquipW9MeshPrim;

typedef struct EgEquipW9MeshHeader {
    u8 tri_count;
    u8 quad_count;
    u8 vertex_count;
    u8 reserved_03;
    u16 vertex_word_offset;
    u16 normal_word_offset;
    EgEquipW9MeshPrim prims[1];
} EgEquipW9MeshHeader;

typedef struct EgEquipW9RigBounds {
    f32 radius_xz;
    f32 reserved_04[2];
    f32 min_y;
    f32 max_y;
} EgEquipW9RigBounds;

typedef struct EgEquipW9AttachPhaseEntry {
    u8 bit_idx_00;
    u8 attach_id_01;
    u8 reserved_02[0x16];
} EgEquipW9AttachPhaseEntry;

typedef struct EgEquipW9ActorDescriptor {
    u8 reserved_00[0x60];
    f32 action_turn_min_time_60;
    u8 anim_mode_table_64[0x0A];
    s8 attach_slot_6e;
    u8 reserved_6f[0x11];
    EgEquipW9AttachPhaseEntry phases_80[4];
    u8 reserved_e0[0x14];
    u16 attach_idx_f4;
    u8 reserved_f6[0x32];
    f32 hover_offset_128;
    u8 reserved_12c[0x0A];
    u8 collision_enabled_136;
    u8 reserved_137[5];
    u8 bob_enabled_13c;
    u8 reserved_13d[3];
} EgEquipW9ActorDescriptor;

typedef struct EgEquipW9Rig {
    u8 reserved_00[0x18];
    EgEquipW9MeshHeader *mesh;
    EgEquipW9RigBounds *bounds;
    u32 reserved_20;
    EgEquipW9ActorDescriptor *descriptor;
} EgEquipW9Rig;

typedef struct EgEquipW9AnimState {
    u8 reserved_00[4];
    u8 state_04;
    u8 reserved_05;
    u16 frame_06;
    u16 end_frame_08;
    u8 reserved_0a[2];
} EgEquipW9AnimState;

typedef struct EgEquipW9Actor {
    EgEquipW9Vec4 pos;
    EgEquipW9Vec4 prev_pos;
    u32 reserved_20;
    f32 angle;
    u8 reserved_28[8];
    EgEquipW9Vec4 scale;
    u8 reserved_40[0xD0];
    EgEquipW9Rig *rig;
    u8 reserved_114[4];
    EgEquipW9AnimState *anim_state;
    u8 reserved_11c[0x20];
    s16 record_index;
    u8 reserved_13e[5];
    u8 hidden_143;
    u8 reserved_144[0x5C];
    u8 push_work_1a0[4];
    f32 ground_y_1a4;
    u8 reserved_1a8[8];
    u8 collision_flag_1b0;
    u8 reserved_1b1[0x53];
    f32 turn_speed_204;
    f32 target_angle_208;
    u8 reserved_20c[0x14];
} EgEquipW9Actor;

typedef struct EgEquipW9EntityB {
    EgEquipW9Vec4 pos;
    EgEquipW9Vec4 prev_pos;
    u32 reserved_20;
    f32 angle;
    u8 reserved_28[8];
    EgEquipW9Vec4 scale;
    u8 reserved_40[0xD0];
    EgEquipW9Rig *rig;
    u8 reserved_114[0x2F];
    u8 hidden_143;
    u8 reserved_144[0xBC];
} EgEquipW9EntityB;

typedef struct EgEquipW9TimeWindow {
    f32 min_time;
    f32 max_time;
} EgEquipW9TimeWindow;

typedef struct EgEquipW9ActionState {
    u32 phase_mask_00;
    u8 reserved_04[4];
    u8 mode_08;
    u8 status_09;
    u8 reserved_0a[0x0A];
    f32 angle_14;
    u8 reserved_18[4];
    f32 timer_1c;
    u8 reserved_20[0x46];
    u8 sub_flag_66;
    u8 submode_67;
    u8 reserved_68[0x18];
    EgEquipW9TimeWindow windows_80[4];
    u8 reserved_a0[0x16];
    u8 attach_slot_b6;
    u8 reserved_b7[5];
    f32 prev_timer_bc;
} EgEquipW9ActionState;

typedef struct EgEquipW9ModelSpec {
    u8 reserved_00[8];
    u8 kind_08;
    u8 subkind_09;
    u8 reserved_0a[0xE6];
} EgEquipW9ModelSpec;

typedef struct EgEquipW9PushImpulses {
    u8 count_00;
    u8 contact_count_01;
    u8 reserved_02[0x2AE];
    f32 contact_y[EGEQUIP_W9_CONTACT_CAP];
    f32 contact_ny[EGEQUIP_W9_CONTACT_CAP];
    u8 reserved_4b0[0x100];
    u8 contact_tag[EGEQUIP_W9_CONTACT_CAP];
    u8 reserved_5f0[0x40];
    EgEquipW9Actor *contact_surface[EGEQUIP_W9_CONTACT_CAP];
} EgEquipW9PushImpulses;

typedef struct EgEquipW9ProbeHits {
    EgEquipW9Vec4 hit_pos[EGEQUIP_W9_PROBE_HIT_CAP];
    EgEquipW9Vec4 hit_normal[EGEQUIP_W9_PROBE_HIT_CAP];
    u32 hit_prim_header[EGEQUIP_W9_PROBE_HIT_CAP];
    void *hit_actor[EGEQUIP_W9_PROBE_HIT_CAP];
    s32 hit_count;
} EgEquipW9ProbeHits;

typedef struct EgEquipW9StageWorkA {
    u8 reserved_00[0x38];
    f32 follow_offset_z;
    u8 reserved_3c[0x0C];
    f32 follow_target_z;
    u8 reserved_4c[0x0C];
    f32 cam_dist_cur;
    f32 cam_dist_target;
} EgEquipW9StageWorkA;

typedef struct EgEquipW9EnvMatrices {
    u8 reserved_00[0xD0];
    EgEquipW9Vec4 cam_rot;
} EgEquipW9EnvMatrices;

typedef struct EgEquipW9SpawnPos {
    EgEquipW9Vec4 pos;
    EgEquipW9Vec4 prev_pos;
} EgEquipW9SpawnPos;

extern EgEquipW9Matrix4 g_egfield_identity_matrix;
extern EgEquipW9EnvMatrices g_egfield_env_matrices;
extern EgEquipW9StageWorkA g_egfield_stage_work_a;
extern EgEquipW9PushImpulses g_egfield_push_impulses;
extern EgEquipW9ModelSpec g_egcore_model_specs[];
extern EgEquipW9SpawnPos g_egfield_spawn_pos;
extern EgEquipW9Vec4 *g_egfield_active_vertex_ptr;
extern EgEquipW9Actor *g_egboot_entity_a_list;
extern s32 g_egboot_entity_a_count;
extern EgEquipW9EntityB *g_egboot_entity_b_list;
extern s32 g_egboot_entity_b_count;
extern s32 g_egworld_slot_value_12;
extern u32 g_egequip_default_state_id;
extern s32 g_egequip_w8_push_tri_next[3];
extern s32 g_egequip_w8_push_quad_next[4];
extern f32 g_egequip_w8_cam_probe_dists[4];
extern f32 g_egequip_w8_cam_probe_dist_center;
extern s32 g_egequip_w8_cam_probe_hit_types[4];
extern f32 g_egequip_w8_cam_probe_dist_a[4];

extern f32 g_egequip_w9_cam_angle_offsets[4];
extern EgEquipW9ProbeHits g_egequip_w9_probe_hits;
extern void *g_egequip_w9_probe_last_hit_actor;

extern f32 g_egequip_w9_probe_back_yaw_offset;
extern f32 g_egequip_w9_cam_zoom_scale_a;
extern f32 g_egequip_w9_cam_zoom_scale_b;
extern f32 g_egequip_w9_cam_pitch_reset_ratio;
extern f32 g_egequip_w9_cam_pitch_reset_min;
extern f32 g_egequip_w9_cam_dist_step_in_ratio;
extern f32 g_egequip_w9_cam_dist_step_out_ratio;
extern f32 g_egequip_w9_cam_pitch_a_scale_1;
extern f32 g_egequip_w9_cam_pitch_a_scale_2;
extern f32 g_egequip_w9_cam_pitch_a_ratio;
extern f32 g_egequip_w9_cam_pitch_a_min;
extern f32 g_egequip_w9_cam_pitch_a_decay_ratio;
extern f32 g_egequip_w9_cam_pitch_a_decay_min;
extern f32 g_egequip_w9_cam_pitch_b_scale_1;
extern f32 g_egequip_w9_cam_pitch_b_scale_2;
extern f32 g_egequip_w9_cam_pitch_b_ratio;
extern f32 g_egequip_w9_cam_pitch_b_min;
extern f32 g_egequip_w9_cam_pitch_b_decay_ratio;
extern f32 g_egequip_w9_cam_pitch_b_decay_min;
extern f32 g_egequip_w9_cam_yaw_reset_ratio;
extern f32 g_egequip_w9_cam_yaw_reset_min;
extern f32 g_egequip_w9_cam_yaw_speed_gain;
extern f32 g_egequip_w9_cam_yaw_a_scale;
extern f32 g_egequip_w9_cam_yaw_a_max;
extern f32 g_egequip_w9_cam_yaw_a_ratio;
extern f32 g_egequip_w9_cam_yaw_a_min;
extern f32 g_egequip_w9_cam_yaw_a_decay_ratio;
extern f32 g_egequip_w9_cam_yaw_a_decay_min;
extern f32 g_egequip_w9_cam_yaw_b_max;
extern f32 g_egequip_w9_cam_yaw_b_scale;
extern f32 g_egequip_w9_cam_yaw_b_ratio;
extern f32 g_egequip_w9_cam_yaw_b_min;
extern f32 g_egequip_w9_cam_yaw_b_decay_ratio;
extern f32 g_egequip_w9_cam_yaw_b_decay_min;
extern f32 g_egequip_w9_action_turn_threshold;

extern void EgCore_TriggerEntityAttachment(EgEquipW9Actor *actor, s32 attach_id);
extern void EgField_ScaleMeshToScratchpad(EgEquipW9Rig *mesh_host, const EgEquipW9Vec4 *scale);
extern void EgField_UpdateAndResolveCollisions(EgEquipW9Actor *actor, void *push_work, f32 target_angle, f32 turn_speed);
extern void EgEquip_ProbeEntityMesh(void *entity, const EgEquipW9Vec4 *origin_pos, const EgEquipW9Vec4 *ray_delta, const EgEquipW9Vec4 *rel_pos);
extern void EgEquip_UpdateCameraProbeDistances(void);
extern s32 EgEquip_UpdateTimedMotion(EgEquipW9Actor *actor, EgEquipW9ActionState *action, s32 update_angle);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern s32 EgWorld_LerpStepFloatTowards(f32 *value, f32 target, f32 ratio, f32 min_step);
extern f32 EgUtil_WrapAngle(f32 angle);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);
extern void sceVu0RotMatrixY(EgEquipW9Matrix4 *dst, const EgEquipW9Matrix4 *src, f32 angle);
extern f32 CRT__cosf(f32 angle);
extern f32 sinf(f32 angle);
extern f32 sqrtf(f32 x);

static inline const EgEquipW9Vec4 *eg_equip_w9_mesh_normals(const EgEquipW9MeshHeader *mesh) {
    return (const EgEquipW9Vec4 *)(const void *)((const u8 *)(const void *)mesh + ((u32)mesh->normal_word_offset << 2));
}

static inline u16 eg_equip_w9_prim_header_u16(const EgEquipW9MeshPrim *prim) {
    return (u16)((u16)prim->flag_a | ((u16)prim->flag_b << 8));
}

static inline void *eg_equip_w9_actor_push_work(EgEquipW9Actor *actor) {
    return (void *)actor->push_work_1a0;
}

static inline EgEquipW9Vec4 eg_equip_w9_vec_sub_xyz(EgEquipW9Vec4 a, EgEquipW9Vec4 b) {
    EgEquipW9Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline EgEquipW9Vec4 eg_equip_w9_vec_abs_xyz(EgEquipW9Vec4 v) {
    EgEquipW9Vec4 out;
    out.x = (v.x < 0.0f) ? -v.x : v.x;
    out.y = (v.y < 0.0f) ? -v.y : v.y;
    out.z = (v.z < 0.0f) ? -v.z : v.z;
    out.w = v.w;
    return out;
}

static inline EgEquipW9Vec4 eg_equip_w9_vec_mul_xyz(EgEquipW9Vec4 a, EgEquipW9Vec4 b) {
    EgEquipW9Vec4 out;
    out.x = a.x * b.x;
    out.y = a.y * b.y;
    out.z = a.z * b.z;
    out.w = a.w;
    return out;
}

static inline EgEquipW9Vec4 eg_equip_w9_mat_mul_vec3(const EgEquipW9Matrix4 *m, EgEquipW9Vec4 v) {
    EgEquipW9Vec4 out;
    out.x = m->rows[0].x * v.x + m->rows[1].x * v.y + m->rows[2].x * v.z;
    out.y = m->rows[0].y * v.x + m->rows[1].y * v.y + m->rows[2].y * v.z;
    out.z = m->rows[0].z * v.x + m->rows[1].z * v.y + m->rows[2].z * v.z;
    out.w = v.w;
    return out;
}

void EgEquip_CollectSurfaceContacts(EgEquipW9Actor *actor, EgEquipW9Actor *surface, EgEquipW9Vec4 *rel_pos);
s32 EgEquip_ProbeSegmentAgainstWorld(const EgEquipW9Vec4 *origin_pos, const EgEquipW9Vec4 *probe_angles, EgEquipW9Vec4 *out_hit_pos, f32 max_dist);
s32 EgEquip_TestCylinderSegment(const EgEquipW9Vec4 *pos_a, const EgEquipW9Vec4 *pos_b, const EgEquipW9Vec4 *pos_c, EgEquipW9Vec4 *out_push, f32 radius_a, f32 radius_b, f32 height_offset);
void EgEquip_UpdateCameraAvoidance(void);
void EgEquip_UpdateActionPhaseAndTrigger(EgEquipW9Actor *actor, EgEquipW9ActionState *action);
void EgEquip_UpdateActorVerticalAndCollision(EgEquipW9Actor *actor);

#endif /* EG_EQUIP_SEGMENT_COLLECT_SURFACE_H */
