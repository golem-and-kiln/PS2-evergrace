#include "common.h"
#include "actor/calc_weight_entity.h"

void EgActor_UpdateTeleportFadeSequence(EgActorCombatEntity *entity, EgActorCombatAi *ai_state) {
    s32 i;
    EgActorAnimState *motion_ctrl;
    f32 fade_rgb;
    f32 fade_alpha;
    f32 rand_x;
    f32 rand_z;
    f32 delta_x;
    f32 delta_z;
    f32 dist_sq;
    f32 inv_scale;

    ai_state->invuln_flag = 1;
    ai_state->action_active = 1;
    for (i = 6; i >= 0; i--) {
        entity->archetype->params->resist_flags[i] = 2;
    }

    switch (ai_state->sub_phase) {
        case 0:
            if (ai_state->anim_id >= 2) {
                ai_state->anim_id = (u8)EgEquip_SelectMotionParity(ai_state);
            }
            EgField_UpdateEntityAnim(entity, ai_state->anim_id, 1);
            ai_state->charge_timer++;
            if ((s32)ai_state->charge_timer > (s32)((u32)entity->archetype->params->cast_windup_half_frames * 2U)) {
                ai_state->sub_phase = 1;
            }
            break;

        case 1:
            EgField_UpdateEntityAnimAlt(entity, 60, 1);
            EgEquip_ApplyActionRootMotionAndAdvance(entity, ai_state, 0);
            motion_ctrl = entity->motion_ctrl;
            fade_rgb = 128.0f - ((128.0f * (f32)motion_ctrl->frame) / (f32)motion_ctrl->frame_count);
            fade_alpha = 127.0f - ((127.0f * (f32)motion_ctrl->frame) / (f32)motion_ctrl->frame_count);
            entity->color_r = fade_rgb;
            entity->color_g = fade_rgb;
            entity->color_b = fade_rgb;
            entity->color_a = fade_alpha;
            if (motion_ctrl->current_anim == 60 && motion_ctrl->frame >= motion_ctrl->frame_count) {
                ai_state->sub_phase = 2;
                rand_x = 1.0f - ((f32)rand() * EG_ACTOR_W5_INV_HALF_RAND);
                entity->pos_x = g_egfield_spawn_pos.pos_x + (ai_state->patrol_radius * rand_x);
                rand_z = 1.0f - ((f32)rand() * EG_ACTOR_W5_INV_HALF_RAND);
                entity->pos_z = g_egfield_spawn_pos.pos_z + (ai_state->patrol_radius * rand_z);

                delta_x = entity->pos_x - (-64000.0f);
                delta_z = entity->pos_z - (-32000.0f);
                dist_sq = (delta_x * delta_x) + (delta_z * delta_z);
                if (dist_sq > g_egactor_teleport_arena_radius_sq) {
                    inv_scale = g_egactor_teleport_arena_radius / sqrtf(dist_sq);
                    entity->pos_z = (delta_z * inv_scale) + (-32000.0f);
                    entity->pos_x = (delta_x * inv_scale) + (-64000.0f);
                }
                entity->yaw = atan2f(
                    g_egfield_spawn_pos.pos_x - entity->pos_x,
                    g_egfield_spawn_pos.pos_z - entity->pos_z);
            }
            break;

        case 2:
            EgField_UpdateEntityAnimAlt(entity, 61, 1);
            EgEquip_ApplyActionRootMotionAndAdvance(entity, ai_state, 0);
            motion_ctrl = entity->motion_ctrl;
            fade_rgb = ((f32)motion_ctrl->frame * 128.0f) / (f32)motion_ctrl->frame_count;
            fade_alpha = ((f32)motion_ctrl->frame * 127.0f) / (f32)motion_ctrl->frame_count;
            entity->color_r = fade_rgb;
            entity->color_g = fade_rgb;
            entity->color_b = fade_rgb;
            entity->color_a = fade_alpha;
            if (motion_ctrl->current_anim == 61 && motion_ctrl->frame >= motion_ctrl->frame_count) {
                for (i = 6; i >= 0; i--) {
                    entity->archetype->params->resist_flags[i] = ai_state->aux_ext.saved_resist[i];
                }
                ai_state->action_active = 0;
            }
            break;

        default:
            break;
    }
}

