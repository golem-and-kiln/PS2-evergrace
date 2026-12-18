#include "script/controller_warp_attack.h"

static void egscript_w12_run_action_decision_loop(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    do {
        EgEquip_UpdateActionDecision(actor, state);
        if (state->action_active_66 == 0U) {
            state->sub_67 = 0U;
            state->action_active_66 = 1U;
        }
    } while (state->phase_08 == 0xFEU);
}

static void egscript_w12_run_ai_decision_loop(
    EgScriptW12Actor *actor,
    EgScriptW12State *state,
    const EgScriptW12WeightCallback *weight_table,
    s32 is_boss_tick
) {
    do {
        s32 should_select = is_boss_tick
            ? EgActor_StepBossAiDecisionTick(actor, state)
            : EgActor_StepAiDecisionTick(actor, state);

        if (should_select != 0) {
            EgActor_SelectNextAiState(actor, state, weight_table);
        }
        if (state->action_active_66 == 0U) {
            state->sub_67 = 0U;
            state->action_active_66 = 1U;
        }
    } while (state->phase_08 == 0xFEU);
}

static s32 egscript_w12_finish_death_phase_strict(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    EgScriptW12AnimState *anim = actor->anim_118;

    if (anim->state_04 != 9U) {
        return 1;
    }
    if (anim->frame_06 >= anim->duration_08) {
        EgEquip_ResetActorEquipState(actor, state, 0);
        return 0;
    }
    return 1;
}

static s32 egscript_w12_finish_death_phase_lead(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    EgScriptW12AnimState *anim = actor->anim_118;

    if (anim->state_04 != 9U) {
        return 1;
    }
    if ((s32)anim->duration_08 < (s32)anim->frame_06 + 2) {
        EgEquip_ResetActorEquipState(actor, state, 0);
        return 0;
    }
    return 1;
}

static s32 egscript_w12_step_collision_and_anim(
    EgScriptW12Actor *actor,
    EgScriptW12State *state,
    s32 update_vertical
) {
    EgField_UpdateAndResolveCollisions(
        actor,
        &actor->push_work_1a0,
        actor->diameter_208,
        actor->step_height_204
    );
    if (update_vertical != 0) {
        EgEquip_UpdateActorVerticalAndCollision(actor);
    }
    if (EgEquip_CheckActionRangeAndAnim(actor, state) != 0) {
        state->action_active_66 = 0U;
    }
    return 1;
}

