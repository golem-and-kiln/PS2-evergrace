#ifndef EG_ACTOR_CALC_WEIGHT_ENTITY_H
#define EG_ACTOR_CALC_WEIGHT_ENTITY_H

#define EG_ACTOR_W5_INV_RAND_MAX (1.0f / 2147483648.0f)
#define EG_ACTOR_W5_INV_HALF_RAND (1.0f / 1073741824.0f)

typedef struct {
    u8 anim_id;
    u8 sfx_offset;
    u8 pad_02[0x02];
    f32 max_dist;
    f32 min_dist;
    u8 recovery_cooldown;
    u8 pad_0d[0x0B];
} EgActorAttackSpec;

typedef struct {
    u8 pad_00[0x67];
    u8 magic_affinity;
    u8 pad_68[0x08];
    u8 cast_windup_half_frames;
    u8 pad_71[0x03];
    f32 turn_rate_warp;
    f32 turn_rate_strafe;
    u8 pad_7c[0x04];
    EgActorAttackSpec attacks[4];
    u8 pad_e0[0x28];
    u8 aggro_flag;
    u8 resist_flags[7];
} EgActorCombatParams;

typedef struct {
    u8 pad_00[0x24];
    EgActorCombatParams *params;
} EgActorCombatArchetype;

typedef struct {
    u8 pad_00[0x04];
    u8 current_anim;
    u8 pad_05;
    u16 frame;
    u16 frame_count;
} EgActorAnimState;

typedef struct {
    u8 pad_00[0x18];
} EgActorGroundProbe;

typedef struct {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_0c[0x08];
    f32 prev_pos_y;
    u8 pad_18[0x0C];
    f32 yaw;
    u8 pad_28[0xD8];
    f32 color_r;
    f32 color_g;
    f32 color_b;
    f32 color_a;
    EgActorCombatArchetype *archetype;
    u8 pad_114[0x04];
    EgActorAnimState *motion_ctrl;
    u8 pad_11c[0x34];
    s16 state_timer_a;
    u8 pad_152[0x02];
    s16 guard_counter;
    u8 pad_156[0x4A];
    EgActorGroundProbe ground_probe;
    f32 prev_yaw;
    u8 pad_1bc[0x48];
    f32 col_height;
    f32 col_radius;
} EgActorCombatEntity;

typedef struct {
    u8 pad_00[0x08];
    f32 target_yaw;
    f32 target_dist;
} EgActorCombatTarget;

typedef struct {
    u32 ai_flags;
    u8 pad_04[0x04];
    u8 action_state;
    u8 anim_id;
    u8 pad_0a;
    u8 blocked_flag;
    EgActorCombatTarget target_metrics;
    u8 pad_1c[0x46];
    u8 invuln_flag;
    u8 pad_63[0x03];
    u8 action_active;
    u8 sub_phase;
    u8 pad_68;
    u8 charge_timer;
    u8 cooldown_timer;
    u8 pad_6b[0x15];
    f32 patrol_radius;
    u8 pad_84[0x04];
    f32 attack_range;
    u8 pad_8c[0x2A];
    u8 attack_slot;
    u8 pad_b7;
    f32 flank_yaw;
    f32 flank_duration;
    u8 pad_c0[0x10];
    union {
        f32 hover_min_y;
        struct {
            u8 pad_00[0x02];
            s16 preferred_attack_slot;
        } slot;
    } limit_min;
    f32 hover_max_y;
    union {
        f32 aggro_charge;
        struct {
            u8 mode;
            u8 attack_count;
            u8 pad_02[0x02];
        } hover;
    } mode_data;
    union {
        u8 saved_resist[8];
        struct {
            u8 pad_00[0x04];
            f32 move_yaw;
        } motion;
    } aux_ext;
    f32 vel_x;
    f32 vel_z;
} EgActorCombatAi;

typedef struct {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_0c[0x18];
    f32 yaw;
} EgActorCombatPlayerCoord;

typedef struct {
    f32 pos_x;
    f32 pad_04;
    f32 pos_z;
} EgActorPartnerPos;