f32 EgActor_CalcPartnerComboWeightA(EgActorCombatEntity *entity, EgActorCombatAi *ai_state) {
    EgActorCombatEntity *local_entity;
    EgActorPartnerPos *partner_pos;
    f32 angle_factor;
    f32 rand_bias;
    f32 delta_x;
    f32 delta_z;
    f32 dist_sq;
    f32 partner_dist;

    local_entity = entity;
    if (g_egequip_global_action_mode == 7 && ai_state->target_metrics.target_dist < g_egactor_combo_a_stage_dist_limit) {
        if (EgUtil_AngleAbsDiff(ai_state->target_metrics.target_yaw, local_entity->yaw) > g_egactor_combo_a_angle_limit) {
            angle_factor = 0.0f;
        } else {
            angle_factor = (g_egactor_combo_a_angle_limit -
                            EgUtil_AngleAbsDiff(ai_state->target_metrics.target_yaw, local_entity->yaw)) /
                           g_egactor_combo_a_angle_limit;
        }
        rand_bias = (f32)rand() * g_egactor_combo_a_stage_rand_scale * EG_ACTOR_W5_INV_RAND_MAX;
        if (ai_state->target_metrics.target_dist > g_egactor_combo_a_stage_dist_b) {
            return (angle_factor * 0.5f) + rand_bias + g_egactor_combo_a_stage_far_bias;
        }
        return (angle_factor *
                (((g_egactor_combo_a_stage_dist_b - ai_state->target_metrics.target_dist) /
                  g_egactor_combo_a_stage_dist_b) +
                 0.5f)) +
               rand_bias + g_egactor_combo_a_stage_near_bias;
    }

    partner_pos = EgRender_FindNthNearestActor(&local_entity, 0);
    if (partner_pos != NULL) {
        delta_x = partner_pos->pos_x - local_entity->pos_x;
        delta_z = partner_pos->pos_z - local_entity->pos_z;
        dist_sq = (delta_x * delta_x) + (delta_z * delta_z);
        if (dist_sq < g_egactor_combo_a_partner_range_sq) {
            partner_dist = sqrtf(dist_sq);
            ai_state->limit_min.slot.preferred_attack_slot = 11;
            rand_bias = (f32)rand() * g_egactor_combo_a_partner_rand_scale * EG_ACTOR_W5_INV_RAND_MAX;
            if (partner_dist > g_egactor_combo_a_partner_dist_limit) {
                return rand_bias + 0.5f + g_egactor_combo_a_partner_far_bias;
            }
            return (((g_egactor_combo_a_partner_dist_limit - partner_dist) /
                     g_egactor_combo_a_partner_dist_limit) +
                    0.5f) +
                   rand_bias + g_egactor_combo_a_partner_near_bias;
        }
    }

    if (ai_state->target_metrics.target_dist > g_egactor_combo_a_fallback_min_dist) {
        rand_bias = (f32)rand() * g_egactor_combo_a_fallback_rand_scale * EG_ACTOR_W5_INV_RAND_MAX;
        if (ai_state->target_metrics.target_dist > g_egactor_combo_a_fallback_max_dist) {
            return rand_bias + 1.0f + g_egactor_combo_a_fallback_far_bias;
        }
        return ((ai_state->target_metrics.target_dist / g_egactor_combo_a_fallback_min_dist) * 2.0f) +
               rand_bias + g_egactor_combo_a_fallback_mid_bias;
    }

    return 0.0f;
}

