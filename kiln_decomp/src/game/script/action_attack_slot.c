#include "script/action_attack_slot.h"

static void egscript_w8_step_phase_init(EgScriptW8Actor *actor, EgScriptW8State *state) {
    EgScriptW8ModelConfig *cfg;
    s32 limit;

    if (state->phase_09 >= 2U) {
        state->phase_09 = (u8)EgEquip_SelectMotionParity(state);
    }
    EgField_UpdateEntityAnim(actor, (s32)state->phase_09, 1);
    state->step_count_69 = (u8)(state->step_count_69 + 1U);
    cfg = actor->model_data_110->config_24;
    limit = (s32)cfg->anim_limit_70 << 1;
    if (limit < (s32)state->step_count_69) {
        state->sub_67 = 2U;
        state->phase_09 = (u8)Equip_GetSlotAttribute(actor, &state->flags_00.raw, 2);
    }
}

static void egscript_w8_step_phase_timed(EgScriptW8Actor *actor, EgScriptW8State *state) {
    if (EgEquip_UpdateTimedMotion(actor, state, 1) != 0) {
        state->sub_67 = 3U;
    } else {
        state->sub_67 = (u8)EgEquip_CheckPrimaryMotionBounds(actor, state);
    }
}

static void egscript_w8_step_phase_turn(
    EgScriptW8Actor *actor,
    EgScriptW8State *state,
    f32 deg_to_rad,
    f32 thresh_hi,
    f32 thresh_lo
) {
    f32 diff;
    u8 flag_81;

    EgEquip_StepPrimaryMotion(
        actor,
        state,
        actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad
    );
    diff = EgUtil_AngleAbsDiff(state->angle_14, actor->rot_20.y);
    flag_81 = actor->model_data_110->config_24->entries_80[state->prev_phase_08].sfx_slot_offset_01;
    if (flag_81 != 0U) {
        if (diff < thresh_hi) {
            state->sub_67 = 4U;
        }
    } else if (diff < thresh_lo) {
        state->sub_67 = 4U;
    }
}

void EgScript_UpdateChainAttackAction(EgScriptW8Actor *actor, EgScriptW8State *state) {
    EgScriptW8AnimState *anim;

    state->action_active_66 = 1U;
    switch (state->sub_67) {
    case 0:
        egscript_w8_step_phase_init(actor, state);
        break;
    case 1:
    case 2:
        egscript_w8_step_phase_timed(actor, state);
        break;
    case 3:
        egscript_w8_step_phase_turn(
            actor,
            state,
            g_egscript_w8_chain_deg_to_rad_a,
            g_egscript_w8_chain_turn_thresh_hi,
            g_egscript_w8_chain_turn_thresh_lo
        );
        break;
    case 4:
        state->phase_09 = actor->model_data_110->config_24->entries_80[state->mode_b6].anim_00;
        (void)g_egscript_w8_chain_deg_to_rad_b;
        EgEquip_ApplyDefaultMotionStep(actor, state);
        anim = actor->anim_118;
        if (anim->state_04 == state->phase_09 && anim->frame_06 >= anim->duration_08) {
            if (EgUtil_AngleAbsDiff(state->angle_14, actor->rot_20.y) < g_egscript_w8_chain_follow_angle
                && state->dist_1c < g_egscript_w8_chain_follow_dist) {
                f32 scaled = state->dist_18 * 3.0f;

                state->phase_09 = 5U;
                state->sub_67 = 1U;
                state->prev_phase_08 = 1U;
                state->val_bc = (scaled < 4000.0f) ? 4000.0f : scaled;
                return;
            }
            state->action_active_66 = 0U;
            state->action_6a = actor->model_data_110->config_24->entries_80[state->mode_b6].action_0c;
        }
        break;
    default:
        break;
    }
}

