#include "common.h"
#include "actor/attack_calc_weight.h"

void EgActor_UpdateStrafeMotion(EgActorFighter *entity, EgActorFighterAi *ai_state) {
    f32 signed_diff;

    signed_diff = EgUtil_AngleSignedDiff(
        ai_state->target_metrics.target_yaw + g_egactor_strafe_yaw_probe_offset,
        g_egcore_hud_default_scale);
    if (signed_diff < 0.0f) {
        EgWorld_StepWrappedAngle(
            &entity->yaw,
            ai_state->target_metrics.target_yaw - g_egactor_strafe_left_yaw_offset,
            entity->archetype->params->turn_rate_strafe * g_egactor_strafe_left_turn_scale);
    } else {
        EgWorld_StepWrappedAngle(
            &entity->yaw,
            ai_state->target_metrics.target_yaw + g_egactor_strafe_right_yaw_offset,
            entity->archetype->params->turn_rate_strafe * g_egactor_strafe_right_turn_scale);
    }

    ai_state->anim_id = (ai_state->target_metrics.target_dist < g_egactor_strafe_fast_dist) ? 4 : 5;
    EgField_UpdateEntityAnim(entity, ai_state->anim_id, 1);

    entity->pos_x -= entity->motion_ctrl->delta->forward * sinf(entity->yaw);
    entity->pos_z -= entity->motion_ctrl->delta->forward * CRT__cosf(entity->yaw);
    entity->pos_x -= entity->motion_ctrl->delta->strafe * CRT__cosf(entity->yaw);
    entity->pos_z += entity->motion_ctrl->delta->strafe * sinf(entity->yaw);
    entity->pos_y += entity->motion_ctrl->delta->vertical;
}

void EgActor_UpdateWarpBehindPlayer(EgActorFighter *entity, EgActorFighterAi *ai_state) {
    u32 warp_timer;
    f32 scale;

    ai_state->anim_id = 0;
    EgField_UpdateEntityAnim(entity, 0, 1);

    ai_state->aux_state.warp_timer++;
    warp_timer = ai_state->aux_state.warp_timer;
    if (warp_timer >= 24U) {
        if (warp_timer == 84U) {
            ai_state->aux_state.warp_timer = 0;
            ai_state->action_active = 0;
        }
        EgWorld_StepWrappedAngle(
            &entity->yaw,
            ai_state->target_metrics.target_yaw,
            entity->archetype->params->turn_rate_warp * g_egactor_warp_turn_scale);
        scale = ai_state->base_scale;
        entity->scale_x = scale;
        entity->scale_z = scale;
        entity->scale_y = scale;
    } else if (warp_timer < 13U) {
        ai_state->invuln_flag = 1;
        scale = (ai_state->base_scale * (f32)(s32)(12U - ai_state->aux_state.warp_timer)) / 12.0f;
        entity->scale_x = scale;
        entity->scale_z = scale;
        entity->scale_y = scale;
        if (ai_state->aux_state.warp_timer == 12U) {
            entity->pos_x = g_egfield_spawn_pos.pos_x - (sinf(g_egfield_spawn_pos.yaw) * g_egactor_warp_behind_dist);
            entity->pos_z = g_egfield_spawn_pos.pos_z - (CRT__cosf(g_egfield_spawn_pos.yaw) * g_egactor_warp_behind_dist);
            entity->yaw = g_egfield_spawn_pos.yaw;
        }
    } else {
        ai_state->invuln_flag = 1;
        scale = (ai_state->base_scale * (f32)(s32)(ai_state->aux_state.warp_timer - 12U)) / 12.0f;
        entity->scale_x = scale;
        entity->scale_z = scale;
        entity->scale_y = scale;
    }
}