f32 EgActor_CalcPartnerComboWeightB(EgActorCombatEntity *entity, EgActorCombatAi *ai_state) {
    EgActorCombatEntity *local_entity;
    EgActorPartnerPos *partner_pos;
    f32 angle_factor;
    f32 rand_bias;
    f32 delta_x;
    f32 delta_z;
    f32 dist_sq;
    f32 partner_dist;

    local_entity = entity;
    if (g_egequip_global_action_mode == 7 && ai_state->target_metrics.target_dist < g_egactor_combo_b_stage_dist_limit) {
        if (EgUtil_AngleAbsDiff(ai_state->target_metrics.target_yaw, local_entity->yaw) > g_egactor_combo_b_angle_limit) {
            angle_factor = 0.0f;
        } else {
            angle_factor = (g_egactor_combo_b_angle_limit -
                            EgUtil_AngleAbsDiff(ai_state->target_metrics.target_yaw, local_entity->yaw)) /
                           g_egactor_combo_b_angle_limit;
        }
        rand_bias = (f32)rand() * g_egactor_combo_b_stage_rand_scale * EG_ACTOR_W5_INV_RAND_MAX;
        if (ai_state->target_metrics.target_dist > g_egactor_combo_b_stage_dist_b) {
            return (angle_factor * 0.5f) + rand_bias + g_egactor_combo_b_stage_far_bias;
        }
        return (angle_factor *
                (((g_egactor_combo_b_stage_dist_b - ai_state->target_metrics.target_dist) /
                  g_egactor_combo_b_stage_dist_b) +
                 0.5f)) +
               rand_bias + g_egactor_combo_b_stage_near_bias;
    }

    partner_pos = EgRender_FindNthNearestActor(&local_entity, 0);
    if (partner_pos != NULL) {
        delta_x = partner_pos->pos_x - local_entity->pos_x;
        delta_z = partner_pos->pos_z - local_entity->pos_z;
        dist_sq = (delta_x * delta_x) + (delta_z * delta_z);
        if (dist_sq < g_egactor_combo_b_partner_range_sq) {
            partner_dist = sqrtf(dist_sq);
            ai_state->limit_min.slot.preferred_attack_slot = 11;
            rand_bias = (f32)rand() * g_egactor_combo_b_partner_rand_scale * EG_ACTOR_W5_INV_RAND_MAX;
            if (partner_dist > g_egactor_combo_b_partner_dist_limit) {
                return rand_bias + 0.5f + g_egactor_combo_b_partner_far_bias;
            }
            return (((g_egactor_combo_b_partner_dist_limit - partner_dist) /
                     g_egactor_combo_b_partner_dist_limit) +
                    0.5f) +
                   rand_bias + g_egactor_combo_b_partner_near_bias;
        }
    }

    if (ai_state->target_metrics.target_dist > g_egactor_combo_b_fallback_min_dist) {
        rand_bias = (f32)rand() * g_egactor_combo_b_fallback_rand_scale * EG_ACTOR_W5_INV_RAND_MAX;
        if (ai_state->target_metrics.target_dist > g_egactor_combo_b_fallback_max_dist) {
            return rand_bias + 1.0f + g_egactor_combo_b_fallback_far_bias;
        }
        return ((ai_state->target_metrics.target_dist / g_egactor_combo_b_fallback_min_dist) * 2.0f) +
               rand_bias + g_egactor_combo_b_fallback_mid_bias;
    }

    return 0.0f;
}