static void egscript_w8_probe_escape_direction(EgScriptW8Actor *actor) {
    f32 step_major = g_egscript_w8_pursuit_probe_step_major;
    f32 step_minor = g_egscript_w8_pursuit_probe_step_minor;
    s32 dir_idx;

    for (dir_idx = 7; dir_idx != -1; dir_idx -= 1) {
        s32 half = dir_idx / 2;
        s32 rem = dir_idx - (half * 2);
        f32 target = (actor->rot_20.y + ((f32)half * step_major)) + ((f32)rem * step_minor);

        actor->rot_20.y = EgUtil_WrapAngle(target);
        if (EgEquip_ProbeSegmentAgainstWorld(
                actor,
                &actor->rot_20,
                g_egscript_w8_pursuit_probe_dist,
                0,
                0,
                0
            ) == 0) {
            return;
        }
    }
}

void EgScript_UpdateBonePursuitAction(EgScriptW8Actor *actor, EgScriptW8State *state) {
    EgScriptW8Vec4 bone_pos;
    EgScriptW8AnimState *anim;
    u8 next_anim;

    state->action_active_66 = 1U;
    switch (state->sub_67) {
    case 0:
        egscript_w8_step_phase_init(actor, state);
        break;
    case 1:
    case 2:
        egscript_w8_step_phase_timed(actor, state);
        break;
    case 3:
        egscript_w8_step_phase_turn(
            actor,
            state,
            g_egscript_w8_pursuit_deg_to_rad_a,
            g_egscript_w8_pursuit_turn_thresh_hi,
            g_egscript_w8_pursuit_turn_thresh_lo
        );
        break;
    case 4:
        next_anim = actor->model_data_110->config_24->entries_80[state->mode_b6].anim_00;
        state->phase_09 = next_anim;
        if (next_anim != 0x0EU) {
            (void)g_egscript_w8_pursuit_deg_to_rad_b;
            EgEquip_ApplyDefaultMotionStep(actor, state);
            anim = actor->anim_118;
            if (anim->state_04 == state->phase_09 && anim->frame_06 >= anim->duration_08) {
                state->action_active_66 = 0U;
                state->action_6a = actor->model_data_110->config_24->entries_80[state->mode_b6].action_0c;
            }
            break;
        }
        actor->bone_pose_active_21a = 1U;
        actor->pose_saved_1bd = 1U;
        EgField_ComputeBoneWorldTransform(
            &g_egfield_spawn_pos,
            &g_egfield_spawn_pos.anim_118->bones_00[state->u_e0.bone.bone_e0],
            &bone_pos,
            NULL
        );
        if (EgWorld_StepVec3Towards(&bone_pos, &actor->pos_00, 128.0f) != 0) {
            EgField_UpdateEntityAnim(actor, 0x0E, 1);
            anim = actor->anim_118;
            if (anim->state_04 == 0x0EU && anim->frame_06 >= anim->duration_08) {
                state->sub_67 = 5U;
                actor->pose_saved_1bd = 0U;
                actor->bone_pose_active_21a = 0U;
                state->u_e0.bone.bone_e0 = 0xFFU;
                egscript_w8_probe_escape_direction(actor);
            }
        } else {
            EgField_UpdateEntityAnim(actor, 0, 1);
            state->u_e0.bone.timer_e1 = (u8)(state->u_e0.bone.timer_e1 - 1U);
            if (state->u_e0.bone.timer_e1 == 0U) {
                state->sub_67 = 5U;
                state->u_e0.bone.bone_e0 = 0xFFU;
                actor->bone_pose_active_21a = 0U;
                actor->pose_saved_1bd = 0U;
            }
        }
        break;
    case 5:
        EgField_UpdateEntityAnim(actor, 0, 1);
        actor->pos_00.x += sinf(actor->rot_20.y) * 128.0f;
        actor->pos_00.z += CRT__cosf(actor->rot_20.y) * 128.0f;
        if (actor->pos_00.y == actor->ground_y_1a4) {
            state->action_active_66 = 0U;
            state->action_6a = actor->model_data_110->config_24->entries_80[state->mode_b6].action_0c;
        }
        break;
    default:
        break;
    }
}

