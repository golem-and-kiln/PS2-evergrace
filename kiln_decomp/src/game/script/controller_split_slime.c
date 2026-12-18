#include "script/controller_split_slime.h"

static void egscript_w11_spawn_split_child(EgScriptW11Actor *actor, EgScriptW11State *state) {
    EgScriptW11ModelConfig *config = actor->model_data_110->config_24;
    void *saved_cursor = g_egcore_draw_slice_cursor;
    s32 tmpl_idx;
    s32 slot_idx;
    s32 i;

    state->stage_e4 += 1.0f;
    actor->scale_30.x *= 0.5f;
    actor->scale_30.y *= 0.5f;
    actor->scale_30.z *= 0.5f;
    state->scale_7c *= 0.5f;
    actor->diameter_208 *= 0.5f;
    actor->step_height_204 *= 0.5f;
    actor->float_20c *= 0.5f;

    for (i = 3; i >= 0; i--) {
        if (config->entries_80[i].anim_00 != 0xFFU) {
            state->ranges_80[i].min_dist = config->entries_80[i].min_dist_04 * state->scale_7c;
            state->ranges_80[i].max_dist = config->entries_80[i].max_dist_08 * state->scale_7c;
        }
    }

    tmpl_idx = 0;
    if ((s32)g_egactor_spawn_templates[0].kind_02 != state->spawn_kind_e8) {
        tmpl_idx = 1;
        while (tmpl_idx < EGSCRIPT_W11_TEMPLATE_COUNT &&
               (s32)g_egactor_spawn_templates[tmpl_idx].kind_02 != state->spawn_kind_e8) {
            tmpl_idx++;
        }
    }

    for (slot_idx = 0; slot_idx < EGSCRIPT_W11_ENTITY_POOL_SIZE; slot_idx++) {
        if (g_egboot_static_nodes_220[slot_idx].model_data_110 == NULL) {
            EgScriptW11Actor *child = &g_egboot_static_nodes_220[slot_idx];
            EgScriptW11State *child_state = &g_egcore_model_specs[slot_idx];
            EgScriptW11ModelData *tmpl = &g_egactor_spawn_templates[tmpl_idx];

            g_egcore_draw_slice_cursor = g_egequip_work_buffer_ptrs[slot_idx];
            EgCore_InitEntitySlot(child, tmpl, 3, NULL, NULL, NULL);
            child->pos_00.x = actor->pos_00.x;
            child->pos_00.w = 1.0f;
            child->pos_00.z = actor->pos_00.z;
            child->actor_id_13c = (s16)slot_idx;
            child->pos_00.y = actor->pos_00.y;
            child->val_200 = (u16)tmpl->config_24->val_02;
            child->layer_mask_148 = actor->layer_mask_148;
            child->rot_20.w = 1.0f;
            child->rot_20.y = state->geom_0c.angle_08;
            child_state->scale_7c = state->scale_7c;
            child->scale_30.x = state->scale_7c;
            child->scale_30.w = 1.0f;
            child->scale_30.z = state->scale_7c;
            child->scale_30.y = state->scale_7c;
            g_egcore_draw_slice_cursor = saved_cursor;
            child->diameter_208 = actor->diameter_208;
            child->step_height_204 = actor->step_height_204;
            child->float_20c = actor->float_20c;
            child->prev_pos_10 = child->pos_00;

            EgField_UpdateAndResolveCollisions(
                child,
                &child->push_work_1a0,
                child->diameter_208,
                child->step_height_204
            );
            EgScript_InitActorModelSpecDefaults(child);

            child->spawn_blocked_212 = 1U;
            child->pos_00.y = actor->push_work_1a0.y;
            child->dead_flag_143 = 0U;
            child->lock_motion_211 = 1U;
            child_state->stage_e4 = state->stage_e4;
            child_state->geom_0c.dist_0c = state->geom_0c.dist_0c;
            child_state->geom_0c.angle_08 = state->geom_0c.angle_08;
            child_state->phase_08 = 5U;
            break;
        }
    }
}

