#include "equip/action_pattern_actors.h"

static s32 eg_equip_w13_can_counter_player(const EgEquipW13Actor *actor, const EgEquipW13ActionState *action) {
    u8 player_mode = g_egfield_player_status.mode_40;
    s32 mode_allowed = 0;

    if (player_mode == 7U) {
        mode_allowed = 1;
    } else if (player_mode == 0xAU) {
        u32 active_char = g_egcore_party_status.parity & 1U;
        u8 slot_id = g_egcore_party_status.slot_83[active_char][0];
        const EgEquipW13InvItem *item = g_egscript_inventory_blocks[((u32)slot_id + 0x2BCU) * 2U + active_char];

        if (item->equip_tier_40 < 2U) {
            mode_allowed = 1;
        }
    }

    if (mode_allowed == 0 || g_egfield_player_status.target_actor_f8 != actor) {
        return 0;
    }

    return (action->target_geom_0c.dist_xz_0c < g_egequip_w13_counter_dist_limit) ? 1 : 0;
}

static s32 eg_equip_w13_try_select_counter(const EgEquipW13Actor *actor, EgEquipW13ActionState *action) {
    u32 roll_pct = ((u32)(rand() & 0xFFFF) * 100U) >> 16;
    const EgEquipW13ActorDescriptor *desc = actor->slot_link->descriptor;
    f32 yaw_diff;
    s32 check_zone_b = 0;

    if (roll_pct >= (u32)desc->counter_chance_67) {
        action->mode_08 = 3U;
        action->sub_flag_66 = 1U;
        return 1;
    }

    yaw_diff = EgUtil_AngleAbsDiff(action->target_geom_0c.yaw_08, actor->angle);
    if (g_egfield_player_status.mode_40 == 0xAU) {
        u32 active_char = g_egcore_party_status.parity & 1U;
        u8 slot_id = g_egcore_party_status.slot_83[active_char][0];
        const EgEquipW13InvItem *item = g_egscript_inventory_blocks[((u32)slot_id + 0x2BCU) * 2U + active_char];

        if (item->equip_tier_40 < 2U) {
            u8 evade_flag;

            if ((action->phase_mask_00 & 0x800U) == 0U) {
                return 0;
            }
            evade_flag = desc->evade_cooldown_flag_f6;
            if (evade_flag == 0U) {
                action->status_09 = 0xBU;
            } else if (evade_flag == 1U) {
                if (!(yaw_diff < g_egequip_w13_counter_angle_a)) {
                    return 0;
                }
                action->status_09 = 0xBU;
            } else if (evade_flag == 2U) {
                if (!(g_egequip_w13_counter_angle_b < yaw_diff)) {
                    return 0;
                }
                action->status_09 = 0xBU;
            } else {
                return 0;
            }
            action->mode_08 = 9U;
            action->timer_6a = 0xF0U;
            action->sub_flag_66 = 1U;
            return 1;
        }
        check_zone_b = 1;
    } else {
        check_zone_b = 1;
    }

    if (check_zone_b != 0) {
        u8 counter_zone;

        if ((action->phase_mask_00 & 0x400U) == 0U) {
            return 0;
        }
        counter_zone = desc->counter_zone_f7;
        if (counter_zone == 0U) {
            action->status_09 = 0xAU;
        } else if (counter_zone == 1U) {
            if (!(yaw_diff < g_egequip_w13_counter_angle_c)) {
                return 0;
            }
            action->status_09 = 0xAU;
        } else if (counter_zone == 2U) {
            if (!(g_egequip_w13_counter_angle_d < yaw_diff)) {
                return 0;
            }
            action->status_09 = 0xAU;
        } else {
            return 0;
        }
        action->mode_08 = 9U;
        action->timer_6a = 0xF0U;
        action->sub_flag_66 = 1U;
        return 1;
    }

    return 0;
}

static s32 eg_equip_w13_run_idle_decision(EgEquipW13Actor *actor, EgEquipW13ActionState *action) {
    while (action->mode_08 == 0xFEU) {
        if (action->timer_6a == 0U) {
            if (action->target_geom_0c.dist_xz_0c < action->windows_80[1].min_time) {
                f32 angle_diff = EgUtil_AngleAbsDiff(action->target_geom_0c.yaw_08, g_egfield_spawn_pos.angle);

                if (angle_diff < g_egequip_w13_front_angle_a) {
                    const EgEquipW13DescAction *entry = eg_equip_w13_desc_action(
                        actor->slot_link->descriptor,
                        action->attach_slot_b6);

                    action->status_09 = 0xDU;
                    action->mode_08 = 6U;
                    EgCore_TriggerEntityAttachment(actor, (s32)entry->attach_id_01 + 7);
                    action->attach_slot_b6 = 1U;
                    action->sub_flag_66 = 1U;
                    break;
                }
            }

            if (action->timer_6a == 0U &&
                action->target_geom_0c.dist_xz_0c < action->windows_80[0].min_time) {
                f32 angle_diff = EgUtil_AngleAbsDiff(action->target_geom_0c.yaw_08, g_egfield_spawn_pos.angle);

                if (angle_diff < g_egequip_w13_front_angle_b) {
                    const EgEquipW13DescAction *entry = eg_equip_w13_desc_action(
                        actor->slot_link->descriptor,
                        action->attach_slot_b6);

                    action->status_09 = 0xCU;
                    action->mode_08 = 6U;
                    EgCore_TriggerEntityAttachment(actor, (s32)entry->attach_id_01 + 7);
                    action->attach_slot_b6 = 0U;
                    action->sub_flag_66 = 1U;
                    break;
                }
            }
        }

        if (eg_equip_w13_can_counter_player(actor, action) == 0) {
            action->mode_08 = 3U;
            action->sub_flag_66 = 1U;
            break;
        }

        if (eg_equip_w13_try_select_counter(actor, action) != 0) {
            break;
        }
    }

    return 0;
}

