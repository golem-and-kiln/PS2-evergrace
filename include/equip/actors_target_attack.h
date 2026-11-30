#ifndef EG_EQUIP_ACTORS_TARGET_ATTACK_H
#define EG_EQUIP_ACTORS_TARGET_ATTACK_H

#include "common.h"
#include "equip/action_pattern_table.h"

typedef struct EgEquipWave5Vec3 {
    f32 x;
    f32 y;
    f32 z;
} EgEquipWave5Vec3;

typedef struct EgEquipWave5AttachPoint {
    u8 padding_00;
    u8 point_count_01;
} EgEquipWave5AttachPoint;

typedef struct EgEquipWave5ModelMetrics {
    f32 radius_00;
    u8 padding_04[8];
    f32 min_y_0c;
    f32 max_y_10;
    f32 height_offset_14;
} EgEquipWave5ModelMetrics;

typedef struct EgEquipWave5ActorDescriptor {
    u8 kind_00;
    u8 padding_01;
    u8 skip_pos_sync_02;
    u8 skip_init_flag_03;
    u8 padding_04[0x0E];
    u8 behavior_flags_12;
    u8 padding_13[0x0A];
    u8 hit_fx_id_1d;
    u8 padding_1e[6];
    s16 trail_rate_24;
    u8 trail_param_26;
    u8 trail_r_27;
    u8 trail_g_28;
    u8 trail_b_29;
    u8 padding_2a;
    u8 floor_skip_flags_2b;
    u8 padding_2c[0x54];
    f32 interact_range;
    u8 padding_84[0x10];
    u8 surface_attr_94;
    u8 padding_95[0x9B];
    u8 skip_height_snap_130;
    u8 padding_131[7];
    u8 move_enabled_138;
} EgEquipWave5ActorDescriptor;

typedef struct EgEquipWave5SlotLink {
    u8 padding_00;
    u8 active_flags_01;
    u8 padding_02[0x1A];
    EgEquipWave5ModelMetrics *model_metrics_1c;
    u8 padding_20[4];
    EgEquipWave5ActorDescriptor *descriptor;
    u8 padding_28[4];
    EgEquipWave5AttachPoint **attach_points_2c;
} EgEquipWave5SlotLink;

typedef struct EgEquipWave5Actor {
    EgEquipVec4 position;
    EgEquipVec4 prev_position;
    u8 padding_20[4];
    EgEquipTransform transform;
    u8 padding_3c[0xC4];
    f32 color_rgba[4];
    EgEquipWave5SlotLink *slot_link;
    u8 padding_114[4];
    EgEquipAnimState *anim_state;
    u8 padding_11c[0x20];
    s16 record_index;
    u8 padding_13e;
    u8 visual_flag;
    u8 padding_140;
    u8 faction_kind_141;
    u8 field_142;
    u8 dead_flag_143;
    u8 padding_144;
    u8 interact_enabled_145;
    u8 padding_146[0x0A];
    EgEquipWave4HitInfo hit_info;
    u8 padding_156[0x0A];
    EgEquipWave4Vec3 hit_pos_160;
    u8 padding_16c[0x38];
    f32 target_y;
    u8 padding_1a8[8];
    u8 contact_flag_1b0;
    u8 padding_1b1[0x1F];
    u8 anim_fx_buf_1d0[0x18];
    u8 reward_index;
    u8 padding_1e9[7];
    s16 hp_1f0;
    u8 death_state_1f2;
    u8 padding_1f3;
    u8 flags_1f4;
    u8 flags_1f5;
    u8 padding_1f6[2];
    u32 field_1f8;
    u8 padding_1fc[8];
    f32 turn_speed_204;
    f32 target_angle_208;
    u8 padding_20c[0x0F];
    s8 field_21b;
} EgEquipWave5Actor;

typedef struct EgEquipWave5ActionSub {
    u8 state_00;
    u8 padding_01[3];
    f32 move_speed_04;
    f32 move_decel_08;
    f32 move_angle_0c;
    s16 trigger_frame_10;
    u8 padding_12[2];
} EgEquipWave5ActionSub;

typedef struct EgEquipWave5ActionState {
    u8 padding_00[8];
    u8 mode;
    u8 status;
    u8 padding_0a[10];
    f32 step_amount;
    u8 padding_18[0x4C];
    s16 step_state_64;
    u8 padding_66[0x0A];
    f32 accum_y;
    u8 padding_74[0x40];
    EgEquipWave5ActionSub sub_b4;
} EgEquipWave5ActionState;