void EgScript_UpdateSideStrafeMotion(EgScriptW8Actor *actor, EgScriptW8State *state) {
    f32 deg_to_rad = g_egscript_w8_strafe_deg_to_rad;
    f32 diff;

    EgWorld_StepWrappedAngle(
        &actor->rot_20.y,
        state->angle_14,
        actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad
    );
    diff = EgUtil_AngleSignedDiff(state->angle_14 + g_egscript_w8_strafe_pi, g_egcore_hud_default_scale);
    if (diff < 0.0f) {
        EgWorld_StepWrappedAngle(
            &state->u_e0.strafe_yaw_e0,
            state->angle_14 + g_egscript_w8_strafe_half_pi_a,
            actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad
        );
        actor->pos_00.x += sinf(state->u_e0.strafe_yaw_e0) * 100.0f;
        actor->pos_00.z += CRT__cosf(state->u_e0.strafe_yaw_e0) * 100.0f;
        state->phase_09 = 2U;
        EgField_UpdateEntityAnim(actor, 2, 1);
    } else {
        EgWorld_StepWrappedAngle(
            &state->u_e0.strafe_yaw_e0,
            state->angle_14 - g_egscript_w8_strafe_half_pi_b,
            actor->model_data_110->config_24->anim_turn_rate_78 * deg_to_rad
        );
        actor->pos_00.x += sinf(state->u_e0.strafe_yaw_e0) * 100.0f;
        actor->pos_00.z += CRT__cosf(state->u_e0.strafe_yaw_e0) * 100.0f;
        state->phase_09 = 3U;
        EgField_UpdateEntityAnim(actor, 3, 1);
    }
}

void EgScript_UpdateFadeChargeAction(EgScriptW8Actor *actor, EgScriptW8State *state) {
    EgScriptW8AnimState *anim;
    f32 fade_val;

    state->phase_09 = (u8)((state->flags_00.bytes[1] & 1U) << 3);
    EgField_UpdateEntityAnimAlt(actor, (s32)state->phase_09, 1);
    anim = actor->anim_118;
    if (anim->state_04 == 0x7FU || anim->frame_06 == 1U) {
        fade_val = 0.0f;
    } else if (anim->frame_06 == anim->duration_08) {
        actor->color_100 = 128.0f;
        actor->color_10c = 128.0f;
        actor->color_108 = 128.0f;
        actor->color_104 = 128.0f;
        if (state->dist_18 < 8000.0f
            && EgUtil_AngleAbsDiff(state->angle_14, actor->rot_20.y) < g_egscript_w8_fade_angle_limit) {
            state->prev_phase_08 = 6U;
            EgCore_TriggerEntityAttachment(
                actor,
                (s32)actor->model_data_110->config_24->entries_80[state->mode_b6].sfx_slot_offset_01 + 7
            );
            return;
        }
        state->action_6a = 1U;
        state->prev_phase_08 = 1U;
        return;
    } else {
        fade_val = ((f32)anim->frame_06 * 128.0f) / (f32)anim->duration_08;
    }
    actor->color_100 = fade_val;
    actor->color_10c = fade_val;
    actor->color_108 = fade_val;
    actor->color_104 = fade_val;
}

void EgScript_UpdateGuardedAttackAction(EgScriptW8Actor *actor, EgScriptW8State *state) {
    EgScriptW8AnimState *anim;

    state->action_active_66 = 1U;
    switch (state->sub_67) {
    case 0:
        egscript_w8_step_phase_init(actor, state);
        break;
    case 1:
    case 2:
        egscript_w8_step_phase_timed(actor, state);
        break;
    case 3:
        egscript_w8_step_phase_turn(
            actor,
            state,
            g_egscript_w8_guard_deg_to_rad_a,
            g_egscript_w8_guard_turn_thresh_hi,
            g_egscript_w8_guard_turn_thresh_lo
        );
        break;
    case 4:
        state->phase_09 = actor->model_data_110->config_24->entries_80[state->mode_b6].anim_00;
        if (state->mode_b6 == 0U
            && g_egscript_w8_guard_cancel_angle < EgUtil_AngleAbsDiff(state->angle_14, g_egcore_hud_default_scale)) {
            state->action_active_66 = 0U;
            state->prev_phase_08 = 0xFEU;
            return;
        }
        (void)g_egscript_w8_guard_deg_to_rad_b;
        EgEquip_ApplyDefaultMotionStep(actor, state);
        anim = actor->anim_118;
        if (anim->state_04 == state->phase_09 && anim->frame_06 >= anim->duration_08) {
            state->action_active_66 = 0U;
            state->action_6a = actor->model_data_110->config_24->entries_80[state->mode_b6].action_0c;
        }
        break;
    default:
        break;
    }
}