typedef void (*EgActorAiStateFn)(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);

extern u8 g_egequip_global_action_mode;
extern EgActorAiStateFn g_egactor_boss_state_table[];
extern EgActorAiStateFn g_egactor_flank_state_table[];
extern EgActorAiStateFn g_egactor_hover_state_table[];
extern EgActorCombatPlayerCoord g_egfield_spawn_pos;
extern f32 g_egcore_hud_default_scale;
extern f32 g_egactor_hover_atk_turn_scale;
extern f32 g_egactor_hover_atk_yaw_speed;
extern f32 g_egactor_hover_atk_yaw_limit;
extern f32 g_egactor_boss_engage_scale;
extern f32 g_egactor_boss_melee_angle_limit;
extern f32 g_egactor_wall_turn_thresh;
extern f32 g_egactor_flank_turn_pos_thresh;
extern f32 g_egactor_flank_turn_neg_thresh;
extern f32 g_egactor_flank_turn_pos_step;
extern f32 g_egactor_flank_turn_neg_step;
extern f32 g_egactor_flank_pursue_yaw_offset;
extern f32 g_egactor_flank_pursue_turn_scale;
extern f32 g_egactor_flank_pursue_max_dist;
extern f32 g_egactor_hover_flank_yaw_rand;
extern f32 g_egactor_combo_a_stage_dist_limit;
extern f32 g_egactor_combo_a_angle_limit;
extern f32 g_egactor_combo_a_stage_rand_scale;
extern f32 g_egactor_combo_a_stage_dist_b;
extern f32 g_egactor_combo_a_stage_far_bias;
extern f32 g_egactor_combo_a_stage_near_bias;
extern f32 g_egactor_combo_a_partner_range_sq;
extern f32 g_egactor_combo_a_partner_rand_scale;
extern f32 g_egactor_combo_a_partner_dist_limit;
extern f32 g_egactor_combo_a_partner_far_bias;
extern f32 g_egactor_combo_a_partner_near_bias;
extern f32 g_egactor_combo_a_fallback_min_dist;
extern f32 g_egactor_combo_a_fallback_rand_scale;
extern f32 g_egactor_combo_a_fallback_max_dist;
extern f32 g_egactor_combo_a_fallback_far_bias;
extern f32 g_egactor_combo_a_fallback_mid_bias;
extern f32 g_egactor_magic_stage_dist_limit;
extern f32 g_egactor_magic_yaw_pos_limit;
extern f32 g_egactor_magic_yaw_neg_limit;
extern f32 g_egactor_magic_partner_range_sq;
extern f32 g_egactor_teleport_arena_radius_sq;
extern f32 g_egactor_teleport_arena_radius;
extern f32 g_egactor_combo_b_stage_dist_limit;
extern f32 g_egactor_combo_b_angle_limit;
extern f32 g_egactor_combo_b_stage_rand_scale;
extern f32 g_egactor_combo_b_stage_dist_b;
extern f32 g_egactor_combo_b_stage_far_bias;
extern f32 g_egactor_combo_b_stage_near_bias;
extern f32 g_egactor_combo_b_partner_range_sq;
extern f32 g_egactor_combo_b_partner_rand_scale;
extern f32 g_egactor_combo_b_partner_dist_limit;
extern f32 g_egactor_combo_b_partner_far_bias;
extern f32 g_egactor_combo_b_partner_near_bias;
extern f32 g_egactor_combo_b_fallback_min_dist;
extern f32 g_egactor_combo_b_fallback_rand_scale;
extern f32 g_egactor_combo_b_fallback_max_dist;
extern f32 g_egactor_combo_b_fallback_far_bias;
extern f32 g_egactor_combo_b_fallback_mid_bias;
extern f32 g_egactor_charged_stage_dist_limit;
extern f32 g_egactor_charged_angle_limit;
extern f32 g_egactor_charged_stage_charge_rand;
extern f32 g_egactor_charged_stage_rand_scale;
extern f32 g_egactor_charged_stage_dist_b;
extern f32 g_egactor_charged_stage_far_bias;
extern f32 g_egactor_charged_stage_near_bias;
extern f32 g_egactor_charged_partner_range_sq;
extern f32 g_egactor_charged_partner_rand_scale;
extern f32 g_egactor_charged_partner_dist_limit;
extern f32 g_egactor_charged_partner_far_bias;
extern f32 g_egactor_charged_partner_near_bias;

