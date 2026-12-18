#include "common.h"
#include "actor/calc_weight_idle.h"

s32 EgActor_FindSlotResult(s32 group_index, s32 slot_index) {
    u32 slot_desc = g_egactor_group_table->rows[group_index].slots[slot_index];
    const u8 *cursor;
    s32 base_index;
    s32 best_index;
    s32 step_index;

    if (slot_desc == 0U) {
        return -1;
    }

    cursor = &g_egactor_group_table->bytes[slot_desc & 0xFFFFU];
    base_index = (s32)(s16)(slot_desc >> 16);
    best_index = -1;
    step_index = 0;

    while (cursor[step_index] != 0xFFU) {
        s32 entry_index = base_index + step_index;

        if ((g_egactor_slot_entries[entry_index].flags & 3U) != 0U) {
            best_index = entry_index;
        }
        step_index += 1;
    }

    if (best_index == -1) {
        return -1;
    }
    return (s32)g_egactor_slot_entries[best_index].result_id;
}

s32 EgActor_HasActiveTargetId(s32 target_id) {
    s32 i;

    for (i = 0; i < EG_ACTOR_ENTITY_COUNT; i += 1) {
        const EgActorProfile *profile = g_egboot_static_nodes_1b0[i].profile;

        if (profile != NULL && (s32)profile->actor_id == target_id) {
            return 1;
        }
    }
    return 0;
}

EgActorWorldObject *EgActor_FindNearbyWorldObject(void) {
    EgActorWorldObject *cursor = g_egboot_entity_b_list;
    EgActorWorldObject *end_object = cursor + g_egboot_entity_b_count;

    while (cursor < end_object) {
        if (cursor->kind < 0x9DU && cursor->inactive == 0U) {
            f32 delta_x = cursor->pos_x - g_egfield_spawn_pos.pos_x;
            f32 delta_z = cursor->pos_z - g_egfield_spawn_pos.pos_z;
            f32 dist_sq = (delta_x * delta_x) + (delta_z * delta_z);

            if (dist_sq < g_egactor_search_radius_sq) {
                return cursor;
            }
        }
        cursor += 1;
    }
    return NULL;
}

s32 EgActor_MirrorTransformFromPlayer(EgActorTransform *dest_transform) {
    dest_transform->pos_x = g_egactor_mirror_origin_x - g_egfield_spawn_pos.pos_x;
    dest_transform->pos_z = g_egfield_spawn_pos.pos_z;
    dest_transform->yaw = -g_egfield_spawn_pos.yaw;
    return 0;
}

f32 EgActor_CalcFarWeight(EgActorEntity *entity, EgActorAiState *ai_state) {
    f32 scale = (f32)(511 - (s32)(u8)ai_state->aggression);
    f32 distance = ai_state->distance;
    f32 dist_limit = g_egactor_far_dist_limit;

    (void)entity;
    if (dist_limit < distance) {
        return scale / 500.0f;
    }
    return ((distance / dist_limit) * scale) / 500.0f;
}

f32 EgActor_CalcNearWeight(EgActorEntity *entity, EgActorAiState *ai_state) {
    f32 scale = (f32)((s32)(u8)ai_state->aggression + 256);
    f32 distance = ai_state->distance;
    f32 dist_limit = g_egactor_near_dist_limit;

    (void)entity;
    if (dist_limit < distance) {
        return 0.0f;
    }
    return (((dist_limit - distance) / dist_limit) * scale) / 500.0f;
}

s32 EgActor_CountActiveSlots(s32 group_index, s32 slot_index) {
    u32 slot_desc = g_egactor_group_table->rows[group_index].slots[slot_index];
    const u8 *cursor;
    s32 base_index;
    s32 match_count;
    s32 step_index;

    if (slot_desc == 0U) {
        return -1;
    }

    cursor = &g_egactor_group_table->bytes[slot_desc & 0xFFFFU];
    base_index = (s32)(s16)(slot_desc >> 16);
    match_count = 0;
    step_index = 0;

    while (cursor[step_index] != 0xFFU) {
        s32 entry_index = base_index + step_index;

        if ((g_egactor_slot_entries[entry_index].flags & 3U) != 0U) {
            match_count += 1;
        }
        step_index += 1;
    }

    return match_count;
}