void EgActor_StepHoverAttackMotion(EgActorCombatEntity *entity, EgActorCombatAi *ai_state) {
    u8 attack_slot;
    EgActorAttackSpec *attack_spec;
    EgActorAnimState *motion_ctrl;

    attack_slot = ai_state->attack_slot;
    ai_state->anim_id = entity->archetype->params->attacks[attack_slot].anim_id;
    EgField_UpdateEntityAnim(entity, ai_state->anim_id, 0);

    attack_slot = ai_state->attack_slot;
    if (attack_slot < 2) {
        EgWorld_LerpStepWrappedAngleClamped(
            &ai_state->aux_ext.motion.move_yaw,
            ai_state->target_metrics.target_yaw,
            entity->archetype->params->turn_rate_strafe * g_egactor_hover_atk_yaw_speed,
            g_egactor_hover_atk_yaw_speed,
            g_egactor_hover_atk_yaw_limit);

        attack_spec = &entity->archetype->params->attacks[ai_state->attack_slot];
        if (ai_state->target_metrics.target_dist < attack_spec->min_dist) {
            ai_state->vel_x -= sinf(ai_state->target_metrics.target_yaw);
            if (ai_state->vel_x < -20.0f) {
                ai_state->vel_x = -20.0f;
            }
            if (ai_state->vel_x > 20.0f) {
                ai_state->vel_x = 20.0f;
            }
            ai_state->vel_z -= CRT__cosf(ai_state->target_metrics.target_yaw);
            if (ai_state->vel_z < -20.0f) {
                ai_state->vel_z = -20.0f;
            }
            if (ai_state->vel_z > 20.0f) {
                ai_state->vel_z = 20.0f;
            }
        } else if (ai_state->target_metrics.target_dist > attack_spec->max_dist) {
            ai_state->vel_x += sinf(ai_state->target_metrics.target_yaw);
            if (ai_state->vel_x < -20.0f) {
                ai_state->vel_x = -20.0f;
            }
            if (ai_state->vel_x > 20.0f) {
                ai_state->vel_x = 20.0f;
            }
            ai_state->vel_z += CRT__cosf(ai_state->target_metrics.target_yaw);
            if (ai_state->vel_z < -20.0f) {
                ai_state->vel_z = -20.0f;
            }
            if (ai_state->vel_z > 20.0f) {
                ai_state->vel_z = 20.0f;
            }
        } else {
            if (ai_state->vel_x > 1.0f) {
                ai_state->vel_x -= 1.0f;
            } else if (ai_state->vel_x < -1.0f) {
                ai_state->vel_x += 1.0f;
            } else {
                ai_state->vel_x = 0.0f;
            }
            if (ai_state->vel_z > 1.0f) {
                ai_state->vel_z -= 1.0f;
            } else if (ai_state->vel_z < -1.0f) {
                ai_state->vel_z += 1.0f;
            } else {
                ai_state->vel_z = 0.0f;
            }
        }
    } else if (attack_slot < 4) {
        EgWorld_StepWrappedAngle(
            &entity->yaw,
            ai_state->target_metrics.target_yaw,
            entity->archetype->params->turn_rate_strafe * g_egactor_hover_atk_turn_scale);
        if (ai_state->vel_x > 1.0f) {
            ai_state->vel_x -= 1.0f;
        } else if (ai_state->vel_x < -1.0f) {
            ai_state->vel_x += 1.0f;
        } else {
            ai_state->vel_x = 0.0f;
        }
        if (ai_state->vel_z > 1.0f) {
            ai_state->vel_z -= 1.0f;
        } else if (ai_state->vel_z < -1.0f) {
            ai_state->vel_z += 1.0f;
        } else {
            ai_state->vel_z = 0.0f;
        }
    }

    entity->pos_x += ai_state->vel_x;
    entity->pos_z += ai_state->vel_z;

    motion_ctrl = entity->motion_ctrl;
    if (motion_ctrl->current_anim == ai_state->anim_id && motion_ctrl->frame >= motion_ctrl->frame_count) {
        ai_state->action_active = 0;
        ai_state->cooldown_timer = entity->archetype->params->attacks[ai_state->attack_slot].recovery_cooldown;
    }
}

f32 EgActor_CalcChargedSpecialWeight(EgActorCombatEntity *entity, EgActorCombatAi *ai_state) {
    EgActorCombatEntity *local_entity;
    EgActorPartnerPos *partner_pos;
    f32 rand_charge;
    f32 angle_factor;
    f32 charge_factor;
    f32 rand_bias;
    f32 delta_x;
    f32 delta_z;
    f32 dist_sq;
    f32 partner_dist;

    local_entity = entity;
    if (g_egequip_global_action_mode == 7 &&
        ai_state->target_metrics.target_dist < g_egactor_charged_stage_dist_limit &&
        (ai_state->ai_flags & 0x400U) != 0U) {
        ai_state->limit_min.slot.preferred_attack_slot = 10;
        rand_charge = (f32)rand() * g_egactor_charged_stage_charge_rand * EG_ACTOR_W5_INV_RAND_MAX;
        ai_state->mode_data.aggro_charge += ((f32)local_entity->archetype->params->magic_affinity / 100.0f) + rand_charge;

        if (EgUtil_AngleAbsDiff(ai_state->target_metrics.target_yaw, local_entity->yaw) > g_egactor_charged_angle_limit) {
            angle_factor = 0.0f;
        } else {
            angle_factor = (g_egactor_charged_angle_limit -
                            EgUtil_AngleAbsDiff(ai_state->target_metrics.target_yaw, local_entity->yaw)) /
                           g_egactor_charged_angle_limit;
        }
        charge_factor = ((f32)local_entity->archetype->params->magic_affinity / 200.0f) +
                        (ai_state->mode_data.aggro_charge / 30.0f);
        rand_bias = (f32)rand() * g_egactor_charged_stage_rand_scale * EG_ACTOR_W5_INV_RAND_MAX;
        if (ai_state->target_metrics.target_dist > g_egactor_charged_stage_dist_b) {
            return ((angle_factor * 0.5f) * charge_factor) + rand_bias + g_egactor_charged_stage_far_bias;
        }
        return ((angle_factor *
                 (((g_egactor_charged_stage_dist_b - ai_state->target_metrics.target_dist) /
                   g_egactor_charged_stage_dist_b) +
                  0.5f)) *
                charge_factor) +
               rand_bias + g_egactor_charged_stage_near_bias;
    }

    if ((ai_state->ai_flags & 0x800U) != 0U) {
        partner_pos = EgRender_FindNthNearestActor(&local_entity, 0);
        if (partner_pos != NULL) {
            delta_x = partner_pos->pos_x - local_entity->pos_x;
            delta_z = partner_pos->pos_z - local_entity->pos_z;
            dist_sq = (delta_x * delta_x) + (delta_z * delta_z);
            if (dist_sq < g_egactor_charged_partner_range_sq) {
                partner_dist = sqrtf(dist_sq);
                ai_state->limit_min.slot.preferred_attack_slot = 11;
                rand_charge = (f32)rand() * g_egactor_charged_partner_rand_scale * EG_ACTOR_W5_INV_RAND_MAX;
                ai_state->mode_data.aggro_charge +=
                    ((f32)local_entity->archetype->params->magic_affinity / 100.0f) + rand_charge;
                charge_factor = (ai_state->mode_data.aggro_charge / 30.0f) +
                                ((f32)local_entity->archetype->params->magic_affinity / 200.0f);
                rand_bias = (f32)rand() * g_egactor_charged_partner_rand_scale * EG_ACTOR_W5_INV_RAND_MAX;
                if (partner_dist > g_egactor_charged_partner_dist_limit) {
                    return (charge_factor * 0.5f) + rand_bias + g_egactor_charged_partner_far_bias;
                }
                return ((((g_egactor_charged_partner_dist_limit - partner_dist) /
                          g_egactor_charged_partner_dist_limit) +
                         0.5f) *
                        charge_factor) +
                       rand_bias + g_egactor_charged_partner_near_bias;
            }
        }
    }

    ai_state->mode_data.aggro_charge = 0.0f;
    return ai_state->mode_data.aggro_charge;
}