static void egscript_w11_spawn_triple_children(EgScriptW11Actor *actor, EgScriptW11State *state) {
    s32 tmpl_idx = 0;
    s32 spawn_idx;

    state->stage_e4 = 1.0f;
    if (g_egactor_spawn_templates[0].kind_02 != 0x1A) {
        tmpl_idx = 1;
        while (tmpl_idx < EGSCRIPT_W11_TEMPLATE_COUNT &&
               g_egactor_spawn_templates[tmpl_idx].kind_02 != 0x1A) {
            tmpl_idx++;
        }
    }

    for (spawn_idx = 2; spawn_idx >= 0; spawn_idx--) {
        void *saved_cursor = g_egcore_draw_slice_cursor;
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < EGSCRIPT_W11_ENTITY_POOL_SIZE; slot_idx++) {
            EgScriptW11Actor *child = &g_egboot_static_nodes_220[slot_idx];

            if (child->model_data_110 == NULL) {
                EgScriptW11State *child_state = &g_egcore_model_specs[slot_idx];
                EgScriptW11ModelData *tmpl = &g_egactor_spawn_templates[tmpl_idx];
                f32 angle_offset;

                g_egcore_draw_slice_cursor = g_egequip_work_buffer_ptrs[slot_idx];
                EgCore_InitEntitySlot(child, tmpl, 3, NULL, NULL, NULL);

                angle_offset = (f32)spawn_idx * g_egscript_w11_half_pi;
                g_egcore_draw_slice_cursor = saved_cursor;
                child->actor_id_13c = (s16)slot_idx;
                child->diameter_208 = actor->diameter_208 * 0.25f;
                child->layer_mask_148 = actor->layer_mask_148;
                child->step_height_204 = actor->step_height_204 * 0.25f;
                child->float_20c = actor->float_20c * 0.25f;
                child->rot_20.w = 1.0f;
                child->rot_20.y = actor->rot_20.y + angle_offset;
                child->pos_00.x = actor->pos_00.x + sinf(actor->rot_20.y) * child->diameter_208;
                child->pos_00.z = actor->pos_00.z + CRT__cosf(actor->rot_20.y) * child->diameter_208;
                child->pos_00.w = 1.0f;
                child->pos_00.y = actor->pos_00.y;
                child_state->scale_7c = state->scale_7c * 0.25f;
                child->val_200 = (u16)(tmpl->config_24->val_02 / 3);
                child->scale_30.x = child_state->scale_7c;
                child->scale_30.z = child_state->scale_7c;
                child->scale_30.y = child_state->scale_7c;
                child->scale_30.w = 1.0f;
                child->prev_pos_10 = child->pos_00;

                EgField_UpdateAndResolveCollisions(
                    child,
                    &child->push_work_1a0,
                    child->diameter_208,
                    child->step_height_204
                );
                EgScript_InitActorModelSpecDefaults(child);

                child->spawn_blocked_212 = 1U;
                child->pos_00.y = actor->push_work_1a0.y;
                child->dead_flag_143 = 0U;
                child->lock_motion_211 = 1U;
                child_state->geom_0c.dist_0c = state->geom_0c.dist_0c;
                child_state->stage_e4 = 1.0f;
                child_state->phase_08 = 7U;
                child_state->geom_0c.angle_08 = state->geom_0c.angle_08 + angle_offset;
                break;
            }
        }
    }
}

static void egscript_w11_run_action_decision_loop(EgScriptW11Actor *actor, EgScriptW11State *state) {
    do {
        EgEquip_UpdateActionDecision(actor, state);
        if (state->action_active_66 == 0U) {
            state->sub_67 = 0U;
            state->action_active_66 = 1U;
        }
    } while (state->phase_08 == 0xFEU);
}

