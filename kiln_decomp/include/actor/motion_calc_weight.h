#ifndef EG_ACTOR_MOTION_CALC_WEIGHT_H
#define EG_ACTOR_MOTION_CALC_WEIGHT_H

#include "common.h"
#include "actor/calc_weight_idle.h"

#define EG_ACTOR_SLOT_MASK_COUNT 40
#define EG_ACTOR_AI_STATE_COUNT 18

typedef f32 (*EgActorWeightCallback)(EgActorEntity *entity, EgActorAiState *ai_state);

typedef struct {
    u32 words[16];
} EgActorSlotMask;

typedef struct {
    u8 pad_00[0x20];
    f32 step_x;
    f32 step_y;
    f32 step_z;
} EgActorMotionFrame;

typedef struct {
    u8 pad_00[0x04];
    u8 current_action;
    u8 pad_05;
    u16 frame_index;
    u16 frame_count;
    u8 pad_0a[0x0A];
    EgActorMotionFrame *frame;
} MotionCalcWeightEgActorMotionCtrl;

typedef struct {
    u8 action_id;
    u8 pad_01[0x0B];
    u8 cooldown;
    u8 pad_0d[0x0B];
} MotionCalcWeightEgActorAttackSpec;

typedef struct {
    u8 pad_00[0x74];
    f32 action_rate;
    f32 turn_rate;
    u8 pad_7c[0x04];
    MotionCalcWeightEgActorAttackSpec attacks[4];
} EgActorStatsDetail;

typedef struct {
    u8 pad_00[0x02];
    s16 actor_id;
    u8 pad_04[0x20];
    EgActorStatsDetail *stats;
} EgActorProfileDetail;

typedef struct {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_0c[0x18];
    f32 yaw;
    u8 pad_28[0xE8];
    EgActorProfileDetail *profile;
    u32 pad_114;
    MotionCalcWeightEgActorMotionCtrl *motion_ctrl;
    u8 pad_11c[0x94];
} EgActorBody;

typedef struct {
    u8 pad_00[0x08];
    u8 state_mode;
    u8 action_id;
    u8 pad_0a[0x0A];
    f32 target_yaw;
    f32 distance;
    u8 pad_1c[0x46];
    u8 step_flags;
    u8 pad_63;
    s16 guard_timer;
    u8 sub_state;
    u8 phase_active;
    u8 pad_68[0x02];
    u8 cooldown_timer;
    u8 pad_6b[0x05];
    f32 ground_y;
    u8 pad_74[0x40];
    s16 pending_action;
    u8 attack_slot;
    u8 pad_b7[0x19];
    u8 preferred_attack_slot;
    u8 pad_d1;
    u8 evade_action_id;
    u8 pad_d3;
    f32 hysteresis_bonus;
    u8 pad_d8[0x04];
    s32 aggression;
    f32 move_yaw;
    f32 vel_x;
    f32 vel_z;
} EgActorAiDetail;

extern EgActorSlotMask g_egactor_slot_masks_a[EG_ACTOR_SLOT_MASK_COUNT];
extern EgActorSlotMask g_egactor_slot_masks_b[EG_ACTOR_SLOT_MASK_COUNT];
extern s8 g_egactor_lookup_table_a[128];
extern s8 g_egactor_lookup_table_b[80];
extern f32 g_egactor_chase_turn_rate;
extern f32 g_egactor_patrol_turn_scale;
extern f32 g_egactor_patrol_target_yaw;
extern f32 g_egactor_approach_turn_scale;
extern f32 g_egactor_run_dist_threshold;
extern f32 g_egactor_strafe_turn_scale_a;
extern f32 g_egactor_strafe_yaw_offset_a;
extern f32 g_egactor_strafe_turn_scale_b;
extern f32 g_egactor_strafe_yaw_offset_b;
extern f32 g_egactor_orbit_yaw_offset;
extern f32 g_egactor_orbit_turn_scale;
extern f32 g_egactor_aggro_scale_c;
extern f32 g_egactor_aggro_high_bias_c;
extern f32 g_egactor_aggro_low_bias_c;
extern f32 g_egactor_near_aggro_rand_scale;
extern f32 g_egactor_near_aggro_dist_limit;
extern f32 g_egactor_near_aggro_far_bias;
extern f32 g_egactor_near_aggro_near_bias;
extern f32 g_egactor_far_aggro_rand_scale;
extern f32 g_egactor_far_aggro_dist_limit;
extern f32 g_egactor_far_aggro_far_bias;
extern f32 g_egactor_far_aggro_near_bias;
extern f32 g_egactor_combo_speed_scale;
extern f32 g_egactor_facing_angle_limit;
extern f32 g_egactor_facing_rand_scale;
extern f32 g_egactor_facing_far_divisor;
extern f32 g_egactor_facing_far_bias;
extern f32 g_egactor_facing_near_divisor;
extern f32 g_egactor_facing_near_bias;

extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern void EgCore_TriggerEntityAttachment(EgActorEntity *entity, s32 mode);
extern s32 EgEquip_ResolveMotionDirection(EgActorEntity *entity, EgActorAiState *ai_state, f64 angle);
extern s32 EgScript_UpdateAerialDiveAttack(EgActorEntity *entity, EgActorAiState *ai_state);
extern void EgWorld_StepWrappedAngle(f32 *yaw_ptr, f32 target_yaw, f32 turn_rate);
extern void EgWorld_LerpStepWrappedAngleClamped(f32 *yaw_ptr, f32 target_yaw, f32 turn_rate, f32 scale, f32 offset);
extern f32 EgUtil_AngleSignedDiff(f32 angle_a, f32 angle_b);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);

void EgActor_ResetSlotTables(void);
void EgActor_StepChaseMotion(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_StepPatrolMotion(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_StepApproachMotion(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_StepStrafeMotionA(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_StepStrafeMotionB(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_StepOrbitMotion(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_SelectNextAiState(EgActorEntity *entity, EgActorAiState *ai_state, const EgActorWeightCallback *weight_table);
f32 EgActor_CalcAggroWeightC(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcNearAggroWeight(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcFarAggroWeight(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_UpdateGuardTransition(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_UpdateComboAttack(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcFacingWeight(EgActorEntity *entity, EgActorAiState *ai_state);

#endif /* EG_ACTOR_MOTION_CALC_WEIGHT_H */
