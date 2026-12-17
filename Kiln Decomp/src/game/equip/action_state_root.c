#include "common.h"
#include "equip/action_state_root.h"

s32 EgEquip_ApplyActionRootMotionAndAdvance(
    void *actor_ptr,
    void *action_ptr,
    s32 play_anim
) {
    EgEquipActor *actor = actor_ptr;
    EgEquipWave3ActionState *action = action_ptr;
    EgEquipAnimState *anim_state;
    EgEquipAnimDelta *root_motion;
    f32 sin_angle;
    f32 cos_angle;
    f32 step_xz;

    if (play_anim != 0) {
        EgField_UpdateEntityAnim(actor, action->status, 1);
    }

    anim_state = actor->anim_state;
    if (anim_state->anim_id == 0x7F) {
        return 0;
    }
    if (action->last_anim_frame == anim_state->frame) {
        return 0;
    }

    root_motion = anim_state->root_motion;
    sin_angle = sinf(actor->transform.angle);
    actor->position.x -= root_motion->z * sin_angle;

    cos_angle = CRT__cosf(actor->transform.angle);
    actor->position.z -= actor->anim_state->root_motion->z * cos_angle;

    cos_angle = CRT__cosf(actor->transform.angle);
    actor->position.x -= actor->anim_state->root_motion->x * cos_angle;

    sin_angle = sinf(actor->transform.angle);
    anim_state = actor->anim_state;
    root_motion = anim_state->root_motion;
    actor->position.z += root_motion->x * sin_angle;
    actor->position.y += root_motion->y;

    step_xz = sqrtf((root_motion->x * root_motion->x) + (root_motion->z * root_motion->z));
    action->step_xz = step_xz;

    if (anim_state->frame == 1) {
        action->accum_y = 0.0f;
    } else {
        action->accum_y += anim_state->root_motion->y;
    }

    if (anim_state->anim_id == action->status && anim_state->frame >= anim_state->frame_count) {
        return 1;
    }
    return 0;
}

s32 EgEquip_IsPlayerInCylinderRange(const EgEquipWave3Actor *actor) {
    const EgEquipWave3ActorDescriptor *descriptor = actor->slot_link->descriptor;
    f32 radius_xz = descriptor->range_xz;
    f32 delta_y;

    if (radius_xz != 0.0f) {
        f32 abs_dx = actor->position.x - g_egfield_spawn_pos.position.x;
        f32 abs_dz = actor->position.z - g_egfield_spawn_pos.position.z;

        if (abs_dx < 0.0f) {
            abs_dx = -abs_dx;
        }
        if (abs_dz < 0.0f) {
            abs_dz = -abs_dz;
        }
        if (radius_xz < abs_dx || radius_xz < abs_dz) {
            return 0;
        }
        if (radius_xz < sqrtf((abs_dx * abs_dx) + (abs_dz * abs_dz))) {
            return 0;
        }
        if (descriptor->range_y_min == 0.0f && descriptor->range_y_max == 0.0f) {
            return 1;
        }
    } else if (descriptor->range_y_min == 0.0f && descriptor->range_y_max == 0.0f) {
        return 0;
    }

    delta_y = actor->position.y - g_egfield_spawn_pos.position.y;
    if (delta_y < descriptor->range_y_min || descriptor->range_y_max < delta_y) {
        return 0;
    }
    return 1;
}

void EgEquip_UpdateSpawnMaterializeEffect(
    EgEquipWave3Actor *actor,
    EgEquipWave3ActionState *action
) {
    EgEquipAnimState *anim_state;

    action->status = (u8)((action->anim_variant & 1U) << 3);
    EgField_UpdateEntityAnimAlt((EgEquipActor *)actor, action->status, 1);

    anim_state = actor->anim_state;
    if (anim_state->frame_count == 120) {
        if (anim_state->anim_id == 0x7F || anim_state->frame < (u16)(anim_state->frame_count - 12)) {
            actor->visual_flag = 1;
            actor->transform.scale_x = 0.0f;
            actor->transform.scale_z = 0.0f;
            actor->transform.scale_y = action->target_scale * 5.0f;
            actor->color_rgba[3] = 0.0f;
            actor->color_rgba[0] = 128.0f;
            actor->color_rgba[2] = 128.0f;
            actor->color_rgba[1] = 128.0f;
        } else {
            f32 factor = 1.0f - ((f32)(anim_state->frame_count - anim_state->frame) / 12.0f);
            f32 scale_xz = factor * action->target_scale;

            actor->transform.scale_x = scale_xz;
            actor->transform.scale_z = scale_xz;
            actor->transform.scale_y = (5.0f - (factor * 4.0f)) * action->target_scale;
            actor->color_rgba[3] = factor * 127.0f;
        }
    } else {
        f32 target_scale = action->target_scale;

        actor->visual_flag = 1;
        actor->transform.scale_x = target_scale;
        actor->transform.scale_y = target_scale;
        actor->transform.scale_z = target_scale;
        actor->color_rgba[0] = 128.0f;
        actor->color_rgba[2] = 128.0f;
        actor->color_rgba[1] = 128.0f;
        if (anim_state->anim_id == 0x7F) {
            actor->color_rgba[3] = 0.0f;
        } else {
            actor->color_rgba[3] = ((f32)anim_state->frame * 127.0f) / (f32)anim_state->frame_count;
        }
    }

    if (anim_state->anim_id == action->status && anim_state->frame >= anim_state->frame_count) {
        f32 target_scale = action->target_scale;

        actor->visual_flag = 0;
        actor->transform.scale_x = target_scale;
        actor->transform.scale_y = target_scale;
        actor->transform.scale_z = target_scale;
        action->submode = 0;
        actor->color_rgba[3] = 127.0f;
        action->phase_flag_62 = 2;
        action->mode = 0xFEU;
        action->sub_flag = 0;
    }
}

