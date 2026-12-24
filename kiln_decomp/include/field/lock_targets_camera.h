#ifndef EG_FIELD_LOCK_TARGETS_CAMERA_H
#define EG_FIELD_LOCK_TARGETS_CAMERA_H

#include "common.h"

#define EGFIELD_W9_STATIC_NODE_COUNT 32
#define EGFIELD_W9_GRID_SIZE         32
#define EGFIELD_W9_PUSH_CAP          32
#define EGFIELD_W9_CLIP_DIST_ROWS    2
#define EGFIELD_W9_CLIP_DIST_COLS    3

typedef struct LockTargetsCameraEgCoreQuadword {
    u64 low;
    u64 high;
} LockTargetsCameraEgCoreQuadword;

typedef struct EgFieldW9Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgFieldW9Vec4;

typedef struct EgFieldW9Matrix4 {
    EgFieldW9Vec4 rows[4];
} EgFieldW9Matrix4;

typedef struct EgFieldW9MeshPrim {
    u8 flag_a;
    u8 flag_b;
    u8 flag_c;
    u8 normal_idx;
    u8 vert_idx[4];
} EgFieldW9MeshPrim;

typedef struct EgFieldW9MeshHeader {
    u8 tri_count;
    u8 quad_count;
    u8 vertex_count;
    u8 reserved_03;
    u16 vertex_word_offset;
    u16 normal_word_offset;
    EgFieldW9MeshPrim prims[1];
} EgFieldW9MeshHeader;

typedef struct EgFieldW9EntityInfo {
    u8 reserved_00[4];
    u8 damage_flag_04;
    u8 reserved_05[0x45];
    u16 target_range_4a;
    u8 reserved_4c[2];
    u16 target_fov_4e;
    u8 reserved_50[0xE4];
    u8 range_mode_134;
} EgFieldW9EntityInfo;

typedef struct EgFieldW9Bounds {
    f32 radius_x;
    u8 reserved_04[8];
    f32 top_y;
    f32 bottom_y;
    f32 hit_y_offset;
    u8 wall_enabled;
    u8 reserved_19[3];
} EgFieldW9Bounds;

typedef struct EgFieldW9Rig {
    u8 reserved_00[0x18];
    EgFieldW9MeshHeader *mesh;
    EgFieldW9Bounds *bounds;
    u32 reserved_20;
    EgFieldW9EntityInfo *info;
} EgFieldW9Rig;

typedef struct EgFieldW9MoveEntity {
    EgFieldW9Vec4 pos;
    EgFieldW9Vec4 prev_pos;
    EgFieldW9Vec4 rot;
    EgFieldW9Vec4 scale;
    u8 reserved_40[0xD0];
    EgFieldW9Rig *rig;
    u8 reserved_114[0x28];
    s16 model_spec_id;
    u8 reserved_13e[2];
    union {
        u64 flags_140;
        struct {
            u8 pad_140;
            u8 mode_141;
            u8 skip_142;
            u8 skip_143;
            u32 high_144;
        } fields;
    } state_140;
    u8 reserved_148[0x58];
    u8 reserved_1a0;
    u8 skip_wall_1a1;
    u8 skip_floor_1a2;
    u8 reserved_1a3;
    f32 ground_y;
    u8 reserved_1a8[9];
    u8 skip_collision_1b1;
    u8 skip_ground_1b2;
    u8 talk_mode_1b3;
    u8 reserved_1b4[9];
    u8 skip_push_1bd;
    u8 reserved_1be[0x2E];
    u8 voice_id_1ec;
    u8 reserved_1ed[0x17];
    f32 half_height_204;
    f32 radius_208;
    f32 y_offset_20c;
    u8 reserved_210[4];
    u8 skip_actor_push_214;
    u8 reserved_215[5];
    u8 skip_target_21a;
    u8 voice_id_21b;
    u8 voice_id_21c;
    u8 reserved_21d[0x83];
    s16 state_2a0;
    u8 reserved_2a2[6];
    f32 base_y_2a8;
    f32 body_radius_2ac;
    u32 reserved_2b0;
    f32 y_offset_2b4;
    u8 reserved_2b8[8];
} EgFieldW9MoveEntity;

