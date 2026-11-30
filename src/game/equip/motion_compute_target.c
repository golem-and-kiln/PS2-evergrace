#include "common.h"
#include "equip/motion_compute_target.h"

s32 EgEquip_CheckActionRangeAndAnim(const EgEquipActor *actor, EgEquipActionState *action) {
    u8 mode = action->mode;
    EgEquipAnimState *anim_state;
    f32 delta_x;
    f32 delta_y;
    f32 delta_z;
    f32 dist_sq;

    if (mode == 1 || mode == 3) {
        if (action->submode == 0) {
            return 0;
        }
    } else if (mode == 6 || mode == 7) {
        if (action->submode >= 3) {
            return 0;
        }
    } else if (mode != 2) {
        return 0;
    }

    anim_state = actor->anim_state;
    if (anim_state->frame == 1) {
        action->anchor_pos = actor->position;
        return 0;
    }
    if (anim_state->anim_id != action->status) {
        return 0;
    }
    if (anim_state->frame < anim_state->frame_count) {
        return 0;
    }

    delta_x = action->anchor_pos.x - actor->position.x;
    delta_y = action->anchor_pos.y - actor->position.y;
    delta_z = action->anchor_pos.z - actor->position.z;
    dist_sq = (delta_x * delta_x) + (delta_y * delta_y) + (delta_z * delta_z);
    if (dist_sq < 1048576.0f) {
        return 1;
    }
    return 0;
}

void EgEquip_UpdateLockedTarget(void) {
    s32 i;
    f32 best_dist_sq = 0.0f;

    for (i = 0; i < g_egequip_target_actor_count; i += 1) {
        EgEquipTargetActor *candidate = &g_egequip_target_actors[i];

        if (candidate->slot_link->descriptor->kind == 2 &&
            g_egequip_locked_target_id == candidate->record_index) {
            return;
        }
    }

    g_egequip_locked_target_id = -1;
    for (i = 0; i < g_egequip_target_actor_count; i += 1) {
        EgEquipTargetActor *candidate = &g_egequip_target_actors[i];

        if (candidate->slot_link->descriptor->kind == 2) {
            f32 delta_x = g_egequip_player_actor.position.x - candidate->position.x;
            f32 delta_y = g_egequip_player_actor.position.y - candidate->position.y;
            f32 delta_z = g_egequip_player_actor.position.z - candidate->position.z;
            f32 dist_sq = (delta_x * delta_x) + (delta_y * delta_y) + (delta_z * delta_z);

            if (g_egequip_locked_target_id == -1 || dist_sq < best_dist_sq) {
                g_egequip_locked_target_id = candidate->record_index;
                best_dist_sq = dist_sq;
            }
        }
    }
}

s32 EgEquip_ComputeEvadePoint(
    const EgEquipActor *actor,
    const EgEquipVec4 *target_pos,
    const EgEquipTargetParam *param,
    EgEquipTargetGeometry *geom
) {
    f32 threshold;
    s32 evade_mode;

    geom->active = 1;
    geom->dir_flag = 0;
    if (func_001B03C0(geom->yaw, actor->transform.angle) < g_egequip_wide_angle_threshold) {
        threshold = 32000.0f;
        evade_mode = 1;
    } else if (param->range_flag == 0) {
        threshold = 8000.0f;
        evade_mode = 0;
    } else {
        threshold = 16000.0f;
        evade_mode = 0;
    }

    if (threshold < geom->dist_xyz) {
        return 0;
    }

    geom->active = 0;
    geom->dest_x = target_pos->x + (sinf(actor->transform.angle) * 1000.0f);
    geom->dest_z = target_pos->z + (CRT__cosf(actor->transform.angle) * 1000.0f);
    geom->dir_flag = (evade_mode == 0) ? 1 : 0;
    return evade_mode | 2;
}

void EgEquip_ComputeTargetGeometry(
    const EgEquipActor *src_actor,
    const EgEquipActor *dst_actor,
    EgEquipTargetGeometry *out_geom
) {
    f32 dst_y_offset = 0.0f;
    f32 delta_x;
    f32 delta_y;
    f32 delta_z;

    if (dst_actor->height_mode == 0) {
        dst_y_offset = dst_actor->height_offset_0;
    } else if (dst_actor->height_mode == 2) {
        dst_y_offset = src_actor->eye_height;
    } else if (dst_actor->height_mode == 3) {
        dst_y_offset = dst_actor->eye_height;
    }

    delta_x = dst_actor->position.x - src_actor->position.x;
    delta_z = dst_actor->position.z - src_actor->position.z;
    delta_y = ((dst_actor->position.y - dst_y_offset) - src_actor->position.y) + src_actor->eye_height;

    out_geom->dist_xz = sqrtf((delta_x * delta_x) + (delta_z * delta_z));
    out_geom->dist_xyz = sqrtf((delta_x * delta_x) + (delta_y * delta_y) + (delta_z * delta_z));
    out_geom->pitch = atan2f(delta_y, out_geom->dist_xz);
    out_geom->yaw = atan2f(delta_x, delta_z);
}