static s32 eg_equip_w13_should_release_actor(const EgEquipW13Actor *actor, const EgEquipW13ActionState *action) {
    const EgEquipW13ActorDescriptor *desc = actor->slot_link->descriptor;
    s32 has_persist_flag = (desc->persist_mode_a_134 != 0U || desc->persist_mode_b_135 != 0U || desc->persist_mode_c_136 != 0U);

    if (has_persist_flag == 0 && action->mode_08 != 0xDU) {
        if (actor->push_work_1a0.ground_state_1f == 2U && actor->surface_y_1d4 <= actor->push_work_1a0.ground_y) {
            return 1;
        }
        if (actor->push_work_1a0.collision_flag != 0U) {
            return 1;
        }
    }

    if (desc->persist_mode_a_134 == 0U &&
        actor->spawn_blocked_212 == 0 &&
        action->mode_08 != 0U &&
        action->mode_08 != 0xDU &&
        g_egequip_w13_cull_dist_limit < action->target_geom_0c.dist_xz_0c) {
        f32 angle_diff = EgUtil_AngleAbsDiff(g_egfield_env_matrices.cam_rot.y, action->target_geom_0c.yaw_08);

        if (angle_diff < g_egequip_w13_cull_angle_limit) {
            return 1;
        }
    }

    return 0;
}

static void eg_equip_w13_update_locked_actors(void) {
    s32 i;
    f32 reset_color = 128.0f;

    for (i = 0; i < EGEQUIP_W13_ACTOR_CAP; i += 1) {
        EgEquipW13Actor *actor = &g_egboot_static_nodes_220[i];
        EgEquipW13ActionState *action;

        if (actor->slot_link == NULL) {
            continue;
        }

        action = &g_egcore_model_specs[i];
        if (action->color_timer_63 != 0U) {
            action->color_timer_63 = 0U;
            actor->color_rgba[2] = reset_color;
            actor->color_rgba[1] = reset_color;
            actor->color_rgba[0] = reset_color;
        }

        if (actor->culled_142 != 0U || actor->hidden_143 != 0U) {
            continue;
        }

        actor->prev_pos = actor->pos;
        EgEquip_ApplyActionRootMotionAndAdvance(actor, action, 0);
        action->saved_frame_a0 = (u32)actor->anim_state->frame;
        EgField_UpdateAndResolveCollisions(actor, &actor->push_work_1a0, actor->target_angle_208, actor->turn_speed_204);

        if (actor->slot_link->descriptor->skip_vertical_13e == 0U) {
            EgEquip_UpdateActorVerticalAndCollision(actor);
        }

        if (actor->slot_link->script_data_28 != NULL) {
            EgCombat_DispatchUnitEvent(
                actor,
                (s32)actor->anim_state->anim_id,
                (s32)actor->anim_state->frame,
                &actor->script_stream_1e0);
        }

        actor->hit_state_150 = 0;
        actor->damage_154 = 0;
    }
}