typedef struct EgFieldW9StaticNode {
    EgFieldW9Vec4 pos;
    EgFieldW9Vec4 prev_pos;
    EgFieldW9Vec4 rot;
    EgFieldW9Vec4 scale;
    u8 reserved_40[0xD0];
    EgFieldW9Rig *rig;
    u8 reserved_114[0x28];
    s16 model_spec_id;
    u8 reserved_13e[2];
    union {
        u64 flags_140;
        struct {
            u8 pad_140;
            u8 mode_141;
            u8 skip_142;
            u8 skip_143;
            u32 high_144;
        } fields;
    } state_140;
    u8 reserved_148[0x58];
    u8 reserved_1a0;
    u8 skip_wall_1a1;
    u8 skip_floor_1a2;
    u8 reserved_1a3;
    f32 ground_y;
    u8 reserved_1a8[9];
    u8 skip_collision_1b1;
    u8 skip_ground_1b2;
    u8 talk_mode_1b3;
    u8 reserved_1b4[9];
    u8 skip_push_1bd;
    u8 reserved_1be[0x2E];
    u8 voice_id_1ec;
    u8 reserved_1ed[0x17];
    f32 half_height_204;
    f32 radius_208;
    f32 y_offset_20c;
    u8 reserved_210[4];
    u8 skip_actor_push_214;
    u8 reserved_215[5];
    u8 skip_target_21a;
    u8 voice_id_21b;
    u8 voice_id_21c;
    u8 reserved_21d[3];
} EgFieldW9StaticNode;

typedef struct EgFieldW9BodyNode {
    u8 raw[0x200];
} EgFieldW9BodyNode;

typedef struct EgFieldW9ModelSpec {
    u8 reserved_00[8];
    u8 kind_08;
    u8 reserved_09[0x5B];
    s16 hp_64;
    u8 reserved_66[0x8A];
} EgFieldW9ModelSpec;

typedef struct EgFieldW9GridBucket {
    u8 *indices;
    s32 count;
} EgFieldW9GridBucket;

typedef struct EgFieldW9PlayerStatus {
    u8 reserved_00[0x40];
    u8 action_mode_40;
    u8 reserved_41[3];
    f32 scatter_angle_44;
    u8 reserved_48[0x98];
    u8 lock_flag_e0;
    u8 lock_flag_e1;
    u8 cam_target_flag_e2;
    u8 reserved_e3;
    f32 target_dist_e4;
    f32 target_pitch_e8;
    f32 target_yaw_ec;
    f32 cam_pitch_f0;
    f32 cam_yaw_diff_f4;
    void *target_f8;
    void *target_fc;
    EgFieldW9MoveEntity *cam_target_100;
    u8 reserved_104[0x6F];
    u8 cam_lock_flag_173;
    u8 reserved_174[0x0C];
} EgFieldW9PlayerStatus;

typedef struct EgFieldW9EnvMatrices {
    EgFieldW9Matrix4 mats[3];
    EgFieldW9Vec4 cam_pos;
    EgFieldW9Vec4 cam_rot;
    EgFieldW9Vec4 prev_cam_pos;
    EgFieldW9Vec4 prev_cam_rot;
} EgFieldW9EnvMatrices;

typedef struct EgFieldW9StageWorkA {
    EgFieldW9Vec4 pos;
    EgFieldW9Vec4 target_pos;
    EgFieldW9Vec4 rot;
    EgFieldW9Vec4 follow_offset;
    EgFieldW9Vec4 follow_target;
    f32 rot_vel_x;
    f32 rot_vel_y;
    f32 cam_dist_cur;
    f32 cam_dist_target;
    f32 cam_zoom_offset;
    u8 active_flag;
    u8 transition_flag;
    u8 aim_flag;
    u8 prev_action_mode;
    f32 height_offset;
    u32 reserved_6c;
    EgFieldW9Vec4 talk_rot;
    EgFieldW9Vec4 talk_origin;
    EgFieldW9Vec4 sky_pts[2];
} EgFieldW9StageWorkA;

typedef struct EgFieldW9StageWorkB {
    u8 state_a;
    u8 state_b;
    u8 reserved_02[2];
} EgFieldW9StageWorkB;

typedef struct EgFieldW9PushImpulses {
    u8 count;
    u8 contact_count;
    u8 reserved_02[0x0E];
    f32 magnitudes[EGFIELD_W9_PUSH_CAP];
    f32 angles[EGFIELD_W9_PUSH_CAP];
    u8 reserved_110[0x630];
    EgFieldW9Vec4 look_target;
} EgFieldW9PushImpulses;

