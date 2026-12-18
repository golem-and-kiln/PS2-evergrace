#ifndef EG_EQUIP_MOTION_COMPUTE_TARGET_H
#define EG_EQUIP_MOTION_COMPUTE_TARGET_H

#include "common.h"
#include "equip/motion_primary_crest.h"

typedef struct EgEquipAnimDelta {
    u8 padding_00[0x20];
    f32 x;
    f32 y;
    f32 z;
} EgEquipAnimDelta;

typedef struct EgEquipAnimState {
    u8 padding_00[4];
    u8 anim_id;
    u8 padding_05;
    u16 frame;
    u16 frame_count;
    u8 padding_0a[10];
    EgEquipAnimDelta *root_motion;
} EgEquipAnimState;

typedef struct EgEquipActorDescStep {
    u8 anim_id;
    u8 padding_01[0x17];
} EgEquipActorDescStep;

typedef struct EgEquipActorDescriptor {
    u8 padding_00[4];
    f32 height_offset;
    f32 angle_offset;
    u8 padding_0c[6];
    u8 kind;
    u8 padding_13[0x59];
    u16 move_speed;
    u8 padding_6e[6];
    f32 turn_speed;
    u8 padding_78[8];
    EgEquipActorDescStep steps[7];
    u8 padding_128[12];
    u8 inactive_flag;
    u8 padding_135[3];
} EgEquipActorDescriptor;

typedef struct EgEquipActorSlotLink {
    u8 padding_00;
    u8 active_flags;
    u8 padding_02[2];
    u8 sync_flags;
    u8 padding_05[0x1F];
    EgEquipActorDescriptor *descriptor;
} EgEquipActorSlotLink;

typedef struct EgEquipActor {
    EgEquipVec4 position;
    EgEquipVec4 prev_position;
    u8 padding_20[4];
    EgEquipTransform transform;
    u8 padding_3c[0xD4];
    EgEquipActorSlotLink *slot_link;
    u8 padding_114[4];
    EgEquipAnimState *anim_state;
    u8 padding_11c[0x20];
    s16 record_index;
    u8 padding_13e[3];
    u8 height_mode;
    u8 padding_142;
    u8 pose_recall_ready_143;
    u8 padding_144[4];
    u32 status_flags;
    u8 padding_14c[0x44];
    s16 item_slots[8];
    u8 padding_1a0[4];
    f32 target_y;
    u8 padding_1a8[0x15];
    u8 pose_saved_1bd;
    u8 padding_1be[0x32];
    u8 pose_recall_blocked_1f0;
    u8 padding_1f1[0x0F];
    u16 saved_hp;
    u8 padding_202[0x0A];
    f32 eye_height;
    u8 padding_210;
    u8 teleported_flag;
    s8 ready_state;
    u8 padding_213[0x95];
    f32 radius;
    u8 padding_2ac[8];
    f32 height_offset_0;
} EgEquipActor;

typedef struct EgEquipTargetActor {
    EgEquipVec4 position;
    u8 padding_10[0x100];
    EgEquipActorSlotLink *slot_link;
    u8 padding_114[0x28];
    s16 record_index;
    u8 padding_13e[0xC2];
} EgEquipTargetActor;

typedef struct EgEquipEffectActor {
    EgEquipVec4 position;
    u8 padding_10[0x14];
    EgEquipTransform transform;
    u8 padding_3c[0xD4];
    EgEquipActorSlotLink *slot_link;
    u8 padding_114[0x10C];
} EgEquipEffectActor;

typedef struct EgEquipTargetGeometry {
    u8 padding_00[2];
    u8 dir_flag;
    u8 active;
    f32 pitch;
    f32 yaw;
    f32 dist_xz;
    f32 dist_xyz;
    f32 dest_x;
    f32 dest_z;
} EgEquipTargetGeometry;

typedef struct EgEquipTargetParam {
    u8 padding_00[0x0A];
    u8 range_flag;
    u8 padding_0b;
} EgEquipTargetParam;

typedef struct EgEquipActionPhase {
    u16 phase_counter;
    u8 padding_02[2];
    f32 target_angle;
    f32 timer;
    f32 velocity_y;
} EgEquipActionPhase;