void EgScript_UpdateModelSyncAttackAction(EgScriptW8Actor *actor, EgScriptW8State *state) {
    EgScriptW8AnimState *anim;

    state->action_active_66 = 1U;
    switch (state->sub_67) {
    case 0:
        egscript_w8_step_phase_init(actor, state);
        break;
    case 1:
    case 2:
        egscript_w8_step_phase_timed(actor, state);
        break;
    case 3:
        egscript_w8_step_phase_turn(
            actor,
            state,
            g_egscript_w8_sync_deg_to_rad,
            g_egscript_w8_sync_turn_thresh_hi,
            g_egscript_w8_sync_turn_thresh_lo
        );
        break;
    case 4:
        state->phase_09 = actor->model_data_110->config_24->entries_80[state->mode_b6].anim_00;
        EgField_UpdateEntityAnimAlt(actor, (s32)state->phase_09, 1);
        EgEquip_ApplyActionRootMotionAndAdvance(actor, state, 0);
        anim = actor->anim_118;
        if (anim->state_04 == state->phase_09 && anim->frame_06 >= anim->duration_08) {
            EgCore_UpdateModelMatrixAndQuad(actor);
            state->action_active_66 = 0U;
            state->action_6a = actor->model_data_110->config_24->entries_80[state->mode_b6].action_0c;
        }
        break;
    default:
        break;
    }
}

static s32 egscript_w8_slot_matches(u32 word0, s32 slot_group, s32 slot_number) {
    return ((s32)((word0 >> 2) & 1U) == slot_group) && ((s32)((word0 >> 3) & 0xFU) == slot_number);
}

static s32 egscript_w8_step_slot_backward_first(s32 idx, s32 slot_group, s32 slot_number) {
    s32 scan = idx - 1;
    s32 best_idx = idx;

    while (scan >= 0) {
        u32 word0 = g_egactor_slot_entries[scan].word0.raw;

        if ((word0 & 3U) != 0U) {
            if (egscript_w8_slot_matches(word0, slot_group, slot_number) != 0) {
                return (s32)g_egactor_slot_entries[scan].word0.bytes.val_02;
            }
            break;
        }
        scan -= 1;
    }

    scan = idx + 1;
    if (egscript_w8_slot_matches(g_egactor_slot_entries[scan].word0.raw, slot_group, slot_number) != 0) {
        u32 word0 = g_egactor_slot_entries[scan].word0.raw;

        while (1) {
            u32 next_word;

            if ((word0 & 3U) != 0U) {
                best_idx = scan;
            }
            scan += 1;
            next_word = g_egactor_slot_entries[scan].word0.raw;
            if (egscript_w8_slot_matches(next_word, slot_group, slot_number) == 0) {
                break;
            }
            word0 = next_word;
        }
    }
    return (s32)g_egactor_slot_entries[best_idx].word0.bytes.val_02;
}

static s32 egscript_w8_step_slot_forward_first(s32 idx, s32 slot_group, s32 slot_number) {
    s32 scan = idx + 1;
    s32 best_idx = idx;

    if (egscript_w8_slot_matches(g_egactor_slot_entries[scan].word0.raw, slot_group, slot_number) != 0) {
        u32 word0 = g_egactor_slot_entries[scan].word0.raw;

        while (1) {
            if ((word0 & 3U) != 0U) {
                return (s32)g_egactor_slot_entries[scan].word0.bytes.val_02;
            }
            scan += 1;
            word0 = g_egactor_slot_entries[scan].word0.raw;
            if (egscript_w8_slot_matches(word0, slot_group, slot_number) == 0) {
                break;
            }
        }
    }

    if (idx != 0) {
        scan = idx - 1;
        if (egscript_w8_slot_matches(g_egactor_slot_entries[scan].word0.raw, slot_group, slot_number) != 0) {
            u32 word0 = g_egactor_slot_entries[scan].word0.raw;

            while (1) {
                if ((word0 & 3U) != 0U) {
                    best_idx = scan;
                }
                scan -= 1;
                if (scan == -1) {
                    break;
                }
                word0 = g_egactor_slot_entries[scan].word0.raw;
                if (egscript_w8_slot_matches(word0, slot_group, slot_number) == 0) {
                    break;
                }
            }
        }
    }
    return (s32)g_egactor_slot_entries[best_idx].word0.bytes.val_02;
}

