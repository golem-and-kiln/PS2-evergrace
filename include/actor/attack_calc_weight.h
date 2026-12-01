#ifndef EG_ACTOR_ATTACK_CALC_WEIGHT_H
#define EG_ACTOR_ATTACK_CALC_WEIGHT_H

#define EG_ACTOR_INV_RAND_MAX (1.0f / 2147483648.0f)

typedef struct {
    u8 pad_00[0x20];
    f32 strafe;
    f32 vertical;
    f32 forward;
} EgActorMotionDelta;

typedef struct {
    u8 pad_00[0x04];
    u8 current_anim;
    u8 pad_05;
    u16 frame;
    u16 frame_count;
    u8 pad_0a[0x0A];
    EgActorMotionDelta *delta;
} EgActorMotionCtrl;

typedef struct {
    u8 pad_00[0x74];
    f32 turn_rate_warp;
    f32 turn_rate_strafe;
    u8 pad_7c[0x8C];
    u8 aggro_flag;
    u8 pad_109[0x03];
} EgActorArchetypeParams;

typedef struct {
    u8 pad_00[0x24];
    EgActorArchetypeParams *params;
} EgActorArchetype;

typedef struct {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_0c[0x18];
    f32 yaw;
    u8 pad_28[0x08];
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    u8 pad_3c[0xD4];
    EgActorArchetype *archetype;
    u8 pad_114[0x04];
    EgActorMotionCtrl *motion_ctrl;
    u8 pad_11c[0x38];
    s16 guard_counter;
    u8 pad_156[0x02];
} EgActorFighter;

typedef struct {
    u8 pad_00[0x08];
    f32 target_yaw;
    f32 target_dist;
} EgActorTargetMetrics;

typedef struct {
    u8 pad_00[0x08];
    u8 action_state;
    u8 anim_id;
    u8 pad_0a[0x02];
    EgActorTargetMetrics target_metrics;
    u8 pad_1c[0x46];
    u8 invuln_flag;
    u8 pad_63[0x03];
    u8 action_active;
    u8 sub_phase;
    u8 pad_68[0x02];
    u8 cooldown_timer;
    u8 pad_6b[0x11];
    f32 base_scale;
    u8 pad_80[0x34];
    union {
        u16 warp_timer;
        struct {
            u8 step_counter;
            u8 retreat_flag;
        } flags;
    } aux_state;
    u8 pad_b6[0x1C];
    s16 preferred_attack_slot;
    f32 decision_timer;
    u8 pad_d8[0x04];
    s32 aggression;
    u8 pad_e0[0x04];
    f32 vel_y;
} EgActorFighterAi;

typedef struct {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_0c[0x18];
    f32 yaw;
} EgActorPlayerCoord;

typedef struct {
    f32 pos_x;
    f32 pad_04;
    f32 pos_z;
} EgActorTargetCoord;