void EgActor_StepFlankPursue(EgActorCombatEntity *entity, EgActorCombatAi *ai_state) {
    u32 roll;
    f32 turn_diff;
    f32 flank_yaw;

    EgEquip_UpdateEntityVisualScale(entity, ai_state);
    ai_state->anim_id = 4;

    if (ai_state->blocked_flag != 0) {
        roll = (((u32)rand() & 0xFFFFU) * 20U) >> 16;
        if (roll == 0U) {
            ai_state->action_state = 4;
            EgActor_SelectFlankAngle(entity, ai_state);
        } else {
            turn_diff = EgUtil_WrapAngle(entity->yaw - entity->prev_yaw);
            if ((turn_diff > 0.0f && turn_diff > g_egactor_flank_turn_pos_thresh) ||
                (turn_diff <= 0.0f && (-turn_diff) > g_egactor_flank_turn_neg_thresh)) {
                if (turn_diff < 0.0f) {
                    entity->yaw = EgUtil_WrapAngle(entity->yaw + g_egactor_flank_turn_pos_step);
                } else {
                    entity->yaw = EgUtil_WrapAngle(entity->yaw - g_egactor_flank_turn_neg_step);
                }
                EgField_UpdateEntityAnim(entity, 5, 1);
            } else {
                EgEquip_ApplyActionRootMotionAndAdvance(entity, ai_state, 1);
            }
        }
    } else {
        flank_yaw = EgUtil_WrapAngle(ai_state->target_metrics.target_yaw + g_egactor_flank_pursue_yaw_offset);
        EgWorld_StepWrappedAngle(
            &entity->yaw,
            flank_yaw,
            entity->archetype->params->turn_rate_warp * g_egactor_flank_pursue_turn_scale);
        EgEquip_ApplyActionRootMotionAndAdvance(entity, ai_state, 1);
    }

    if (ai_state->target_metrics.target_dist > g_egactor_flank_pursue_max_dist) {
        ai_state->action_state = 1;
    }
}

