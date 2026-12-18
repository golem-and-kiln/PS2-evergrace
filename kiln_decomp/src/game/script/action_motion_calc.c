#include "script/action_motion_calc.h"

void EgScript_ResetActorAndApplyStage2Spawn(EgScriptW9Actor *actor) {
    EgScriptW9Actor *cur;
    s32 count;
    s32 i;

    EgEquip_ResetActorModelState(actor);
    if (g_egequip_reward_table != 2) {
        return;
    }
    if (actor->mode_1f0 != 3U) {
        return;
    }

    count = g_egboot_entity_b_count;
    cur = g_egboot_entity_b_list;
    for (i = 0; i < count; i++) {
        if (cur != NULL) {
            EgScriptW9ModelData *model_data = cur->model_data_110;
            if (model_data != NULL && model_data->kind_02 == 5) {
                s16 actor_idx = actor->actor_id_13c;
                u8 partner_id = egscript_w9_low_u8_from_s16(cur->actor_id_13c);
                g_egcore_model_specs[actor_idx].slot_28 = (u8)(partner_id + 1U);
                g_egcore_model_specs[actor_idx].mode_29 = 2U;
                break;
            }
        }
        cur++;
    }

    actor->pos_00.x = g_egscript_w9_stage2_spawn_x;
    actor->pos_00.y = g_egscript_w9_stage2_spawn_y;
    actor->pos_00.z = g_egscript_w9_stage2_spawn_z;
    g_egcore_model_specs[actor->actor_id_13c].reset_active_6b = 1U;
}

void EgScript_UpdateTimedTurnStepAction(EgScriptW9Actor *actor, EgScriptW9State *state) {
    switch (state->sub_67) {
        case 0U: {
            EgScriptW9ModelConfig *config = actor->model_data_110->config_24;
            f32 target_angle;
            f32 step;

            if (state->use_target_yaw_d0 == 0U) {
                target_angle = state->target_angle_30;
                step = config->turn_rate_74 * g_egscript_w9_timed_turn_deg_to_rad_a;
            } else {
                target_angle = state->angle_14;
                step = config->anim_turn_rate_78 * g_egscript_w9_timed_turn_deg_to_rad_b;
            }

            if (EgWorld_StepWrappedAngle(&actor->rot_20.y, target_angle, step) != 0) {
                state->sub_67 = 1U;
                state->phase_09 = 0x0DU;
            }
            break;
        }
        case 1U:
            if (EgEquip_ApplyActionRootMotionAndAdvance(actor, state, 1) != 0) {
                state->phase_09 = 0U;
                state->sub_67 = 2U;
                state->action_6a = actor->model_data_110->config_24->entries_80[1].action_0c;
            }
            break;
        case 2U:
            EgEquip_ApplyActionRootMotionAndAdvance(actor, state, 1);
            state->action_6a = (u8)(state->action_6a - 1U);
            if (state->action_6a == 0U) {
                state->action_active_66 = 0U;
                state->prev_phase_08 = 0xFEU;
            }
            break;
        default:
            break;
    }
}

s32 EgScript_UpdateAerialDiveAttack(EgScriptW9Actor *actor, EgScriptW9State *state) {
    EgScriptW9AnimState *anim;

    actor->color_10c = 127.0f;
    actor->timer_158 = actor->timer_158 - 1;
    actor->gif_render_mode_13f = 0U;
    if ((actor->flags_150 & 0x00FE0000ULL) == 0x00080000ULL) {
        return 1;
    }

    if (state->phase_09 == 0x10U) {
        f32 angle_diff = EgUtil_AngleAbsDiff(state->angle_14, actor->rot_20.y);
        if (angle_diff <= g_egscript_w9_dive_angle_limit) {
            state->phase_09 = 0x17U;
            state->timer_dc = 10U;
        }
    }

    EgEquip_ApplyActionRootMotionAndAdvance(actor, state, 1);
    EgWorld_StepFloatTowards(&actor->pos_00.y, actor->ground_y_1a4, 256.0f);

    anim = actor->anim_118;
    if (anim->state_04 != state->phase_09) {
        return 0;
    }
    return (anim->frame_06 >= anim->duration_08) ? 1 : 0;
}