extern s32 rand(void);
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern f32 sqrtf(f32 value);
extern f32 atan2f(f32 y, f32 x);
extern void FlushCache(s32 mode);
extern void EgCore_TriggerEntityAttachment(EgActorCombatEntity *entity, u32 sound_id);
extern void EgField_UpdateEntityAnimAlt(EgActorCombatEntity *entity, u32 anim_id, s32 blend_flag);
extern void EgField_UpdateEntityAnim(EgActorCombatEntity *entity, u32 anim_id, s32 blend_flag);
extern void EgField_UpdateAndResolveCollisions(EgActorCombatEntity *entity, EgActorGroundProbe *probe, f32 radius, f32 height);
extern s32 EgEquip_ReturnZero(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
extern void EgEquip_ComputeTargetGeometry(EgActorCombatEntity *entity, EgActorCombatPlayerCoord *player_coord, EgActorCombatTarget *target_metrics);
extern void EgEquip_ComputeEvadePoint(EgActorCombatEntity *entity, EgActorCombatPlayerCoord *player_coord, EgActorCombatAi *ai_state, EgActorCombatTarget *target_metrics);
extern s32 EgEquip_CheckActionRangeAndAnim(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
extern s32 EgEquip_SelectMotionParity(EgActorCombatAi *ai_state);
extern s32 Equip_GetSlotAttribute(EgActorCombatEntity *entity, EgActorCombatAi *ai_state, s32 mode);
extern void EgEquip_SetupActionMoveProbe(EgActorCombatEntity *entity, EgActorCombatAi *ai_state, s32 mode);
extern s32 EgEquip_ProcessActorDamageReaction(EgActorCombatEntity *entity, EgActorCombatAi *ai_state, u8 aggro_flag);
extern void EgEquip_ApplyActionRootMotionAndAdvance(EgActorCombatEntity *entity, EgActorCombatAi *ai_state, s32 move_mode);
extern void EgEquip_UpdateActorVerticalAndCollision(EgActorCombatEntity *entity);
extern void EgEquip_ResetActorEquipState(EgActorCombatEntity *entity, EgActorCombatAi *ai_state, s32 param_2);
extern void EgEquip_UpdateEntityVisualScale(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
extern void EgActor_SelectFlankAngle(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
extern EgActorPartnerPos *EgRender_FindNthNearestActor(EgActorCombatEntity **entity_ref, s32 slot);
extern void EgWorld_StepFloatTowards(f32 *value_ptr, f32 target, f32 speed);
extern void EgWorld_StepWrappedAngle(f32 *angle_ptr, f32 target_angle, f32 step);
extern void EgWorld_LerpStepWrappedAngleClamped(f32 *angle_ptr, f32 target_angle, f32 turn_speed, f32 min_step, f32 max_step);
extern f32 EgUtil_WrapAngle(f32 angle);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);

void EgActor_UpdateTeleportFadeSequence(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
f32 EgActor_CalcPartnerComboWeightA(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
f32 EgActor_CalcPartnerComboWeightB(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
void EgActor_StepHoverAttackMotion(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
f32 EgActor_CalcChargedSpecialWeight(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
void EgActor_StepFlankPursue(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
s32 EgActor_UpdateFlankEntityAi(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
f32 EgActor_CalcRangedMagicWeight(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
s32 EgActor_UpdateBossEntityAi(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);
s32 EgActor_UpdateHoverEntityAi(EgActorCombatEntity *entity, EgActorCombatAi *ai_state);

#endif /* EG_ACTOR_CALC_WEIGHT_ENTITY_H */