void EgActor_UpdateHoverFlight(EgActorFighter *entity, EgActorFighterAi *ai_state) {
    f32 target_y;

    ai_state->anim_id = 4;
    EgField_UpdateEntityAnim(entity, 4, 1);
    EgWorld_StepWrappedAngle(&entity->yaw, ai_state->target_metrics.target_yaw, g_egactor_hover_turn_step);

    entity->pos_x -= entity->motion_ctrl->delta->forward * sinf(entity->yaw);
    entity->pos_z -= entity->motion_ctrl->delta->forward * CRT__cosf(entity->yaw);
    entity->pos_x -= entity->motion_ctrl->delta->strafe * CRT__cosf(entity->yaw);
    entity->pos_z += entity->motion_ctrl->delta->strafe * sinf(entity->yaw);
    entity->pos_y += ai_state->vel_y;

    target_y = g_egactor_player_pos_y - 500.0f;
    if (entity->pos_y > target_y + 5.0f) {
        if (ai_state->vel_y > -50.0f) {
            ai_state->vel_y -= 5.0f;
        }
    } else if (entity->pos_y < target_y - 5.0f) {
        if (ai_state->vel_y < 50.0f) {
            ai_state->vel_y += 5.0f;
        }
    } else if (ai_state->vel_y >= 5.0f) {
        ai_state->vel_y -= 5.0f;
    } else if (ai_state->vel_y <= -5.0f) {
        ai_state->vel_y += 5.0f;
    } else {
        ai_state->vel_y = 0.0f;
    }
}

void EgActor_UpdateBoundedWarpBehindPlayer(EgActorFighter *entity, EgActorFighterAi *ai_state) {
    u32 warp_timer;
    f32 scale;

    ai_state->anim_id = 0;
    ai_state->invuln_flag = 1;
    EgField_UpdateEntityAnim(entity, 0, 1);

    ai_state->aux_state.warp_timer++;
    warp_timer = ai_state->aux_state.warp_timer;
    if (warp_timer >= 24U) {
        if (warp_timer == 84U) {
            ai_state->aux_state.warp_timer = 0;
            ai_state->action_active = 0;
        }
        EgWorld_StepWrappedAngle(
            &entity->yaw,
            ai_state->target_metrics.target_yaw,
            entity->archetype->params->turn_rate_warp * g_egactor_bounded_warp_turn_scale);
        scale = ai_state->base_scale;
        entity->scale_x = scale;
        entity->scale_z = scale;
        entity->scale_y = scale;
    } else if (warp_timer < 13U) {
        scale = (ai_state->base_scale * (f32)(s32)(12U - ai_state->aux_state.warp_timer)) / 12.0f;
        entity->scale_x = scale;
        entity->scale_z = scale;
        entity->scale_y = scale;
        if (ai_state->aux_state.warp_timer == 12U) {
            entity->pos_x = g_egfield_spawn_pos.pos_x - (sinf(g_egfield_spawn_pos.yaw) * g_egactor_bounded_warp_behind_dist);
            entity->pos_z = g_egfield_spawn_pos.pos_z - (CRT__cosf(g_egfield_spawn_pos.yaw) * g_egactor_bounded_warp_behind_dist);
            if (entity->pos_x < g_egactor_bounded_warp_min_x) {
                entity->pos_x = g_egactor_bounded_warp_min_x;
            } else if (entity->pos_x > g_egactor_bounded_warp_max_x) {
                entity->pos_x = g_egactor_bounded_warp_max_x;
            }
            if (entity->pos_z < g_egactor_bounded_warp_min_z) {
                entity->pos_z = g_egactor_bounded_warp_min_z;
            } else if (entity->pos_z > g_egactor_bounded_warp_max_z) {
                entity->pos_z = g_egactor_bounded_warp_max_z;
            }
            entity->yaw = g_egfield_spawn_pos.yaw;
        }
    } else {
        scale = (ai_state->base_scale * (f32)(s32)(ai_state->aux_state.warp_timer - 12U)) / 12.0f;
        entity->scale_x = scale;
        entity->scale_z = scale;
        entity->scale_y = scale;
    }
}