typedef struct EgFieldW9PushResult {
    u8 reserved_00[0x11];
    u8 disabled_11;
    u8 reserved_12[0x0E];
} EgFieldW9PushResult;

typedef struct EgFieldW9RenderSettings {
    u32 reserved_00;
    u32 mode_flags;
    f32 draw_dist;
    f32 fog_scale;
} EgFieldW9RenderSettings;

typedef struct EgFieldW9CameraRig {
    u8 reserved_00[0x24];
    EgFieldW9EntityInfo *info;
} EgFieldW9CameraRig;

typedef struct EgFieldW9PartyStatus {
    u32 parity;
} EgFieldW9PartyStatus;

typedef struct EgFieldW9MeshHost {
    u8 reserved_00[0x18];
    void *scaled_mesh;
} EgFieldW9MeshHost;

typedef struct LockTargetsCameraEgEquipWave4Actor {
    u8 raw[0x2C0];
} LockTargetsCameraEgEquipWave4Actor;

typedef struct LockTargetsCameraEgEquipWave4Vec3 {
    f32 x;
    f32 y;
    f32 z;
} LockTargetsCameraEgEquipWave4Vec3;

typedef struct EgUtilVec3 {
    f32 x;
    f32 y;
    f32 z;
} EgUtilVec3;

typedef struct EgWorldVec3 {
    f32 x;
    f32 y;
    f32 z;
} EgWorldVec3;

extern LockTargetsCameraEgCoreQuadword g_egcore_default_quad;
extern EgFieldW9Matrix4 g_egfield_identity_matrix;
extern EgFieldW9Vec4 g_egmenu_fx_zero_vec;
extern EgFieldW9Vec4 g_egfield_w8_cam_pos;
extern EgFieldW9EnvMatrices g_egfield_env_matrices;
extern EgFieldW9StageWorkA g_egfield_stage_work_a;
extern EgFieldW9StageWorkB g_egfield_stage_work_b;
extern EgFieldW9PlayerStatus g_egfield_player_status;
extern EgFieldW9PushImpulses g_egfield_push_impulses;
extern EgFieldW9ModelSpec g_egcore_model_specs[];
extern EgFieldW9StaticNode g_egboot_static_nodes_220[EGFIELD_W9_STATIC_NODE_COUNT];
extern EgFieldW9StaticNode *g_egboot_entity_a_list;
extern EgFieldW9BodyNode *g_egboot_entity_b_list;
extern s32 g_egboot_entity_b_count;
extern EgFieldW9MoveEntity g_egfield_spawn_pos;
extern f32 g_egcore_hud_default_scale;
extern EgFieldW9MoveEntity g_egboot_root_scene_node;
extern EgFieldW9CameraRig *g_egfield_camera_ptr;
extern EgFieldW9PartyStatus g_egcore_party_status;
extern EgFieldW9GridBucket g_egfield_grid_buckets[EGFIELD_W9_GRID_SIZE][EGFIELD_W9_GRID_SIZE];
extern u8 g_egfield_spawn_slots_a[40];
extern f32 g_egfield_fog_scale_table[4];
extern EgFieldW9Vec4 g_egfield_w9_sky_offsets[2];
extern EgFieldW9Vec4 *g_egfield_active_vertex_ptr;
extern s32 g_egfield_draw_dist_index;
extern u32 g_egcore_overlay_locked;
extern s32 g_egworld_slot_value_04;
extern s32 g_egworld_slot_value_05;
extern s32 g_egworld_slot_value_06;
extern s32 g_egworld_slot_value_07;
extern s32 g_egworld_slot_value_12;
extern s32 g_egworld_slot_value_13;
extern f32 g_egfield_clip_distances[EGFIELD_W9_CLIP_DIST_ROWS * EGFIELD_W9_CLIP_DIST_COLS];
extern EgFieldW9RenderSettings g_egfield_render_settings;
extern f32 g_egfield_w9_wall_probe_radius_x;
extern f32 g_egfield_w9_wall_probe_radius_z;
extern f32 g_egfield_w9_wall_probe_radius_sq;
extern f32 g_egfield_push_radius_x;
extern f32 g_egfield_push_radius_z;
extern f32 g_egfield_push_radius_sq;
extern s32 g_egfield_w8_tri_next_idx[3];
extern s32 g_egfield_w8_quad_next_idx[4];
extern u8 g_egfield_pad_mode;
extern f32 g_egfield_w9_pad_axis_10;
extern f32 g_egfield_w9_pad_axis_14;
extern f32 g_egfield_w9_pad_axis_18;