void EgEquip_ResetActorPools(void) {
    s32 i;

    for (i = 31; i >= 0; i -= 1) {
        s32 slot_index;

        Memory_ZeroWords((EgEquipActor *)&g_egboot_static_nodes_220[i], 0x88);
        g_egequip_work_buffer_ptrs[i] = &g_egequip_work_buffers[i];
        Memory_ZeroWords((EgEquipActor *)&g_egcore_model_specs[i], 0x3C);
        for (slot_index = 7; slot_index >= 0; slot_index -= 1) {
            g_egboot_static_nodes_220[i].item_slots[slot_index] = -1;
        }
    }

    g_egequip_active_count = 0;
    g_egequip_init_flag = 0;
}

s32 EgEquip_CheckSpecialActionCondition(const EgEquipWave3Actor *actor) {
    const EgEquipWave3ActorSlotLink *slot_link = actor->slot_link;
    const EgEquipWave3Record *record =
        (const EgEquipWave3Record *)&g_egcore_model_specs[actor->record_index];
    const EgEquipWave3ActorDescriptor *descriptor;

    if (slot_link->kind_id == 0x42 && record->mode_09 == 0xC) {
        return 1;
    }
    if (record->mode_08 == 0xE && record->primary_flag == 3) {
        return 1;
    }
    if (actor->anim_state->anim_id != 10) {
        return 0;
    }

    descriptor = slot_link->descriptor;
    if (descriptor->turn_check_mode == 1) {
        if (g_egequip_min_turn_diff < EgUtil_AngleAbsDiff(record->step_amount, actor->transform.angle)) {
            return 0;
        }
        descriptor = actor->slot_link->descriptor;
    }
    if (descriptor->turn_check_mode == 2) {
        if (EgUtil_AngleAbsDiff(record->step_amount, actor->transform.angle) < g_egequip_max_turn_diff) {
            return 0;
        }
    }

    if (g_egfield_player_status.phase_40 != 7) {
        return 1;
    }
    if (g_egfield_player_status.sub_73 != 2) {
        return 1;
    }
    return g_egcore_party_status.members[g_egcore_party_status.active_index & 1U].equip_state != 0x19;
}

void EgEquip_ProcessDropAndDeathState(EgEquipWave3Actor *actor) {
    switch (actor->drop_item_id) {
        case 0:
            if (actor->anim_state->frame == 1 &&
                FlagTable_GetBit(g_egequip_reward_table, actor->reward_index) == 0) {
                FlagTable_SetBit(g_egequip_reward_table, actor->reward_index, 1);
            }
            break;
        case 0x26AC:
            if (actor->anim_state->frame == 1 &&
                FlagTable_GetBit(g_egequip_reward_table, actor->reward_index) == 0) {
                FlagTable_SetBit(g_egequip_reward_table, actor->reward_index, 1);
                if (g_egequip_crest_spawn_flag == 0) {
                    EgRender_SpawnEffectSlot(0, actor, actor, &actor->spawn_anchor);
                }
            }
            break;
        case 0x26AD:
            if (actor->anim_state->frame == 1 &&
                FlagTable_GetBit(g_egequip_reward_table, actor->reward_index) == 0) {
                FlagTable_SetBit(g_egequip_reward_table, actor->reward_index, 1);
                EgRender_SpawnEffectSlot(1, actor, actor, &actor->spawn_anchor);
            }
            break;
        case 0x26AE:
        case 0x26AF:
        case 0x26B0:
        case 0x26B1:
            break;
        default:
            if (actor->anim_state->frame == 1 &&
                FlagTable_GetBit(g_egequip_reward_table, actor->reward_index) == 0) {
                EgAi_TrySpawnChestOrDrop(actor, actor->drop_item_id);
            }
            break;
    }

    if (EgField_CancelActiveEntityAction(actor, 0) != 0) {
        actor->death_state = 2;
    }
}

void EgEquip_UpdateEngageTurnState(
    EgEquipWave3Actor *actor,
    EgEquipWave3ActionState *action
) {
    f32 detect_range = actor->slot_link->descriptor->detect_range * g_egequip_detect_scale;
    f32 target_angle;
    f32 current_angle;

    if (EgEquip_TryFinishEntityAction(actor, action, detect_range) == 0) {
        return;
    }

    target_angle = action->step_amount;
    current_angle = actor->transform.angle;
    if (current_angle < target_angle) {
        if ((target_angle - current_angle) < g_egequip_turn_thresh_pos) {
            action->phase_flag_62 = 0x10;
        }
    } else {
        if ((current_angle - target_angle) < g_egequip_turn_thresh_neg) {
            action->phase_flag_62 = 0x10;
        }
    }

    action->mode = 0xC;
    action->status = (u8)EgEquip_ResolveMotionDirection(
        (EgEquipEntity *)actor,
        (const EgEquipMotionState *)action,
        action->step_amount
    );
}