s32 EgActor_UpdateFlankEntityAi(EgActorCombatEntity *entity, EgActorCombatAi *ai_state) {
    u8 action_state;
    EgActorAnimState *motion_ctrl;
    f32 abs_prev_yaw;

    if (EgEquip_ReturnZero(entity, ai_state) != 0) {
        return 0;
    }
    if (ai_state->action_state == 0xFF) {
        return 0;
    }

    if (ai_state->action_state == 13) {
        entity->state_timer_a = 0;
        entity->guard_counter = 0;
    } else {
        EgEquip_ComputeTargetGeometry(entity, &g_egfield_spawn_pos, &ai_state->target_metrics);
        EgEquip_ComputeEvadePoint(entity, &g_egfield_spawn_pos, ai_state, &ai_state->target_metrics);
        if (ai_state->action_state != 0) {
            if (EgEquip_ProcessActorDamageReaction(entity, ai_state, entity->archetype->params->aggro_flag) != 0) {
                ai_state->action_active = 1;
            } else {
                action_state = ai_state->action_state;
                if (action_state != 10 && action_state != 13 &&
                    action_state >= 2 && action_state != 3 && action_state != 4) {
                    ai_state->action_state = 1;
                }
            }
        }
    }

    FlushCache(0);
    g_egactor_flank_state_table[ai_state->action_state](entity, ai_state);

    if (ai_state->action_state == 13) {
        motion_ctrl = entity->motion_ctrl;
        if (motion_ctrl->current_anim == 9 && (s32)motion_ctrl->frame_count < (s32)motion_ctrl->frame + 2) {
            EgEquip_ResetActorEquipState(entity, ai_state, 0);
            return 0;
        }
        return 1;
    }

    EgField_UpdateAndResolveCollisions(entity, &entity->ground_probe, entity->col_radius, entity->col_height);
    abs_prev_yaw = (entity->prev_yaw >= 0.0f) ? entity->prev_yaw : -entity->prev_yaw;
    ai_state->blocked_flag = (abs_prev_yaw < g_egactor_wall_turn_thresh) ? 1 : 0;
    return 1;
}

f32 EgActor_CalcRangedMagicWeight(EgActorCombatEntity *entity, EgActorCombatAi *ai_state) {
    EgActorCombatEntity *local_entity;
    EgActorPartnerPos *partner_pos;
    f32 rand_bias;
    f32 dist_term;
    u8 magic_affinity;
    f32 affinity_scale;
    f32 yaw_diff;
    f32 angle_term;
    f32 delta_x;
    f32 delta_z;

    local_entity = entity;
    if (g_egequip_global_action_mode == 7 && ai_state->target_metrics.target_dist < g_egactor_magic_stage_dist_limit) {
        ai_state->limit_min.slot.preferred_attack_slot = 10;
        rand_bias = ((f32)rand() * 20.0f * EG_ACTOR_W5_INV_RAND_MAX) + 20.0f;
        dist_term = ((g_egactor_magic_stage_dist_limit - ai_state->target_metrics.target_dist) * 30.0f) /
                    g_egactor_magic_stage_dist_limit;

        magic_affinity = local_entity->archetype->params->magic_affinity;
        affinity_scale = (f32)(magic_affinity +
                               (u8)((((u32)rand() & 0xFFFFU) * (u32)(100U - magic_affinity)) >> 16));

        yaw_diff = ai_state->target_metrics.target_yaw - local_entity->yaw;
        if (yaw_diff > 0.0f) {
            angle_term = ((g_egactor_magic_yaw_pos_limit - yaw_diff) * 30.0f) / g_egactor_magic_yaw_pos_limit;
        } else {
            angle_term = ((yaw_diff + g_egactor_magic_yaw_neg_limit) * 30.0f) / g_egactor_magic_yaw_neg_limit;
        }
        return ((rand_bias + angle_term + dist_term) * affinity_scale) / 100.0f;
    }

    partner_pos = EgRender_FindNthNearestActor(&local_entity, 0);
    if (partner_pos != NULL) {
        delta_x = partner_pos->pos_x - local_entity->pos_x;
        delta_z = partner_pos->pos_z - local_entity->pos_z;
        if ((delta_x * delta_x) + (delta_z * delta_z) < g_egactor_magic_partner_range_sq) {
            ai_state->limit_min.slot.preferred_attack_slot = 11;
            return ((f32)rand() * 50.0f * EG_ACTOR_W5_INV_RAND_MAX) + 50.0f;
        }
    }

    return 0.0f;
}