extern f32 g_egfield_w9_target_sentinel_init;
extern f32 g_egfield_w9_target_best_dist_init;
extern f32 g_egfield_w9_target_detect_extra_a;
extern f32 g_egfield_w9_target_fov_scale;
extern f32 g_egfield_w9_target_fov_limit_b;
extern f32 g_egfield_w9_target_detect_extra_b;
extern f32 g_egfield_w9_target_root_fov_limit;
extern f32 g_egfield_w9_target_sentinel_e4;
extern f32 g_egfield_w9_target_sentinel_e8;

extern f32 g_egfield_w9_cam_talk_yaw_bias;
extern f32 g_egfield_w9_cam_talk_yaw_offset;
extern f32 g_egfield_w9_cam_chase_ratio;
extern f32 g_egfield_w9_cam_pitch_reset_ratio;
extern f32 g_egfield_w9_cam_pitch_reset_min;
extern f32 g_egfield_w9_cam_idle_pitch_target;
extern f32 g_egfield_w9_cam_yaw_diff_base;
extern f32 g_egfield_w9_cam_yaw_diff_limit;
extern f32 g_egfield_w9_cam_rot_smooth_ratio;
extern f32 g_egfield_w9_cam_rot_smooth_min;
extern f32 g_egfield_w9_cam_rot_smooth_max;
extern f32 g_egfield_w9_cam_pad_thresh_up;
extern f32 g_egfield_w9_cam_pad_target_up;
extern f32 g_egfield_w9_cam_pad_step_up;
extern f32 g_egfield_w9_cam_pad_thresh_down;
extern f32 g_egfield_w9_cam_pad_target_down;
extern f32 g_egfield_w9_cam_pad_step_down;
extern f32 g_egfield_w9_cam_pad_vel_decay_x;
extern f32 g_egfield_w9_cam_pad_thresh_left;
extern f32 g_egfield_w9_cam_pad_target_left;
extern f32 g_egfield_w9_cam_pad_thresh_right;
extern f32 g_egfield_w9_cam_pad_target_right;
extern f32 g_egfield_w9_cam_pad_step_y;
extern f32 g_egfield_w9_cam_pad_vel_decay_y;
extern f32 g_egfield_w9_cam_pad_rot_ratio;
extern f32 g_egfield_w9_cam_pad_rot_min;
extern f32 g_egfield_w9_cam_free_pitch_scale;
extern f32 g_egfield_w9_cam_free_pitch_offset;
extern f32 g_egfield_w9_cam_free_rot_ratio;
extern f32 g_egfield_w9_cam_free_rot_min;
extern f32 g_egfield_w9_cam_zoom_ratio;
extern f32 g_egfield_w9_cam_zoom_min;
extern f32 g_egfield_w9_cam_yaw_bias_base;
extern f32 g_egfield_w9_cam_follow_dist_ratio;
extern f32 g_egfield_w9_cam_look_scale_pos;
extern f32 g_egfield_w9_cam_look_scale_neg;
extern f32 g_egfield_w9_cam_follow_rot_min;
extern f32 g_egfield_w9_cam_follow_vec_ratio;
extern f32 g_egfield_w9_cam_lock_rot_ratio;
extern f32 g_egfield_w9_cam_lock_x_min;
extern f32 g_egfield_w9_cam_lock_x_max;
extern f32 g_egfield_w9_cam_lock_y_min;
extern f32 g_egfield_w9_cam_dist_step_near;
extern f32 g_egfield_w9_cam_dist_ratio;
extern f32 g_egfield_w9_cam_dist_min;

extern f32 g_egfield_w9_col_wall_radius_extra_a;
extern f32 g_egfield_w9_col_push_scale_a;
extern f32 g_egfield_w9_col_push_scale_b;
extern f32 g_egfield_w9_col_floor_radius_extra;
extern f32 g_egfield_w9_wall_y_min_offset;
extern f32 g_egfield_w9_wall_y_max_offset;
extern f32 g_egfield_w9_wall_tri_ymin_init;
extern f32 g_egfield_w9_wall_tri_ymax_init;
extern f32 g_egfield_w9_wall_quad_ymin_init;
extern f32 g_egfield_w9_wall_quad_ymax_init;
extern f32 g_egfield_w9_probe_step_scale;
extern f32 g_egfield_w9_probe_push_scale_a;
extern f32 g_egfield_w9_probe_push_scale_b;

