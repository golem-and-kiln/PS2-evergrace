#include "common.h"
#include "equip/actors_target_attack.h"

s32 EgEquip_StepAttackChargeAction(void *actor_ptr, void *action_ptr) {
    EgEquipWave5Actor *actor = actor_ptr;
    EgEquipWave5ActionState *action = action_ptr;
    EgEquipWave5ActionSub *sub = &action->sub_b4;
    EgEquipAnimState *anim;
    s32 step_result = 0;

    actor->visual_flag = 0;
    actor->color_rgba[3] = 127.0f;

    if (sub->state_00 == 4) {
        return 1;
    }

    if (sub->state_00 == 2) {
        EgField_UpdateEntityAnimAlt((EgEquipActor *)actor, action->status, 1);
        EgWorld_StepFloatTowards(&actor->position.y, actor->target_y, 256.0f);
        anim = actor->anim_state;
        if (anim->anim_id != action->status) {
            return 0;
        }
        return (s32)anim->frame_count < (s32)anim->frame + 2;
    }

    EgField_UpdateEntityAnimAlt((EgEquipActor *)actor, action->status, 1);
    anim = actor->anim_state;
    {
        s16 trigger_frame = sub->trigger_frame_10;
        s32 abs_trigger = (trigger_frame < 0) ? -trigger_frame : trigger_frame;
        if ((s32)anim->frame < (s32)anim->frame_count - abs_trigger) {
            EgEquipWave5Vec3 probe_pos;
            EgEquipWave5Vec3 probe_vel;
            EgEquipWave5Particle *particle;
            f32 sin_angle = sinf(sub->move_angle_0c);
            f32 cos_angle;

            probe_pos.x = actor->position.x - (actor->target_angle_208 * sin_angle * 0.5f);
            probe_pos.y = actor->position.y - (actor->turn_speed_204 * 0.5f);
            cos_angle = CRT__cosf(sub->move_angle_0c);
            probe_pos.z = actor->position.z - (actor->target_angle_208 * cos_angle * 0.5f);

            probe_vel.x = 0.0f;
            probe_vel.y = action->step_amount;
            probe_vel.z = 0.0f;

            particle = EgActor_AllocDrawPacket(actor, 7, 0xA000, 0x32, &probe_pos, &probe_vel, 0);
            if (particle != NULL) {
                particle->kind_03 = 4;
                particle->spawn_active_36 = 1;
            }
            anim = actor->anim_state;
        }
    }

    if (anim->anim_id != action->status ||
        sub->trigger_frame_10 == -1 ||
        (s32)anim->frame < (s32)sub->trigger_frame_10) {
        if (actor->slot_link->descriptor->move_enabled_138 != 0) {
            actor->position.x -= sub->move_speed_04 * sinf(sub->move_angle_0c);
            actor->position.z -= sub->move_speed_04 * CRT__cosf(sub->move_angle_0c);
            sub->move_speed_04 -= sub->move_decel_08;
            if (sub->move_speed_04 < sub->move_decel_08) {
                sub->move_speed_04 = sub->move_decel_08;
            }
            step_result = 0;
        }
    }

    if (action->step_state_64 <= 0 &&
        sub->trigger_frame_10 != -1 &&
        actor->anim_state->anim_id == action->status &&
        (s32)actor->anim_state->frame == (s32)sub->trigger_frame_10) {
        actor->color_rgba[0] = 128.0f;
        actor->color_rgba[2] = 128.0f;
        actor->color_rgba[1] = 128.0f;
        action->status = 9;
        action->mode = 0x0D;
        return 1;
    }

    if (actor->contact_flag_1b0 != 0 || (actor->position.y - action->accum_y) > g_egequip_fall_height_thresh) {
        action->status = 9;
        action->mode = 0x0D;
        return 0;
    }

    if (sub->state_00 == 0 && actor->ready_counter_21b < g_egequip_ready_state_limit) {
        sub->state_00 = 2;
    }

    anim = actor->anim_state;
    if (anim->anim_id == action->status) {
        step_result = ((s32)anim->frame_count < (s32)anim->frame + 2);
    }

    if (actor->slot_link->descriptor->skip_height_snap_130 != 1) {
        EgWorld_StepFloatTowards(&actor->position.y, actor->target_y, 256.0f);
    }
    return step_result;
}

