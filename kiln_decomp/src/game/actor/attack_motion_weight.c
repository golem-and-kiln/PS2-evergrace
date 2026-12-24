#include "common.h"
#include "actor/attack_motion_weight.h"

static void EgActor_ApplyMotionStepW3(EgActorBodyW3 *body) {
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

static void EgActor_FinishAttackCooldown(EgActorBodyW3 *body, EgActorAiExt *ai_ext) {
    MotionCalcWeightEgActorMotionCtrl *motion_ctrl = body->motion_ctrl;

    if (motion_ctrl->current_action == ai_ext->action_id && motion_ctrl->frame_index >= motion_ctrl->frame_count) {
        u16 base_cooldown = body->profile->stats->attacks[ai_ext->attack_slot].cooldown;
        u32 roll = (u32)rand() & 0xFFFFU;
        u32 cooldown = ((u32)base_cooldown >> 1) + ((roll * (u32)base_cooldown) >> 16);

        if ((cooldown & 0xFFU) < 2U) {
            ai_ext->cooldown_timer = 2U;
        } else {
            ai_ext->cooldown_timer = (u8)cooldown;
        }
        ai_ext->sub_state = 0U;
    }
}

static f32 EgActor_ScoreAttackRange(f32 distance, f32 max_range, f32 min_range) {
    f32 mid_range = (min_range + max_range) * 0.5f;
    f32 delta;
    f32 span;

    if (mid_range < distance) {
        span = max_range - mid_range;
        delta = distance - mid_range;
    } else {
        span = mid_range - min_range;
        delta = mid_range - distance;
    }
    return (f32)(1.0 - (f64)((delta / span) * 0.5f));
}

static f32 EgActor_WeightByFacing(
    const EgActorBodyW3 *body,
    const EgActorAiExt *ai_ext,
    f32 best_score,
    f32 angle_limit,
    f32 rand_scale,
    f32 far_bias,
    f32 near_bias
) {
    f32 jitter;
    f32 angle_diff;

    if (best_score == 0.0f) {
        return 0.0f;
    }

    jitter = ((f32)rand() * rand_scale) * (1.0f / 2147483648.0f);
    angle_diff = EgUtil_AngleAbsDiff(ai_ext->target_yaw, body->yaw);
    if (angle_limit < angle_diff) {
        return ((best_score * 0.0f) + jitter) + far_bias;
    }
    angle_diff = EgUtil_AngleAbsDiff(ai_ext->target_yaw, body->yaw);
    return ((best_score * ((angle_limit - angle_diff) / angle_limit)) + jitter) + near_bias;
}

void EgActor_SelectFlankAngle(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBodyW3 *body = (EgActorBodyW3 *)entity;
    EgActorAiExt *ai_ext = (EgActorAiExt *)ai_state;
    f32 probe_dist = g_egactor_flank_probe_dist;
    f32 player_yaw = g_egfield_spawn_pos.yaw;
    EgActorVec4 probe_vecs[2];
    s32 hit_sum;

    ai_ext->flank_duration = g_egactor_flank_duration;
    probe_vecs[0].x = 0.0f;
    probe_vecs[0].z = 0.0f;
    probe_vecs[0].w = 1.0f;
    probe_vecs[1].x = 0.0f;
    probe_vecs[1].z = 0.0f;
    probe_vecs[1].w = 1.0f;

    probe_vecs[0].y = atan2f(
        (g_egfield_spawn_pos.pos_x + (CRT__cosf(player_yaw) * probe_dist)) - body->pos_x,
        (g_egfield_spawn_pos.pos_z - (sinf(player_yaw) * probe_dist)) - body->pos_z
    );
    hit_sum = EgEquip_ProbeSegmentAgainstWorld(entity, probe_vecs, probe_dist, 0, 0, 0);

    probe_vecs[1].y = atan2f(
        (g_egfield_spawn_pos.pos_x - (CRT__cosf(player_yaw) * probe_dist)) - body->pos_x,
        (g_egfield_spawn_pos.pos_z + (sinf(player_yaw) * probe_dist)) - body->pos_z
    );
    hit_sum += EgEquip_ProbeSegmentAgainstWorld(entity, probe_vecs, probe_dist, 0, 0, 0);

    if (hit_sum == 1) {
        ai_ext->flank_yaw = probe_vecs[1].y;
    } else if (hit_sum == 2) {
        ai_ext->flank_yaw = probe_vecs[0].y;
    } else if ((rand() & 1) != 0) {
        ai_ext->flank_yaw = probe_vecs[0].y;
    } else {
        ai_ext->flank_yaw = probe_vecs[1].y;
    }
}

void EgActor_UpdateWarpScaleAndPos(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBodyW3 *body = (EgActorBodyW3 *)entity;
    EgActorAiExt *ai_ext = (EgActorAiExt *)ai_state;
    u16 step = ai_ext->warp_timer + 1U;

    ai_ext->warp_timer = step;
    if (step == 0x18U) {
        f32 scale = ai_ext->base_scale;

        ai_ext->warp_timer = 0U;
        body->scale_x = scale;
        body->scale_y = scale;
        body->scale_z = scale;
        ai_ext->sub_state = 1U;
        ai_ext->state_mode = 0xFEU;
    } else if (step < 0xDU) {
        f32 shrink = (ai_ext->base_scale * (f32)(12 - (s32)ai_ext->warp_timer)) / 12.0f;

        body->scale_x = shrink;
        body->scale_y = shrink;
        body->scale_z = shrink;
        if (ai_ext->warp_timer == 12U) {
            f32 dist = (((f32)rand() * 1000.0f) * (1.0f / 2147483648.0f)) * g_egactor_warp_dist_scale;
            f32 player_yaw = g_egfield_spawn_pos.yaw;
            f32 new_x = g_egfield_spawn_pos.pos_x - (dist * sinf(player_yaw));
            f32 new_z;

            body->pos_x = new_x;
            new_z = g_egfield_spawn_pos.pos_z - (dist * CRT__cosf(player_yaw));
            body->pos_z = new_z;
            body->yaw = atan2f(g_egfield_spawn_pos.pos_x - new_x, g_egfield_spawn_pos.pos_z - new_z);
        }
    } else {
        f32 grow = (ai_ext->base_scale * (f32)((s32)ai_ext->warp_timer - 12)) / 12.0f;

        body->scale_x = grow;
        body->scale_y = grow;
        body->scale_z = grow;
    }
}

f32 EgActor_CalcAttackWeightA(EgActorEntity *entity, EgActorAiState *ai_state) {
    const EgActorBodyW3 *body = (const EgActorBodyW3 *)entity;
    EgActorAiExt *ai_ext = (EgActorAiExt *)ai_state;
    f32 best_score = 0.0f;
    s32 i;

    if (ai_ext->cooldown_timer != 0U) {
        return 0.0f;
    }

    for (i = 0; i < 4; i += 1) {
        const EgActorAttackEntry *attack = &body->profile->stats->attacks[i];
        f32 score;

        if (attack->action_id == 0xFFU) {
            continue;
        }
        score = EgActor_ScoreAttackRange(ai_ext->distance, attack->max_range, attack->min_range);
        score += ((f32)rand() * g_egactor_attack_rand_scale_a) * (1.0f / 2147483648.0f);
        if (best_score < score) {
            ai_ext->preferred_attack_slot = (s16)i;
            best_score = score;
        }
    }

    return EgActor_WeightByFacing(
        body,
        ai_ext,
        best_score,
        g_egactor_attack_angle_limit_a,
        g_egactor_attack_angle_rand_a,
        g_egactor_attack_far_bias_a,
        g_egactor_attack_near_bias_a
    );
}

f32 EgActor_CalcAttackWeightB(EgActorEntity *entity, EgActorAiState *ai_state) {
    const EgActorBodyW3 *body = (const EgActorBodyW3 *)entity;
    EgActorAiExt *ai_ext = (EgActorAiExt *)ai_state;
    f32 best_score = 0.0f;
    s32 i;

    if (!(body->pos_x < g_egactor_arena_x_limit) || ai_ext->cooldown_timer != 0U) {
        return 0.0f;
    }

    for (i = 0; i < 4; i += 1) {
        const EgActorAttackEntry *attack = &body->profile->stats->attacks[i];
        f32 score;

        if (attack->action_id == 0xFFU) {
            continue;
        }
        score = EgActor_ScoreAttackRange(ai_ext->distance, attack->max_range, attack->min_range);
        score += ((f32)rand() * g_egactor_attack_rand_scale_b) * (1.0f / 2147483648.0f);
        if (best_score < score) {
            ai_ext->preferred_attack_slot = (s16)i;
            best_score = score;
        }
    }

    return EgActor_WeightByFacing(
        body,
        ai_ext,
        best_score,
        g_egactor_attack_angle_limit_b,
        g_egactor_attack_angle_rand_b,
        g_egactor_attack_far_bias_b,
        g_egactor_attack_near_bias_b
    );
}

f32 EgActor_CalcSpecialAttackWeight(EgActorEntity *entity, EgActorAiState *ai_state) {
    const EgActorBodyW3 *body = (const EgActorBodyW3 *)entity;
    EgActorAiExt *ai_ext = (EgActorAiExt *)ai_state;
    f32 best_score = 0.0f;

    if (ai_ext->cooldown_timer != 0U) {
        return 0.0f;
    }

    if (ai_ext->aggression == 0) {
        const EgActorAttackEntry *attack = &body->profile->stats->attacks[1];
        f32 score;

        ai_ext->preferred_attack_slot = 1;
        score = EgActor_ScoreAttackRange(ai_ext->distance, attack->max_range, attack->min_range);
        best_score = score + (((f32)rand() * g_egactor_special_rand_scale_solo) * (1.0f / 2147483648.0f));
    } else {
        s32 i;

        for (i = 0; i < 4; i += 1) {
            const EgActorAttackEntry *attack;
            f32 score;

            if (i == 1) {
                continue;
            }
            attack = &body->profile->stats->attacks[i];
            score = EgActor_ScoreAttackRange(ai_ext->distance, attack->max_range, attack->min_range);
            score += ((f32)rand() * g_egactor_special_rand_scale_loop) * (1.0f / 2147483648.0f);
            if (best_score < score) {
                ai_ext->preferred_attack_slot = (s16)i;
                best_score = score;
            }
        }
    }

    return EgActor_WeightByFacing(
        body,
        ai_ext,
        best_score,
        g_egactor_special_angle_limit,
        g_egactor_special_angle_rand,
        g_egactor_special_far_bias,
        g_egactor_special_near_bias
    );
}

s32 EgActor_SpawnPartnerEntity(EgActorSpawnSlot *source_slot) {
    void *saved_ctx = g_egcore_draw_slice_cursor;
    s32 template_index;
    s32 slot_index;

    for (template_index = 0; template_index < EG_ACTOR_TEMPLATE_COUNT; template_index += 1) {
        if (g_egactor_spawn_templates[template_index].kind_id == 0x31) {
            break;
        }
    }

    for (slot_index = 0; slot_index < EG_ACTOR_SPAWN_SLOT_COUNT; slot_index += 1) {
        EgActorSpawnSlot *spawned = &g_egboot_static_nodes_220[slot_index];

        if (spawned->profile == NULL) {
            const EgActorPlayerFull *player_full = (const EgActorPlayerFull *)&g_egfield_spawn_pos;
            const EgActorModelRes *model_res = g_egactor_spawn_templates[template_index].model_res;
            f32 angle;

            g_egcore_draw_slice_cursor = g_egequip_work_buffer_ptrs[slot_index];
            EgCore_InitEntitySlot(spawned, &g_egactor_spawn_templates[template_index], 3, 0, 0, 0);

            angle = atan2f(g_egfield_spawn_pos.pos_x - source_slot->pos.x, g_egfield_spawn_pos.pos_z - source_slot->pos.z);
            g_egcore_draw_slice_cursor = saved_ctx;
            spawned->slot_index = (s16)slot_index;
            spawned->entity_flags = source_slot->entity_flags;
            spawned->pos.x = source_slot->pos.x + (sinf(angle) * 1000.0f);
            spawned->pos.y = g_egfield_spawn_pos.pos_y - player_full->height_offset;
            spawned->pos.z = source_slot->pos.z + (CRT__cosf(angle) * 1000.0f);
            spawned->pos.w = 1.0f;
            spawned->model_id = model_res->model_id;
            spawned->yaw = source_slot->yaw;
            spawned->rot_w = 1.0f;
            g_egcore_model_specs[slot_index].base_scale = model_res->base_scale;
            spawned->scale.x = 1.0f;
            spawned->scale.y = 1.0f;
            spawned->scale.z = 1.0f;
            spawned->scale.w = 1.0f;
            spawned->color_g = model_res->color_g;
            spawned->color_r = model_res->color_r;
            spawned->color_b = model_res->color_b;
            spawned->prev_pos = spawned->pos;
            EgEquip_InitActorByPattern(spawned);
            Memory_CopyWords(&spawned->spawn_offset, &g_egactor_spawn_offsets[template_index], 4);
            spawned->active_flag = 1U;
            spawned->ground_y = spawned->pos.y;
            spawned->state_flag = 0U;
            spawned->inactive = 0U;
            return 1;
        }
    }

    return 0;
}

void EgActor_StepAttackMotionA(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBodyW3 *body = (EgActorBodyW3 *)entity;
    EgActorAiExt *ai_ext = (EgActorAiExt *)ai_state;

    ai_ext->action_id = body->profile->stats->attacks[ai_ext->attack_slot].action_id;
    EgField_UpdateEntityAnim(entity, (u32)ai_ext->action_id, 0);
    EgActor_ApplyMotionStepW3(body);
    EgActor_FinishAttackCooldown(body, ai_ext);
}

void EgActor_StepAttackMotionB(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBodyW3 *body = (EgActorBodyW3 *)entity;
    EgActorAiExt *ai_ext = (EgActorAiExt *)ai_state;

    ai_ext->action_id = body->profile->stats->attacks[ai_ext->attack_slot].action_id;
    EgField_UpdateEntityAnim(entity, (u32)ai_ext->action_id, 0);
    EgActor_ApplyMotionStepW3(body);
    EgActor_FinishAttackCooldown(body, ai_ext);
}

void EgActor_StepLeapAttackMotion(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBodyW3 *body = (EgActorBodyW3 *)entity;
    EgActorAiExt *ai_ext = (EgActorAiExt *)ai_state;
    MotionCalcWeightEgActorMotionCtrl *motion_ctrl;

    if (ai_ext->attack_slot != 1U) {
        EgWorld_LerpStepWrappedAngleClamped(
            &body->yaw,
            ai_ext->target_yaw,
            body->profile->stats->turn_rate * g_egactor_leap_turn_scale,
            g_egactor_leap_yaw_scale,
            g_egactor_leap_yaw_offset
        );
    }

    if (ai_ext->attack_slot == 2U) {
        EgWorld_StepFloatTowards(&body->pos_y, body->ground_y, 20.0f);
        body->pos_x += sinf(body->yaw) * 50.0f;
        body->pos_z += CRT__cosf(body->yaw) * 50.0f;
    }

    ai_ext->action_id = body->profile->stats->attacks[ai_ext->attack_slot].action_id;
    EgField_UpdateEntityAnim(entity, (u32)ai_ext->action_id, 1);

    motion_ctrl = body->motion_ctrl;
    if (motion_ctrl->current_action == ai_ext->action_id && motion_ctrl->frame_index >= motion_ctrl->frame_count) {
        u16 base_cooldown = body->profile->stats->attacks[ai_ext->attack_slot].cooldown;
        u32 roll = (u32)rand() & 0xFFFFU;
        u32 cooldown = ((u32)base_cooldown >> 1) + ((roll * (u32)base_cooldown) >> 16);

        if ((cooldown & 0xFFU) < 2U) {
            ai_ext->cooldown_timer = 2U;
        } else {
            ai_ext->cooldown_timer = (u8)cooldown;
        }

        if (ai_ext->attack_slot == 2U) {
            ai_ext->sub_state = 1U;
            ai_ext->state_mode = 8U;
            ai_ext->vel_x = 120.0f;
            ai_ext->phase_active = 1U;
        } else {
            ai_ext->sub_state = 0U;
        }
    }
}

void EgActor_StepTrackingAttackMotion(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgActorBodyW3 *body = (EgActorBodyW3 *)entity;
    EgActorAiExt *ai_ext = (EgActorAiExt *)ai_state;

    ai_ext->action_id = body->profile->stats->attacks[ai_ext->attack_slot].action_id;
    EgField_UpdateEntityAnim(entity, (u32)ai_ext->action_id, 0);
    EgWorld_StepWrappedAngle(&body->yaw, ai_ext->target_yaw, (body->profile->stats->turn_rate * g_egactor_melee_turn_scale) * 0.5f);
    EgActor_ApplyMotionStepW3(body);
    EgActor_FinishAttackCooldown(body, ai_ext);
}
