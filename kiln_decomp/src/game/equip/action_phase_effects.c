#include "equip/action_phase_effects.h"

static void eg_equip_w12_step_idle_phase(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    u8 next_timer;

    if (action->status_09 >= 2U) {
        action->status_09 = (u8)EgEquip_SelectMotionParity(action);
    }
    EgField_UpdateEntityAnim(actor, (s32)action->status_09, 1);
    next_timer = (u8)(action->timer_69 + 1U);
    action->timer_69 = next_timer;
    if (((s32)actor->slot_link->descriptor->wait_frames_70 * 2) < (s32)next_timer) {
        action->submode_67 = 2U;
        action->status_09 = (u8)Equip_GetSlotAttribute(actor, action, 2);
        action->timer_69 = 0U;
    }
}

static void eg_equip_w12_step_timed_phase(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    if (EgEquip_UpdateTimedMotion(actor, action, 1) != 0) {
        action->submode_67 = 3U;
    } else {
        action->submode_67 = (u8)EgEquip_CheckPrimaryMotionBounds(actor, action);
    }
}

static void eg_equip_w12_check_turn_ready(const EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    f32 angle_diff = EgUtil_AngleAbsDiff(action->angle_14, actor->angle);
    u8 flag = eg_equip_w12_desc_action(actor->slot_link->descriptor, action->mode_08)->attach_id_01;

    if (flag != 0U) {
        if (angle_diff < eg_equip_w12_f32_from_bits(0x3E508238U)) {
            action->submode_67 = 4U;
        }
    } else if (angle_diff < eg_equip_w12_f32_from_bits(0x3F9C61AAU)) {
        action->submode_67 = 4U;
    }
}

static void eg_equip_w12_trigger_primary_attach(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    u8 slot_idx = (u8)actor->slot_link->descriptor->attach_idx_f4;
    const EgEquipW12DescAction *entry = eg_equip_w12_desc_action(actor->slot_link->descriptor, slot_idx);

    action->mode_08 = 6U;
    action->attach_slot_b6 = slot_idx;
    action->submode_67 = 3U;
    action->status_09 = entry->bit_idx_00;
    action->sub_flag_66 = 1U;
    EgCore_TriggerEntityAttachment(actor, (s32)entry->attach_id_01 + 7);
}

void EgEquip_UpdateTargetsAndEffects(void) {
    EgEquip_UpdateTargetActors();
    EgEquip_UpdateEffectSlots();
}

void EgEquip_UpdateEffectSlots(void) {
    s32 i;
    f32 rand_scale = eg_equip_w12_f32_from_bits(0x30800000U);

    for (i = 0; i < 16; i += 1) {
        EgEquipW12EffectSlot *slot = &g_egequip_effect_slots[i];

        if (slot->active != 0U) {
            EgEquipW12EffectParam *param = slot->param_ptr;

            if (slot->state == 0U) {
                s32 remaining = (s32)param->count_01;

                while (remaining > 0) {
                    f32 range = (f32)param->spread_04;
                    f32 r0 = (f32)rand();
                    f32 r1;
                    f32 r2;

                    slot->owner->pos.x = slot->position.x + (range - (r0 * range * rand_scale));
                    r1 = (f32)rand();
                    slot->owner->pos.y = slot->position.y + (range - (r1 * range * rand_scale));
                    r2 = (f32)rand();
                    slot->owner->pos.z = slot->position.z + (range - (r2 * range * rand_scale));

                    if (param->kind_00 != 0U) {
                        u32 cfg_idx = g_egequip_w12_effect_type_table[param->kind_00];
                        EgEquipW12EffectSlotCfg *cfg = &g_egfield_gauge_cfg.effect_slots[cfg_idx];

                        EgRender_DispatchEffectSlot(0, cfg->slot_id, 0xFB, &cfg->param_a, slot->owner);
                    }
                    remaining -= 1;
                }

                param = slot->param_ptr;
                slot->sub_state = (u8)(slot->sub_state + 1U);
                if (slot->sub_state == param->max_sub_state_02) {
                    slot->active = 0U;
                }
            }

            if (param->cycle_mod_03 != 0U) {
                slot->state = (u8)(((s32)slot->state + 1) % (s32)param->cycle_mod_03);
            }
        }
    }
}