s32 EgScript_UpdateSplitSlimeController(EgScriptW11Actor *actor, EgScriptW11State *state) {
    if (EgEquip_ReturnZero() != 0) {
        return 0;
    }
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    actor->gif_render_mode_13f = 1U;
    if (state->stage_e4 == 2.0f) {
        if (state->u_e0.bytes.step_e2 == 0U) {
            state->phase_08 = 0xDU;
        } else {
            state->u_e0.bytes.step_e2 = (u8)(state->u_e0.bytes.step_e2 - 1U);
        }
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        if (actor->hit_val_154 != 0 && (actor->flags_150 & 0x4000U) != 0U) {
            actor->flags_150 = 0U;
            actor->hit_val_154 = 0;
            if (state->stage_e4 < 2.0f) {
                egscript_w11_spawn_split_child(actor, state);
            }
        }
        egscript_w11_run_action_decision_loop(actor, state);
    }

    if (state->u_e0.bytes.mode_e0 == 0xFFU) {
        u32 roll = (((u32)rand() & 0xFFFFU) * 6U) >> 16;

        switch (roll) {
            case 0U:
                state->u_e0.bytes.mode_e0 = 1U;
                break;
            case 1U:
                state->u_e0.bytes.mode_e0 = 4U;
                break;
            case 2U:
                state->u_e0.bytes.mode_e0 = 8U;
                break;
            case 3U:
                state->u_e0.bytes.mode_e0 = (u8)(((g_egcore_party_status.flags_00 & 1U) << 3) + 0xDU);
                break;
            case 4U:
                state->u_e0.bytes.mode_e0 = (u8)((g_egcore_party_status.flags_00 & 1U) * 0x17U + 0x10U);
                break;
            case 5U:
                state->u_e0.bytes.mode_e0 = (u8)((g_egcore_party_status.flags_00 & 1U) * 6U + 0x13U);
                break;
            default:
                break;
        }
        state->u_e0.bytes.timer_e1 = 0x78U;
    }

    FlushCache(0);
    g_egscript_w11_state_table_140f28[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        EgScriptW11AnimState *anim = actor->anim_118;

        if ((s32)anim->duration_08 < (s32)anim->frame_06 + 2) {
            EgEquip_ResetActorEquipState(actor, state, 0);
            return 0;
        }
        return 1;
    }

    if (actor->pose_saved_1bd == 0U) {
        EgField_UpdateAndResolveCollisions(
            actor,
            &actor->push_work_1a0,
            actor->diameter_208,
            actor->step_height_204
        );
        EgEquip_UpdateActorVerticalAndCollision(actor);
        if (EgEquip_CheckActionRangeAndAnim(actor, state) != 0) {
            state->action_active_66 = 0U;
        }
    }
    return 1;
}

s32 EgScript_UpdateTripleSpawnActorController(EgScriptW11Actor *actor, EgScriptW11State *state) {
    s32 run_decision = 0;

    if (EgEquip_ReturnZero() != 0) {
        return 0;
    }
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->stage_e4 == 1.0f) {
        if (state->u_e0.bytes.step_e2 == 0U) {
            state->phase_08 = 0xDU;
        } else {
            state->u_e0.bytes.step_e2 = (u8)(state->u_e0.bytes.step_e2 - 1U);
        }

        if (state->phase_08 == 0U) {
            actor->flags_150 = 0U;
            actor->hit_val_154 = 0;
        } else if (EgEquip_ProcessActorDamageReaction(actor, state, actor->model_data_110->config_24->aggro_flag_108) != 0) {
            state->action_active_66 = 1U;
        } else if (state->phase_08 != 0xAU && state->phase_08 != 0xDU) {
            state->phase_08 = 7U;
        }
    } else if (state->phase_08 == 0xDU && state->stage_e4 == 0.0f) {
        egscript_w11_spawn_triple_children(actor, state);
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        run_decision = 1;
    }

    if (run_decision != 0 || state->phase_08 == 0xFEU) {
        egscript_w11_run_action_decision_loop(actor, state);
    }

    if (state->phase_09 == 0x7FU) {
        state->phase_09 = 0U;
    }

    g_egscript_w11_state_table_142fc8[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        EgScriptW11AnimState *anim = actor->anim_118;

        if ((s32)anim->duration_08 < (s32)anim->frame_06 + 2) {
            EgEquip_ResetActorEquipState(actor, state, 0);
            return 0;
        }
        return 1;
    }

    EgField_UpdateAndResolveCollisions(
        actor,
        &actor->push_work_1a0,
        actor->diameter_208,
        actor->step_height_204
    );
    EgEquip_UpdateActorVerticalAndCollision(actor);
    if (EgEquip_CheckActionRangeAndAnim(actor, state) != 0) {
        state->action_active_66 = 0U;
    }
    return 1;
}

