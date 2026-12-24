#include "common.h"
#include "actor/motion_calc_weight.h"

static void EgActor_ApplyMotionStep(EgActorBody *body) {
    EgActorMotionFrame *frame = body->motion_ctrl->frame;

    body->pos_x -= frame->step_z * sinf(body->yaw);
    frame = body->motion_ctrl->frame;
    body->pos_z -= frame->step_z * CRT__cosf(body->yaw);
    frame = body->motion_ctrl->frame;
    body->pos_x -= frame->step_x * CRT__cosf(body->yaw);
    frame = body->motion_ctrl->frame;
    body->pos_z += frame->step_x * sinf(body->yaw);
    frame = body->motion_ctrl->frame;
    body->pos_y += frame->step_y;
}

static void EgActor_IntegrateVelocity2D(EgActorBody *body, EgActorAiDetail *ai_detail) {
    ai_detail->vel_x += sinf(ai_detail->move_yaw);
    if (ai_detail->vel_x < -20.0f) {
        ai_detail->vel_x = -20.0f;
    }
    if (20.0f < ai_detail->vel_x) {
        ai_detail->vel_x = 20.0f;
    }

    ai_detail->vel_z += CRT__cosf(ai_detail->move_yaw);
    if (ai_detail->vel_z < -20.0f) {
        ai_detail->vel_z = -20.0f;
    }
    if (20.0f < ai_detail->vel_z) {
        ai_detail->vel_z = 20.0f;
    }

    body->pos_x += ai_detail->vel_x;
    body->pos_z += ai_detail->vel_z;
}

void EgActor_ResetSlotTables(void) {
    s32 i;
    s32 j;

    for (i = 0; i < EG_ACTOR_SLOT_MASK_COUNT; i += 1) {
        for (j = 15; j >= 0; j -= 1) {
            g_egactor_slot_masks_a[i].words[j] = 0U;
        }
        for (j = 15; j >= 0; j -= 1) {
            g_egactor_slot_masks_b[i].words[j] = 0U;
        }
    }
    for (i = 127; i >= 0; i -= 1) {
        g_egactor_lookup_table_a[i] = -1;
    }
    for (i = 79; i >= 0; i -= 1) {
        g_egactor_lookup_table_b[i] = -1;
    }
}

void EgActor_StepChaseMotion(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBody *body = (EgActorBody *)entity;
    EgActorAiDetail *ai_detail = (EgActorAiDetail *)ai_state;

    ai_detail->action_id = 4U;
    EgField_UpdateEntityAnim(entity, 4U, 1);
    EgWorld_StepWrappedAngle(&body->yaw, ai_detail->target_yaw, g_egactor_chase_turn_rate);
    EgActor_ApplyMotionStep(body);
}

void EgActor_StepPatrolMotion(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBody *body = (EgActorBody *)entity;

    EgWorld_StepWrappedAngle(&body->yaw, g_egactor_patrol_target_yaw, body->profile->stats->turn_rate * g_egactor_patrol_turn_scale);
    ai_state->action_id = 4U;
    EgField_UpdateEntityAnim(entity, 4U, 1);
    EgActor_ApplyMotionStep(body);
}

void EgActor_StepApproachMotion(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBody *body = (EgActorBody *)entity;
    EgActorAiDetail *ai_detail = (EgActorAiDetail *)ai_state;

    EgWorld_StepWrappedAngle(&body->yaw, ai_detail->target_yaw, body->profile->stats->turn_rate * g_egactor_approach_turn_scale);
    if (ai_detail->distance < g_egactor_run_dist_threshold) {
        ai_detail->action_id = 4U;
    } else {
        ai_detail->action_id = 5U;
    }
    EgField_UpdateEntityAnim(entity, (u32)ai_detail->action_id, 1);
    EgActor_ApplyMotionStep(body);
}

void EgActor_StepStrafeMotionA(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBody *body = (EgActorBody *)entity;
    EgActorAiDetail *ai_detail = (EgActorAiDetail *)ai_state;
    f32 turn_scale = g_egactor_strafe_turn_scale_a;

    ai_detail->action_id = 0U;
    EgField_UpdateEntityAnim(entity, 0U, 1);
    EgWorld_StepWrappedAngle(&body->yaw, ai_detail->target_yaw, body->profile->stats->turn_rate * turn_scale);
    EgWorld_LerpStepWrappedAngleClamped(&ai_detail->move_yaw, ai_detail->target_yaw, body->profile->stats->turn_rate * turn_scale, turn_scale, g_egactor_strafe_yaw_offset_a);
    EgActor_IntegrateVelocity2D(body, ai_detail);
}