void EgScript_UpdatePivotChaseMotion(EgScriptW9Actor *actor, EgScriptW9State *state) {
    EgEquip_UpdateEntityVisualScale(actor, state);
    state->phase_09 = 4U;

    if (state->pivot_turn_enabled_0b != 0U) {
        f32 angle_diff = EgUtil_WrapAngle(actor->rot_20.y - actor->target_yaw_1b8);
        s32 should_pivot = 0;

        if (0.0f < angle_diff) {
            if (g_egscript_w9_pivot_turn_thresh_pos < angle_diff) {
                should_pivot = 1;
            }
        } else {
            if (g_egscript_w9_pivot_turn_thresh_neg < -angle_diff) {
                should_pivot = 1;
            }
        }

        if (should_pivot != 0) {
            f32 next_yaw;
            if (angle_diff < 0.0f) {
                next_yaw = actor->rot_20.y + g_egscript_w9_pivot_turn_step_pos;
            } else {
                next_yaw = actor->rot_20.y - g_egscript_w9_pivot_turn_step_neg;
            }
            actor->rot_20.y = EgUtil_WrapAngle(next_yaw);
            EgField_UpdateEntityAnim(actor, 5, 1);
        } else {
            EgEquip_ApplyActionRootMotionAndAdvance(actor, state, 1);
        }
    } else {
        f32 turn_step = actor->model_data_110->config_24->turn_rate_74 * g_egscript_w9_pivot_deg_to_rad;
        EgWorld_StepWrappedAngle(&actor->rot_20.y, state->angle_14, turn_step);
        EgEquip_ApplyActionRootMotionAndAdvance(actor, state, 1);
    }

    if (state->dist_18 < g_egscript_w9_pivot_chase_dist_limit) {
        state->prev_phase_08 = 1U;
    }
}

void EgScript_UpdateVerticalPhaseAction(EgScriptW9Actor *actor, EgScriptW9State *state) {
    EgScriptW9AnimState *anim;
    u16 frame;

    if (state->phase_d8 == 0U) {
        EgField_UpdateEntityAnimAlt(actor, 0x3C, 0);
        anim = actor->anim_118;
        frame = anim->frame_06;
        if (frame < 0x40U) {
            actor->pos_00.y -= 110.0f;
        } else if (frame < 0x78U) {
            actor->pos_00.y += 110.0f;
        }

        if (anim->state_04 == 0x3CU && anim->frame_06 >= anim->duration_08) {
            state->phase_d8 = 1U;
            state->prev_phase_08 = 0xFEU;
        }
    } else {
        EgField_UpdateEntityAnim(actor, 0x3D, 0);
        anim = actor->anim_118;
        frame = anim->frame_06;
        if (frame < 0x3CU) {
            actor->pos_00.y += 95.0f;
        } else if (frame < 0x78U) {
            actor->pos_00.y -= 95.0f;
        }

        if (anim->state_04 == 0x3DU && anim->frame_06 >= anim->duration_08) {
            EgCore_UpdateModelMatrixAndQuad(actor);
            state->phase_d8 = 3U;
            state->prev_phase_08 = 0xFEU;
        }
    }
}

void EgScript_UpdateConfiguredModeAction(EgScriptW9Actor *actor, EgScriptW9State *state) {
    switch (state->sub_67) {
        case 0U: {
            u8 mode = state->mode_b6;
            if (mode == 0U) {
                state->sub_67 = 1U;
            } else {
                f32 step;
                state->phase_09 = mode;
                EgField_UpdateEntityAnim(actor, 1, 1);
                step = actor->model_data_110->config_24->turn_rate_74 * g_egscript_w9_mode_turn_deg_to_rad;
                if (EgWorld_StepWrappedAngle(&actor->rot_20.y, state->angle_14, step) != 0) {
                    state->sub_67 = 1U;
                }
            }
            break;
        }
        case 1U: {
            EgScriptW9AnimState *anim;
            u8 mode = state->mode_b6;

            state->phase_09 = actor->model_data_110->config_24->entries_80[mode].anim_00;
            EgEquip_ApplyActionRootMotionAndAdvance(actor, state, 1);

            anim = actor->anim_118;
            if (anim->state_04 == state->phase_09 && anim->frame_06 >= anim->duration_08) {
                mode = state->mode_b6;
                state->prev_phase_08 = 0xFEU;
                state->action_6a = actor->model_data_110->config_24->entries_80[mode].action_0c;
            }
            break;
        }
        default:
            break;
    }
}