s32 EgActor_UpdateBossEntityAi(EgActorCombatEntity *entity, EgActorCombatAi *ai_state) {
    s32 select_action;
    u8 action_state;
    u32 roll;
    EgActorAnimState *motion_ctrl;

    if (EgEquip_ReturnZero(entity, ai_state) != 0) {
        return 0;
    }
    if (ai_state->action_state == 0xFF) {
        return 0;
    }

    select_action = 0;
    if (ai_state->action_state == 13) {
        entity->state_timer_a = 0;
        entity->guard_counter = 0;
    } else {
        EgEquip_ComputeTargetGeometry(entity, &g_egfield_spawn_pos, &ai_state->target_metrics);
        if (ai_state->cooldown_timer != 0) {
            ai_state->cooldown_timer--;
        }
        if (ai_state->action_state != 0) {
            if (EgEquip_ProcessActorDamageReaction(entity, ai_state, entity->archetype->params->aggro_flag) != 0) {
                ai_state->action_active = 1;
            } else {
                action_state = ai_state->action_state;
                if (action_state != 10 && action_state != 13) {
                    EgEquip_ComputeEvadePoint(entity, &g_egfield_spawn_pos, ai_state, &ai_state->target_metrics);
                    action_state = ai_state->action_state;
                    if (action_state != 6 && (ai_state->cooldown_timer == 0 || action_state == 0xFE)) {
                        EgEquip_UpdateEntityVisualScale(entity, ai_state);
                        select_action = 1;
                    }
                }
            }
        }
    }

    if (select_action != 0 || ai_state->action_state == 0xFE) {
        if (ai_state->target_metrics.target_dist > ai_state->patrol_radius * g_egactor_boss_engage_scale) {
            roll = (((u32)rand() & 0xFFFFU) * 3U) >> 16;
            if (roll == 0U) {
                ai_state->action_state = 2;
                ai_state->anim_id = (u8)Equip_GetSlotAttribute(entity, ai_state, 0);
                EgEquip_SetupActionMoveProbe(entity, ai_state, 0);
                ai_state->cooldown_timer = 30;
            } else {
                ai_state->action_state = 4;
                ai_state->anim_id = (u8)Equip_GetSlotAttribute(entity, ai_state, 2);
                ai_state->cooldown_timer = 30;
            }
        } else if (ai_state->cooldown_timer == 0 &&
                   ai_state->target_metrics.target_dist < ai_state->patrol_radius &&
                   EgUtil_AngleAbsDiff(ai_state->target_metrics.target_yaw, g_egcore_hud_default_scale) < g_egactor_boss_melee_angle_limit) {
            ai_state->anim_id = 12;
            ai_state->action_state = 6;
            EgCore_TriggerEntityAttachment(
                entity,
                (u32)entity->archetype->params->attacks[ai_state->attack_slot].sfx_offset + 7U);
            ai_state->attack_slot = 0;
        } else {
            ai_state->action_state = 9;
            ai_state->anim_id = 10;
        }
    }

    g_egactor_boss_state_table[ai_state->action_state](entity, ai_state);

    if (ai_state->action_state == 13) {
        motion_ctrl = entity->motion_ctrl;
        if (motion_ctrl->current_anim == 9 && (s32)motion_ctrl->frame_count < (s32)motion_ctrl->frame + 2) {
            EgEquip_ResetActorEquipState(entity, ai_state, 0);
            return 0;
        }
        return 1;
    }

    EgField_UpdateAndResolveCollisions(entity, &entity->ground_probe, entity->col_radius, entity->col_height);
    EgEquip_UpdateActorVerticalAndCollision(entity);
    if (EgEquip_CheckActionRangeAndAnim(entity, ai_state) != 0) {
        ai_state->action_active = 0;
    }
    return 1;
}