s32 EgScript_UpdateTrackedEntityActorController(EgScriptW11Actor *actor, EgScriptW11State *state) {
    s32 run_phase_select = 0;

    if (EgEquip_ReturnZero() != 0) {
        return 0;
    }
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        EgEquip_ComputeTargetGeometry(actor, &g_egfield_spawn_pos, &state->geom_0c);
        EgEquip_ComputeTargetGeometry(
            actor,
            egscript_w11_entity_b_at(state->target_geom_28.slot_00),
            &state->target_geom_28
        );

        if (state->action_6a != 0U) {
            state->action_6a = (u8)(state->action_6a - 1U);
        }

        if (state->phase_08 != 0U) {
            if (g_egequip_reward_table == 2 && actor->mode_1f0 == 3U) {
                state->special_bit_6b = (u8)FlagTable_GetBit(2, 9);
            }

            if (EgEquip_ProcessActorDamageReaction(actor, state, actor->model_data_110->config_24->aggro_flag_108) != 0) {
                state->action_active_66 = 1U;
            } else if (state->phase_08 != 0xAU && state->phase_08 != 0xDU) {
                EgEquip_ComputeEvadePoint(actor, &g_egfield_spawn_pos, state, &state->geom_0c);
                if (state->action_active_66 != 1U || state->phase_08 == 0xFEU) {
                    EgEquip_UpdateEntityVisualScale(actor, state);
                    run_phase_select = 1;
                }
            }
        }
    }

    while (run_phase_select != 0 || state->phase_08 == 0xFEU) {
        run_phase_select = 0;
        if (g_egequip_reward_table == 2 && actor->mode_1f0 == 3U && FlagTable_GetBit(2, 2) == 0) {
            if (state->charge_in_range_d0 != 0U) {
                state->charge_in_range_d0 = 0U;
            } else {
                state->charge_in_range_d0 = (state->geom_0c.dist_0c < g_egscript_w11_charge_dist_limit) ? 1U : 0U;
            }
            state->phase_09 = 0U;
            state->phase_08 = 7U;
            EgCore_TriggerEntityAttachment(
                actor,
                (s32)actor->model_data_110->config_24->entries_80[state->attack_slot_b6].sfx_slot_offset_01 + 7
            );
        } else if (state->action_6a == 0U && state->geom_0c.dist_0c < state->ranges_80[1].min_dist) {
            state->phase_09 = 0xDU;
            state->phase_08 = 6U;
            EgCore_TriggerEntityAttachment(
                actor,
                (s32)actor->model_data_110->config_24->entries_80[state->attack_slot_b6].sfx_slot_offset_01 + 7
            );
            state->attack_slot_b6 = 1U;
        } else if (state->action_6a == 0U && state->geom_0c.dist_0c < state->ranges_80[0].min_dist) {
            state->phase_09 = 0xCU;
            state->phase_08 = 6U;
            EgCore_TriggerEntityAttachment(
                actor,
                (s32)actor->model_data_110->config_24->entries_80[state->attack_slot_b6].sfx_slot_offset_01 + 7
            );
            state->attack_slot_b6 = 0U;
        } else if (state->geom_0c.dist_0c < g_egscript_w11_close_dist_limit) {
            state->phase_08 = 3U;
            state->timer_bc = state->geom_0c.dist_0c + state->geom_0c.dist_0c;
            state->val_b8 = state->geom_0c.angle_08;
        } else {
            state->phase_08 = 4U;
            state->val_b8 = state->geom_0c.angle_08;
            state->timer_bc = state->geom_0c.dist_0c - 2000.0f;
        }
        state->sub_67 = 0U;
        state->action_active_66 = 1U;
    }

    g_egscript_w11_state_table_140560[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        EgScriptW11AnimState *anim = actor->anim_118;

        if (anim->state_04 != 9U) {
            return 1;
        }
        if ((s32)anim->duration_08 < (s32)anim->frame_06 + 2) {
            EgEquip_ResetActorEquipState(actor, state, 0);
            return 0;
        }
        return 1;
    }

    EgField_UpdateAndResolveCollisions(
        actor,
        &actor->push_work_1a0,
        actor->diameter_208,
        actor->step_height_204
    );
    EgEquip_UpdateActorVerticalAndCollision(actor);
    if (EgEquip_CheckActionRangeAndAnim(actor, state) != 0) {
        state->action_active_66 = 0U;
    }
    return 1;
}