f32 EgScript_CalcRetreatActionWeightA(EgScriptW9Actor *actor, EgScriptW9State *state) {
    f32 pi = g_egscript_w9_retreat_weight_a_pi;
    f32 angle_diff = EgUtil_AngleAbsDiff(state->angle_14 + pi, g_egfield_spawn_pos.rot_20.y);
    f32 angle_factor;
    f32 action_scale;
    f32 jitter;
    f32 dist;
    f32 dist_limit;
    f32 base;
    f32 bias;

    (void)actor;
    if (pi < angle_diff) {
        angle_factor = 0.0f;
    } else {
        f32 clamped_diff = EgUtil_AngleAbsDiff(state->angle_14 + pi, g_egfield_spawn_pos.rot_20.y);
        angle_factor = (pi - clamped_diff) / pi;
    }

    action_scale = (f32)state->action_6a;
    jitter = ((f32)rand() * g_egscript_w9_retreat_weight_a_rand) * (1.0f / 2147483648.0f);
    dist = state->dist_18;
    dist_limit = g_egscript_w9_retreat_weight_a_dist;

    if (dist_limit < dist) {
        base = angle_factor * 0.0f;
        bias = g_egscript_w9_retreat_weight_a_far_bias;
    } else {
        base = angle_factor * ((dist_limit - dist) / dist_limit);
        bias = g_egscript_w9_retreat_weight_a_near_bias;
    }

    return ((base * action_scale) / 60.0f) + jitter + bias;
}

void EgScript_UpdateBackstepDriftMotion(EgScriptW9Actor *actor, EgScriptW9State *state) {
    f32 deg_to_rad = g_egscript_w9_backstep_drift_deg_to_rad;
    f32 pi = g_egscript_w9_backstep_drift_pi;
    f32 min_step = g_egscript_w9_backstep_drift_min_step;
    f32 speed = 50.0f;

    EgWorld_LerpStepWrappedAngleClamped(
        &actor->rot_20.y,
        state->angle_14,
        actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad,
        min_step,
        pi
    );
    EgWorld_LerpStepWrappedAngleClamped(
        &state->strafe_yaw_e0,
        state->angle_14 + pi,
        actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad,
        min_step,
        pi
    );

    actor->pos_00.x += sinf(state->strafe_yaw_e0) * speed;
    actor->pos_00.z += CRT__cosf(state->strafe_yaw_e0) * speed;
    EgField_UpdateEntityAnim(actor, (s32)state->phase_09, 1);
}

void EgScript_UpdateForwardStepMotion(EgScriptW9Actor *actor, EgScriptW9State *state) {
    f32 deg_to_rad = g_egscript_w9_forward_step_deg_to_rad;
    f32 min_step = g_egscript_w9_forward_step_min_step;
    f32 pi = g_egscript_w9_forward_step_pi;
    f32 speed = 100.0f;

    EgWorld_LerpStepWrappedAngleClamped(
        &actor->rot_20.y,
        state->angle_14,
        actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad,
        min_step,
        pi
    );
    EgWorld_LerpStepWrappedAngleClamped(
        &state->strafe_yaw_e0,
        state->angle_14,
        actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad,
        min_step,
        pi
    );

    actor->pos_00.x += sinf(state->strafe_yaw_e0) * speed;
    actor->pos_00.z += CRT__cosf(state->strafe_yaw_e0) * speed;
    state->phase_09 = 4U;
    EgField_UpdateEntityAnim(actor, 4, 1);
}