s32 EgActor_UpdateHoverEntityAi(EgActorCombatEntity *entity, EgActorCombatAi *ai_state) {
    s32 select_hover_state;
    u8 action_state;
    u32 roll;
    f32 flank_offset;
    EgActorAnimState *motion_ctrl;

    if (EgEquip_ReturnZero(entity, ai_state) != 0) {
        return 0;
    }
    if (ai_state->action_state == 0xFF) {
        return 0;
    }

    select_hover_state = 0;
    if (ai_state->action_state == 13) {
        entity->state_timer_a = 0;
        entity->guard_counter = 0;
    } else {
        EgEquip_ComputeTargetGeometry(entity, &g_egfield_spawn_pos, &ai_state->target_metrics);
        if (ai_state->cooldown_timer != 0) {
            ai_state->cooldown_timer--;
        }
        if (ai_state->action_state != 0) {
            if (ai_state->mode_data.hover.mode != 1) {
                entity->guard_counter = 0;
                entity->state_timer_a = 0;
            }
            if (EgEquip_ProcessActorDamageReaction(entity, ai_state, entity->archetype->params->aggro_flag) != 0) {
                ai_state->action_active = 1;
            } else {
                action_state = ai_state->action_state;
                if (action_state != 10 && action_state != 13) {
                    EgEquip_ComputeEvadePoint(entity, &g_egfield_spawn_pos, ai_state, &ai_state->target_metrics);
                    if (ai_state->action_state == 0xFE) {
                        EgEquip_UpdateEntityVisualScale(entity, ai_state);
                        select_hover_state = 1;
                    }
                }
            }
        }
    }

    if (select_hover_state != 0 || ai_state->action_state == 0xFE) {
        if (ai_state->mode_data.hover.mode == 1) {
            if (ai_state->cooldown_timer != 0) {
                ai_state->action_state = 3;
            } else {
                roll = (((u32)rand() & 0xFFFFU) * 5U) >> 16;
                if (roll < (u32)ai_state->mode_data.hover.attack_count) {
                    ai_state->mode_data.hover.attack_count = 0;
                    ai_state->action_state = 2;
                    ai_state->mode_data.hover.mode = 2;
                } else if (ai_state->target_metrics.target_dist < ai_state->attack_range) {
                    ai_state->attack_slot = 1;
                    ai_state->sub_phase = 0;
                    ai_state->action_state = 6;
                    ai_state->anim_id = 13;
                    EgCore_TriggerEntityAttachment(entity, 7);
                    ai_state->mode_data.hover.attack_count++;
                } else {
                    ai_state->sub_phase = 0;
                    ai_state->action_state = 6;
                    ai_state->anim_id = 14;
                    ai_state->attack_slot = 2;
                    EgCore_TriggerEntityAttachment(entity, 8);
                    ai_state->mode_data.hover.attack_count++;
                }
            }
        } else if (ai_state->mode_data.hover.mode == 3) {
            if (ai_state->cooldown_timer != 0) {
                ai_state->action_state = 1;
                flank_offset = (f32)rand() * g_egactor_hover_flank_yaw_rand * EG_ACTOR_W5_INV_RAND_MAX;
                ai_state->flank_yaw = EgUtil_WrapAngle(ai_state->target_metrics.target_yaw + flank_offset);
                ai_state->flank_duration = 1024.0f;
            } else {
                roll = (((u32)rand() & 0xFFFFU) * 5U) >> 16;
                if (roll < (u32)ai_state->mode_data.hover.attack_count) {
                    ai_state->mode_data.hover.mode = 0;
                    ai_state->action_state = 2;
                    ai_state->mode_data.hover.attack_count = 0;
                } else {
                    ai_state->sub_phase = 1;
                    ai_state->attack_slot = 0;
                    ai_state->action_state = 6;
                    ai_state->anim_id = 12;
                    EgCore_TriggerEntityAttachment(entity, 7);
                    ai_state->mode_data.hover.attack_count++;
                }
            }
        }
    }

    g_egactor_hover_state_table[ai_state->action_state](entity, ai_state);

    if (ai_state->action_state == 13) {
        motion_ctrl = entity->motion_ctrl;
        if (motion_ctrl->current_anim == 9 && (s32)motion_ctrl->frame_count < (s32)motion_ctrl->frame + 2) {
            EgEquip_ResetActorEquipState(entity, ai_state, 0);
            return 0;
        }
        return 1;
    }

    EgField_UpdateAndResolveCollisions(entity, &entity->ground_probe, entity->col_radius, entity->col_height);
    if (ai_state->mode_data.hover.mode < 2) {
        EgWorld_StepFloatTowards(&entity->pos_y, ai_state->hover_max_y, 110.0f);
    } else {
        EgWorld_StepFloatTowards(&entity->pos_y, ai_state->limit_min.hover_min_y, 95.0f);
    }

    entity->prev_pos_y = entity->pos_y;
    if (entity->pos_y > ai_state->hover_max_y) {
        entity->pos_y = ai_state->hover_max_y;
    }
    if (entity->pos_y < ai_state->limit_min.hover_min_y) {
        entity->pos_y = ai_state->limit_min.hover_min_y;
    }
    return 1;
}
