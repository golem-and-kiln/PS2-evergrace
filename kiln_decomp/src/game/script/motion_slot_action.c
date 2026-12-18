#include "script/motion_slot_action.h"

void EgScript_UpdateTimedStepMotionAction(EgScriptW10Actor *actor, EgScriptW10State *state) {
    f32 remaining;

    if (state->sub_67 == 0U) {
        f32 turn_rate = actor->model_data_110->config_24->turn_rate_74 * g_egscript_w10_step_phase_deg_to_rad;

        if (EgEquip_StepPhaseMotion(actor, state, turn_rate) != 0) {
            state->phase_09 = 5U;
            state->sub_67 = 1U;
        }
        return;
    }

    EgEquip_ApplyActionRootMotionAndAdvance(actor, state, 1);
    remaining = state->timer_bc - state->speed_74;
    state->timer_bc = remaining;
    if (remaining <= 0.0f) {
        EgScriptW10AnimState *anim = actor->anim_118;

        if (anim->state_04 == 5U && anim->frame_06 >= anim->duration_08) {
            state->action_active_66 = 0U;
            state->prev_phase_08 = 0xFEU;
        }
        state->timer_bc = 0.0f;
    }
}

void EgScript_InitActorModelSpecDefaults(EgScriptW10Actor *actor) {
    s16 spec_idx = actor->actor_id_13c;
    EgScriptW10ModelSpec *spec = &g_egcore_model_specs[spec_idx];
    s16 kind;

    EgEquip_ResetActorModelState(actor);
    spec->val_e4 = 0;
    spec->u_dc.fields.tail_mode_e0 = 0xFFU;
    kind = actor->model_data_110->kind_02;
    spec->u_dc.fields.tail_param_e2 = 0xA0U;
    spec->kind_e8 = (s32)kind;

    if (actor->model_data_110->kind_02 == 0xE) {
        if (g_egequip_reward_table == 0xE || g_egequip_reward_table == 0x1B) {
            spec->stage_state_08 = 0U;
            spec->stage_timer_09 = 0x3CU;
            actor->pos_00.y = actor->val_1ac;
        }
    }
}

void EgScript_UpdateIdleDelayAndChase(EgScriptW10Actor *actor, EgScriptW10State *state) {
    EgEquip_UpdateEntityVisualScale(actor, state);
    state->phase_09 = 0U;
    EgField_UpdateEntityAnim(actor, 0, 1);
    state->action_6a = (u8)(state->action_6a - 1U);
    if (state->action_6a != 0U) {
        return;
    }

    if (state->dist_18 < 8000.0f) {
        f32 angle_diff = EgUtil_AngleAbsDiff(state->angle_14, actor->rot_20.y);

        if (angle_diff < g_egscript_w10_idle_delay_chase_angle) {
            state->prev_phase_08 = 6U;
            return;
        }
    }

    state->action_6a = 1U;
}

void EgScript_UpdateReadyAnimAction(EgScriptW10Actor *actor, EgScriptW10State *state) {
    EgScriptW10AnimState *anim;

    EgEquip_UpdateEntityVisualScale(actor, state);
    state->phase_09 = 0x0CU;
    EgField_UpdateEntityAnim(actor, 0x0C, 1);

    anim = actor->anim_118;
    if (anim->state_04 == state->phase_09 && anim->frame_06 >= anim->duration_08) {
        state->prev_phase_08 = 1U;
        state->action_6a = actor->model_data_110->config_24->val_8c;
    }
}

void EgScript_UpdateChaseStartAction(EgScriptW10Actor *actor, EgScriptW10State *state) {
    EgScriptW10AnimState *anim;

    state->phase_09 = 0x10U;
    EgField_UpdateEntityAnim(actor, 0x10, 1);

    anim = actor->anim_118;
    if (anim->state_04 != state->phase_09 || anim->frame_06 < anim->duration_08) {
        return;
    }

    if (state->dist_18 < 8000.0f) {
        f32 angle_diff = EgUtil_AngleAbsDiff(state->angle_14, actor->rot_20.y);

        if (angle_diff < g_egscript_w10_chase_start_angle) {
            state->prev_phase_08 = 6U;
            return;
        }
    }

    state->action_6a = 1U;
    state->prev_phase_08 = 1U;
}