f32 EgScript_CalcRetreatActionWeightB(EgScriptW9Actor *actor, EgScriptW9State *state) {
    f32 pi;
    f32 angle_diff;
    f32 angle_factor;
    f32 jitter;
    f32 dist;
    f32 dist_limit;

    (void)actor;
    if (state->timer_dc == 0U) {
        return 0.0f;
    }

    pi = g_egscript_w9_retreat_weight_b_pi;
    angle_diff = EgUtil_AngleAbsDiff(state->angle_14 + pi, g_egfield_spawn_pos.rot_20.y);
    if (pi < angle_diff) {
        angle_factor = 0.0f;
    } else {
        f32 clamped_diff = EgUtil_AngleAbsDiff(state->angle_14 + pi, g_egfield_spawn_pos.rot_20.y);
        angle_factor = (pi - clamped_diff) / pi;
    }

    jitter = ((f32)rand() * g_egscript_w9_retreat_weight_b_rand) * (1.0f / 2147483648.0f);
    dist = state->dist_18;
    dist_limit = g_egscript_w9_retreat_weight_b_dist;

    if (dist_limit < dist) {
        return ((angle_factor * 0.0f) + jitter) + g_egscript_w9_retreat_weight_b_far_bias;
    }
    return ((angle_factor * ((dist_limit - dist) / dist_limit)) + jitter) + g_egscript_w9_retreat_weight_b_near_bias;
}

void EgScript_UpdateBackpedalTurnMotion(EgScriptW9Actor *actor, EgScriptW9State *state) {
    f32 pi = g_egscript_w9_backpedal_turn_pi;
    f32 deg_to_rad = g_egscript_w9_backpedal_turn_deg_to_rad;
    f32 orig_yaw = actor->rot_20.y;
    f32 move_speed = 100.0f;
    f32 yaw_delta;
    f32 anim_rate;
    f32 thresh;
    u8 phase;

    EgWorld_LerpStepWrappedAngleClamped(
        &actor->rot_20.y,
        state->angle_14 + pi,
        actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad,
        deg_to_rad,
        pi
    );

    actor->pos_00.x += sinf(actor->rot_20.y) * move_speed;
    actor->pos_00.z += CRT__cosf(actor->rot_20.y) * move_speed;
    yaw_delta = EgUtil_AngleSignedDiff(actor->rot_20.y, orig_yaw);

    anim_rate = actor->model_data_110->config_24->anim_turn_rate_78;
    thresh = anim_rate * 0.5f;
    if (thresh < yaw_delta) {
        phase = 2U;
    } else if (yaw_delta < (-anim_rate * 0.5f)) {
        phase = 3U;
    } else {
        phase = 4U;
    }

    state->phase_09 = phase;
    EgField_UpdateEntityAnim(actor, (s32)state->phase_09, 1);
}

void EgScript_UpdateForwardTurnMotion(EgScriptW9Actor *actor, EgScriptW9State *state) {
    f32 deg_to_rad = g_egscript_w9_forward_turn_deg_to_rad;
    f32 pi = g_egscript_w9_forward_turn_pi;
    f32 orig_yaw = actor->rot_20.y;
    f32 move_speed = 100.0f;
    f32 yaw_delta;
    f32 anim_rate;
    f32 thresh;
    u8 phase;

    EgWorld_LerpStepWrappedAngleClamped(
        &actor->rot_20.y,
        state->angle_14,
        actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad,
        deg_to_rad,
        pi
    );

    actor->pos_00.x += sinf(actor->rot_20.y) * move_speed;
    actor->pos_00.z += CRT__cosf(actor->rot_20.y) * move_speed;
    yaw_delta = EgUtil_AngleSignedDiff(actor->rot_20.y, orig_yaw);

    anim_rate = actor->model_data_110->config_24->anim_turn_rate_78;
    thresh = anim_rate * 0.5f;
    if (thresh < yaw_delta) {
        phase = 2U;
    } else if (yaw_delta < (-anim_rate * 0.5f)) {
        phase = 3U;
    } else {
        phase = 4U;
    }

    state->phase_09 = phase;
    EgField_UpdateEntityAnim(actor, (s32)state->phase_09, 1);
}