s32 EgScript_StepActiveSlotItemId(s32 slot_group, s32 slot_number, s32 target_value, s32 direction) {
    s32 idx = PackedLookup_FindValueIndex(slot_group, slot_number, target_value);

    if (direction == 0) {
        return egscript_w8_step_slot_backward_first(idx, slot_group, slot_number);
    }
    if (direction == 1) {
        return egscript_w8_step_slot_forward_first(idx, slot_group, slot_number);
    }
    return 1;
}

void EgScript_SetOrIncrementItemSlot(s32 item_code) {
    s32 slot_group = (s32)(g_egcore_party_status.flags_00 & 1U);
    s32 slot_number = item_code / 1000;
    s32 target_value = (item_code / 10) % 100;
    s32 idx = PackedLookup_FindValueIndex(slot_group, slot_number, target_value);
    u32 word0;
    s32 slot_field;
    u32 updated;

    if (idx == -1) {
        return;
    }

    word0 = g_egactor_slot_entries[idx].word0.raw;
    slot_field = (s32)((word0 >> 3) & 0xFU);
    if (slot_field < 4 && ((word0 >> 14) & 3U) == 1U) {
        if ((g_egactor_slot_entries[idx + 1].word0.raw & 3U) != 0U
            || (g_egactor_slot_entries[idx + 2].word0.raw & 3U) != 0U) {
            g_egactor_slot_entries[idx].word0.raw = word0 & (~0x783U);
            return;
        }
    }

    updated = (word0 & (~3U)) | 1U;
    g_egactor_slot_entries[idx].word0.raw = updated;
    if ((s32)((updated >> 3) & 0xFU) == 8 && ((updated >> 11) & 3U) == 0U) {
        s32 count = (s32)((updated >> 7) & 0xFU);

        if (count < 9) {
            u32 next_count = (u32)(count + 1) & 0xFU;

            g_egactor_slot_entries[idx].word0.raw = (updated & (~0x780U)) | (next_count << 7);
        }
        return;
    }

    g_egactor_slot_entries[idx].word0.raw =
        (g_egactor_slot_entries[idx].word0.raw & (~0x780U)) | 0x80U;
}

static EgScriptW8ItemBlock *egscript_w8_inv_item(s32 equip_slot, u32 party, u8 item_id) {
    return g_egscript_inventory_blocks[((equip_slot * 100) + (s32)item_id) * 2 + (s32)party];
}

static s32 egscript_w8_select_slot_break_fx(s32 slot_index, s32 default_fx) {
    u32 party;

    switch (slot_index) {
    case 0:
        party = g_egcore_party_status.flags_00 & 1U;
        return (party != 0U) ? 0x29 : 0x12;
    case 1:
        party = g_egcore_party_status.flags_00 & 1U;
        return (party != 0U) ? 0x1A : 0x17;
    case 2:
        party = g_egcore_party_status.flags_00 & 1U;
        return (party != 0U) ? 0x14 : 0x0C;
    case 3:
        return 3;
    case 4:
        party = g_egcore_party_status.flags_00 & 1U;
        return (party != 0U) ? 0x19 : 0x13;
    default:
        return default_fx;
    }
}

static void egscript_w8_dispatch_break_fx(s32 slot_index, s32 equip_slot, s32 fallback_fx) {
    s32 fx_id = egscript_w8_select_slot_break_fx(slot_index, fallback_fx);

    EgRender_DispatchEffectSlot(0, 12, fx_id, &g_egscript_w8_effect_param, &g_egfield_spawn_pos);
    if (equip_slot == 2) {
        u32 party = g_egcore_party_status.flags_00 & 1U;

        fx_id = (party != 0U) ? 0x26 : 0x0F;
    } else if (equip_slot == 3) {
        fx_id = 7;
    }
    EgRender_DispatchEffectSlot(0, 12, fx_id, &g_egscript_w8_effect_param, &g_egfield_spawn_pos);
}