void EgActor_StepStrafeMotionB(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBody *body = (EgActorBody *)entity;
    EgActorAiDetail *ai_detail = (EgActorAiDetail *)ai_state;
    f32 turn_scale = g_egactor_strafe_turn_scale_b;
    f32 yaw_offset = g_egactor_strafe_yaw_offset_b;

    ai_detail->action_id = 0U;
    EgField_UpdateEntityAnim(entity, 0U, 1);
    EgWorld_StepWrappedAngle(&body->yaw, ai_detail->target_yaw, body->profile->stats->turn_rate * turn_scale);
    EgWorld_LerpStepWrappedAngleClamped(&ai_detail->move_yaw, ai_detail->target_yaw + yaw_offset, body->profile->stats->turn_rate * turn_scale, turn_scale, yaw_offset);
    EgActor_IntegrateVelocity2D(body, ai_detail);
}

void EgActor_StepOrbitMotion(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBody *body = (EgActorBody *)entity;
    EgActorAiDetail *ai_detail = (EgActorAiDetail *)ai_state;
    f32 angle_delta = EgUtil_AngleSignedDiff(ai_detail->target_yaw + g_egactor_orbit_yaw_offset, g_egfield_spawn_pos.yaw);

    if (angle_delta < 0.0f) {
        ai_detail->action_id = 2U;
    } else {
        ai_detail->action_id = 3U;
    }
    EgField_UpdateEntityAnim(entity, (u32)ai_detail->action_id, 1);
    EgWorld_StepWrappedAngle(&body->yaw, ai_detail->target_yaw, body->profile->stats->turn_rate * g_egactor_orbit_turn_scale);
    EgActor_ApplyMotionStep(body);
}

void EgActor_SelectNextAiState(EgActorEntity *entity, EgActorAiState *ai_state, const EgActorWeightCallback *weight_table) {
    EgActorAiDetail *ai_detail = (EgActorAiDetail *)ai_state;
    f32 best_weight = 0.0f;
    s32 best_state = 0;
    s32 i;
    u8 current_state;

    for (i = 0; i < EG_ACTOR_AI_STATE_COUNT; i += 1) {
        EgActorWeightCallback callback = weight_table[i];
        f32 weight = (callback != NULL) ? callback(entity, ai_state) : 0.0f;

        current_state = ai_detail->state_mode;
        if (i == (s32)current_state && 0.0f < weight) {
            weight += ai_detail->hysteresis_bonus;
        }
        if (best_weight < weight) {
            best_weight = weight;
            best_state = i;
        }
    }

    if ((s32)current_state != best_state) {
        ai_detail->state_mode = (u8)best_state;
        ai_detail->phase_active = 0U;
        ai_detail->hysteresis_bonus = (((f32)rand() * 0.5f) * (1.0f / 2147483648.0f)) + 0.5f;
        current_state = ai_detail->state_mode;
    }

    if (current_state == 6U) {
        ai_detail->attack_slot = ai_detail->preferred_attack_slot;
    }
    if (current_state == 9U) {
        u32 roll;

        ai_detail->action_id = ai_detail->evade_action_id;
        roll = (u32)rand() & 0xFFFFU;
        ai_detail->cooldown_timer = (u8)((roll * 100U) >> 16);
    }
}

f32 EgActor_CalcAggroWeightC(EgActorEntity *entity, EgActorAiState *ai_state) {
    f32 jitter;
    f32 aggression;

    (void)entity;
    if (ai_state->aggression == 0) {
        return 0.0f;
    }

    jitter = ((f32)rand() * g_egactor_aggro_scale_c) * (1.0f / 2147483648.0f);
    aggression = (f32)ai_state->aggression;
    if (480.0f < aggression) {
        return (jitter + 0.0f) + g_egactor_aggro_high_bias_c;
    }
    return (((480.0f - aggression) / 480.0f) + jitter) + g_egactor_aggro_low_bias_c;
}