s32 EgEquip_InitRandomFallbackTarget(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    f32 rand_scale = eg_equip_w12_f32_from_bits(0x30000000U);
    f32 base_offset = (((f32)rand() * 333.0f) * rand_scale) / 53.0f;
    f32 angle = EgUtil_WrapAngle(actor->angle - base_offset);
    s32 dir_choice = rand() % 7;
    f32 dist_rand;

    switch (dir_choice) {
    case 0:
        angle = EgUtil_WrapAngle(angle - eg_equip_w12_f32_from_bits(0x3F490FDBU));
        break;
    case 1:
        angle = EgUtil_WrapAngle(angle - eg_equip_w12_f32_from_bits(0x3FC90FDBU));
        break;
    case 2:
        angle = EgUtil_WrapAngle(angle - eg_equip_w12_f32_from_bits(0x4016CBE4U));
        break;
    case 3:
        angle = EgUtil_WrapAngle(angle - eg_equip_w12_f32_from_bits(0x40490FDBU));
        break;
    case 4:
        angle = EgUtil_WrapAngle(angle + eg_equip_w12_f32_from_bits(0x3F490FDBU));
        break;
    case 5:
        angle = EgUtil_WrapAngle(angle + eg_equip_w12_f32_from_bits(0x3FC90FDBU));
        break;
    case 6:
        angle = EgUtil_WrapAngle(angle + eg_equip_w12_f32_from_bits(0x4016CBE4U));
        break;
    default:
        break;
    }

    action->target_angle_44 = angle;
    dist_rand = (f32)rand();
    action->target_dist_48 = (5000.0f - 1000.0f) - ((dist_rand * 1000.0f) * rand_scale);
    return 1;
}

void EgEquip_TurnAndAdvanceAction(EgEquipW12Actor *actor, EgEquipW12ActionState *action, f32 turn_rate) {
    EgWorld_StepWrappedAngle(&actor->angle, action->angle_14, turn_rate);
    EgEquip_ApplyActionRootMotionAndAdvance(actor, action, 1);
}

void EgEquip_UpdateTimedPhaseActionA(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    if (action->submode_67 == 0U) {
        f32 turn_rate = actor->slot_link->descriptor->turn_rate_74 * eg_equip_w12_f32_from_bits(0x3C8EFA35U);

        if (EgEquip_StepPhaseMotion(actor, action, turn_rate) != 0) {
            action->prev_timer_bc = action->target_dist_48;
            action->status_09 = (u8)Equip_GetSlotAttribute(actor, action, 1);
            action->submode_67 = 1U;
        }
    } else if (EgEquip_UpdateTimedMotion(actor, action, 0) != 0) {
        action->sub_flag_66 = 0U;
        action->mode_08 = 0xFEU;
    }
}

void EgEquip_UpdateTimedPhaseActionB(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    if (action->submode_67 == 0U) {
        f32 turn_rate = actor->slot_link->descriptor->turn_rate_74 * eg_equip_w12_f32_from_bits(0x3C8EFA35U);

        if (EgEquip_StepPhaseMotion(actor, action, turn_rate) != 0) {
            action->status_09 = (u8)Equip_GetSlotAttribute(actor, action, 2);
            action->submode_67 = 1U;
        }
    } else if (EgEquip_UpdateTimedMotion(actor, action, 0) != 0) {
        action->mode_08 = 5U;
    }
}

