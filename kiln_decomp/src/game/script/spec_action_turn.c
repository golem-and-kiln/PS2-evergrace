#include "script/spec_action_turn.h"

void EgScript_UpdatePhase4RootMotionAction(EgScriptW13Actor *actor, EgScriptW13State *state) {
    state->phase_09 = 4U;
    EgEquip_ApplyActionRootMotionAndAdvance(actor, state, 1);
}

void EgScript_ResetActorAndSetSpecBit10(EgScriptW13Actor *actor) {
    EgEquip_ResetActorModelState(actor);
    g_egcore_model_specs[actor->u_13c.actor_id_13c].flags_00 |= 0x400U;
}

void EgScript_ResetActorAndPromoteSpecPhase(EgScriptW13Actor *actor) {
    EgScriptW13ModelSpec *spec;

    EgEquip_ResetActorModelState(actor);
    spec = &g_egcore_model_specs[actor->u_13c.actor_id_13c];
    if (spec->spec_state_08 == 5U) {
        spec->spec_state_08 = 1U;
    }
}

void EgScript_UpdateMaterializeToPhase3(EgScriptW13Actor *actor, EgScriptW13State *state) {
    EgScriptW13AnimState *anim;

    state->phase_09 = 0U;
    EgEquip_UpdateSpawnMaterializeEffect(actor, state);
    anim = actor->anim_118;
    if (anim->state_04 == 0U && anim->frame_06 >= anim->duration_08) {
        state->prev_phase_08 = 3U;
    }
}

void EgScript_UpdateMaterializeToPhase1(EgScriptW13Actor *actor, EgScriptW13State *state) {
    EgScriptW13AnimState *anim;

    state->phase_09 = 0U;
    EgEquip_UpdateSpawnMaterializeEffect(actor, state);
    anim = actor->anim_118;
    if (anim->state_04 == state->phase_09 && anim->frame_06 >= anim->duration_08) {
        state->prev_phase_08 = 1U;
    }
}

void EgScript_UpdateTurnToTargetIdleAction(EgScriptW13Actor *actor, EgScriptW13State *state) {
    f32 step = actor->model_data_110->config_24->turn_rate_74 * g_egscript_w13_turn_idle_deg_to_rad;

    EgWorld_StepWrappedAngle(&actor->rot_20.y, state->angle_14, step);
    state->phase_09 = 0U;
    EgField_UpdateEntityAnim(actor, 0, 1);
    state->prev_phase_08 = 0xFEU;
}

void EgScript_UpdatePhase1AnimResetAction(EgScriptW13Actor *actor, EgScriptW13State *state) {
    state->phase_09 = 1U;
    EgField_UpdateEntityAnim(actor, 1, 1);
    state->prev_phase_08 = 0xFEU;
}

void EgScript_ResetActorAndSetSubMode2(EgScriptW13Actor *actor) {
    EgEquip_ResetActorModelState(actor);
    actor->sub_mode_219 = 2U;
}

void EgScript_ResetActorAndSetSpecTimer(EgScriptW13Actor *actor) {
    EgScriptW13ModelSpec *spec = &g_egcore_model_specs[actor->u_13c.actor_id_13c];

    EgEquip_ResetActorModelState(actor);
    spec->u_dc.timer_dc = 0x1E0;
}

void EgScript_UpdateTimerSelectIdleAnim(EgScriptW13Actor *actor, EgScriptW13State *state) {
    s32 anim_id = (state->timer_dc == 0) ? 1 : 0;

    state->phase_09 = (u8)anim_id;
    EgField_UpdateEntityAnim(actor, anim_id, 1);
}

void EgScript_ResetActorAndCopySpecPattern(EgScriptW13Actor *actor) {
    s16 spec_idx = actor->u_13c.actor_id_13c;
    EgScriptW13ModelSpec *spec = &g_egcore_model_specs[spec_idx];
    s32 i;

    EgEquip_ResetActorModelState(actor);
    for (i = EGSCRIPT_W13_PATTERN_LEN - 1; i >= 0; i--) {
        spec->u_dc.pattern_dc[i] = actor->model_data_110->config_24->pattern_109[i];
    }
}

void EgScript_UpdateIdleAnimAndTurn(EgScriptW13Actor *actor, EgScriptW13State *state) {
    f32 step;

    state->phase_09 = 0U;
    EgField_UpdateEntityAnim(actor, 0, 1);
    step = actor->model_data_110->config_24->anim_turn_rate_78 * g_egscript_w13_idle_anim_turn_deg_to_rad;
    EgWorld_StepWrappedAngle(&actor->rot_20.y, state->angle_14, step);
}

void EgScript_ResetActorAndSetSubMode1(EgScriptW13Actor *actor) {
    EgEquip_ResetActorModelState(actor);
    actor->sub_mode_219 = 1U;
}

void EgScript_UpdateDirectionalTurnAnim(EgScriptW13Actor *actor, EgScriptW13State *state) {
    s32 anim_id = (EgUtil_AngleSignedDiff(state->angle_14, actor->rot_20.y) < 0.0f) ? 2 : 3;
    f32 step;

    state->phase_09 = (u8)anim_id;
    EgField_UpdateEntityAnim(actor, anim_id, 1);
    step = actor->model_data_110->config_24->anim_turn_rate_78 * g_egscript_w13_dir_turn_deg_to_rad;
    EgWorld_StepWrappedAngle(&actor->rot_20.y, state->angle_14, step);
}

void EgScript_ResetActorStatePreserveId(EgScriptW13Actor *actor) {
    u8 saved_id_lo = actor->u_13c.bytes.lo_13c;

    Memory_ZeroWords(egscript_w13_actor_words(actor), 0x6CU);
    actor->u_13c.actor_id_13c = (s16)saved_id_lo;
    actor->faction_kind_141 = 4U;
}

s32 EgScript_GetGroupSlotByte04(s32 slot_group, s32 slot_number, s32 target_value) {
    s32 slot = (slot_number == 5) ? 0 : slot_number;
    s32 idx;

    if (slot >= 5) {
        return -1;
    }

    idx = PackedLookup_FindValueIndex(slot_group, slot, target_value);
    if (idx == -1) {
        return -1;
    }

    return (s32)g_egactor_slot_entries[idx].equip_slot_04;
}