void EgActor_UpdateLeapAttackFast(EgActorFighter *entity, EgActorFighterAi *ai_state) {
    EgActorMotionCtrl *motion_ctrl;

    switch (ai_state->sub_phase) {
        case 0:
            ai_state->anim_id = 28;
            EgField_UpdateEntityAnim(entity, 28, 0);
            motion_ctrl = entity->motion_ctrl;
            if (motion_ctrl->current_anim == 28 && motion_ctrl->frame >= motion_ctrl->frame_count) {
                ai_state->vel_y = 400.0f;
                ai_state->sub_phase++;
            }
            ai_state->action_active = 1;
            break;

        case 1:
            EgWorld_StepWrappedAngle(
                &entity->yaw,
                ai_state->target_metrics.target_yaw,
                entity->archetype->params->turn_rate_strafe * g_egactor_leap_fast_ascend_turn_scale);
            entity->pos_x += sinf(entity->yaw) * 80.0f;
            entity->pos_z += CRT__cosf(entity->yaw) * 80.0f;
            ai_state->anim_id = 28;
            EgField_UpdateEntityAnim(entity, 28, 0);
            ai_state->vel_y -= 20.0f;
            entity->pos_y -= ai_state->vel_y;
            if (ai_state->vel_y < 0.0f) {
                ai_state->sub_phase = 0;
                ai_state->action_state = 16;
            }
            break;

        case 100:
            EgWorld_StepWrappedAngle(
                &entity->yaw,
                ai_state->target_metrics.target_yaw,
                entity->archetype->params->turn_rate_strafe * g_egactor_leap_fast_finish_turn_scale);
            entity->pos_x += sinf(entity->yaw) * 80.0f;
            entity->pos_z += CRT__cosf(entity->yaw) * 80.0f;
            ai_state->action_state = 16;
            ai_state->sub_phase = 0;
            break;

        default:
            break;
    }
}

void EgActor_UpdateLeapAttackSlow(EgActorFighter *entity, EgActorFighterAi *ai_state) {
    EgActorMotionCtrl *motion_ctrl;

    switch (ai_state->sub_phase) {
        case 0:
            ai_state->anim_id = 28;
            EgField_UpdateEntityAnim(entity, 28, 0);
            motion_ctrl = entity->motion_ctrl;
            if (motion_ctrl->current_anim == 28 && motion_ctrl->frame >= motion_ctrl->frame_count) {
                ai_state->vel_y = 300.0f;
                ai_state->sub_phase++;
            }
            ai_state->action_active = 1;
            break;

        case 1:
            EgWorld_StepWrappedAngle(
                &entity->yaw,
                ai_state->target_metrics.target_yaw,
                entity->archetype->params->turn_rate_strafe * g_egactor_leap_slow_ascend_turn_scale);
            entity->pos_x += sinf(entity->yaw) * 50.0f;
            entity->pos_z += CRT__cosf(entity->yaw) * 50.0f;
            ai_state->anim_id = 28;
            EgField_UpdateEntityAnim(entity, 28, 0);
            ai_state->vel_y -= 10.0f;
            entity->pos_y -= ai_state->vel_y;
            if (ai_state->vel_y < 0.0f) {
                ai_state->sub_phase = 0;
                ai_state->action_state = 16;
            }
            break;

        case 100:
            EgWorld_StepWrappedAngle(
                &entity->yaw,
                ai_state->target_metrics.target_yaw,
                entity->archetype->params->turn_rate_strafe * g_egactor_leap_slow_finish_turn_scale);
            entity->pos_x += sinf(entity->yaw) * 50.0f;
            entity->pos_z += CRT__cosf(entity->yaw) * 50.0f;
            ai_state->action_state = 16;
            ai_state->sub_phase = 0;
            break;

        default:
            break;
    }
}