void EgEquip_StepPrimaryActionAndTrigger(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    f32 turn_rate = actor->slot_link->descriptor->anim_turn_rate_78 * eg_equip_w12_f32_from_bits(0x3C8EFA35U);
    u16 attach_idx;
    u8 bit_idx;

    if (EgEquip_StepPrimaryMotion(actor, action, turn_rate) == 0) {
        return;
    }

    action->sub_flag_66 = 0U;
    action->mode_08 = 0xFEU;

    attach_idx = actor->slot_link->descriptor->attach_idx_f4;
    bit_idx = eg_equip_w12_desc_action(actor->slot_link->descriptor, attach_idx)->bit_idx_00;
    if (((action->phase_mask_00 >> (bit_idx & 31U)) & 1U) == 0U) {
        return;
    }

    if (action->timer_1c < (actor->timer_208 + 1000.0f)) {
        eg_equip_w12_trigger_primary_attach(actor, action);
    }
}

void EgEquip_UpdateActionPhaseDefault(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    action->sub_flag_66 = 1U;

    switch (action->submode_67) {
    case 0:
        eg_equip_w12_step_idle_phase(actor, action);
        break;
    case 1:
    case 2:
        eg_equip_w12_step_timed_phase(actor, action);
        break;
    case 3:
        EgEquip_StepPrimaryMotion(
            actor,
            action,
            actor->slot_link->descriptor->anim_turn_rate_78 * eg_equip_w12_f32_from_bits(0x3C8EFA35U)
        );
        eg_equip_w12_check_turn_ready(actor, action);
        break;
    case 4: {
        const EgEquipW12DescAction *entry = eg_equip_w12_desc_action(actor->slot_link->descriptor, action->attach_slot_b6);
        EgEquipW12AnimState *anim;

        action->status_09 = entry->bit_idx_00;
        EgEquip_ApplyDefaultMotionStep(actor, action);
        anim = actor->anim_state;
        if (anim->anim_id == action->status_09 && anim->frame >= anim->frame_count) {
            action->sub_flag_66 = 0U;
            action->sub_flag_6a = (u8)eg_equip_w12_desc_action(actor->slot_link->descriptor, action->attach_slot_b6)->duration_0c;
        }
        break;
    }
    default:
        break;
    }
}

void EgEquip_UpdateActionPhaseTowardsAngle(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    switch (action->submode_67) {
    case 0:
        eg_equip_w12_step_idle_phase(actor, action);
        break;
    case 1:
    case 2:
        eg_equip_w12_step_timed_phase(actor, action);
        break;
    case 3:
        EgEquip_StepActionTowardsAngle(
            actor,
            action,
            actor->slot_link->descriptor->anim_turn_rate_78 * eg_equip_w12_f32_from_bits(0x3C8EFA35U)
        );
        eg_equip_w12_check_turn_ready(actor, action);
        break;
    case 4: {
        const EgEquipW12DescAction *entry = eg_equip_w12_desc_action(actor->slot_link->descriptor, action->attach_slot_b6);
        EgEquipW12AnimState *anim;

        action->status_09 = entry->bit_idx_00;
        EgEquip_StepPrimaryActionAngleAndAdvance(
            actor,
            action,
            actor->slot_link->descriptor->turn_rate_74 * eg_equip_w12_f32_from_bits(0x3C8EFA35U)
        );
        anim = actor->anim_state;
        if (anim->anim_id == action->status_09 && anim->frame >= anim->frame_count) {
            action->sub_flag_66 = 0U;
            action->sub_flag_6a = (u8)eg_equip_w12_desc_action(actor->slot_link->descriptor, action->attach_slot_b6)->duration_0c;
        }
        break;
    }
    default:
        break;
    }
}