s32 EgScript_UpdateAiWeightedActorController(EgScriptW11Actor *actor, EgScriptW11State *state) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist_sq;
    u32 tick_state;
    s32 effect_id;

    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        do {
            if (EgActor_StepAiDecisionTick(actor, state) != 0) {
                EgActor_SelectNextAiState(actor, state, g_egscript_w11_weight_table_149220);
                if (state->phase_08 == 6U) {
                    u8 slot = state->attack_slot_b6;

                    if (slot == 0U) {
                        state->phase_09 = 4U;
                    } else if (slot == 2U) {
                        state->phase_09 = 0x3CU;
                    } else {
                        state->phase_09 = actor->model_data_110->config_24->entries_80[slot].anim_00;
                    }
                }
            }
            if (state->action_active_66 == 0U) {
                state->sub_67 = 0U;
                state->action_active_66 = 1U;
            }
        } while (state->phase_08 == 0xFEU);
    }

    g_egscript_w11_state_table_149220[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        EgScriptW11AnimState *anim = actor->anim_118;

        if (anim->state_04 != 9U) {
            return 1;
        }
        if (anim->frame_06 >= anim->duration_08) {
            EgEquip_ResetActorEquipState(actor, state, 0);
            return 0;
        }
        return 1;
    }

    dx = actor->pos_00.x - actor->prev_pos_10.x;
    dy = actor->pos_00.y - actor->prev_pos_10.y;
    dz = actor->pos_00.z - actor->prev_pos_10.z;
    dist_sq = ((dx * dx) + (dy * dy)) + (dz * dz);

    if (g_egscript_w11_move_dist_sq_limit < dist_sq) {
        effect_id = 0x8B;
        EgRender_DispatchEffectSlot(0, 0x18, 0, &effect_id, actor);
    } else if (6400.0f < dist_sq) {
        if ((g_egequip_default_state_id % 6U) == 0U) {
            effect_id = 0x8B;
            EgRender_DispatchEffectSlot(0, 0x18, 0, &effect_id, actor);
        }
    }

    tick_state = g_egequip_default_state_id;
    if ((tick_state & 1U) == 1U) {
        effect_id = 0x8A;
        EgRender_DispatchEffectSlot(0, 0x18, 0, &effect_id, actor);
        tick_state = g_egequip_default_state_id;
    }
    if ((tick_state & 0x1FU) == 0U) {
        effect_id = 0x89;
        EgRender_DispatchEffectSlot(0, 0x18, 0, &effect_id, actor);
    }

    EgField_UpdateAndResolveCollisions(
        actor,
        &actor->push_work_1a0,
        actor->diameter_208,
        actor->step_height_204
    );
    if (EgEquip_CheckActionRangeAndAnim(actor, state) != 0) {
        state->action_active_66 = 0U;
    }
    return 1;
}

