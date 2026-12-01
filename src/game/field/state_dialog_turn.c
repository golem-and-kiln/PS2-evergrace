#include "common.h"
#include "field/state_dialog_turn.h"

void EgField_BuildActorSpatialGrid(void) {
    s32 i;
    s32 cell_x;
    s32 cell_z;
    u8 *cursor;

    g_egfield_grid_max_y = g_egfield_grid_min_y_init;
    Memory_ZeroWords(g_egboot_scratch_bank_ptr_1, 0x2000);
    Memory_ZeroWords(g_egfield_grid_buckets, 2);

    for (i = 0; i < g_egboot_entity_a_count; i++) {
        EgFieldActor *actor = &g_egboot_entity_a_list[i];
        if (actor->rig->model_data != NULL) {
            f32 offset_x = (actor->x - 8000.0f) + 256000.0f;
            f32 offset_z = (actor->z - 8000.0f) + 256000.0f;
            s32 grid_x = (s32)(offset_x / 16000.0f);
            s32 grid_z = (s32)(offset_z / 16000.0f);
            EgFieldSpatialCell *cell = &g_egboot_scratch_bank_ptr_1[(grid_z * 32) + grid_x];
            f32 top_y;

            cell->actor_indices[cell->count] = (u8)i;
            cell->count += 1;
            top_y = actor->y + actor->rig->bounds->height;
            if (g_egfield_grid_max_y <= top_y) {
                g_egfield_grid_max_y = top_y;
            }
        }
    }

    g_egfield_grid_max_y += 8000.0f;
    cursor = g_egcore_draw_slice_cursor;

    for (cell_z = 0; cell_z < 32; cell_z++) {
        for (cell_x = 0; cell_x < 32; cell_x++) {
            EgFieldSpatialCell *cell = &g_egboot_scratch_bank_ptr_1[(cell_z * 32) + cell_x];
            EgFieldGridBucket *bucket = &g_egfield_grid_buckets[cell_z][cell_x];
            u32 count = cell->count;

            bucket->count = count;
            if (count != 0) {
                u32 idx;

                bucket->indices = cursor;
                if (bucket->count != 0) {
                    for (idx = 0; idx < bucket->count; idx++) {
                        *cursor = cell->actor_indices[idx];
                        cursor += 1;
                    }
                }
                cursor += (4U - (bucket->count & 3U)) & 3U;
            }
        }
    }

    g_egcore_draw_slice_cursor = cursor;
}

void EgField_UpdateDialogFade(void) {
    g_egfield_dialog_flag = 0;

    if (g_egfield_player_status.dialog_active_a == 0) {
        if (g_egcore_overlay_locked == 0) {
            g_egfield_player_status.dialog_target_a = NULL;
        }
        if (g_egfield_player_status.dialog_fade_a < 5) {
            g_egfield_player_status.dialog_fade_a = 0;
        } else {
            Math_StepTowardS8(4, &g_egfield_player_status.dialog_fade_a, 4);
        }
    } else {
        if (g_egfield_player_status.dialog_fade_a < 4) {
            g_egfield_player_status.dialog_fade_a = 4;
        } else {
            Math_StepTowardS8(0x18, &g_egfield_player_status.dialog_fade_a, 4);
        }
        g_egfield_player_status.dialog_active_a = 0;
        if ((g_egfield_player_status.dialog_target_a->rig->properties->dialog_flags & 2) != 0) {
            if (g_egfield_spawn_slots_d[g_egfield_player_status.move_mode] == 1) {
                g_egfield_dialog_flag = 1;
            }
        }
    }

    if (g_egfield_player_status.dialog_timer_b == 0) {
        if (g_egfield_player_status.dialog_fade_b < 5) {
            g_egfield_player_status.dialog_fade_b = 0;
        } else {
            Math_StepTowardS8(4, &g_egfield_player_status.dialog_fade_b, 4);
        }
        if (g_egfield_player_status.dialog_fade_b == 0) {
            g_egfield_player_status.dialog_active_b = 0;
        }
    } else {
        if (g_egfield_player_status.dialog_fade_b < 4) {
            g_egfield_player_status.dialog_fade_b = 4;
        } else {
            Math_StepTowardS8(0x18, &g_egfield_player_status.dialog_fade_b, 4);
        }
        if (g_egfield_player_status.dialog_fade_b == 0x18) {
            g_egfield_player_status.dialog_timer_b -= 1;
        }
    }
}