void EgScript_UpdateIdleWatchAndFlank(EgScriptW10Actor *actor, EgScriptW10State *state) {
    f32 turn_step;
    f32 dist;

    EgEquip_UpdateEntityVisualScale(actor, state);
    state->phase_09 = 0U;
    EgField_UpdateEntityAnim(actor, 0, 1);

    turn_step = actor->model_data_110->config_24->turn_rate_74 * g_egscript_w10_idle_watch_deg_to_rad;
    EgWorld_StepWrappedAngle(&actor->rot_20.y, state->angle_14, turn_step);

    dist = state->dist_18;
    if (dist < g_egscript_w10_idle_watch_near_dist) {
        u32 roll = ((u32)rand() & 0xFFFFU) * 5U;

        if ((roll >> 16) == 0U) {
            state->prev_phase_08 = 4U;
            EgActor_SelectFlankAngle(actor, state);
            return;
        }
        state->prev_phase_08 = 2U;
        return;
    }

    if (g_egscript_w10_idle_watch_far_dist < dist) {
        state->prev_phase_08 = 3U;
    }
}

void EgScript_UpdateFlankApproachMotion(EgScriptW10Actor *actor, EgScriptW10State *state) {
    f32 turn_step;
    f32 remaining;

    EgEquip_UpdateEntityVisualScale(actor, state);
    turn_step = actor->model_data_110->config_24->turn_rate_74 * g_egscript_w10_flank_approach_deg_to_rad;
    EgWorld_StepWrappedAngle(&actor->rot_20.y, state->val_b8, turn_step);

    state->phase_09 = 4U;
    EgEquip_ApplyActionRootMotionAndAdvance(actor, state, 1);

    remaining = state->timer_bc - state->speed_74;
    state->timer_bc = remaining;
    if (remaining < 1000.0f) {
        state->timer_bc = 0.0f;
        state->prev_phase_08 = 1U;
    }
}

void EgScript_ResetActorAndSetSpawnHeight(EgScriptW10Actor *actor) {
    s16 spec_idx;
    f32 spawn_y;

    EgEquip_ResetActorModelState(actor);
    spec_idx = actor->actor_id_13c;
    if (g_egequip_reward_table == 0xC) {
        g_egcore_model_specs[spec_idx].pos_d4 = 0.0f;
        g_egcore_model_specs[actor->actor_id_13c].pos_d0 = g_egscript_w10_spawn_height_alt;
    } else {
        g_egcore_model_specs[spec_idx].pos_d4 = g_egscript_w10_spawn_height_prev;
        g_egcore_model_specs[actor->actor_id_13c].pos_d0 = g_egscript_w10_spawn_height_default;
    }

    spec_idx = actor->actor_id_13c;
    spawn_y = g_egcore_model_specs[spec_idx].pos_d0;
    actor->prev_pos_10.y = spawn_y;
    actor->pos_00.y = spawn_y;
    g_egcore_model_specs[spec_idx].init_phase_d8 = 3U;
}

void EgScript_UpdateBackstepStrafeMotion(EgScriptW10Actor *actor, EgScriptW10State *state) {
    f32 deg_to_rad = g_egscript_w10_strafe_back_deg_to_rad;
    f32 pi = g_egscript_w10_strafe_back_pi;
    f32 min_step = g_egscript_w10_strafe_back_min_step;
    f32 ratio = actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad;
    f32 speed = 50.0f;

    EgWorld_LerpStepWrappedAngleClamped(&actor->rot_20.y, state->angle_14, ratio, min_step, pi);
    actor->pos_00.x += sinf(actor->rot_20.y + pi) * speed;
    actor->pos_00.z += sinf(actor->rot_20.y + pi) * speed;
    state->phase_09 = 4U;
    EgField_UpdateEntityAnim(actor, 4, 1);
}

void EgScript_UpdateSlowSidestepMotion(EgScriptW10Actor *actor, EgScriptW10State *state) {
    f32 deg_to_rad = g_egscript_w10_sidestep_slow_deg_to_rad;
    f32 min_step = g_egscript_w10_sidestep_slow_min_step;
    f32 pi = g_egscript_w10_sidestep_slow_pi;
    f32 half_pi = g_egscript_w10_sidestep_slow_half_pi;
    f32 ratio = actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad;
    f32 speed = 50.0f;

    EgWorld_LerpStepWrappedAngleClamped(&actor->rot_20.y, state->angle_14, ratio, min_step, pi);
    actor->pos_00.x -= sinf(state->angle_14 + half_pi) * speed;
    actor->pos_00.z -= CRT__cosf(state->angle_14 + half_pi) * speed;
    state->phase_09 = 3U;
    EgField_UpdateEntityAnim(actor, 3, 1);
}