f32 EgScript_CalcHalfPiRetreatWeight(EgScriptW9Actor *actor, EgScriptW9State *state) {
    f32 pi = g_egscript_w9_half_pi_retreat_pi;
    f32 half_pi = g_egscript_w9_half_pi_retreat_half_pi;
    f32 angle_diff = EgUtil_AngleAbsDiff(state->angle_14 + pi, g_egfield_spawn_pos.rot_20.y);
    f32 angle_factor;
    f32 jitter;
    f32 dist;
    f32 dist_limit;

    (void)actor;
    if (half_pi < angle_diff) {
        angle_factor = 0.0f;
    } else {
        f32 clamped_diff = EgUtil_AngleAbsDiff(state->angle_14 + pi, g_egfield_spawn_pos.rot_20.y);
        angle_factor = (half_pi - clamped_diff) / half_pi;
    }

    jitter = ((f32)rand() * g_egscript_w9_half_pi_retreat_rand) * (1.0f / 2147483648.0f);
    dist = state->dist_18;
    dist_limit = g_egscript_w9_half_pi_retreat_dist;

    if (dist_limit < dist) {
        return ((angle_factor * 0.0f) + jitter) + g_egscript_w9_half_pi_retreat_far_bias;
    }
    return ((angle_factor * ((dist_limit - dist) / dist_limit)) + jitter) + g_egscript_w9_half_pi_retreat_near_bias;
}

f32 EgScript_CalcPiRetreatWeight(EgScriptW9Actor *actor, EgScriptW9State *state) {
    f32 pi = g_egscript_w9_pi_retreat_pi;
    f32 angle_diff = EgUtil_AngleAbsDiff(state->angle_14 + pi, g_egfield_spawn_pos.rot_20.y);
    f32 angle_factor;
    f32 jitter;
    f32 dist;
    f32 dist_limit;

    (void)actor;
    if (pi < angle_diff) {
        angle_factor = 0.0f;
    } else {
        f32 clamped_diff = EgUtil_AngleAbsDiff(state->angle_14 + pi, g_egfield_spawn_pos.rot_20.y);
        angle_factor = (pi - clamped_diff) / pi;
    }

    jitter = ((f32)rand() * g_egscript_w9_pi_retreat_rand) * (1.0f / 2147483648.0f);
    dist = state->dist_18;
    dist_limit = g_egscript_w9_pi_retreat_dist;

    if (dist_limit < dist) {
        return ((angle_factor * 0.0f) + jitter) + g_egscript_w9_pi_retreat_far_bias;
    }
    return ((angle_factor * ((dist_limit - dist) / dist_limit)) + jitter) + g_egscript_w9_pi_retreat_near_bias;
}

s32 EgScript_CalcSlotGroupCompletionPercent(s32 slot_group) {
    s32 matched_count = 0;
    s32 total_count = 0;
    s32 slot_idx;
    s32 pct;

    for (slot_idx = 0; slot_idx < 5; slot_idx++) {
        u32 packed = g_egactor_group_table->rows[slot_group].slots[slot_idx];
        u32 table_off = egscript_w9_packed_table_offset(packed);
        const u8 *entry_bytes = &g_egactor_group_table->bytes[table_off];

        if (*entry_bytes != 0xFFU) {
            s32 base_idx = egscript_w9_packed_base_index(packed);
            s32 step = 0;

            while (entry_bytes[step] != 0xFFU) {
                u32 flags = g_egactor_slot_entries[base_idx + step].word0;
                u32 kind = (flags >> 14) & 3U;

                if (kind != 0U) {
                    if (kind == 1U) {
                        total_count++;
                    }
                    if ((flags & 3U) != 0U) {
                        matched_count++;
                    }
                }
                step++;
            }
        }
    }

    pct = (matched_count * 100) / total_count;
    if (pct > 100) {
        pct = 100;
    }
    if (pct == 100 && matched_count < total_count) {
        pct = 99;
    }
    if (pct == 0) {
        pct = (0 < matched_count) ? 1 : 0;
    }
    return pct;
}