s32 EgScript_UpdateHoveringActorController(EgScriptW11Actor *actor, EgScriptW11State *state) {
    u32 rem;
    f32 base_y;

    if (EgEquip_ReturnZero() != 0) {
        return 0;
    }
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    state->u_e0.counter -= 1;
    if (state->u_e0.counter == 0) {
        state->phase_08 = 0xDU;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        EgEquip_ComputeTargetGeometry(actor, &g_egfield_spawn_pos, &state->geom_0c);
        if (state->action_6a != 0U) {
            state->action_6a = (u8)(state->action_6a - 1U);
        }

        if (state->phase_08 != 0U) {
            if (EgEquip_ProcessActorDamageReaction(actor, state, actor->model_data_110->config_24->aggro_flag_108) != 0) {
                state->action_active_66 = 1U;
                if (state->phase_08 == 0xDU) {
                    state->phase_09 = 9U;
                }
            } else if (state->phase_08 != 0xAU && state->phase_08 != 0xDU) {
                EgEquip_ComputeEvadePoint(actor, &g_egfield_spawn_pos, state, &state->geom_0c);
                if (state->action_active_66 == 0U) {
                    state->phase_08 = 3U;
                    state->action_active_66 = 1U;
                } else if (state->phase_08 == 0xFEU) {
                    state->action_active_66 = 1U;
                } else if (state->val_b4 == 0U) {
                    state->phase_08 = 3U;
                    state->action_active_66 = 1U;
                }
            }
        }
    }

    FlushCache(0);
    g_egscript_w11_state_table_144fd0[state->phase_08](actor, state);

    base_y = g_egfield_spawn_pos.pos_00.y - g_egfield_spawn_pos.float_2b4;
    rem = (g_egequip_default_state_id + (u32)(s32)actor->actor_id_13c) % 0x84U;
    actor->pos_00.y = base_y - (sinf((f32)rem / 21.0f) * 128.0f);

    if (state->phase_08 == 0xDU) {
        EgScriptW11AnimState *anim = actor->anim_118;

        if ((s32)anim->duration_08 < (s32)anim->frame_06 + 2) {
            EgEquip_ResetActorEquipState(actor, state, 0);
            return 0;
        }
        return 1;
    }

    EgField_UpdateAndResolveCollisions(
        actor,
        &actor->push_work_1a0,
        actor->diameter_208,
        actor->step_height_204
    );
    return 1;
}

s32 EgScript_UpdateBoundedActorController(EgScriptW11Actor *actor, EgScriptW11State *state) {
    if (EgEquip_ReturnZero() != 0) {
        return 0;
    }
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        egscript_w11_run_action_decision_loop(actor, state);
    }

    g_egscript_w11_state_table_145d18[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        EgScriptW11AnimState *anim = actor->anim_118;

        if (anim->state_04 != 9U) {
            return 1;
        }
        if ((s32)anim->duration_08 < (s32)anim->frame_06 + 2) {
            EgEquip_ResetActorEquipState(actor, state, 0);
            return 0;
        }
        return 1;
    }

    EgField_UpdateAndResolveCollisions(
        actor,
        &actor->push_work_1a0,
        actor->diameter_208,
        actor->step_height_204
    );
    EgEquip_UpdateActorVerticalAndCollision(actor);

    if (g_egscript_w11_zone_x_min < actor->pos_00.x &&
        actor->pos_00.x < g_egscript_w11_zone_xz_max &&
        actor->pos_00.z < g_egscript_w11_zone_xz_max) {
        actor->pos_00.y = egscript_w11_f32_from_bits(0xC6B50000U) - actor->model_data_110->config_24->float_128;
    }

    if (EgEquip_CheckActionRangeAndAnim(actor, state) != 0) {
        state->action_active_66 = 0U;
    }
    return 1;
}