void EgEquip_InitTargetActorsFrameState(void) {
    u8 next_reward_idx = 0xFF;
    s32 i;

    for (i = 0; i < g_egboot_entity_b_count; i++) {
        EgEquipWave5Actor *actor = (EgEquipWave5Actor *)&g_egboot_entity_b_list[i];
        EgEquipWave5SlotLink *slot_link;
        EgEquipWave5ActorDescriptor *desc;
        s16 trail_rate;

        actor->prev_position = actor->position;
        slot_link = actor->slot_link;
        desc = slot_link->descriptor;
        trail_rate = desc->trail_rate_24;

        if (trail_rate != 0 && slot_link->attach_points_2c != NULL) {
            f32 rate_f = (f32)trail_rate;
            u8 trail_param = desc->trail_param_26;
            EgEquipWave5Vec3 color_vec;
            s32 probe_idx = 0;
            u8 point_count;
            s32 j;

            color_vec.x = (f32)desc->trail_r_27;
            color_vec.y = (f32)desc->trail_g_28;
            color_vec.z = (f32)desc->trail_b_29;

            while (slot_link->attach_points_2c[probe_idx] == NULL) {
                probe_idx++;
            }
            point_count = slot_link->attach_points_2c[probe_idx]->point_count_01;

            for (j = 0; j < (s32)point_count; j++) {
                if (slot_link->attach_points_2c[j] != NULL) {
                    EgEquipVec4 out_pos;
                    EgCore_EvalEntityPartTransformA((EgEquipWave4Actor *)actor, (EgEquipWave4SlotLink *)slot_link, j, &out_pos, 0);
                    EgCore_AllocTaskSlot64(actor, &out_pos, 0, &color_vec, rate_f, trail_param, 1);
                    slot_link = actor->slot_link;
                }
            }
        }

        if ((slot_link->active_flags_01 & 0x01) != 0) {
            if (slot_link->descriptor->skip_init_flag_03 == 0) {
                actor->flags_1f4 = (u8)((actor->flags_1f4 & ~0x0CU) | 0x04U);
            }
            if (ActorModel_HasPartTag((EgEquipActor *)actor, 0x0A) != -1) {
                actor->flags_1f5 = (u8)((actor->flags_1f5 & ~0x0FU) | 0x01U);
            }
            slot_link = actor->slot_link;
            if (slot_link->descriptor->kind_00 == 2) {
                EgEquipAnimState *anim = actor->anim_state;
                s32 steps = (s32)(((u32)(rand() & 0xFFFF) * (u32)(anim->frame_count - 1)) >> 16);
                s32 step_idx;

                for (step_idx = 0; step_idx < steps; step_idx++) {
                    EgField_CancelActiveEntityAction((EgEquipWave3Actor *)actor, 1);
                }
                anim = actor->anim_state;
                EgCombat_AdvanceUnitScript(actor, anim->anim_id, anim->frame, actor->anim_fx_buf_1d0);
                slot_link = actor->slot_link;
            }
        }

        if ((slot_link->descriptor->behavior_flags_12 & 0x01) != 0) {
            if (actor->reward_index == 0) {
                actor->reward_index = next_reward_idx;
                next_reward_idx--;
            }
            if (FlagTable_GetBit(g_egequip_reward_table, actor->reward_index) != 0) {
                EgField_StepEntityAnimRepeat(actor, actor->anim_state->frame_count, 0);
            }
            slot_link = actor->slot_link;
        }

        if ((slot_link->descriptor->behavior_flags_12 & 0x02) != 0) {
            EgWorld_PlaySoundEffectAtPos(actor, g_egscript_gs_packet_table.sfx_bank_handle_08, 0x0D, -1, 0, 0x3F, -1, -1, 0);
        }
    }
}