extern u8 g_egequip_global_action_mode;
extern EgActorPlayerCoord g_egfield_spawn_pos;
extern f32 g_egactor_player_pos_y;
extern f32 g_egcore_hud_default_scale;
extern f32 g_egactor_leap_fast_ascend_turn_scale;
extern f32 g_egactor_leap_fast_finish_turn_scale;
extern f32 g_egactor_hover_turn_step;
extern f32 g_egactor_boss_ai_timer_decay_scale;
extern f32 g_egactor_leap_slow_ascend_turn_scale;
extern f32 g_egactor_leap_slow_finish_turn_scale;
extern f32 g_egactor_strafe_yaw_probe_offset;
extern f32 g_egactor_strafe_left_yaw_offset;
extern f32 g_egactor_strafe_left_turn_scale;
extern f32 g_egactor_strafe_right_yaw_offset;
extern f32 g_egactor_strafe_right_turn_scale;
extern f32 g_egactor_strafe_fast_dist;
extern f32 g_egactor_close_angle_limit;
extern f32 g_egactor_close_rand_scale;
extern f32 g_egactor_close_dist_limit;
extern f32 g_egactor_close_far_bias;
extern f32 g_egactor_close_near_bias;
extern f32 g_egactor_arena_x_center_offset;
extern f32 g_egactor_arena_angle_limit;
extern f32 g_egactor_arena_turn_rand_scale;
extern f32 g_egactor_arena_far_turn_div;
extern f32 g_egactor_arena_far_turn_bias;
extern f32 g_egactor_arena_near_turn_div;
extern f32 g_egactor_arena_near_turn_bias;
extern f32 g_egactor_bounded_warp_turn_scale;
extern f32 g_egactor_bounded_warp_behind_dist;
extern f32 g_egactor_bounded_warp_min_x;
extern f32 g_egactor_bounded_warp_max_x;
extern f32 g_egactor_bounded_warp_min_z;
extern f32 g_egactor_bounded_warp_max_z;
extern f32 g_egactor_special_stage_dist_limit;
extern f32 g_egactor_special_stage_rand_scale;
extern f32 g_egactor_special_far_bias;
extern f32 g_egactor_special_stage_near_bias;
extern f32 g_egactor_special_partner_range_sq;
extern f32 g_egactor_special_partner_rand_scale;
extern f32 g_egactor_special_partner_dist_limit;
extern f32 g_egactor_special_partner_near_bias;
extern f32 g_egactor_special_fallback_min_dist;
extern f32 g_egactor_special_fallback_rand_scale;
extern f32 g_egactor_special_fallback_max_dist;
extern f32 g_egactor_special_fallback_far_bias;
extern f32 g_egactor_special_fallback_mid_bias;
extern f32 g_egactor_warp_turn_scale;
extern f32 g_egactor_warp_behind_dist;
extern f32 g_egactor_ai_timer_decay_scale;
extern f32 g_egactor_approach_angle_limit;
extern f32 g_egactor_approach_rand_scale;
extern f32 g_egactor_approach_dist_limit;
extern f32 g_egactor_approach_far_bias;
extern f32 g_egactor_approach_near_bias;

extern s32 rand(void);
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern f32 sqrtf(f32 value);
extern void EgField_UpdateEntityAnim(EgActorFighter *entity, u32 anim_id, s32 blend_flag);
extern void EgEquip_ComputeTargetGeometry(EgActorFighter *entity, EgActorPlayerCoord *player_coord, EgActorTargetMetrics *metrics);
extern void EgEquip_ComputeEvadePoint(EgActorFighter *entity, EgActorPlayerCoord *player_coord, EgActorFighterAi *ai_state, EgActorTargetMetrics *metrics);
extern s32 EgEquip_ProcessActorDamageReaction(EgActorFighter *entity, EgActorFighterAi *ai_state, u8 aggro_flag);
extern EgActorTargetCoord *EgRender_FindNthNearestActor(EgActorFighter **entity_ref, s32 slot);
extern void EgWorld_StepWrappedAngle(f32 *angle_ptr, f32 target_angle, f32 step);
extern f32 EgUtil_AngleSignedDiff(f32 angle_a, f32 angle_b);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);

void EgActor_UpdateStrafeMotion(EgActorFighter *entity, EgActorFighterAi *ai_state);
void EgActor_UpdateWarpBehindPlayer(EgActorFighter *entity, EgActorFighterAi *ai_state);
void EgActor_UpdateHoverFlight(EgActorFighter *entity, EgActorFighterAi *ai_state);
void EgActor_UpdateBoundedWarpBehindPlayer(EgActorFighter *entity, EgActorFighterAi *ai_state);
void EgActor_UpdateLeapAttackFast(EgActorFighter *entity, EgActorFighterAi *ai_state);
void EgActor_UpdateLeapAttackSlow(EgActorFighter *entity, EgActorFighterAi *ai_state);
f32 EgActor_CalcSpecialActionWeight(EgActorFighter *entity, EgActorFighterAi *ai_state);
s32 EgActor_StepAiDecisionTick(EgActorFighter *entity, EgActorFighterAi *ai_state);
s32 EgActor_StepBossAiDecisionTick(EgActorFighter *entity, EgActorFighterAi *ai_state);
f32 EgActor_CalcArenaTurnWeight(EgActorFighter *entity);
f32 EgActor_CalcApproachAttackWeight(EgActorFighter *entity, EgActorFighterAi *ai_state);
f32 EgActor_CalcCloseRangeAttackWeight(EgActorFighter *entity, EgActorFighterAi *ai_state);

#endif /* EG_ACTOR_ATTACK_CALC_WEIGHT_H */