void EgEquip_ApplyAnimRootMotion(EgEquipActor *actor) {
    EgEquipAnimDelta *root_motion;
    f32 sin_angle;
    f32 cos_angle;

    if ((actor->slot_link->active_flags & 1U) == 0U) {
        return;
    }
    root_motion = actor->anim_state->root_motion;
    if (root_motion == NULL) {
        return;
    }

    sin_angle = sinf(actor->transform.angle);
    cos_angle = CRT__cosf(actor->transform.angle);
    actor->position.x -= (root_motion->z * sin_angle) - (root_motion->x * cos_angle);
    actor->position.y += root_motion->y;
    actor->position.z -= (root_motion->z * cos_angle) - (root_motion->x * sin_angle);
    root_motion->z = 0.0f;
    root_motion->x = 0.0f;
    root_motion->y = 0.0f;
}

s32 EgEquip_StepDescentMotion(EgEquipActor *actor, EgEquipActionState *action, f32 rate) {
    f32 move_speed = (f32)actor->slot_link->descriptor->move_speed;
    f32 velocity_y;
    EgEquipAnimState *anim_state;

    actor->position.x += move_speed * sinf(action->phase.target_angle);
    actor->position.y -= action->phase.velocity_y;
    actor->position.z += move_speed * CRT__cosf(action->phase.target_angle);

    velocity_y = action->phase.velocity_y - 64.0f;
    if (velocity_y < 64.0f) {
        velocity_y = 64.0f;
    }
    action->phase.velocity_y = velocity_y;

    func_001AF4D0(&actor->transform, action->step_amount, rate);
    func_00120500(actor, 29, 1);

    anim_state = actor->anim_state;
    if (anim_state->anim_id == 28 && anim_state->frame >= anim_state->frame_count) {
        return 1;
    }
    return 0;
}

void EgEquip_TryRecallSavedPose(EgEquipActor *actor, EgEquipActionState *action) {
    u32 roll;
    f32 yaw;

    if (actor->slot_link->descriptor->inactive_flag == 1) {
        return;
    }
    if (actor->flag_1f0 != 0 || actor->flag_143 == 0 || actor->flag_1bd == 0 || actor->ready_state == 0) {
        return;
    }
    if ((actor->status_flags & g_egequip_action_block_mask) != 0U) {
        return;
    }
    if (g_egequip_force_action_flag == 0 && (actor->status_flags & 1U) != 0U) {
        return;
    }

    roll = ((u32)(rand() & 0xFFFF) * 100U) >> 16;
    if (roll >= 76U) {
        return;
    }

    yaw = atan2f(
        g_egequip_camera_state.pos_x - action->saved_pos.x,
        g_egequip_camera_state.pos_z - action->saved_pos.z
    );
    action->step_amount = yaw;
    if (func_001B03C0(yaw, g_egequip_camera_state.yaw) < g_egequip_max_view_angle) {
        return;
    }

    actor->position.x = action->saved_pos.x;
    actor->position.y = action->saved_pos.y;
    actor->position.z = action->saved_pos.z;
    actor->transform.angle = action->saved_pos.w;
    func_001382C8(actor);
    actor->prev_position = actor->position;
    actor->teleported_flag = 1;
    actor->flag_143 = 0;
}

s32 EgEquip_StepLungeMotion(EgEquipActor *actor, EgEquipActionState *action, f32 rate) {
    u8 step_index;
    u8 target_anim;
    EgEquipAnimState *anim_state;
    EgEquipVec4 probe;
    s32 hit;

    func_001AF4D0(&actor->transform, action->step_amount, rate);

    step_index = (u8)(action->phase.phase_counter & 0xFFU);
    target_anim = actor->slot_link->descriptor->steps[step_index].anim_id;
    anim_state = actor->anim_state;
    if (anim_state->anim_id != target_anim || anim_state->frame < anim_state->frame_count) {
        func_00120920(actor, target_anim, 1);
    }

    actor->position.y += 512.0f;
    probe.x = g_egequip_player_actor.position.x +
        (g_egequip_player_actor.radius * sinf(actor->transform.angle) * 0.5f);
    probe.y = actor->position.y;
    probe.z = g_egequip_player_actor.position.z +
        (g_egequip_player_actor.radius * CRT__cosf(actor->transform.angle) * 0.5f);
    probe.w = 0.0f;

    hit = func_001AF740(&probe, actor, 448.0f);
    if (hit != 0 || (actor->target_y - actor->position.y) < 0.0f) {
        actor->position.y = actor->target_y;
        return 1;
    }
    return 0;
}