void EgEquip_UpdateTargetActors(void) {
    s32 i;

    for (i = 0; i < g_egboot_entity_b_count; i++) {
        EgEquipWave5Actor *actor = (EgEquipWave5Actor *)&g_egboot_entity_b_list[i];
        EgEquipWave5SlotLink *slot_link;
        s32 updated = 0;
        u8 state_nibble;

        if (actor->culled_142 != 0 || actor->dead_flag_143 != 0) {
            continue;
        }

        if (actor->hit_info.hit_state_150 != 0) {
            if (actor->hp_1f0 != 0 || actor->slot_link->descriptor->hit_fx_id_1d != 0) {
                EgEquip_ApplyDamageAndEffects(
                    (EgEquipWave4Actor *)actor,
                    actor->hit_info.damage_154,
                    &actor->hit_pos_160);
            }
        }

        slot_link = actor->slot_link;
        if (actor->interact_enabled_145 != 0 && slot_link->descriptor->interact_range != 0.0f) {
            EgEquip_CheckActorInteraction((EgEquipWave4Actor *)actor);
            slot_link = actor->slot_link;
        }

        if ((slot_link->active_flags_01 & 0x01) == 0) {
            continue;
        }

        if (slot_link->descriptor->skip_pos_sync_02 == 0) {
            if (EgField_IsEntityAnimSynced((EgEquipActor *)actor) != 0) {
                actor->position = actor->prev_position;
            }
        }

        if ((actor->flags_1f5 & 0x40) != 0) {
            continue;
        }

        {
            EgEquipAnimState *anim = actor->anim_state;
            EgCombat_DispatchUnitEvent(actor, anim->anim_id, anim->frame, actor->anim_fx_buf_1d0);
        }

        state_nibble = (u8)(actor->flags_1f5 & 0x0F);
        if (state_nibble == 0) {
            if (actor->death_state_1f2 == 1) {
                EgEquip_ProcessDropAndDeathState((EgEquipWave3Actor *)actor);
            }
            if ((actor->flags_1f4 & 0xE0) != 0) {
                if (EgField_CancelActiveEntityAction((EgEquipWave3Actor *)actor, 0) != 0 &&
                    actor->slot_link->descriptor->skip_pos_sync_02 == 0) {
                    actor->flags_1f4 &= (u8)~0xE0U;
                }
                updated = 1;
                EgEquip_ApplyAnimRootMotion((EgEquipActor *)actor);
            } else if (EgEquip_IsPlayerInCylinderRange((const EgEquipWave3Actor *)actor) != 0) {
                EgCore_UpdateModelMatrixAndQuad(actor, 1);
                updated = 1;
                EgEquip_ApplyAnimRootMotion((EgEquipActor *)actor);
                actor->flags_1f4 = (u8)((actor->flags_1f4 & ~0xE0U) | 0x20U);
            } else if (actor->slot_link->descriptor->kind_00 != 0) {
                EgField_UpdateEntityAnimAlt((EgEquipActor *)actor, 0, 1);
                updated = 1;
                EgEquip_ApplyAnimRootMotion((EgEquipActor *)actor);
            }
        } else if (state_nibble == 1) {
            if (actor->slot_link->descriptor->kind_00 != 0) {
                EgField_CancelActiveEntityAction((EgEquipWave3Actor *)actor, 1);
                updated = 1;
                EgEquip_ApplyAnimRootMotion((EgEquipActor *)actor);
            }
        } else if (state_nibble == 2) {
            s32 anim_done;
            if (actor->anim_state->anim_id != 0x0A) {
                do {
                    anim_done = EgField_CancelActiveEntityAction((EgEquipWave3Actor *)actor, 0);
                    EgEquip_ApplyAnimRootMotion((EgEquipActor *)actor);
                } while (anim_done == 0);
            }
            updated = 1;
            anim_done = ((EgEquipAnimSwitchFn)(void *)EgField_UpdateEntityAnimAlt)((EgEquipActor *)actor, 0x0A, 0);
            EgEquip_ApplyAnimRootMotion((EgEquipActor *)actor);
            if (anim_done != 0) {
                if (actor->slot_link->descriptor->skip_pos_sync_02 == 0) {
                    actor->pose_timer_1f8 = 0;
                }
                if (ActorModel_HasPartTag((EgEquipActor *)actor, 0) != -1) {
                    EgCore_UpdateModelMatrixAndQuad(actor, 0);
                } else {
                    EgCore_UpdateModelMatrixAndQuad(actor, 0x0A);
                }
                actor->flags_1f5 = (u8)((actor->flags_1f5 & ~0x0FU) | 0x01U);
                updated = 1;
                EgEquip_ApplyAnimRootMotion((EgEquipActor *)actor);
            }
        }

        if (updated == 0 && (actor->slot_link->active_flags_01 & 0x01) != 0) {
            EgEquip_ApplyAnimRootMotion((EgEquipActor *)actor);
        }
    }
}