void EgField_TriggerEquipSkillMarker(void) {
    u32 slot_index;
    u32 equip_slot;
    u32 item_id;

    EgScript_UpdateEquipDurability(0, 1, 0);
    slot_index = g_egcore_party_status.active_slot_raw & 1U;
    equip_slot = g_egcore_hud_overlay.active_equip_slot[slot_index];
    item_id = g_egcore_party_status.slot_equip_ids[slot_index][equip_slot];

    if (EgScript_GetOrSetSlotBrokenFlag(equip_slot, item_id, 2) != 0) {
        g_egfield_player_status.marker_mode_a = 6;
        g_egfield_player_status.marker_x = g_egfield_spawn_marker.pos_x;
        g_egfield_player_status.marker_y = g_egfield_spawn_marker.pos_y;
        g_egfield_player_status.marker_z = g_egfield_spawn_marker.pos_z;
        g_egfield_player_status.marker_w = 120.0f;
        g_egfield_player_status.marker_duration = 0x48;
        g_egfield_player_status.marker_mode_b = 6;
    }
}

s32 EgField_UpdateTurnState(s32 state_id) {
    f32 angle_delta;

    EgField_UpdateEntityAnim(&g_egfield_spawn_pos, 1, 1);
    angle_delta = EgUtil_AngleAbsDiff(
        g_egfield_spawn_pos.facing_angle,
        g_egfield_player_status.target_angle
    );

    if (angle_delta < g_egfield_turn_angle_threshold) {
        EgWorld_LerpStepFloatTowards(&g_egfield_player_status.move_velocity, 512.0f, 0.25f, 16.0f);
        EgField_OffsetSpawnPosXZ(
            (g_egfield_player_status.speed_scale * g_egfield_player_status.move_velocity) * (1.0f / 512.0f)
        );
    }

    return state_id;
}

s32 EgField_UpdateFallState(s32 state_id) {
    f32 next_y;

    g_egfield_player_status.fall_speed += 30.0f;
    if (g_egfield_player_status.fall_speed > 400.0f) {
        g_egfield_player_status.fall_speed = 400.0f;
    }

    next_y = g_egfield_spawn_pos.y + g_egfield_player_status.fall_speed;
    g_egfield_spawn_pos.y = next_y;

    if (next_y >= g_egfield_spawn_pos.ground_y && g_egfield_spawn_pos.ground_lock == 0) {
        u16 fall_frames = g_egfield_player_status.fall_frames;
        s32 land_frames = 0x14;

        g_egfield_spawn_pos.y = g_egfield_spawn_pos.ground_y;
        g_egfield_player_status.fall_lock = 0;
        if (fall_frames >= 10) {
            land_frames = (s32)fall_frames;
        }
        g_egfield_player_status.land_frames = (s16)land_frames;
        g_egfield_player_status.land_speed = g_egfield_player_status.fall_speed;
        EgField_UpdateEntityAnimAlt(&g_egfield_spawn_pos, 0x10, 0);
        return 4;
    }

    EgField_UpdateAnimAndModel(&g_egfield_spawn_pos, 0x10);
    g_egfield_player_status.fall_frames += 1;
    return state_id;
}

s32 EgField_UpdateActionStopState(s32 state_id) {
    if (EgField_UpdateEntityAnimAlt(&g_egfield_spawn_pos, (s32)g_egfield_player_status.action_anim_id, 0) != 0) {
        g_egfield_player_status.action_active = 0;
        g_egfield_player_status.action_substate = -1;
        state_id = 0;
        g_egfield_player_status.action_state = -1;
    }

    if (g_egfield_player_status.move_velocity != 0.0f) {
        if (EgWorld_LerpStepFloatTowards(&g_egfield_player_status.move_velocity, 0.0f, 0.5f, 32.0f) == 0) {
            EgField_OffsetSpawnPosXZ(
                (g_egfield_player_status.speed_scale * g_egfield_player_status.move_velocity) * (1.0f / 512.0f)
            );
        }
    }

    return state_id;
}

s32 EgField_UpdateUpperEquipAnim(s32 state_id) {
    s32 anim_frame;
    u32 slot_index;
    u32 equip_id;

    EgField_UpdateEntityAnim(&g_egfield_spawn_pos, 0x37, 1);
    anim_frame = ActorModel_GetAttachSlotId(&g_egfield_spawn_pos);
    if (anim_frame == -1) {
        return state_id;
    }

    slot_index = g_egcore_party_status.active_slot_raw & 1U;
    equip_id = g_egcore_party_status.slot_equip_ids[slot_index][7];

    if (equip_id == 0x1C) {
        g_egfield_player_status.equip_flag_b = 2;
    } else if (equip_id < 0x1D) {
        if (equip_id == 0x1B) {
            g_egfield_player_status.equip_flag_b = 1;
        }
    } else if (equip_id == 0x20) {
        g_egfield_player_status.equip_flag_a = 1;
    }

    return state_id;
}