f32 EgActor_CalcNearAggroWeight(EgActorEntity *entity, EgActorAiState *ai_state) {
    f32 jitter;
    f32 distance;
    f32 dist_limit;

    (void)entity;
    if (ai_state->aggression == 0) {
        return 0.0f;
    }

    jitter = ((f32)rand() * g_egactor_near_aggro_rand_scale) * (1.0f / 2147483648.0f);
    distance = ai_state->distance;
    dist_limit = g_egactor_near_aggro_dist_limit;
    if (dist_limit < distance) {
        return (jitter + 0.0f) + g_egactor_near_aggro_far_bias;
    }
    return ((((dist_limit - distance) / dist_limit) * 0.5f) + jitter) + g_egactor_near_aggro_near_bias;
}

f32 EgActor_CalcFarAggroWeight(EgActorEntity *entity, EgActorAiState *ai_state) {
    f32 jitter;
    f32 distance;
    f32 dist_limit;

    (void)entity;
    if (ai_state->aggression == 0) {
        return 0.0f;
    }

    jitter = ((f32)rand() * g_egactor_far_aggro_rand_scale) * (1.0f / 2147483648.0f);
    distance = ai_state->distance;
    dist_limit = g_egactor_far_aggro_dist_limit;
    if (dist_limit < distance) {
        return (jitter + 0.5f) + g_egactor_far_aggro_far_bias;
    }
    return ((((distance / dist_limit) * 0.5f) + jitter) + g_egactor_far_aggro_near_bias);
}

void EgActor_UpdateGuardTransition(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBody *body = (EgActorBody *)entity;
    EgActorAiDetail *ai_detail = (EgActorAiDetail *)ai_state;

    if (ai_detail->ground_y < body->pos_y) {
        ai_detail->ground_y = body->pos_y;
    }
    if (EgScript_UpdateAerialDiveAttack(entity, ai_state) != 0) {
        EgCore_TriggerEntityAttachment(entity, 6);
        if (ai_detail->guard_timer <= 0) {
            ai_detail->state_mode = 0xDU;
            ai_detail->action_id = 9U;
        } else if (ai_detail->action_id < 0x18U) {
            ai_detail->state_mode = 5U;
            ai_detail->action_id = (u8)EgEquip_ResolveMotionDirection(entity, ai_state, (f64)ai_detail->target_yaw);
        } else {
            ai_detail->state_mode = 0xBU;
            ai_detail->action_id += 1U;
        }
    }
    if (ai_detail->action_id != 0x17U) {
        ai_detail->step_flags = 0xAU;
    }
}

void EgActor_UpdateComboAttack(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBody *body = (EgActorBody *)entity;
    EgActorAiDetail *ai_detail = (EgActorAiDetail *)ai_state;
    EgActorStatsDetail *stats = body->profile->stats;
    MotionCalcWeightEgActorMotionCtrl *motion_ctrl;

    ai_detail->action_id = stats->attacks[ai_detail->attack_slot].action_id;
    EgEquip_ApplyDefaultMotionStep(entity, ai_state, (f64)(stats->action_rate * g_egactor_combo_speed_scale));

    motion_ctrl = body->motion_ctrl;
    if (motion_ctrl->current_action == ai_detail->action_id && motion_ctrl->frame_index >= motion_ctrl->frame_count) {
        ai_detail->pending_action = 0x17;
        ai_detail->cooldown_timer = body->profile->stats->attacks[ai_detail->attack_slot].cooldown;
        ai_detail->state_mode = 3U;
        ai_detail->sub_state = 0U;
    }
}

f32 EgActor_CalcFacingWeight(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBody *body = (EgActorBody *)entity;
    EgActorAiDetail *ai_detail = (EgActorAiDetail *)ai_state;
    f32 distance = ai_detail->distance;
    f32 angle_limit = g_egactor_facing_angle_limit;
    f32 jitter = ((f32)rand() * g_egactor_facing_rand_scale) * (1.0f / 2147483648.0f);
    f32 angle_diff = EgUtil_AngleAbsDiff(ai_detail->target_yaw, body->yaw);

    if (angle_limit < angle_diff) {
        return (((distance * 0.0f) / g_egactor_facing_far_divisor) + jitter) + g_egactor_facing_far_bias;
    }
    angle_diff = EgUtil_AngleAbsDiff(ai_detail->target_yaw, body->yaw);
    return (((((angle_limit - angle_diff) / angle_limit) * distance) / g_egactor_facing_near_divisor) + jitter) + g_egactor_facing_near_bias;
}