void EgEquip_ResolveGroundAndCeilingHits(
    const EgEquipActor *actor,
    EgEquipWave5GroundHit *out_hit,
    f32 max_step_down) {
    s32 best_ceil_idx = -1;
    f32 best_ceil_y = g_egequip_ceil_init_y;
    s32 best_above_idx = -1;
    s32 best_below_idx = -1;
    f32 best_below_y = g_egequip_floor_below_init_y;
    f32 best_above_y = g_egequip_floor_above_init_y;
    u8 surface_attr = 0;
    s32 chosen_idx;
    f32 chosen_y;
    s32 i;

    for (i = 0; i < (s32)g_egfield_push_impulses.hit_count; i++) {
        if (g_egfield_push_impulses.slope_y[i] >= 0.0f) {
            f32 surf_y = g_egfield_push_impulses.surface_y[i];
            if (surf_y >= actor->position.y - 250.0f && surf_y > best_ceil_y) {
                best_ceil_y = surf_y;
                best_ceil_idx = i;
            }
        }
    }

    out_hit->attr_flag_1e = 0;
    out_hit->wall_flag_1f = 0;
    out_hit->out_of_bounds_13 = 0;

    for (i = 0; i < (s32)g_egfield_push_impulses.hit_count; i++) {
        u8 skip_floor = 0;
        f32 surf_y;
        EgEquipWave5Actor *hit_actor;
        u8 kind;

        if (g_egfield_push_impulses.slope_y[i] > 0.0f) {
            continue;
        }

        if (g_egfield_push_impulses.surface_flags[i] == 0x80) {
            hit_actor = g_egfield_push_impulses.hit_actors[i];
            if (hit_actor->faction_kind_141 != 1 && hit_actor->faction_kind_141 == 2) {
                skip_floor = hit_actor->slot_link->descriptor->floor_skip_flags_2b;
                if ((skip_floor & 0x01) != 0) {
                    out_hit->wall_flag_1f = 1;
                    out_hit->step_y_34 = g_egfield_push_impulses.surface_y[i];
                    if (g_egfield_push_impulses.surface_y[i] < actor->position.y - max_step_down) {
                        out_hit->wall_flag_1f = 2;
                    }
                }
            }
        }

        if (g_egfield_push_impulses.surface_y[i] < best_ceil_y) {
            continue;
        }

        hit_actor = g_egfield_push_impulses.hit_actors[i];
        kind = hit_actor->faction_kind_141;
        if (kind == 1) {
            surface_attr = g_egequip_env_surface_attr;
        } else if (kind == 2) {
            surface_attr = hit_actor->slot_link->descriptor->surface_attr_94;
        }

        if ((surface_attr & 0x04) != 0) {
            out_hit->attr_flag_1e = (u8)EgField_CheckGaugeThreshold(actor, g_egfield_push_impulses.surface_y[i], max_step_down);
        }

        if ((skip_floor & 0x01) != 0) {
            continue;
        }

        surf_y = g_egfield_push_impulses.surface_y[i];
        if (surf_y < actor->position.y) {
            if (best_below_y < surf_y) {
                best_below_idx = i;
                best_below_y = surf_y;
            }
        } else {
            if (surf_y < best_above_y) {
                best_above_y = surf_y;
                best_above_idx = i;
            }
        }
    }

    if (best_above_y == g_egequip_floor_sentinel_y) {
        best_above_idx = -1;
        best_above_y = actor->position.y + 16000.0f;
    }

    out_hit->hit_state_10 = 0;
    if (actor->prev_position.y < best_below_y || (actor->position.y - best_below_y) <= max_step_down) {
        chosen_y = best_below_y;
        chosen_idx = best_below_idx;
    } else {
        chosen_idx = best_above_idx;
        chosen_y = best_above_y;
        if (chosen_idx == -1) {
            out_hit->hit_state_10 = 1;
        }
    }

    out_hit->ground_y_04 = chosen_y;
    if (chosen_idx != -1) {
        EgEquipWave5Actor *chosen_actor = g_egfield_push_impulses.hit_actors[chosen_idx];
        out_hit->prev_actor_38 = out_hit->actor_00;
        out_hit->actor_00 = chosen_actor;
        out_hit->hit_pos_x_20 = chosen_actor->position.x;
        out_hit->hit_pos_y_24 = chosen_actor->position.y;
        out_hit->hit_pos_z_28 = chosen_actor->position.z;
        out_hit->hit_rot_y_30 = chosen_actor->transform.angle;
        out_hit->slope_or_dot_14 = g_egfield_push_impulses.slope_y[chosen_idx];
        out_hit->out_of_bounds_13 = 0;
    } else {
        out_hit->out_of_bounds_13 = 1;
        out_hit->slope_or_dot_14 = 1.0f;
        out_hit->actor_00 = NULL;
    }

    if (g_egfield_grid_max_y <= actor->position.y) {
        out_hit->out_of_bounds_13 = 1;
    }

    if (best_ceil_idx != -1) {
        out_hit->ceil_actor_08 = g_egfield_push_impulses.hit_actors[best_ceil_idx];
        out_hit->ceil_y_0c = g_egfield_push_impulses.surface_y[best_ceil_idx];
    } else {
        out_hit->ceil_actor_08 = NULL;
        out_hit->ceil_y_0c = g_egequip_ceil_default_y;
    }
}