static void egscript_w8_wear_active_item(s32 *inout_equip_slot, s32 *out_slot_idx) {
    u32 party = g_egcore_party_status.flags_00 & 1U;
    u8 selected_slot = g_egcore_hud_overlay.equip_cursor_13[party];
    u8 slot_item = g_egcore_party_status.slot_ids[party][selected_slot];
    EgScriptW8ItemBlock *item;
    s32 variant_idx;
    u8 wear_rate;
    u32 wear_step;

    if (slot_item == 0xFFU) {
        return;
    }
    item = egscript_w8_inv_item((s32)selected_slot, party, slot_item);
    variant_idx = (s32)item->variant_kind_03 - 1;
    while (variant_idx != -1) {
        u32 cur_party = g_egcore_party_status.flags_00 & 1U;
        u8 cur_selected = g_egcore_hud_overlay.equip_cursor_13[cur_party];
        u8 cur_slot_item = g_egcore_party_status.slot_ids[cur_party][cur_selected];
        u8 target_val = g_egcore_party_status.slot_ids[cur_party][7];
        EgScriptW8ItemBlock *cur_item = egscript_w8_inv_item((s32)cur_selected, cur_party, cur_slot_item);

        if (cur_item->variant_ids_0b[variant_idx] == target_val) {
            s32 found_idx = PackedLookup_FindValueIndex((s32)cur_party, (s32)cur_selected, (s32)cur_slot_item);
            u32 post_party = g_egcore_party_status.flags_00 & 1U;
            u8 post_selected = g_egcore_hud_overlay.equip_cursor_13[post_party];
            u8 post_item_id = g_egcore_party_status.slot_ids[post_party][post_selected];
            EgScriptW8ItemBlock *post_item = egscript_w8_inv_item((s32)post_selected, post_party, post_item_id);

            *out_slot_idx = found_idx;
            wear_rate = post_item->wear_rate_1e;
            if (wear_rate != 0U) {
                wear_step = (u32)wear_rate >> 1;
                if (wear_step == 0U) {
                    wear_step = 1U;
                }
            } else {
                wear_step = 0U;
            }
            *inout_equip_slot = (s32)post_selected;
            g_egactor_slot_entries[found_idx].val_06 =
                (u16)(g_egactor_slot_entries[found_idx].val_06 - (u16)wear_step);
            return;
        }
        variant_idx -= 1;
    }
}