void EgEquip_UpdateHoverAction(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    f32 deg2rad = eg_equip_w12_f32_from_bits(0x3C8EFA35U);

    switch (action->submode_67) {
    case 0: {
        f32 turn_rate = actor->slot_link->descriptor->anim_turn_rate_78 * deg2rad;

        if (EgEquip_StepDescentMotion(actor, action, turn_rate) == 0) {
            return;
        }
        if (action->hover_locked_0f == 0U && (g_egequip_default_state_id & 7U) != 0U) {
            u8 hover_mode = actor->slot_link->descriptor->hover_mode_139;

            if (hover_mode != 0xFFU) {
                action->hover_action_idx_b4 = hover_mode;
                action->submode_67 = 2U;
            }
        }
        if (action->submode_67 != 2U) {
            action->submode_67 = 1U;
            action->move_angle_c0 = 96.0f;
        }
        break;
    }
    case 1:
        if (EgEquip_StepAscentMotion(actor, action, actor->slot_link->descriptor->anim_turn_rate_78 * deg2rad) != 0) {
            action->submode_67 = 3U;
        }
        break;
    case 2:
        if (EgEquip_StepLungeMotion(actor, action, actor->slot_link->descriptor->anim_turn_rate_78 * deg2rad) != 0) {
            action->submode_67 = 4U;
        }
        break;
    case 3:
    case 4: {
        EgEquipW12AnimState *anim;

        if (action->min_hover_y_70 < actor->pos.y) {
            action->min_hover_y_70 = actor->pos.y;
        }
        EgWorld_StepFloatTowards(
            &actor->pos.y,
            actor->ground_y_1a4 - actor->slot_link->descriptor->hover_offset_128,
            256.0f
        );
        EgField_UpdateEntityAnim(actor, 0x1E, 1);
        anim = actor->anim_state;
        if (anim->anim_id == 0x1EU && anim->frame >= anim->frame_count) {
            action->sub_flag_6a = 0U;
            action->submode_67 = (u8)(action->submode_67 + 2U);
            action->status_09 = (u8)EgEquip_SelectMotionParity(action);
        }
        break;
    }
    case 5: {
        u8 next_count;

        EgWorld_StepFloatTowards(
            &actor->pos.y,
            actor->ground_y_1a4 - actor->slot_link->descriptor->hover_offset_128,
            256.0f
        );
        EgField_UpdateEntityAnim(actor, (s32)action->status_09, 1);
        next_count = (u8)(action->sub_flag_6a + 1U);
        action->sub_flag_6a = next_count;
        if (next_count >= 0x0BU) {
            action->sub_flag_66 = 0U;
            action->mode_08 = 0xFEU;
            action->sub_flag_6a = 0U;
        }
        break;
    }
    default:
        EgWorld_StepFloatTowards(
            &actor->pos.y,
            actor->ground_y_1a4 - actor->slot_link->descriptor->hover_offset_128,
            256.0f
        );
        if (eg_equip_w12_desc_action(actor->slot_link->descriptor, action->hover_action_idx_b4)->duration_0c == 0U) {
            action->sub_flag_66 = 0U;
        } else {
            u8 next_count;

            EgField_UpdateEntityAnim(actor, EgEquip_SelectMotionParity(action), 1);
            next_count = (u8)(action->sub_flag_6a + 1U);
            action->sub_flag_6a = next_count;
            if (eg_equip_w12_desc_action(actor->slot_link->descriptor, action->hover_action_idx_b4)->duration_0c < (u16)next_count) {
                action->sub_flag_6a = 0U;
                action->sub_flag_66 = 0U;
            }
        }
        break;
    }
}

void EgEquip_StepAltMotionAndTrigger(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    f32 turn_rate = actor->slot_link->descriptor->alt_turn_rate_7c * eg_equip_w12_f32_from_bits(0x3C8EFA35U);
    u16 attach_idx;
    u8 bit_idx;

    if (EgEquip_StepPrimaryMotion(actor, action, turn_rate) == 0) {
        return;
    }

    action->sub_flag_66 = 0U;
    action->mode_08 = 0xFEU;

    if (!(action->timer_1c < (actor->timer_208 + 1000.0f))) {
        return;
    }

    attach_idx = actor->slot_link->descriptor->attach_idx_f4;
    bit_idx = eg_equip_w12_desc_action(actor->slot_link->descriptor, attach_idx)->bit_idx_00;
    if (((action->phase_mask_00 >> (bit_idx & 31U)) & 1U) == 0U) {
        return;
    }

    eg_equip_w12_trigger_primary_attach(actor, action);
}