s32 EgEquip_SweepSphereAgainstActors(
    const EgEquipVec4 *ray_start,
    const EgEquipVec4 *ray_end,
    EgEquipVec4 *out_hit_pos,
    f32 radius) {
    s32 i;

    for (i = 0; i < g_egboot_entity_b_count; i++) {
        EgEquipWave5Actor *actor = (EgEquipWave5Actor *)&g_egboot_entity_b_list[i];
        EgEquipWave5ModelMetrics *bounds;
        EgEquipVec4 rel_end;
        EgEquipVec4 rel_start;
        EgEquipVec4 hit_pos;
        f32 extent_xz;
        f32 abs_dx;
        f32 abs_dz;
        f32 top_thresh;
        f32 bot_thresh;

        if (actor->culled_142 != 0 || actor->interact_enabled_145 == 0 || actor->dead_flag_143 != 0) {
            continue;
        }
        if ((actor->flags_1f4 & 0x02) != 0) {
            continue;
        }

        bounds = actor->slot_link->model_metrics_1c;
        extent_xz = radius + (bounds->radius_00 * actor->transform.scale_x);
        abs_dx = actor->position.x - ray_end->x;
        if (abs_dx < 0.0f) {
            abs_dx = -abs_dx;
        }
        if (extent_xz < abs_dx) {
            continue;
        }

        abs_dz = actor->position.z - ray_end->z;
        if (abs_dz < 0.0f) {
            abs_dz = -abs_dz;
        }
        if (extent_xz < abs_dz) {
            continue;
        }

        top_thresh = (ray_end->y + radius) - (bounds->max_y_10 * actor->transform.scale_y);
        if (actor->position.y < top_thresh) {
            continue;
        }

        bot_thresh = (ray_end->y - radius) - (bounds->min_y_0c * actor->transform.scale_y);
        if (bot_thresh < actor->position.y) {
            continue;
        }

        rel_end.x = ray_end->x - actor->position.x;
        rel_end.y = ray_end->y - actor->position.y;
        rel_end.z = ray_end->z - actor->position.z;
        rel_start.x = ray_start->x - actor->position.x;
        rel_start.y = rel_end.y;
        rel_start.z = ray_start->z - actor->position.z;

        if (EgEquip_TestSphereSegmentMeshA(actor, &rel_end, &rel_start, &hit_pos, radius) != 0) {
            if (out_hit_pos != NULL) {
                *out_hit_pos = hit_pos;
            }
            return 1;
        }
    }

    for (i = 0; i < g_egboot_entity_a_count; i++) {
        EgEquipWave5Actor *eff_actor = (EgEquipWave5Actor *)&g_egboot_entity_a_list[i];
        EgEquipWave5ModelMetrics *bounds;
        EgEquipVec4 rel_end;
        EgEquipVec4 rel_start;
        EgEquipVec4 hit_pos;
        f32 extent_xz;
        f32 abs_dx;
        f32 abs_dz;
        f32 top_thresh;
        f32 bot_thresh;

        if (eff_actor->culled_142 != 0 || eff_actor->interact_enabled_145 == 0 || eff_actor->dead_flag_143 != 0) {
            continue;
        }

        bounds = eff_actor->slot_link->model_metrics_1c;
        extent_xz = radius + bounds->radius_00;
        abs_dx = eff_actor->position.x - ray_end->x;
        if (abs_dx < 0.0f) {
            abs_dx = -abs_dx;
        }
        if (extent_xz < abs_dx) {
            continue;
        }

        abs_dz = eff_actor->position.z - ray_end->z;
        if (abs_dz < 0.0f) {
            abs_dz = -abs_dz;
        }
        if (extent_xz < abs_dz) {
            continue;
        }

        top_thresh = (ray_end->y + radius) - bounds->max_y_10;
        if (eff_actor->position.y < top_thresh) {
            continue;
        }

        bot_thresh = (ray_end->y - radius) - bounds->min_y_0c;
        if (bot_thresh < eff_actor->position.y) {
            continue;
        }

        rel_end.x = ray_end->x - eff_actor->position.x;
        rel_end.y = ray_end->y - eff_actor->position.y;
        rel_end.z = ray_end->z - eff_actor->position.z;
        rel_start.x = ray_start->x - eff_actor->position.x;
        rel_start.y = rel_end.y;
        rel_start.z = ray_start->z - eff_actor->position.z;

        if (EgEquip_TestSphereSegmentMeshA(eff_actor, &rel_end, &rel_start, &hit_pos, radius) != 0) {
            if (out_hit_pos != NULL) {
                *out_hit_pos = hit_pos;
            }
            return 1;
        }
    }

    return 0;
}