void EgActor_TriggerActionAndCooldown(EgActorEntity *entity, EgActorAiState *ai_state) {
    EgField_UpdateEntityAnim(entity, (u32)ai_state->action_id, 0);
    if (ai_state->cooldown_timer == 0U) {
        u32 roll;

        ai_state->sub_state = 0U;
        roll = (u32)rand() & 0xFFFFU;
        ai_state->cooldown_timer = (u8)((roll * 50U) >> 16);
    }
}

f32 EgActor_CalcIdleWeightA(EgActorEntity *entity, EgActorAiState *ai_state) {
    (void)entity;
    if (ai_state->aggression != 0) {
        return 0.0f;
    }
    return ((((f32)rand() * g_egactor_idle_scale_a) * (1.0f / 2147483648.0f)) + 0.5f) + g_egactor_idle_bias_a;
}

f32 EgActor_CalcIdleWeightB(EgActorEntity *entity, EgActorAiState *ai_state) {
    (void)entity;
    if (ai_state->aggression != 0) {
        return 0.0f;
    }
    return ((((f32)rand() * g_egactor_idle_scale_b) * (1.0f / 2147483648.0f)) + 0.5f) + g_egactor_idle_bias_b;
}

f32 EgActor_CalcIdleWeightC(EgActorEntity *entity, EgActorAiState *ai_state) {
    (void)entity;
    if (ai_state->aggression != 0) {
        return 0.0f;
    }
    return ((((f32)rand() * g_egactor_idle_scale_c) * (1.0f / 2147483648.0f)) + 0.5f) + g_egactor_idle_bias_c;
}

void EgActor_TryStartAttackPhase(EgActorEntity *entity, EgActorAiState *ai_state) {
    f32 action_interval = entity->profile->stats->action_rate * g_egactor_attack_speed_scale;

    if (EgEquip_ApplyDefaultMotionStep(entity, ai_state, (f64)action_interval) != 0) {
        ai_state->state_mode = 0xFEU;
        ai_state->cooldown_timer = entity->profile->stats->action_cooldown;
        ai_state->sub_state = 0U;
    }
}

f32 EgActor_CalcDistanceWeight(EgActorEntity *entity, EgActorAiState *ai_state) {
    f32 jitter = ((f32)rand() * g_egactor_dist_rand_scale) * (1.0f / 2147483648.0f);
    f32 distance = ai_state->distance;
    f32 dist_limit = g_egactor_dist_threshold;

    (void)entity;
    if (dist_limit < distance) {
        return (jitter + 0.5f) + g_egactor_dist_far_bias;
    }
    return (((distance / dist_limit) * 0.5f) + jitter) + g_egactor_dist_near_bias;
}

void EgActor_UpdateActionPhase(EgActorEntity *entity, EgActorAiState *ai_state) {
    if (ai_state->phase_active == 0U) {
        f32 move_interval = entity->profile->stats->action_rate * g_egactor_move_speed_scale;

        if (EgEquip_StepPrimaryMotion(entity, ai_state, (f64)move_interval) != 0) {
            ai_state->action_id = 4U;
            ai_state->phase_active = 1U;
        }
    } else if (EgEquip_UpdateTimedMotion(entity, ai_state, 1) != 0) {
        ai_state->sub_state = 0U;
        ai_state->state_mode = 0xFEU;
    }
}

f32 EgActor_CalcAggroWeightA(EgActorEntity *entity, EgActorAiState *ai_state) {
    f32 jitter;
    f32 aggression;

    (void)entity;
    if (ai_state->aggression == 0) {
        return 0.0f;
    }

    jitter = ((f32)rand() * g_egactor_aggro_scale_a) * (1.0f / 2147483648.0f);
    aggression = (f32)ai_state->aggression;
    if (480.0f < aggression) {
        return (jitter + 0.0f) + g_egactor_aggro_high_bias_a;
    }
    return (((480.0f - aggression) / 480.0f) + jitter) + g_egactor_aggro_low_bias_a;
}

f32 EgActor_CalcAggroWeightB(EgActorEntity *entity, EgActorAiState *ai_state) {
    f32 jitter;
    f32 aggression;

    (void)entity;
    if (ai_state->aggression == 0) {
        return 0.0f;
    }

    jitter = ((f32)rand() * g_egactor_aggro_scale_b) * (1.0f / 2147483648.0f);
    aggression = (f32)ai_state->aggression;
    if (480.0f < aggression) {
        return (jitter + 0.0f) + g_egactor_aggro_high_bias_b;
    }
    return (((480.0f - aggression) / 480.0f) + jitter) + g_egactor_aggro_low_bias_b;
}