static s32 egscript_w8_distribute_durability_wear(s32 equip_slot, s32 amount) {
    s32 slot_indices[5];
    s32 total_weight = 0;
    s32 slot_idx;
    s32 wear_budget;
    s32 remaining_amount;
    s32 broke_any = 0;

    for (slot_idx = 4; slot_idx >= 0; slot_idx -= 1) {
        u32 party = g_egcore_party_status.flags_00 & 1U;
        u8 item_id = g_eganim_overlay_bank_slots[party][slot_idx];
        EgScriptW8ItemBlock *item = egscript_w8_inv_item(slot_idx, party, item_id);

        if (item->equip_weight_24 != 0U) {
            s32 found_idx = PackedLookup_FindValueIndex((s32)party, slot_idx, (s32)item_id);

            slot_indices[slot_idx] = found_idx;
            if (g_egactor_slot_entries[found_idx].broken_05 != 1U
                && egscript_w8_u16_as_s16_s32(g_egactor_slot_entries[found_idx].val_06) != 0) {
                u32 cur_party = g_egcore_party_status.flags_00 & 1U;
                u8 cur_item_id = g_eganim_overlay_bank_slots[cur_party][slot_idx];
                EgScriptW8ItemBlock *cur_item = egscript_w8_inv_item(slot_idx, cur_party, cur_item_id);

                total_weight += (s32)cur_item->equip_weight_24;
                continue;
            }
        }
        slot_indices[slot_idx] = -1;
    }

    if (total_weight == 0) {
        return amount;
    }
    if (total_weight >= 101) {
        total_weight = 100;
    }
    wear_budget = (amount * total_weight) / 100;
    remaining_amount = amount - wear_budget;

    if (wear_budget > 0) {
        while (wear_budget > 0
               && (slot_indices[0] != -1
                   || slot_indices[1] != -1
                   || slot_indices[2] != -1
                   || slot_indices[3] != -1
                   || slot_indices[4] != -1)) {
            for (slot_idx = 4; slot_idx >= 0; slot_idx -= 1) {
                s32 entry_idx = slot_indices[slot_idx];

                if (entry_idx == -1) {
                    continue;
                }
                g_egactor_slot_entries[entry_idx].val_06 =
                    (u16)(g_egactor_slot_entries[entry_idx].val_06 - 1U);
                if (g_egactor_slot_entries[entry_idx].val_06 == 0U) {
                    egscript_w8_dispatch_break_fx(slot_idx, equip_slot, 0);
                    g_egactor_slot_entries[slot_indices[slot_idx]].broken_05 = 1U;
                    slot_indices[slot_idx] = -1;
                    broke_any = 1;
                }
                wear_budget -= 1;
            }
        }
    }

    if (broke_any != 0) {
        EgAnim_RecalcPartyEquipStats();
        EgWorld_PlaySoundEffectAtTarget(&g_egfield_spawn_pos, g_egfield_warp_sound_handle, 0x0F, -1, 0, 0x3F, -1, -1, 0);
    } else {
        g_egactor_slot_entries[0].val_06 =
            (u16)(g_egactor_slot_entries[0].val_06 - (u16)remaining_amount);
        EgWorld_PlaySoundEffectAtTarget(&g_egfield_spawn_pos, g_egfield_warp_sound_handle, 0x11, -1, 0, 0x3F, -1, -1, 0);
    }
    return remaining_amount + wear_budget;
}

s32 EgScript_UpdateEquipDurability(s32 equip_slot, s32 mode, s32 amount) {
    s32 slot_idx = 0;
    u32 party;
    u8 item_id;
    EgScriptW8ItemBlock *item;

    if (mode != 1 && mode != 4) {
        party = g_egcore_party_status.flags_00 & 1U;
        item_id = g_egcore_party_status.slot_ids[party][equip_slot];
        slot_idx = PackedLookup_FindValueIndex((s32)party, equip_slot, (s32)item_id);
        if (slot_idx == -1) {
            return -1;
        }
    }

    switch (mode) {
    case 1:
        egscript_w8_wear_active_item(&equip_slot, &slot_idx);
        break;
    case 2:
        party = g_egcore_party_status.flags_00 & 1U;
        item_id = g_egcore_party_status.slot_ids[party][equip_slot];
        item = egscript_w8_inv_item(equip_slot, party, item_id);
        g_egactor_slot_entries[slot_idx].val_06 =
            (u16)(g_egactor_slot_entries[slot_idx].val_06
                  - (u16)(((s32)item->repair_base_1f * (100 - (s32)item->repair_discount_23)) / 100));
        break;
    case 3:
        if (g_egactor_slot_entries[slot_idx].broken_05 == 0U) {
            s32 next_val = (s32)(s16)((u16)g_egactor_slot_entries[slot_idx].val_06 + (u16)amount);
            u16 max_dur;

            g_egactor_slot_entries[slot_idx].val_06 = (u16)next_val;
            party = g_egcore_party_status.flags_00 & 1U;
            item_id = g_egcore_party_status.slot_ids[party][equip_slot];
            max_dur = egscript_w8_inv_item(equip_slot, party, item_id)->max_durability_1c;
            if ((s32)max_dur < next_val) {
                g_egactor_slot_entries[slot_idx].val_06 = max_dur;
            }
        } else {
            return egscript_w8_u16_as_s16_s32(g_egactor_slot_entries[slot_idx].val_06);
        }
        break;
    case 4:
        return egscript_w8_distribute_durability_wear(equip_slot, amount);
    case 5:
        party = g_egcore_party_status.flags_00 & 1U;
        item_id = g_egcore_party_status.slot_ids[party][equip_slot];
        item = egscript_w8_inv_item(equip_slot, party, item_id);
        g_egactor_slot_entries[slot_idx].broken_05 = 0U;
        g_egactor_slot_entries[slot_idx].val_06 = item->max_durability_1c;
        break;
    case 0:
    default:
        break;
    }

    if (egscript_w8_u16_as_s16_s32(g_egactor_slot_entries[slot_idx].val_06) <= 0) {
        g_egactor_slot_entries[slot_idx].val_06 = 0U;
        party = g_egcore_party_status.flags_00 & 1U;
        item_id = g_egcore_party_status.slot_ids[party][equip_slot];
        item = egscript_w8_inv_item(equip_slot, party, item_id);
        if (item->max_durability_1c != 0U && g_egactor_slot_entries[slot_idx].broken_05 == 0U) {
            egscript_w8_dispatch_break_fx(equip_slot, equip_slot, 0);
            EgWorld_PlaySoundEffectAtTarget(&g_egfield_spawn_pos, g_egfield_warp_sound_handle, 0x0F, -1, 0, 0x3F, -1, -1, 0);
            g_egactor_slot_entries[slot_idx].broken_05 = 1U;
            EgAnim_RecalcPartyEquipStats();
        }
    }
    return egscript_w8_u16_as_s16_s32(g_egactor_slot_entries[slot_idx].val_06);
}