void EgEquip_FlushMissingVoice(EgEquipW12Actor *actor) {
    u8 voice_id = actor->voice_id_1f1;

    if (voice_id != 0U && ActiveVoice_IsPresent((s32)voice_id) == 0) {
        EgRender_FlushBuffers((u32)actor->voice_id_1f1, actor);
    }
}

void EgEquip_ClearSlotEffects(const EgEquipW12Actor *actor) {
    s32 slot_id;

    for (slot_id = 4; slot_id >= 0; slot_id -= 1) {
        (void)EgScript_UpdateEquipDurability(slot_id, 3, (s32)actor->slot_link->descriptor->item_id_16);
    }
}

s32 EgEquip_ScaleSlotDamageByAnim(const EgEquipW12Actor *actor, s32 value) {
    s32 slot_idx;
    u8 mod_kind;

    switch (actor->anim_state->anim_id) {
    case 0:
        slot_idx = 0;
        break;
    case 1:
        slot_idx = 1;
        break;
    case 2:
        slot_idx = 2;
        break;
    case 3:
        slot_idx = 3;
        break;
    case 4:
        slot_idx = 4;
        break;
    case 5:
        slot_idx = 5;
        break;
    case 6:
        slot_idx = 6;
        break;
    case 7:
        slot_idx = 7;
        break;
    case 10:
        slot_idx = 8;
        break;
    case 11:
        slot_idx = 9;
        break;
    case 12:
        slot_idx = 10;
        break;
    case 13:
        slot_idx = 11;
        break;
    case 14:
        slot_idx = 12;
        break;
    case 15:
        slot_idx = 13;
        break;
    case 28:
    case 29:
    case 30:
        slot_idx = 14;
        break;
    default:
        return value;
    }

    mod_kind = actor->slot_link->descriptor->anim_mod_140[slot_idx];
    if (mod_kind == 0U) {
        return (s32)((u32)value << 1);
    }
    if (mod_kind == 2U) {
        s32 scaled = value / 10;
        return (scaled != 0) ? scaled : 1;
    }
    return value;
}

void EgEquip_UpdateActionPhaseAttack(EgEquipW12Actor *actor, EgEquipW12ActionState *action) {
    action->sub_flag_66 = 1U;

    switch (action->submode_67) {
    case 0:
        eg_equip_w12_step_idle_phase(actor, action);
        break;
    case 1:
    case 2:
        eg_equip_w12_step_timed_phase(actor, action);
        break;
    case 3:
        EgEquip_StepPrimaryMotion(
            actor,
            action,
            actor->slot_link->descriptor->anim_turn_rate_78 * eg_equip_w12_f32_from_bits(0x3C8EFA35U)
        );
        eg_equip_w12_check_turn_ready(actor, action);
        break;
    case 4: {
        const EgEquipW12DescAction *entry = eg_equip_w12_desc_action(actor->slot_link->descriptor, action->attach_slot_b6);
        EgEquipW12AnimState *anim;

        action->status_09 = entry->bit_idx_00;
        EgField_UpdateEntityAnimAlt(actor, (s32)action->status_09, 1);
        EgEquip_ApplyActionRootMotionAndAdvance(actor, action, 0);
        anim = actor->anim_state;
        if (anim->anim_id == action->status_09 && anim->frame >= anim->frame_count) {
            EgCore_UpdateModelMatrixAndQuad(actor, 2);
            action->sub_flag_66 = 0U;
            action->sub_flag_6a = (u8)eg_equip_w12_desc_action(actor->slot_link->descriptor, action->attach_slot_b6)->duration_0c;
        }
        break;
    }
    default:
        break;
    }
}