void EgScript_InitActorModelSpecPattern(EgScriptW10Actor *actor) {
    s16 spec_idx = actor->actor_id_13c;
    EgScriptW10ModelConfig *config;
    s32 i;

    EgEquip_ResetActorModelState(actor);

    actor->model_data_110->config_24->pattern_109[0] = 0U;
    actor->model_data_110->config_24->pattern_109[1] = 0U;
    actor->model_data_110->config_24->pattern_109[2] = 0U;
    actor->model_data_110->config_24->pattern_109[3] = 0U;
    actor->model_data_110->config_24->pattern_109[4] = 3U;
    actor->model_data_110->config_24->pattern_109[5] = 0U;
    actor->model_data_110->config_24->pattern_109[6] = 3U;

    for (i = 6; i >= 0; i--) {
        config = actor->model_data_110->config_24;
        g_egcore_model_specs[spec_idx].u_dc.pattern_dc[i] = config->pattern_109[i];
    }

    actor->hover_flag_1b1 = 1U;
    actor->hover_flag_1b2 = 1U;
}

void EgScript_UpdateFastSidestepMotion(EgScriptW10Actor *actor, EgScriptW10State *state) {
    f32 deg_to_rad = g_egscript_w10_sidestep_fast_deg_to_rad;
    f32 pi = g_egscript_w10_sidestep_fast_pi;
    f32 half_pi = g_egscript_w10_sidestep_fast_half_pi;
    f32 ratio = actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad;
    f32 speed = 100.0f;

    EgWorld_LerpStepWrappedAngleClamped(&actor->rot_20.y, state->angle_14, ratio, deg_to_rad, pi);
    actor->pos_00.x -= sinf(state->angle_14 + half_pi) * speed;
    actor->pos_00.z -= CRT__cosf(state->angle_14 + half_pi) * speed;
    state->phase_09 = 3U;
    EgField_UpdateEntityAnim(actor, 3, 1);
}

f32 EgScript_CalcFacingActionWeightA(EgScriptW10Actor *actor, EgScriptW10State *state) {
    f32 half_pi = g_egscript_w10_facing_weight_half_pi;
    f32 angle_diff = EgUtil_AngleAbsDiff(state->angle_14, actor->rot_20.y);
    f32 angle_factor;
    f32 jitter;
    f32 dist;
    f32 dist_limit;

    if (half_pi < angle_diff) {
        angle_factor = 1.0f;
    } else {
        angle_factor = EgUtil_AngleAbsDiff(state->angle_14, actor->rot_20.y) / half_pi;
    }

    jitter = ((f32)rand() * g_egscript_w10_facing_weight_rand) * egscript_w10_f32_from_bits(0x30000000U);
    dist = state->dist_18;
    dist_limit = g_egscript_w10_facing_weight_dist;

    if (dist_limit < dist) {
        return ((angle_factor * 0.0f) + jitter) + g_egscript_w10_facing_weight_far_bias;
    }
    return ((angle_factor * ((dist_limit - dist) / dist_limit)) + jitter) + g_egscript_w10_facing_weight_near_bias;
}

void EgScript_UpdateActorBoundsAndCollision(EgScriptW10Actor *actor) {
    EgScriptW10ModelData *model_data = actor->model_data_110;
    s32 kind_cat = (s32)model_data->kind_02 / 1000;
    const EgScriptW10ModelBounds *bounds = model_data->bounds_08;
    f32 span_x = bounds->max_x_0c - bounds->min_x_08;
    f32 diameter;
    f32 height;

    actor->prev_pos_10 = actor->pos_00;
    if (kind_cat == 8 || (kind_cat & 1) != 0) {
        f32 span_z = bounds->max_z_1c - bounds->min_z_18;

        diameter = (span_x < span_z) ? span_z : span_x;
        height = bounds->max_y_14 - bounds->min_y_10;
    } else {
        f32 span_y = bounds->max_y_14 - bounds->min_y_10;

        diameter = (span_x < span_y) ? span_y : span_x;
        height = bounds->max_z_1c - bounds->min_z_18;
    }

    EgField_UpdateAndResolveCollisions(actor, &actor->push_work_160, diameter, height);
}