static s32 egscript_w8_consume_party_timer(u16 *timer_slot) {
    if (*timer_slot == 0U) {
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, -1, 0, 0x3F, -1);
        return -1;
    }
    *timer_slot = 0U;
    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 8, -1, 0, 0x3F, -1);
    return 0;
}

s32 EgScript_ConsumeSlotActionCharge(s32 slot_group, s32 slot_number, s32 action_id) {
    s32 idx = PackedLookup_FindValueIndex(slot_group, slot_number, action_id);
    u32 word0;
    s32 charge_count;
    u32 party;
    u32 next_count;
    u32 updated_word0;

    if (idx == -1) {
        return -1;
    }

    word0 = g_egactor_slot_entries[idx].word0.raw;
    charge_count = (s32)((word0 >> 7) & 0xFU);
    if (charge_count <= 0) {
        return -1;
    }

    if (slot_number == 8) {
        switch (action_id) {
        case 0:
            if (g_egfield_spawn_pos.stat_2a0 <= 0
                || g_egfield_spawn_pos.stat_2a0 == g_egcore_party_status.stat_24) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, -1, 0, 0x3F, -1);
                return -1;
            }
            g_egfield_spawn_pos.stat_2a0 = g_egcore_party_status.stat_24;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 8, -1, 0, 0x3F, -1);
            break;
        case 1:
            party = g_egcore_party_status.flags_00 & 1U;
            if (egscript_w8_consume_party_timer(&g_egcore_party_status.timer_60[party]) != 0) {
                return -1;
            }
            break;
        case 2:
            party = g_egcore_party_status.flags_00 & 1U;
            if (egscript_w8_consume_party_timer(&g_egcore_party_status.timer_64[party]) != 0) {
                return -1;
            }
            break;
        case 3:
            party = g_egcore_party_status.flags_00 & 1U;
            if (egscript_w8_consume_party_timer(&g_egcore_party_status.timer_6c[party]) != 0) {
                return -1;
            }
            break;
        case 4:
            party = g_egcore_party_status.flags_00 & 1U;
            if (egscript_w8_consume_party_timer(&g_egcore_party_status.timer_68[party]) != 0) {
                return -1;
            }
            break;
        case 6:
            party = g_egcore_party_status.flags_00 & 1U;
            g_egcore_party_status.equip_timers_5c[party] = 0x2EE0U;
            break;
        case 5:
        default:
            break;
        }
    }

    word0 = g_egactor_slot_entries[idx].word0.raw;
    next_count = (((word0 >> 7) & 0xFU) - 1U) & 0xFU;
    updated_word0 = (word0 & (~0x780U)) | (next_count << 7);
    g_egactor_slot_entries[idx].word0.raw = updated_word0;
    if (next_count == 0U) {
        g_egactor_slot_entries[idx].word0.raw = updated_word0 & (~3U);
    }
    return (s32)((g_egactor_slot_entries[idx].word0.raw >> 7) & 0xFU);
}