f32 EgActor_CalcSpecialActionWeight(EgActorFighter *entity, EgActorFighterAi *ai_state) {
    EgActorFighter *local_entity;
    EgActorTargetCoord *target_coord;
    f32 rand_bias;
    f32 delta_x;
    f32 delta_z;
    f32 dist_sq;
    f32 partner_dist;

    local_entity = entity;
    if (g_egequip_global_action_mode == 7 && ai_state->target_metrics.target_dist < g_egactor_special_stage_dist_limit) {
        rand_bias = (f32)rand() * g_egactor_special_stage_rand_scale * EG_ACTOR_INV_RAND_MAX;
        if (ai_state->target_metrics.target_dist > g_egactor_special_stage_dist_limit) {
            return rand_bias + g_egactor_special_far_bias;
        }
        return (((g_egactor_special_stage_dist_limit - ai_state->target_metrics.target_dist) /
                 g_egactor_special_stage_dist_limit) *
                1.5f) +
               rand_bias + g_egactor_special_stage_near_bias;
    }

    target_coord = EgRender_FindNthNearestActor(&local_entity, 0);
    if (target_coord != NULL) {
        delta_x = target_coord->pos_x - local_entity->pos_x;
        delta_z = target_coord->pos_z - local_entity->pos_z;
        dist_sq = (delta_x * delta_x) + (delta_z * delta_z);
        if (dist_sq < g_egactor_special_partner_range_sq) {
            partner_dist = sqrtf(dist_sq);
            ai_state->preferred_attack_slot = 11;
            rand_bias = (f32)rand() * g_egactor_special_partner_rand_scale * EG_ACTOR_INV_RAND_MAX;
            if (partner_dist > g_egactor_special_partner_dist_limit) {
                return rand_bias + g_egactor_special_far_bias;
            }
            return (((g_egactor_special_partner_dist_limit - partner_dist) /
                     g_egactor_special_partner_dist_limit) *
                    1.5f) +
                   rand_bias + g_egactor_special_partner_near_bias;
        }
    }

    if (ai_state->target_metrics.target_dist > g_egactor_special_fallback_min_dist) {
        rand_bias = (f32)rand() * g_egactor_special_fallback_rand_scale * EG_ACTOR_INV_RAND_MAX;
        if (ai_state->target_metrics.target_dist > g_egactor_special_fallback_max_dist) {
            return rand_bias + 1.0f + g_egactor_special_fallback_far_bias;
        }
        return ((ai_state->target_metrics.target_dist / g_egactor_special_fallback_min_dist) * 2.0f) +
               rand_bias + g_egactor_special_fallback_mid_bias;
    }

    return 0.0f;
}

s32 EgActor_StepAiDecisionTick(EgActorFighter *entity, EgActorFighterAi *ai_state) {
    u8 action_state;

    EgEquip_ComputeTargetGeometry(entity, &g_egfield_spawn_pos, &ai_state->target_metrics);
    if (ai_state->action_state == 0 && ai_state->action_active != 0) {
        return 0;
    }
    if (ai_state->aux_state.flags.retreat_flag != 0) {
        ai_state->action_state = 14;
        return 0;
    }
    if (EgEquip_ProcessActorDamageReaction(entity, ai_state, entity->archetype->params->aggro_flag) != 0) {
        ai_state->action_active = 1;
        return 0;
    }

    action_state = ai_state->action_state;
    if (action_state == 10 || action_state == 13) {
        if (ai_state->cooldown_timer == 0) {
            ai_state->cooldown_timer = (u8)((((u32)rand() & 0xFFFFU) * 50U) >> 16);
        }
        return 0;
    }

    EgEquip_ComputeEvadePoint(entity, &g_egfield_spawn_pos, ai_state, &ai_state->target_metrics);
    if (ai_state->cooldown_timer != 0) {
        ai_state->cooldown_timer--;
    }
    if (ai_state->decision_timer > 0.0f) {
        ai_state->decision_timer -= (f32)rand() * g_egactor_ai_timer_decay_scale * EG_ACTOR_INV_RAND_MAX;
    }

    if (ai_state->action_active == 0) {
        return 1;
    }

    action_state = ai_state->action_state;
    if (action_state == 6) {
        return 0;
    }
    if ((action_state == 8 || action_state == 16) && ai_state->sub_phase < 100) {
        return 0;
    }
    if (action_state == 1 || action_state == 9 || action_state == 15) {
        return 0;
    }

    return 1;
}

s32 EgActor_StepBossAiDecisionTick(EgActorFighter *entity, EgActorFighterAi *ai_state) {
    u8 action_state;

    EgEquip_ComputeTargetGeometry(entity, &g_egfield_spawn_pos, &ai_state->target_metrics);
    if (ai_state->action_state == 0 && ai_state->action_active != 0) {
        return 0;
    }
    if (ai_state->aux_state.flags.retreat_flag != 0) {
        ai_state->action_state = 14;
        return 0;
    }

    if (ai_state->anim_id == 23) {
        if (entity->guard_counter == 0) {
            ai_state->aggression = 0;
        } else if (ai_state->aggression != 0) {
            ai_state->aggression--;
            ai_state->invuln_flag = 1;
        } else {
            entity->guard_counter *= 10;
            ai_state->aggression = 10;
        }
    }

    if (EgEquip_ProcessActorDamageReaction(entity, ai_state, entity->archetype->params->aggro_flag) != 0) {
        ai_state->action_active = 1;
        return 0;
    }

    action_state = ai_state->action_state;
    if (action_state == 10 || action_state == 13) {
        if (ai_state->cooldown_timer == 0) {
            ai_state->cooldown_timer = (u8)((((u32)rand() & 0xFFFFU) * 50U) >> 16);
        }
        return 0;
    }

    EgEquip_ComputeEvadePoint(entity, &g_egfield_spawn_pos, ai_state, &ai_state->target_metrics);
    if (ai_state->cooldown_timer != 0) {
        ai_state->cooldown_timer--;
    }
    if (ai_state->decision_timer > 0.0f) {
        ai_state->decision_timer -= (f32)rand() * g_egactor_boss_ai_timer_decay_scale * EG_ACTOR_INV_RAND_MAX;
    }

    if (ai_state->action_active == 0) {
        return 1;
    }

    action_state = ai_state->action_state;
    if (action_state == 6) {
        return 0;
    }
    if ((action_state == 8 || action_state == 16) && ai_state->sub_phase < 100) {
        return 0;
    }
    if (action_state == 9 || action_state == 15) {
        return 0;
    }

    return 1;
}