s32 EgField_UpdateJumpState(s32 state_id) {
    f32 next_y;

    g_egfield_player_status.jump_speed += 30.0f;
    if (g_egfield_player_status.jump_speed > 400.0f) {
        g_egfield_player_status.jump_speed = 400.0f;
    }

    next_y = g_egfield_spawn_pos.y + g_egfield_player_status.jump_speed;
    g_egfield_spawn_pos.y = next_y;
    if (next_y >= g_egfield_spawn_pos.ground_y && g_egfield_spawn_pos.ground_lock == 0) {
        g_egfield_spawn_pos.y = g_egfield_spawn_pos.ground_y;
    }

    if (EgField_UpdateEntityAnimAlt(&g_egfield_spawn_pos, (s32)g_egfield_player_status.jump_anim_id, 0) != 0) {
        if (g_egfield_spawn_pos.y >= g_egfield_spawn_pos.ground_y && g_egfield_spawn_pos.ground_lock == 0) {
            return 0;
        }
        g_egfield_player_status.fall_lock = 1;
        g_egfield_player_status.fall_speed = g_egfield_player_status.jump_speed;
        g_egfield_player_status.fall_frames = g_egfield_player_status.jump_frames;
        return 3;
    }

    return state_id;
}

s32 EgField_UpdateKnockbackFallState(s32 state_id) {
    f32 next_y;
    u8 ground_lock;

    g_egfield_player_status.jump_speed += 30.0f;
    if (g_egfield_player_status.jump_speed > 400.0f) {
        g_egfield_player_status.jump_speed = 400.0f;
    }

    next_y = g_egfield_spawn_pos.y + g_egfield_player_status.jump_speed;
    g_egfield_spawn_pos.y = next_y;
    if (next_y >= g_egfield_spawn_pos.ground_y && g_egfield_spawn_pos.ground_lock == 0) {
        g_egfield_spawn_pos.y = g_egfield_spawn_pos.ground_y;
    }

    ground_lock = g_egfield_spawn_pos.ground_lock;
    if (ground_lock != 1 && ground_lock != 3) {
        EgField_UpdateEntityAnimAlt(&g_egfield_spawn_pos, 0x11, 0);
        ground_lock = g_egfield_spawn_pos.ground_lock;
        if (ground_lock != 1 && ground_lock != 3 && g_egfield_spawn_pos.anim_ctrl->state_flag != 0x11) {
            return state_id;
        }
    }

    if (g_egfield_player_status.fade_started == 0) {
        EgBoot_SetOverlayTransform(0x46, 0.0f, 0.0f, 0.0f, 128.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        EgBoot_SetOverlayCmdMode(1);
        g_egfield_player_status.fade_started = 1;
    } else if (EgBoot_IsVifModeEnabled() != 0) {
        g_egcombat_prev_menu_state = 0x65;
    }

    return state_id;
}

s32 EgField_UpdateInteractionTurnState(s32 state_id) {
    if (g_egfield_spawn_pos.anim_ctrl->anim_id == 0x14) {
        EgField_FindTargetEntity(2);
    } else {
        EgField_FindTargetEntity(1);
    }

    if (g_egfield_player_status.turn_enabled != 0) {
        EgWorld_LerpStepFloatClamped(
            &g_egfield_player_status.target_angle,
            g_egfield_player_status.turn_target_angle,
            g_egfield_turn_step_factor,
            g_egfield_turn_max_step,
            g_egfield_turn_min_step
        );
    }

    if (EgField_UpdateEntityAnimAlt(&g_egfield_spawn_pos, (s32)g_egfield_player_status.turn_anim_id, 0) != 0) {
        state_id = 0;
    }

    return state_id;
}

s32 EgField_UpdateDialogTalkState(s32 state_id) {
    if (EgField_UpdateEntityAnim(&g_egfield_spawn_pos, 0x14, 0) != 0) {
        state_id = 0;
    }

    if (g_egfield_player_status.dialog_active_a != 0) {
        EgFieldActor *target = g_egfield_player_status.dialog_target_a;

        if (target->facing_lock == 0 && g_egfield_spawn_pos.anim_ctrl->anim_id == 0x0A) {
            target->facing_lock = 1;
        }
        EgWorld_LerpStepWrappedAngle(
            &g_egfield_player_status.target_angle,
            target->facing_angle + g_egfield_talk_angle_offset,
            g_egfield_talk_turn_factor,
            g_egfield_talk_turn_max_step
        );
    }

    return state_id;
}