extern f32 sqrtf(f32 x);
extern f32 atan2f(f32 y, f32 x);
extern f32 sinf(f32 x);
extern f32 CRT__cosf(f32 x);
extern void FlushCache(s32 mode);
extern void sceVu0RotMatrixY(EgFieldW9Matrix4 *dst, const EgFieldW9Matrix4 *src, f32 angle);
extern void atof(s32 sound_id);
extern s32 ActiveVoice_IsPresent(s32 target_id);
extern u32 Timer_GetTicks(void);
extern f32 EgUtil_WrapAngle(f32 angle);
extern f32 EgUtil_AngleSignedDiff(f32 a, f32 b);
extern f32 EgUtil_AngleAbsDiff(f32 a, f32 b);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern s32 EgWorld_LerpStepFloatTowards(f32 *value, f32 target, f32 ratio, f32 min_step);
extern s32 EgWorld_LerpStepFloatClamped(f32 *value, f32 target, f32 ratio, f32 min_step, f32 max_step);
extern s32 EgWorld_LerpStepWrappedAngle(f32 *angle_out, f32 target_angle, f32 ratio, f32 min_step);
extern s32 EgWorld_LerpStepWrappedAngleClamped(f32 *angle_out, f32 target_angle, f32 ratio, f32 min_step, f32 max_step);
extern s32 EgWorld_LerpStepVec3Towards(const EgWorldVec3 *target, EgWorldVec3 *current, f32 ratio, f32 min_step);
extern s32 EgUtil_StepAngleVec3Linear(EgUtilVec3 *target, EgUtilVec3 *current, f32 ratio, f32 min_step);
extern s32 EgUtil_StepAngleVec3Smooth(EgUtilVec3 *target, EgUtilVec3 *current, f32 ratio, f32 min_step, f32 max_step);
extern s32 EgWorld_ClampedLerpStepVec3Towards(void *target, void *current, f32 ratio, f32 min_step, f32 max_step);
extern void EgField_ScaleMeshToScratchpad(EgFieldW9MeshHost *mesh_host, const EgFieldW9Vec4 *scale);
extern void EgEquip_ApplyDamageAndEffects(LockTargetsCameraEgEquipWave4Actor *actor, s32 damage, const LockTargetsCameraEgEquipWave4Vec3 *hit_pos);
extern void EgField_UpdateCameraRig(void);
extern void EgField_UpdateSkyMatrices(void);
extern void EgField_ApplyPushImpulses(EgFieldW9MoveEntity *entity, s32 skip_facing_update);
extern void EgField_ApplyPushImpulsesWithState(EgFieldW9MoveEntity *entity, EgFieldW9PushResult *result, s32 skip_facing_update);
extern void EgField_ResolveFloorAndPlatformTargets(EgFieldW9MoveEntity *actor);
extern void EgField_CollectSurfaceContacts(EgFieldW9MoveEntity *actor, EgFieldW9MoveEntity *surface, EgFieldW9Vec4 *rel_pos);
extern void EgEquip_UpdateCameraAvoidance(void);
struct EgEquipW8Actor;
struct EgEquipW8Vec4;
extern void EgEquip_CollectWallPushImpulses(struct EgEquipW8Actor *target_actor, struct EgEquipW8Actor *wall_actor, struct EgEquipW8Vec4 *probe_pos, f32 actor_height);

static inline void eg_field_w9_collect_wall_push_impulses(EgFieldW9MoveEntity *actor, EgFieldW9MoveEntity *surface, EgFieldW9Vec4 *rel_pos, f32 height) {
    EgEquip_CollectWallPushImpulses((struct EgEquipW8Actor *)(void *)actor, (struct EgEquipW8Actor *)(void *)surface, (struct EgEquipW8Vec4 *)(void *)rel_pos, height);
}

static inline EgFieldW9MoveEntity *eg_field_w9_static_as_entity(EgFieldW9StaticNode *node) {
    return (EgFieldW9MoveEntity *)(void *)node;
}