f32 EgActor_CalcArenaTurnWeight(EgActorFighter *entity) {
    f32 neg_x_offset;
    f32 rand_bias;
    f32 angle_diff;

    neg_x_offset = -(entity->pos_x + g_egactor_arena_x_center_offset);
    rand_bias = (f32)rand() * g_egactor_arena_turn_rand_scale * EG_ACTOR_INV_RAND_MAX;
    angle_diff = EgUtil_AngleAbsDiff(g_egactor_arena_angle_limit, entity->yaw);
    if (angle_diff > g_egactor_arena_angle_limit) {
        return (neg_x_offset / g_egactor_arena_far_turn_div) + rand_bias + g_egactor_arena_far_turn_bias;
    }
    angle_diff = EgUtil_AngleAbsDiff(g_egactor_arena_angle_limit, entity->yaw);
    return (((angle_diff / g_egactor_arena_angle_limit) * neg_x_offset) / g_egactor_arena_near_turn_div) +
           rand_bias + g_egactor_arena_near_turn_bias;
}

f32 EgActor_CalcApproachAttackWeight(EgActorFighter *entity, EgActorFighterAi *ai_state) {
    f32 angle_factor;
    f32 rand_bias;

    if (EgUtil_AngleAbsDiff(ai_state->target_metrics.target_yaw, entity->yaw) > g_egactor_approach_angle_limit) {
        angle_factor = 0.0f;
    } else {
        angle_factor = (g_egactor_approach_angle_limit -
                        EgUtil_AngleAbsDiff(ai_state->target_metrics.target_yaw, entity->yaw)) /
                       g_egactor_approach_angle_limit;
    }

    rand_bias = (f32)rand() * g_egactor_approach_rand_scale * EG_ACTOR_INV_RAND_MAX;
    if (ai_state->target_metrics.target_dist > g_egactor_approach_dist_limit) {
        return angle_factor + rand_bias + g_egactor_approach_far_bias;
    }
    return (angle_factor * (ai_state->target_metrics.target_dist / g_egactor_approach_dist_limit)) +
           rand_bias + g_egactor_approach_near_bias;
}

f32 EgActor_CalcCloseRangeAttackWeight(EgActorFighter *entity, EgActorFighterAi *ai_state) {
    f32 angle_factor;
    f32 rand_bias;

    if (EgUtil_AngleAbsDiff(ai_state->target_metrics.target_yaw, entity->yaw) > g_egactor_close_angle_limit) {
        angle_factor = 0.0f;
    } else {
        angle_factor = (g_egactor_close_angle_limit -
                        EgUtil_AngleAbsDiff(ai_state->target_metrics.target_yaw, entity->yaw)) /
                       g_egactor_close_angle_limit;
    }

    rand_bias = (f32)rand() * g_egactor_close_rand_scale * EG_ACTOR_INV_RAND_MAX;
    if (ai_state->target_metrics.target_dist > g_egactor_close_dist_limit) {
        return (angle_factor * 0.0f) + rand_bias + g_egactor_close_far_bias;
    }
    return (angle_factor * ((g_egactor_close_dist_limit - ai_state->target_metrics.target_dist) /
                            g_egactor_close_dist_limit)) +
           rand_bias + g_egactor_close_near_bias;
}