s32 EgScript_SetSlotItemFlagBit13(s32 item_code, s32 flag) {
    s32 slot_group = item_code % 10;
    s32 slot_number = item_code / 1000;
    s32 target_value = (item_code / 10) % 100;
    s32 idx = PackedLookup_FindValueIndex(slot_group, slot_number, target_value);
    u32 word0;

    if (idx == -1) {
        return 0;
    }

    word0 = g_egactor_slot_entries[idx].word0;
    word0 = (word0 & (~0x2000U)) | (((u32)flag & 1U) << 13);
    g_egactor_slot_entries[idx].word0 = word0;
    return 1;
}

s32 EgScript_GetOrResetSlotDurability(s32 slot_number, s32 target_value, s32 mode) {
    s32 slot_group = (s32)(g_egcore_party_status.flags_00 & 1U);
    s32 idx = PackedLookup_FindValueIndex(slot_group, slot_number, target_value);
    s32 val;

    if (idx == -1) {
        return -1;
    }

    if (mode == 1) {
        u32 party = g_egcore_party_status.flags_00 & 1U;
        EgScriptW10ItemBlock *item = g_egscript_inventory_blocks[((slot_number * 100) + target_value) * 2 + (s32)party];

        g_egactor_slot_entries[idx].broken_05 = 0U;
        g_egactor_slot_entries[idx].val_06 = item->max_durability_1c;
    }

    val = egscript_w10_u16_as_s16_s32(g_egactor_slot_entries[idx].val_06);
    if (val <= -1) {
        return 0;
    }
    return val;
}

s32 EgScript_GetOrSetSlotBrokenFlag(s32 slot_number, s32 target_value, s32 value) {
    s32 slot = (slot_number == 5) ? 0 : slot_number;
    s32 slot_group;
    s32 idx;

    if (slot >= 5) {
        return -1;
    }

    slot_group = (s32)(g_egcore_party_status.flags_00 & 1U);
    idx = PackedLookup_FindValueIndex(slot_group, slot, target_value);
    if (idx == -1) {
        return -1;
    }

    if (value == 2) {
        return (s32)g_egactor_slot_entries[idx].broken_05;
    }

    g_egactor_slot_entries[idx].broken_05 = (u8)value;
    return value;
}

s32 EgScript_GetOrSetSlotByte04(s32 slot_number, s32 target_value, s32 value) {
    s32 slot = (slot_number == 5) ? 0 : slot_number;
    s32 slot_group;
    s32 idx;

    if (slot >= 5) {
        return -1;
    }

    slot_group = (s32)(g_egcore_party_status.flags_00 & 1U);
    idx = PackedLookup_FindValueIndex(slot_group, slot, target_value);
    if (idx == -1) {
        return -1;
    }

    if (value == 5) {
        return (s32)g_egactor_slot_entries[idx].pad_04;
    }

    g_egactor_slot_entries[idx].pad_04 = (u8)value;
    return value;
}

void EgScript_DrawSlotItemIcons(s32 item_id) {
    s32 block_idx = (item_id + 800) * 2;
    u32 icon = (u32)g_egscript_inventory_blocks[block_idx]->icon_1b;

    EgBoot_CopyGsVramImage((s32)((icon * 8U) + 0x1A40U), 0, 0, 0x20, 0x10, 0x3B30, 0, 0, 0);
    icon = (u32)g_egscript_inventory_blocks[block_idx]->icon_1b;
    EgBoot_CopyGsVramImage((s32)(icon + 0x21C0U), 0, 0, 8, 2, 0x3FFD, 0, 0, 0);
}

s32 EgScript_CalcFlagCompletionPercent(void) {
    s32 count = 0;
    s32 i;
    s32 pct;

    for (i = 0; i < 128; i++) {
        u32 word = g_egscript_w10_flag_bits[i >> 5];

        count += (s32)((word >> (u32)(i & 31)) & 1U);
    }

    pct = (count * 100) / 51;
    if (pct >= 101) {
        pct = 100;
    }
    if (pct == 100 && count <= 50) {
        pct = 99;
    }
    return pct;
}
