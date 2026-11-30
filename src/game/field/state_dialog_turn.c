#include "common.h"
#include "field/state_dialog_turn.h"

void EgField_BuildActorSpatialGrid(void) {
    s32 i;
    s32 cell_x;
    s32 cell_z;
    u8 *cursor;

    g_egfield_grid_max_y = g_egfield_grid_min_y_init;
    EgField_ClearWords(g_egfield_spatial_grid, 0x2000);
    EgField_ClearWords(g_egfield_grid_buckets, 2);

    for (i = 0; i < g_egfield_actor_count; i++) {
        EgFieldActor *actor = &g_egfield_actor_pool[i];
        if (actor->rig->model_data != NULL) {
            f32 offset_x = (actor->x - 8000.0f) + 256000.0f;
            f32 offset_z = (actor->z - 8000.0f) + 256000.0f;
            s32 grid_x = (s32)(offset_x / 16000.0f);
            s32 grid_z = (s32)(offset_z / 16000.0f);
            EgFieldSpatialCell *cell = &g_egfield_spatial_grid[(grid_z * 32) + grid_x];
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
    cursor = g_egfield_grid_index_cursor;

    for (cell_z = 0; cell_z < 32; cell_z++) {
        for (cell_x = 0; cell_x < 32; cell_x++) {
            EgFieldSpatialCell *cell = &g_egfield_spatial_grid[(cell_z * 32) + cell_x];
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

    g_egfield_grid_index_cursor = cursor;
}

void EgField_UpdateDialogFade(void) {
    g_egfield_dialog_flag = 0;

    if (g_egfield_control_state.dialog_active_a == 0) {
        if (g_egfield_dialog_pending == 0) {
            g_egfield_control_state.dialog_target_a = NULL;
        }
        if (g_egfield_control_state.dialog_fade_a < 5) {
            g_egfield_control_state.dialog_fade_a = 0;
        } else {
            EgField_StepByteToward(4, &g_egfield_control_state.dialog_fade_a, 4);
        }
    } else {
        if (g_egfield_control_state.dialog_fade_a < 4) {
            g_egfield_control_state.dialog_fade_a = 4;
        } else {
            EgField_StepByteToward(0x18, &g_egfield_control_state.dialog_fade_a, 4);
        }
        g_egfield_control_state.dialog_active_a = 0;
        if ((g_egfield_control_state.dialog_target_a->rig->properties->dialog_flags & 2) != 0) {
            if (g_egfield_dialog_mode_flags[g_egfield_control_state.move_mode] == 1) {
                g_egfield_dialog_flag = 1;
            }
        }
    }

    if (g_egfield_control_state.dialog_timer_b == 0) {
        if (g_egfield_control_state.dialog_fade_b < 5) {
            g_egfield_control_state.dialog_fade_b = 0;
        } else {
            EgField_StepByteToward(4, &g_egfield_control_state.dialog_fade_b, 4);
        }
        if (g_egfield_control_state.dialog_fade_b == 0) {
            g_egfield_control_state.dialog_active_b = 0;
        }
    } else {
        if (g_egfield_control_state.dialog_fade_b < 4) {
            g_egfield_control_state.dialog_fade_b = 4;
        } else {
            EgField_StepByteToward(0x18, &g_egfield_control_state.dialog_fade_b, 4);
        }
        if (g_egfield_control_state.dialog_fade_b == 0x18) {
            g_egfield_control_state.dialog_timer_b -= 1;
        }
    }
}

void EgField_TriggerEquipSkillMarker(void) {
    u32 slot_index;
    u32 equip_slot;
    u32 item_id;

    EgField_TriggerSceneEffect(0, 1, 0);
    slot_index = g_egfield_party_state.active_slot_raw & 1U;
    equip_slot = g_egfield_equip_config.active_equip_slot[slot_index];
    item_id = g_egfield_party_state.slot_equip_ids[slot_index][equip_slot];

    if (EgField_CheckEquipSkillEffect(equip_slot, item_id, 2) != 0) {
        g_egfield_control_state.marker_mode_a = 6;
        g_egfield_control_state.marker_x = g_egfield_spawn_marker.pos_x;
        g_egfield_control_state.marker_y = g_egfield_spawn_marker.pos_y;
        g_egfield_control_state.marker_z = g_egfield_spawn_marker.pos_z;
        g_egfield_control_state.marker_w = 120.0f;
        g_egfield_control_state.marker_duration = 0x48;
        g_egfield_control_state.marker_mode_b = 6;
    }
}

s32 EgField_UpdateTurnState(s32 state_id) {
    f32 angle_delta;

    EgField_PlayUpperActorAnim(&g_egfield_player_actor, 1, 1);
    angle_delta = EgField_ComputeAngleDelta(
        g_egfield_player_actor.facing_angle,
        g_egfield_control_state.target_angle
    );

    if (angle_delta < g_egfield_turn_angle_threshold) {
        EgField_ApproachFloatStep(&g_egfield_control_state.move_velocity, 512.0f, 0.25f, 16.0f);
        EgField_AdvancePlayerForward(
            (g_egfield_control_state.speed_scale * g_egfield_control_state.move_velocity) * (1.0f / 512.0f)
        );
    }

    return state_id;
}

s32 EgField_UpdateFallState(s32 state_id) {
    f32 next_y;

    g_egfield_control_state.fall_speed += 30.0f;
    if (g_egfield_control_state.fall_speed > 400.0f) {
        g_egfield_control_state.fall_speed = 400.0f;
    }

    next_y = g_egfield_player_actor.y + g_egfield_control_state.fall_speed;
    g_egfield_player_actor.y = next_y;

    if (next_y >= g_egfield_player_actor.ground_y && g_egfield_player_actor.ground_lock == 0) {
        u16 fall_frames = g_egfield_control_state.fall_frames;
        s32 land_frames = 0x14;

        g_egfield_player_actor.y = g_egfield_player_actor.ground_y;
        g_egfield_control_state.fall_lock = 0;
        if (fall_frames >= 10) {
            land_frames = (s32)fall_frames;
        }
        g_egfield_control_state.land_frames = (s16)land_frames;
        g_egfield_control_state.land_speed = g_egfield_control_state.fall_speed;
        EgField_PlayActorAnim(&g_egfield_player_actor, 0x10, 0);
        return 4;
    }

    EgField_SetActorAnimLoop(&g_egfield_player_actor, 0x10);
    g_egfield_control_state.fall_frames += 1;
    return state_id;
}

s32 EgField_UpdateActionStopState(s32 state_id) {
    if (EgField_PlayActorAnim(&g_egfield_player_actor, (s32)g_egfield_control_state.action_anim_id, 0) != 0) {
        g_egfield_control_state.action_active = 0;
        g_egfield_control_state.action_substate = -1;
        state_id = 0;
        g_egfield_control_state.action_state = -1;
    }

    if (g_egfield_control_state.move_velocity != 0.0f) {
        if (EgField_ApproachFloatStep(&g_egfield_control_state.move_velocity, 0.0f, 0.5f, 32.0f) == 0) {
            EgField_AdvancePlayerForward(
                (g_egfield_control_state.speed_scale * g_egfield_control_state.move_velocity) * (1.0f / 512.0f)
            );
        }
    }

    return state_id;
}

s32 EgField_UpdateUpperEquipAnim(s32 state_id) {
    s32 anim_frame;
    u32 slot_index;
    u32 equip_id;

    EgField_PlayUpperActorAnim(&g_egfield_player_actor, 0x37, 1);
    anim_frame = EgField_GetUpperActorAnimFrame(&g_egfield_player_actor);
    if (anim_frame == -1) {
        return state_id;
    }

    slot_index = g_egfield_party_state.active_slot_raw & 1U;
    equip_id = g_egfield_party_state.slot_equip_ids[slot_index][7];

    if (equip_id == 0x1C) {
        g_egfield_control_state.equip_flag_b = 2;
    } else if (equip_id < 0x1D) {
        if (equip_id == 0x1B) {
            g_egfield_control_state.equip_flag_b = 1;
        }
    } else if (equip_id == 0x20) {
        g_egfield_control_state.equip_flag_a = 1;
    }

    return state_id;
}

s32 EgField_UpdateJumpState(s32 state_id) {
    f32 next_y;

    g_egfield_control_state.jump_speed += 30.0f;
    if (g_egfield_control_state.jump_speed > 400.0f) {
        g_egfield_control_state.jump_speed = 400.0f;
    }

    next_y = g_egfield_player_actor.y + g_egfield_control_state.jump_speed;
    g_egfield_player_actor.y = next_y;
    if (next_y >= g_egfield_player_actor.ground_y && g_egfield_player_actor.ground_lock == 0) {
        g_egfield_player_actor.y = g_egfield_player_actor.ground_y;
    }

    if (EgField_PlayActorAnim(&g_egfield_player_actor, (s32)g_egfield_control_state.jump_anim_id, 0) != 0) {
        if (g_egfield_player_actor.y >= g_egfield_player_actor.ground_y && g_egfield_player_actor.ground_lock == 0) {
            return 0;
        }
        g_egfield_control_state.fall_lock = 1;
        g_egfield_control_state.fall_speed = g_egfield_control_state.jump_speed;
        g_egfield_control_state.fall_frames = g_egfield_control_state.jump_frames;
        return 3;
    }

    return state_id;
}

s32 EgField_UpdateKnockbackFallState(s32 state_id) {
    f32 next_y;
    u8 ground_lock;

    g_egfield_control_state.jump_speed += 30.0f;
    if (g_egfield_control_state.jump_speed > 400.0f) {
        g_egfield_control_state.jump_speed = 400.0f;
    }

    next_y = g_egfield_player_actor.y + g_egfield_control_state.jump_speed;
    g_egfield_player_actor.y = next_y;
    if (next_y >= g_egfield_player_actor.ground_y && g_egfield_player_actor.ground_lock == 0) {
        g_egfield_player_actor.y = g_egfield_player_actor.ground_y;
    }

    ground_lock = g_egfield_player_actor.ground_lock;
    if (ground_lock != 1 && ground_lock != 3) {
        EgField_PlayActorAnim(&g_egfield_player_actor, 0x11, 0);
        ground_lock = g_egfield_player_actor.ground_lock;
        if (ground_lock != 1 && ground_lock != 3 && g_egfield_player_actor.anim_ctrl->state_flag != 0x11) {
            return state_id;
        }
    }

    if (g_egfield_control_state.fade_started == 0) {
        EgField_StartScreenFade(0x46, 0.0f, 0.0f, 0.0f, 128.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        EgField_SetFadeActive(1);
        g_egfield_control_state.fade_started = 1;
    } else if (EgField_IsFadeFinished() != 0) {
        g_egfield_game_over_state = 0x65;
    }

    return state_id;
}

s32 EgField_UpdateInteractionTurnState(s32 state_id) {
    if (g_egfield_player_actor.anim_ctrl->anim_id == 0x14) {
        EgField_SetInteractionMode(2);
    } else {
        EgField_SetInteractionMode(1);
    }

    if (g_egfield_control_state.turn_enabled != 0) {
        EgField_ApproachAngleClamped(
            &g_egfield_control_state.target_angle,
            g_egfield_control_state.turn_target_angle,
            g_egfield_turn_step_factor,
            g_egfield_turn_max_step,
            g_egfield_turn_min_step
        );
    }

    if (EgField_PlayActorAnim(&g_egfield_player_actor, (s32)g_egfield_control_state.turn_anim_id, 0) != 0) {
        state_id = 0;
    }

    return state_id;
}

s32 EgField_UpdateDialogTalkState(s32 state_id) {
    if (EgField_PlayUpperActorAnim(&g_egfield_player_actor, 0x14, 0) != 0) {
        state_id = 0;
    }

    if (g_egfield_control_state.dialog_active_a != 0) {
        EgFieldActor *target = g_egfield_control_state.dialog_target_a;

        if (target->facing_lock == 0 && g_egfield_player_actor.anim_ctrl->anim_id == 0x0A) {
            target->facing_lock = 1;
        }
        EgField_ApproachAngle(
            &g_egfield_control_state.target_angle,
            target->facing_angle + g_egfield_talk_angle_offset,
            g_egfield_talk_turn_factor,
            g_egfield_talk_turn_max_step
        );
    }

    return state_id;
}