s32 EgScript_UpdateAttackMotionAActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        egscript_w12_run_ai_decision_loop(actor, state, g_egscript_w12_weight_table_140168, 0);
    }

    g_egscript_w12_state_table_140168[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_lead(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateLeapDashActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        egscript_w12_run_ai_decision_loop(actor, state, g_egscript_w12_weight_table_141860, 0);
    }

    g_egscript_w12_state_table_141860[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_strict(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateHoverStrafeActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        egscript_w12_run_ai_decision_loop(actor, state, g_egscript_w12_weight_table_141ec8, 0);
    }

    g_egscript_w12_state_table_141ec8[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_strict(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateBossGuardActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        egscript_w12_run_ai_decision_loop(actor, state, g_egscript_w12_weight_table_142348, 1);
    }

    g_egscript_w12_state_table_142348[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_lead(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateStandardAiActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        egscript_w12_run_ai_decision_loop(actor, state, g_egscript_w12_weight_table_142858, 0);
    }

    g_egscript_w12_state_table_142858[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_lead(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateLeapChargeActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        egscript_w12_run_ai_decision_loop(actor, state, g_egscript_w12_weight_table_1429a0, 0);
    }

    g_egscript_w12_state_table_1429a0[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_strict(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateWarpScaleActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        do {
            EgEquip_UpdateActionDecision(actor, state);
            if (state->action_active_66 == 0U) {
                state->action_active_66 = 1U;
                if (state->phase_08 == 6U && state->phase_09 == 0xEU) {
                    state->sub_67 = 5U;
                } else {
                    state->sub_67 = 0U;
                }
            }
        } while (state->phase_08 == 0xFEU);
    }

    g_egscript_w12_state_table_1434a0[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_lead(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateStrafeHoverActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        do {
            if (actor->model_data_110->kind_02 == 0x1C) {
                actor->model_data_110->config_24->aggro_flag_108 =
                    (FlagTable_GetBit(0xB, 0xF) == 0) ? 1U : 0U;
            }
            if (EgActor_StepAiDecisionTick(actor, state) != 0) {
                EgActor_SelectNextAiState(actor, state, g_egscript_w12_weight_table_143770);
            }
            if (state->action_active_66 == 0U) {
                state->sub_67 = 0U;
                state->action_active_66 = 1U;
            }
        } while (state->phase_08 == 0xFEU);
    }

    g_egscript_w12_state_table_143770[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_strict(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateFadeChargeActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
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
        EgEquip_ComputeEvadePoint(actor, &g_egfield_spawn_pos, state, &state->geom_0c);
        if (state->phase_08 != 0U) {
            EgEquip_ProcessActorDamageReaction(actor, state, 2U);
        }
    }

    g_egscript_w12_state_table_143fe8[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_lead(actor, state);
    }

    EgField_UpdateAndResolveCollisions(
        actor,
        &actor->push_work_1a0,
        actor->diameter_208,
        actor->step_height_204
    );
    return 1;
}

s32 EgScript_UpdateGuardedAttackActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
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
        egscript_w12_run_action_decision_loop(actor, state);
    }

    g_egscript_w12_state_table_1447f8[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_lead(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateStepHeightActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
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
        egscript_w12_run_action_decision_loop(actor, state);
    }

    g_egscript_w12_state_table_144b90[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_lead(actor, state);
    }

    if (state->phase_08 == 6U) {
        actor->step_height_204 = actor->model_data_110->config_24->step_height_04 * state->scale_7c;
    } else {
        actor->step_height_204 = 0.0f;
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateArenaPatrolActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        egscript_w12_run_ai_decision_loop(actor, state, g_egscript_w12_weight_table_1468c8, 0);
        if (actor->pos_00.x < g_egscript_w12_arena_x_min) {
            actor->push_work_1a0.arena_bounds_flag_11 = 0U;
        } else {
            actor->push_work_1a0.arena_bounds_flag_11 = 1U;
        }
    }

    g_egscript_w12_state_table_1468c8[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        EgScriptW12AnimState *anim = actor->anim_118;

        if (anim->state_04 != 9U) {
            return 1;
        }
        if ((s32)anim->duration_08 < (s32)anim->frame_06 + 2) {
            return 0;
        }
        return 1;
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateBoundedWarpActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        egscript_w12_run_ai_decision_loop(actor, state, g_egscript_w12_weight_table_1474d0, 0);
    }

    g_egscript_w12_state_table_1474d0[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_lead(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateJumpLungeActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        do {
            if (EgActor_StepAiDecisionTick(actor, state) != 0) {
                if (state->timer_dc >= 2) {
                    state->timer_dc -= 1;
                }
                EgActor_SelectNextAiState(actor, state, g_egscript_w12_weight_table_147cb8);
            }
            if (state->action_active_66 == 0U) {
                state->sub_67 = 0U;
                state->action_active_66 = 1U;
            }
        } while (state->phase_08 == 0xFEU);
    }

    g_egscript_w12_state_table_147cb8[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_strict(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 0);
}

s32 EgScript_UpdateTeleportFadeActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        egscript_w12_run_ai_decision_loop(actor, state, g_egscript_w12_weight_table_14a230, 0);
    }

    g_egscript_w12_state_table_14a230[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_strict(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}

s32 EgScript_UpdateWarpComboActorController(
    EgScriptW12Actor *actor,
    EgScriptW12State *state
) {
    if (state->phase_08 == 0xFFU) {
        return 0;
    }

    if (state->phase_08 == 0xDU) {
        actor->flags_150 = 0U;
        actor->hit_val_154 = 0;
    } else {
        egscript_w12_run_ai_decision_loop(actor, state, g_egscript_w12_weight_table_14a9e8, 0);
    }

    g_egscript_w12_state_table_14a9e8[state->phase_08](actor, state);

    if (state->phase_08 == 0xDU) {
        return egscript_w12_finish_death_phase_strict(actor, state);
    }
    return egscript_w12_step_collision_and_anim(actor, state, 1);
}