static inline EgFieldW9MoveEntity *eg_field_w9_body_as_entity(EgFieldW9BodyNode *node) {
    return (EgFieldW9MoveEntity *)(void *)node;
}

static inline EgFieldW9StaticNode *eg_field_w9_entity_as_static(EgFieldW9MoveEntity *entity) {
    return (EgFieldW9StaticNode *)(void *)entity;
}

static inline EgFieldW9MeshHost *eg_field_w9_rig_to_mesh_host(EgFieldW9Rig *rig) {
    return (EgFieldW9MeshHost *)(void *)rig;
}

static inline LockTargetsCameraEgEquipWave4Actor *eg_field_w9_static_to_equip_actor(EgFieldW9StaticNode *node) {
    return (LockTargetsCameraEgEquipWave4Actor *)(void *)node;
}

static inline const LockTargetsCameraEgEquipWave4Vec3 *eg_field_w9_vec4_to_equip_vec3(const EgFieldW9Vec4 *v) {
    return (const LockTargetsCameraEgEquipWave4Vec3 *)(const void *)v;
}

static inline EgUtilVec3 *eg_field_w9_vec4_to_util3(EgFieldW9Vec4 *v) {
    return (EgUtilVec3 *)(void *)v;
}

static inline EgUtilVec3 *eg_field_w9_f32_to_util3(f32 *v) {
    return (EgUtilVec3 *)(void *)v;
}

static inline const EgWorldVec3 *eg_field_w9_vec4_to_const_world3(const EgFieldW9Vec4 *v) {
    return (const EgWorldVec3 *)(const void *)v;
}

static inline EgWorldVec3 *eg_field_w9_vec4_to_world3(EgFieldW9Vec4 *v) {
    return (EgWorldVec3 *)(void *)v;
}

static inline void eg_field_w9_copy_quad_to_vec4(EgFieldW9Vec4 *dst, const LockTargetsCameraEgCoreQuadword *src) {
    *(LockTargetsCameraEgCoreQuadword *)(void *)dst = *src;
}

static inline EgFieldW9Vec4 *eg_field_w9_mesh_normals(EgFieldW9MeshHeader *mesh) {
    return (EgFieldW9Vec4 *)(void *)((u8 *)mesh + ((u32)mesh->normal_word_offset << 2));
}

static inline EgFieldW9Vec4 eg_field_w9_vec_sub_xyz(EgFieldW9Vec4 a, EgFieldW9Vec4 b) {
    EgFieldW9Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline EgFieldW9Vec4 eg_field_w9_vec_mul_xyz(EgFieldW9Vec4 a, EgFieldW9Vec4 b) {
    EgFieldW9Vec4 out;
    out.x = a.x * b.x;
    out.y = a.y * b.y;
    out.z = a.z * b.z;
    out.w = a.w;
    return out;
}

static inline EgFieldW9Vec4 eg_field_w9_vec_abs_xyz(EgFieldW9Vec4 a) {
    EgFieldW9Vec4 out;
    out.x = a.x < 0.0f ? -a.x : a.x;
    out.y = a.y < 0.0f ? -a.y : a.y;
    out.z = a.z < 0.0f ? -a.z : a.z;
    out.w = a.w;
    return out;
}

static inline EgFieldW9Vec4 eg_field_w9_mat_mul_vec3(const EgFieldW9Matrix4 *m, EgFieldW9Vec4 v) {
    EgFieldW9Vec4 out;
    out.x = m->rows[0].x * v.x + m->rows[1].x * v.y + m->rows[2].x * v.z;
    out.y = m->rows[0].y * v.x + m->rows[1].y * v.y + m->rows[2].y * v.z;
    out.z = m->rows[0].z * v.x + m->rows[1].z * v.y + m->rows[2].z * v.z;
    out.w = v.w;
    return out;
}

void EgField_UpdateLockOnTargets(void);
void EgField_UpdateCameraAndSky(s32 reset_mode);
void EgField_ProcessActorCollision(EgFieldW9MoveEntity *actor);
void EgField_CollectWallContacts(EgFieldW9MoveEntity *actor, EgFieldW9StaticNode *collider, EgFieldW9Vec4 *rel_pos, s32 pass);
void EgField_ProcessActorGroundProbe(EgFieldW9MoveEntity *actor, EgFieldW9PushResult *push_result, f32 radius, f32 height);

#endif /* EG_FIELD_LOCK_TARGETS_CAMERA_H */