s32 EgEquip_StepAscentMotion(EgEquipActor *actor, EgEquipActionState *action, f32 rate) {
    f32 move_speed = (f32)actor->slot_link->descriptor->move_speed;
    f32 velocity_y;
    EgEquipAnimState *anim_state;

    actor->position.x += move_speed * sinf(action->phase.target_angle);
    actor->position.y += action->phase.velocity_y;
    actor->position.z += move_speed * CRT__cosf(action->phase.target_angle);

    velocity_y = action->phase.velocity_y + 64.0f;
    if (768.0f < velocity_y) {
        velocity_y = 768.0f;
    }
    action->phase.velocity_y = velocity_y;

    func_001AF4D0(&actor->transform, action->step_amount, rate);

    anim_state = actor->anim_state;
    if (anim_state->anim_id != 29 || anim_state->frame < anim_state->frame_count) {
        func_00120500(actor, 29, 1);
    }

    if ((actor->target_y - actor->position.y) < 10.0f) {
        actor->position.y = actor->target_y;
        return 1;
    }
    return 0;
}

void EgEquip_UpdateWarpScaleMotion(EgEquipActor *actor, EgEquipActionState *action) {
    u16 counter;
    f32 scale;

    func_00120920(actor, 0, 1);
    counter = (u16)(action->phase.phase_counter + 1U);
    action->phase.phase_counter = counter;

    if (counter < 24U) {
        if (counter < 13U) {
            scale = (action->target_scale * (f32)(12U - counter)) / 12.0f;
            actor->transform.scale_x = scale;
            actor->transform.scale_z = scale;
            actor->transform.scale_y = scale;
            if (counter == 12U) {
                actor->position.x = g_egequip_player_actor.position.x -
                    (action->offset_dist * sinf(g_egequip_player_actor.transform.angle));
                actor->position.z = g_egequip_player_actor.position.z -
                    (action->offset_dist * CRT__cosf(g_egequip_player_actor.transform.angle));
                actor->transform.angle = g_egequip_player_actor.transform.angle;
            }
            return;
        }
        scale = (action->target_scale * (f32)(counter - 12U)) / 12.0f;
        actor->transform.scale_x = scale;
        actor->transform.scale_z = scale;
        actor->transform.scale_y = scale;
        return;
    }

    if (counter == 84U) {
        action->phase.phase_counter = 0;
        action->mode = 0xFEU;
        action->sub_flag = 0;
    }
    func_001AF4D0(
        &actor->transform,
        action->step_amount,
        actor->slot_link->descriptor->turn_speed * g_egequip_warp_turn_scale
    );
    scale = action->target_scale;
    actor->transform.scale_x = scale;
    actor->transform.scale_z = scale;
    actor->transform.scale_y = scale;
}

f32 EgEquip_ComputeMaxAlertScore(const EgEquipVec4 *query_pos) {
    s32 i;
    f32 max_ratio;

    if (g_egequip_alert_entry_count == 0) {
        return -1.0f;
    }

    max_ratio = 0.0f;
    for (i = g_egequip_alert_entry_count - 1; i >= 0; i -= 1) {
        s16 weight = g_egequip_alert_entries[i].weight;

        if (weight != 0) {
            f32 delta_x = g_egequip_player_actor.position.x - query_pos->x;
            f32 delta_y = g_egequip_player_actor.position.y - query_pos->y;
            f32 delta_z = g_egequip_player_actor.position.z - query_pos->z;
            f32 dist = sqrtf((delta_x * delta_x) + (delta_y * delta_y) + (delta_z * delta_z));
            f32 ratio = (f32)(weight * weight) / dist;

            if (max_ratio < ratio) {
                max_ratio = ratio;
            }
        }
    }
    return max_ratio;
}

void EgEquip_ResetActorEquipState(EgEquipActor *actor, EgEquipActionState *action, s32 increment_active) {
    s16 saved_record_index = actor->record_index;
    s32 i;

    func_00178740(actor, actor->slot_link);
    if (actor->ready_state < 2) {
        func_001B0418(actor, 0x88);
        for (i = 7; i >= 0; i -= 1) {
            actor->item_slots[i] = -1;
        }
    } else {
        if (actor->ready_state != 100) {
            actor->ready_state -= 1;
        }
        actor->flag_1bd = 1;
        actor->flag_143 = 1;
        action->saved_hp = actor->saved_hp;
        action->mode = 0xFFU;
    }

    actor->record_index = saved_record_index;
    actor->height_mode = 3;
    action->state_id = g_egequip_default_state_id;
    if (increment_active != 0) {
        g_egequip_active_count += 1;
    }
}

void EgEquip_SyncAttachedEffectActors(void) {
    s32 i;

    for (i = 0; i < g_egequip_effect_actor_count; i += 1) {
        EgEquipEffectActor *actor = &g_egequip_effect_actors[i];
        EgEquipActorSlotLink *slot_link = actor->slot_link;

        if ((slot_link->sync_flags & 4U) != 0U) {
            EgEquipActorDescriptor *descriptor = slot_link->descriptor;

            actor->position.x = g_egequip_player_actor.position.x;
            actor->position.y =
                (g_egequip_env_state.base_height * 1000.0f) +
                (descriptor->height_offset * 1000.0f);
            actor->position.z = g_egequip_player_actor.position.z;
            actor->transform.angle = func_001B02F8(actor->transform.angle + descriptor->angle_offset);
        }
    }
}