typedef struct EgEquipActionState {
    u8 padding_00[8];
    u8 mode;
    u8 status;
    u8 padding_0a[10];
    f32 step_amount;
    u8 padding_18[0x38];
    EgEquipVec4 anchor_pos;
    u8 padding_60[4];
    u16 saved_hp;
    u8 sub_flag;
    u8 submode;
    u8 padding_68[4];
    u32 state_id;
    u8 padding_70[12];
    f32 target_scale;
    u8 padding_80[8];
    f32 offset_dist;
    u8 padding_8c[0x18];
    EgEquipVec4 saved_pos;
    EgEquipActionPhase phase;
} EgEquipActionState;

typedef struct EgEquipCameraState {
    u8 padding_00[0xC0];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 padding_cc[8];
    f32 yaw;
} EgEquipCameraState;

typedef struct EgEquipEnvState {
    u8 padding_00[0x160];
    f32 base_height;
} EgEquipEnvState;

typedef struct EgEquipAlertEntry {
    s16 weight;
    s16 flags;
} EgEquipAlertEntry;

extern EgEquipCameraState g_egfield_env_matrices;
extern EgEquipEnvState g_egequip_env_state;
extern EgEquipActor g_egfield_spawn_pos;
extern EgEquipAlertEntry g_egequip_alert_entries[];
extern f32 g_egequip_max_view_angle;
extern f32 g_egequip_wide_angle_threshold;
extern f32 g_egequip_warp_turn_scale;
extern u32 g_egequip_default_state_id;
extern s32 g_egboot_prev_layer_mask;
extern u32 g_egboot_active_layer_mask;
extern s32 g_egequip_locked_target_id;
extern EgEquipEffectActor *g_egboot_entity_a_list;
extern EgEquipTargetActor *g_egboot_entity_b_list;
extern s32 g_egboot_entity_a_count;
extern s32 g_egboot_entity_b_count;
extern s32 g_egequip_alert_entry_count;

f32 sinf(f32 angle);
f32 CRT__cosf(f32 angle);
f32 sqrtf(f32 value);
f32 atan2f(f32 y_val, f32 x_val);
f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);
void EgField_UpdateEntityAnimAlt(EgEquipActor *actor, s32 anim_id, s32 flag);
s32 EgField_UpdateEntityAnim(void *actor, s32 anim_id, s32 flag);
void EgEquip_InitActorByPattern(EgEquipActor *actor);
s32 EgWorld_StepVec3Towards(const EgEquipVec4 *probe, EgEquipActor *actor, f32 radius);
void EgMenu_ClearOwnerEffects(EgEquipActor *actor, EgEquipActorSlotLink *slot_link);
void Memory_ZeroWords(EgEquipActor *actor, s32 param);

s32 EgEquip_CheckActionRangeAndAnim(const EgEquipActor *actor, EgEquipActionState *action);
void EgEquip_UpdateLockedTarget(void);
s32 EgEquip_ComputeEvadePoint(const EgEquipActor *actor, const EgEquipVec4 *target_pos, const EgEquipTargetParam *param, EgEquipTargetGeometry *geom);
void EgEquip_ComputeTargetGeometry(const EgEquipActor *src_actor, const EgEquipActor *dst_actor, EgEquipTargetGeometry *out_geom);
void EgEquip_ApplyAnimRootMotion(EgEquipActor *actor);
s32 EgEquip_StepDescentMotion(EgEquipActor *actor, EgEquipActionState *action, f32 rate);
void EgEquip_TryRecallSavedPose(EgEquipActor *actor, EgEquipActionState *action);
s32 EgEquip_StepLungeMotion(EgEquipActor *actor, EgEquipActionState *action, f32 rate);
s32 EgEquip_StepAscentMotion(EgEquipActor *actor, EgEquipActionState *action, f32 rate);
void EgEquip_UpdateWarpScaleMotion(EgEquipActor *actor, EgEquipActionState *action);
f32 EgEquip_ComputeMaxAlertScore(const EgEquipVec4 *query_pos);
void EgEquip_ResetActorEquipState(EgEquipActor *actor, EgEquipActionState *action, s32 increment_active);
void EgEquip_SyncAttachedEffectActors(void);

#endif /* EG_EQUIP_MOTION_COMPUTE_TARGET_H */
