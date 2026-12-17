#include "common.h"
#include "equip/action_decision.h"

s32 EgEquip_UpdateActionDecision(EgEquipW10Actor *actor, EgEquipW10ActionState *action) {
    EgEquipW10Actor *local_actor;
    EgEquipW10TargetGeometry *target_geom;
    EgEquipW10ActorDescriptor *desc;
    u8 initial_mode;
    u8 ally_slot;
    u8 ally_kind;
    s32 evade_result;

    local_actor = actor;
    target_geom = &action->target_geom_0c;
    initial_mode = action->mode_08;
    EgEquip_ComputeTargetGeometry(actor, &g_egfield_spawn_pos, target_geom);

    ally_slot = action->ally_geom_28.slot_00;
    if (ally_slot != 0) {
        ally_kind = action->ally_geom_28.kind_01;
        if (ally_kind == 2) {
            EgEquip_ComputeTargetGeometry(
                local_actor,
                &g_egboot_entity_b_list[(s32)ally_slot - 1],
                &action->ally_geom_28);
        } else if (ally_kind == 3) {
            EgEquip_ComputeTargetGeometry(
                local_actor,
                &g_egboot_static_nodes_220[(s32)ally_slot - 1],
                &action->ally_geom_28);
        }
    }

    if (action->sub_flag_66 != 0 && action->mode_08 == 0) {
        local_actor->damage_154 = 0;
        local_actor->hit_state_150 = 0;
        return 3;
    }

    if (action->mode_08 == 0x0B) {
        local_actor->damage_154 = 0;
        local_actor->hit_state_150 = 0;
        return 0;
    }

    if (action->override_mode_b5 != 0) {
        action->mode_08 = 0x0E;
        return 0;
    }

    if (EgEquip_ProcessActorDamageReaction(local_actor, action, local_actor->rig->descriptor->aggro_flag_108) != 0) {
        action->sub_flag_66 = 1;
        return 0;
    }

    if (action->mode_08 == 0x0A || action->mode_08 == 0x0D) {
        return 0;
    }

    evade_result = EgEquip_ComputeEvadePoint(local_actor, &g_egfield_spawn_pos, action, target_geom);

    if (action->sub_flag_66 != 0) {
        u8 cur_mode = action->mode_08;
        if (cur_mode == 9) {
            local_actor->damage_154 = 0;
            local_actor->hit_state_150 = 0;
            return 3;
        }
        if ((u8)(cur_mode - 6) < 2 && action->submode_67 == 4) {
            return evade_result;
        }
        if (cur_mode == 8 || cur_mode == 9 || cur_mode == 0x0F) {
            return evade_result;
        }
    }

    if (action->timer_6a != 0) {
        u8 next_timer = (u8)(action->timer_6a - 1);
        action->timer_6a = next_timer;
        if (action->mode_08 == 6) {
            u8 slot = action->attach_slot_b6;
            f32 dist_3d = action->target_geom_0c.dist_3d_10;
            if (dist_3d < action->windows_80[slot].min_time) {
                action->mode_08 = 3;
                action->status_09 = (u8)Equip_GetSlotAttribute(local_actor, action, 2);
            } else if (action->windows_80[slot].max_time < dist_3d) {
                action->mode_08 = 4;
                action->status_09 = (u8)Equip_GetSlotAttribute(local_actor, action, 1);
            } else {
                action->mode_08 = 2;
                action->status_09 = (u8)Equip_GetSlotAttribute(local_actor, action, 0);
            }
            EgEquip_SetupActionMoveProbe(local_actor, action, 0);
            return evade_result;
        }
    }

    if (action->ally_geom_28.slot_00 != 0 && action->timer_6a == 0) {
        s32 ally_evade = 0;
        u8 cur_mode;

        ally_kind = action->ally_geom_28.kind_01;
        if (ally_kind == 2) {
            ally_evade = EgEquip_ComputeEvadePoint(
                local_actor,
                &g_egboot_entity_b_list[(s32)action->ally_geom_28.slot_00 - 1],
                action,
                &action->ally_geom_28);
        } else if (ally_kind == 3) {
            ally_evade = EgEquip_ComputeEvadePoint(
                local_actor,
                &g_egboot_static_nodes_220[(s32)action->ally_geom_28.slot_00 - 1],
                action,
                &action->ally_geom_28);
        }

        cur_mode = action->mode_08;
        if (cur_mode == 7) {
            return ally_evade;
        }

        if (evade_result != 3) {
            if (ally_evade != 0) {
                action->mode_08 = 7;
                if (EgEquip_SetupActionMoveProbe(local_actor, action, 1) == 0) {
                    action->mode_08 = initial_mode;
                } else {
                    action->sub_flag_66 = 0;
                    return evade_result;
                }
            }
        } else if (action->ally_geom_28.dist_3d_10 < action->target_geom_0c.dist_3d_10) {
            action->mode_08 = 7;
            if (EgEquip_SetupActionMoveProbe(local_actor, action, 1) == 0) {
                action->mode_08 = initial_mode;
            } else {
                action->sub_flag_66 = 0;
                return 3;
            }
        }
    }

    desc = local_actor->rig->descriptor;
    if (desc->force_alert_135 != 0) {
        action->alert_state_68 = 2;
    } else if (action->alert_state_68 != 2 && evade_result != 0) {
        if (evade_result == 3) {
            action->alert_state_68 = 2;
            action->sub_flag_66 = 0;
            action->alert_flag_0a = 1;
            EgCore_TriggerEntityAttachment(local_actor, 3);
        } else {
            f32 max_alert = EgEquip_ComputeMaxAlertScore(local_actor);
            s32 rand_val = rand();
            s32 alert_scale = (s32)((2U - (u32)action->alert_flag_0a) << 6);
            f32 roll = (f32)rand_val * (f32)alert_scale * eg_equip_w10_f32_from_bits(0x30000000U);
            if (!(max_alert < roll)) {
                action->alert_state_68 = 2;
                action->sub_flag_66 = 0;
                action->alert_flag_0a = 1;
                EgCore_TriggerEntityAttachment(local_actor, 3);
            }
        }
    }

    EgEquip_UpdateEntityVisualScale(local_actor, action);

    if (evade_result == 0 && action->alert_state_68 == 2) {
        if (action->alert_flag_0a != 0) {
            action->alert_state_68 = 1;
            EgCore_TriggerEntityAttachment(local_actor, 5);
        } else {
            action->alert_state_68 = 0;
            EgCore_TriggerEntityAttachment(local_actor, 4);
        }
        action->mode_08 = 1;
        action->status_09 = (u8)Equip_GetSlotAttribute(local_actor, action, 1);
        action->submode_67 = 0;
        return evade_result;
    }

    {
        u32 phase_mask = action->phase_mask_00;
        s32 checked_counter = 0;

        if (g_egfield_player_status.mode_40 == 7 &&
            action->target_geom_0c.dist_xz_0c < g_egequip_w10_engage_dist_limit &&
            g_egfield_player_status.target_actor_f8 == local_actor &&
            (phase_mask & 0x400U) != 0) {
            f32 yaw_diff = EgUtil_AngleAbsDiff(
                action->target_geom_0c.yaw_08,
                g_egfield_player_status.target_actor_f8->angle);
            u8 counter_zone = local_actor->rig->descriptor->counter_zone_f7;
            s32 do_roll = 0;

            checked_counter = 1;
            if (counter_zone == 0) {
                do_roll = 1;
            } else if (counter_zone == 1) {
                if (yaw_diff < g_egequip_w10_ally_near_angle_limit) {
                    do_roll = 1;
                }
            } else if (counter_zone == 2) {
                if (g_egequip_w10_ally_far_angle_limit < yaw_diff) {
                    do_roll = 1;
                }
            }

            if (do_roll != 0) {
                u32 roll_pct = ((u32)(rand() & 0xFFFF) * 100U) >> 16;
                if (roll_pct < (u32)local_actor->rig->descriptor->counter_chance_67) {
                    u8 next_timer = (local_actor->rig->descriptor->evade_cooldown_flag_f6 != 0) ? 120U : 60U;
                    action->status_09 = 10;
                    action->mode_08 = 9;
                    action->timer_6a = next_timer;
                    action->sub_flag_66 = 1;
                }
            }
        }

        if (checked_counter == 0 && (phase_mask & 0x800U) != 0) {
            EgEquipW10RenderActor *nearest = EgRender_FindNthNearestActor(&local_actor, 0);
            if (nearest != NULL) {
                f32 dx = nearest->x - local_actor->pos.x;
                f32 dz = nearest->z - local_actor->pos.z;
                f32 dist_sq = (dx * dx) + (dz * dz);
                if (dist_sq < g_egequip_w10_partner_range_sq) {
                    u32 roll_pct = ((u32)(rand() & 0xFFFF) * 100U) >> 16;
                    if (roll_pct < (u32)local_actor->rig->descriptor->counter_chance_67) {
                        u8 next_timer = (local_actor->rig->descriptor->counter_zone_f7 != 0) ? 120U : 60U;
                        action->status_09 = 11;
                        action->mode_08 = 9;
                        action->timer_6a = next_timer;
                        action->sub_flag_66 = 1;
                    }
                }
            }
        }
    }

    if (action->sub_flag_66 == 0 || action->mode_08 == 0xFE) {
        action->sub_flag_66 = 0;
        action->submode_67 = 0;
        action->mode_08 = 0xFE;
        EgEquip_SelectNextActionPhase(local_actor, action);
    }

    return evade_result;
}