typedef struct EgEquipWave5Particle {
    u8 padding_00[3];
    u8 kind_03;
    u8 padding_04[0x32];
    u8 flag_36;
} EgEquipWave5Particle;

typedef struct EgEquipWave5GroundHit {
    EgEquipWave5Actor *actor_00;
    f32 ground_y_04;
    EgEquipWave5Actor *ceil_actor_08;
    f32 ceil_y_0c;
    u8 hit_state_10;
    u8 padding_11[2];
    u8 out_of_bounds_13;
    f32 slope_or_dot_14;
    u8 padding_18[6];
    u8 attr_flag_1e;
    u8 wall_flag_1f;
    f32 hit_pos_x_20;
    f32 hit_pos_y_24;
    f32 hit_pos_z_28;
    u8 padding_2c[4];
    f32 hit_rot_y_30;
    f32 step_y_34;
    EgEquipWave5Actor *prev_actor_38;
} EgEquipWave5GroundHit;

typedef struct EgEquipWave5CollisionBuffer {
    u8 padding_00;
    u8 hit_count;
    u8 padding_02[0x2AE];
    f32 surface_y[64];
    f32 slope_y[128];
    u8 surface_flags[128];
    EgEquipWave5Actor *hit_actors[64];
} EgEquipWave5CollisionBuffer;

typedef struct EgEquipWave5SpawnParam {
    u8 padding_00[8];
    s32 field_08;
} EgEquipWave5SpawnParam;

typedef s32 (*EgEquipAnimSwitchFn)(EgEquipActor *actor, s32 anim_id, s32 flag);

extern f32 g_egequip_fall_height_thresh;
extern s8 g_egequip_ready_state_limit;
extern EgEquipWave5SpawnParam g_egequip_spawn_param_table;
extern EgEquipWave5CollisionBuffer g_egequip_collision_hits;
extern f32 g_egequip_ceil_init_y;
extern f32 g_egequip_floor_below_init_y;
extern f32 g_egequip_floor_above_init_y;
extern u8 g_egequip_env_surface_attr;
extern f32 g_egequip_floor_sentinel_y;
extern f32 g_egequip_world_height_limit;
extern f32 g_egequip_ceil_default_y;

extern void func_001AF378(f32 *value, f32 target, f32 rate);
extern EgEquipWave5Particle *func_001702B0(EgEquipWave5Actor *actor, s32 kind, s32 flags, s32 lifetime, const EgEquipWave5Vec3 *pos, const EgEquipWave5Vec3 *vel, s32 param);
extern void func_00115E18(EgEquipWave5Actor *actor, const EgEquipVec4 *pos, s32 mode, const EgEquipWave5Vec3 *color, f32 rate, s32 param, s32 flag);
extern s32 func_00120980(EgEquipActor *actor, s32 anim_id);
extern void func_0016FFE8(EgEquipWave5Actor *actor, u8 anim_id, u16 frame, void *out_buf);
extern void func_001204A0(EgEquipWave5Actor *actor, u16 frame, s32 flag);
extern void func_001A8658(EgEquipWave5Actor *actor, s32 param1, s32 param2, s32 param3, s32 param4, s32 param5, s32 param6, s32 param7, s32 param8);
extern s32 func_00120A00(EgEquipActor *actor);
extern void func_0016F0E0(EgEquipWave5Actor *actor, u8 anim_id, u16 frame, void *out_buf);
extern void func_00137C68(EgEquipWave5Actor *actor);
extern void func_001379E0(EgEquipWave5Actor *actor);
extern s32 func_001375F0(EgEquipWave5Actor *actor);
extern void func_0011FD48(EgEquipWave5Actor *actor, s32 mode);
extern s32 func_0012ED40(const EgEquipActor *actor, f32 surface_y, f32 max_step);
extern s32 func_00133498(EgEquipWave5Actor *actor, const EgEquipVec4 *rel_end, const EgEquipVec4 *rel_start, EgEquipVec4 *out_hit, f32 radius);

s32 EgEquip_StepAttackChargeAction(EgEquipWave5Actor *actor, EgEquipWave5ActionState *action);
void EgEquip_InitTargetActorsFrameState(void);
void EgEquip_UpdateTargetActors(void);
void EgEquip_ResolveGroundAndCeilingHits(const EgEquipActor *actor, EgEquipWave5GroundHit *out_hit, f32 max_step_down);
s32 EgEquip_SweepSphereAgainstActors(const EgEquipVec4 *ray_start, const EgEquipVec4 *ray_end, EgEquipVec4 *out_hit_pos, f32 radius);

#endif /* EG_EQUIP_ACTORS_TARGET_ATTACK_H */