s32 EgEquip_StepActionPatternC(EgEquipW13Actor *actor, EgEquipW13ActionState *action) {
    u8 mode = action->mode_08;

    if (mode == 0xFFU) {
        return 0;
    }

    if (mode == 0xDU) {
        actor->hit_state_150 = 0;
        actor->damage_154 = 0;
    } else {
        EgEquip_ComputeTargetGeometry(actor, &g_egfield_spawn_pos, &action->target_geom_0c);
        if (action->timer_6a != 0U) {
            action->timer_6a = (u8)(action->timer_6a - 1U);
        }

        if (action->mode_08 != 0U) {
            if (EgEquip_ProcessActorDamageReaction(actor, action, actor->slot_link->descriptor->aggro_flag_108) != 0) {
                action->sub_flag_66 = 1U;
            } else {
                u8 cur_mode = action->mode_08;

                if (cur_mode != 0xAU && cur_mode != 0xDU) {
                    EgEquip_ComputeEvadePoint(actor, &g_egfield_spawn_pos, action, &action->target_geom_0c);
                }
            }
        }

        if (action->mode_08 == 0xFEU) {
            eg_equip_w13_run_idle_decision(actor, action);
        }
    }

    mode = action->mode_08;
    if (mode != 0U && mode != 3U && mode != 0xDU && mode != 0xFFU) {
        EgEquip_UpdateEntityVisualScale(actor, action);
    }

    g_egequip_w13_action_handlers_c[action->mode_08](actor, action);

    if (action->mode_08 == 0xDU) {
        EgEquipW13AnimState *anim = actor->anim_state;

        if (anim->anim_id == 9U && (s32)anim->frame_count < (s32)anim->frame + 2) {
            EgEquip_ResetActorEquipState(actor, action, 0);
            return 0;
        }
        return 1;
    }

    EgField_UpdateAndResolveCollisions(actor, &actor->push_work_1a0, actor->target_angle_208, actor->turn_speed_204);
    if (actor->push_work_1a0.collision_flag != 0U) {
        EgWorld_ReleaseEntitySound(actor);
        EgEquip_ResetActorEquipState(actor, action, 1);
        return 0;
    }

    EgEquip_UpdateActorVerticalAndCollision(actor);
    if (EgEquip_CheckActionRangeAndAnim(actor, action) != 0) {
        action->sub_flag_66 = 0U;
    }
    return 1;
}

void EgEquip_UpdateAllActors(void) {
    s32 i;
    f32 reset_color = 128.0f;

    if (g_egcore_overlay_locked != 0) {
        eg_equip_w13_update_locked_actors();
        return;
    }

    EgEquip_TrySpawnActiveLayerActor();

    for (i = 0; i < EGEQUIP_W13_ACTOR_CAP; i += 1) {
        EgEquipW13Actor *actor = &g_egboot_static_nodes_220[i];
        EgEquipW13ActionState *action;

        if (actor->slot_link == NULL) {
            continue;
        }

        action = &g_egcore_model_specs[i];
        EgEquip_TryRecallSavedPose(actor, action);
        action->saved_frame_a0 = (u32)actor->anim_state->frame;
        EgField_UpdateOcclusionFade(actor, &actor->push_work_1a0, actor->fade_ctrl_11c);

        if (action->color_timer_63 != 0U) {
            u8 next_timer = (u8)(action->color_timer_63 - 1U);

            action->color_timer_63 = next_timer;
            if (next_timer == 0U) {
                actor->color_rgba[2] = reset_color;
                actor->color_rgba[1] = reset_color;
                actor->color_rgba[0] = reset_color;
            }
        }

        if (eg_equip_w13_should_release_actor(actor, action) != 0) {
            EgWorld_ReleaseEntitySound(actor);
            EgEquip_ResetActorEquipState(actor, action, 1);
            continue;
        }

        if (actor->culled_142 != 0U || actor->hidden_143 != 0U) {
            f32 scale = action->scale_7c;

            actor->color_rgba[3] = reset_color;
            actor->visual_flag_13f = actor->slot_link->descriptor->visual_flag_13d;
            actor->color_rgba[2] = reset_color;
            actor->color_rgba[1] = reset_color;
            actor->color_rgba[0] = reset_color;
            actor->scale.x = scale;
            actor->scale.z = scale;
            actor->scale.w = scale;
            actor->scale.y = scale;
            continue;
        }

        actor->prev_pos = actor->pos;
        if (actor->lock_motion_211 == 0U) {
            EgEquip_ApplyActionRootMotionAndAdvance(actor, action, 0);
            EgField_UpdateAndResolveCollisions(actor, &actor->push_work_1a0, actor->target_angle_208, actor->turn_speed_204);
            EgEquip_UpdateActorVerticalAndCollision(actor);
            if (actor->slot_link->script_data_28 != NULL) {
                EgCombat_DispatchUnitEvent(
                    actor,
                    (s32)actor->anim_state->anim_id,
                    (s32)actor->anim_state->frame,
                    &actor->script_stream_1e0);
            }
            actor->hit_state_150 = 0;
            actor->damage_154 = 0;
        } else if (actor->slot_link->descriptor->persist_mode_a_134 != 0U) {
            action->status_09 = 0U;
            EgEquip_ApplyActionRootMotionAndAdvance(actor, action, 1);
            EgField_UpdateAndResolveCollisions(actor, &actor->push_work_1a0, actor->target_angle_208, actor->turn_speed_204);
            if (actor->slot_link->script_data_28 != NULL) {
                EgCombat_DispatchUnitEvent(
                    actor,
                    (s32)actor->anim_state->anim_id,
                    (s32)actor->anim_state->frame,
                    &actor->script_stream_1e0);
            }
        } else if (g_egequip_w13_pattern_table[actor->slot_link->kind_id_02].step_fn(actor, action) != 0) {
            if (actor->slot_link->script_data_28 != NULL) {
                EgCombat_DispatchUnitEvent(
                    actor,
                    (s32)actor->anim_state->anim_id,
                    (s32)actor->anim_state->frame,
                    &actor->script_stream_1e0);
            }
        }
    }

    EgWorld_ClearEquipAlertCount();
}
