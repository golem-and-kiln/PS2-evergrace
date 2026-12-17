#include "actor/effect_projectile_beam.h"

static f32 eg_actor_clamp_axis(f32 value, f32 limit) {
    if (limit < value) {
        return limit;
    }
    if (value < -limit) {
        return -limit;
    }
    return value;
}

static f32 eg_actor_wrap_angle_step(f32 angle) {
    f32 step = g_egactor_w7_angle_wrap_step;

    while ((angle - step) > 0.0f) {
        angle -= step;
    }
    return angle;
}

static f32 eg_actor_rand_in_range(f32 *max_val, f32 *min_val) {
    f32 hi = *max_val;
    f32 lo = *min_val;
    f32 val;

    if (hi < lo) {
        *max_val = lo;
        *min_val = hi;
        hi = lo;
        lo = *min_val;
    }
    do {
        f32 r = (f32)rand();
        val = hi - (r * hi) * EG_ACTOR_W7_RAND_INV_SCALE;
    } while (val < lo || hi < val);
    return val;
}

static f32 eg_actor_rand_signed_offset(f32 pos_offset, f32 range) {
    f32 probe = range - ((f32)rand() * range) * EG_ACTOR_W7_RAND_INV_SCALE;
    f32 mag = range - ((f32)rand() * range) * EG_ACTOR_W7_RAND_INV_SCALE;

    if (0.0f <= pos_offset) {
        return (0.0f <= probe) ? mag : -mag;
    }
    return (0.0f <= probe) ? -mag : mag;
}

static void eg_actor_apply_rot_mode(EgActorEntity *entity, s32 rot_mode) {
    if (rot_mode == 3) {
        entity->rot = g_egmenu_fx_zero_vec;
        entity->rot.x = 0.0f;
        entity->rot.z = 0.0f;
    } else if (rot_mode != 0 && rot_mode != 2) {
        entity->rot = g_egmenu_fx_zero_vec;
        entity->rot.z = 0.0f;
    }
    entity->scale.w = 1.0f;
    entity->pos.w = 1.0f;
    entity->rot.w = 1.0f;
}

static void eg_actor_step_homing_steering(
    EgActorEntity *entity,
    EgActorVec4f *target_pos,
    f32 target_y_off,
    EgActorVec4f *dir,
    f32 turn_limit,
    f32 speed
) {
    EgActorVec4f aim_result;
    f32 dx = target_pos->x - entity->pos.x;
    f32 dy = -((target_pos->y - target_y_off) - entity->pos.y);
    f32 dz = target_pos->z - entity->pos.z;
    f32 dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    f32 nx = dx / dist;
    f32 ny = dy / dist;
    f32 nz = dz / dist;
    f32 sx = dir->x + eg_actor_clamp_axis(nx - dir->x, turn_limit);
    f32 sy = dir->y + eg_actor_clamp_axis(ny - dir->y, turn_limit);
    f32 sz = dir->z + eg_actor_clamp_axis(nz - dir->z, turn_limit);
    f32 norm_len = sqrtf((sx * sx) + (sy * sy) + (sz * sz));

    nx = sx / norm_len;
    ny = sy / norm_len;
    nz = sz / norm_len;

    entity->pos.x += nx * speed;
    entity->pos.y -= ny * speed;
    entity->pos.z += nz * speed;

    aim_result.x = 0.0f;
    aim_result.y = atan2f(nx, nz);
    (void)aim_result;

    dir->x = nx;
    dir->y = ny;
    dir->z = nz;
    dir->w = 1.0f;
}

static void eg_actor_step_beam_anim(
    EgActorEntity *entity,
    EgActorTask *task,
    const EgActorBeamParam *param,
    u32 frame_counter
) {
    u8 step_interval = param->anim_step_byte;
    u8 cur_anim;
    u8 max_anim;

    if (task->action_done != 0 || step_interval == 0u) {
        return;
    }
    cur_anim = entity->anim_frame;
    if ((entity->data_ptr->reserved_01[0] & 1u) != 0u) {
        s32 mode = ((param->action_flags & 0x40u) != 0u) ? 1 : 0;
        s32 res = EgField_CancelActiveEntityAction(entity, mode);
        if (mode == 0 && res == 1) {
            task->action_done = 1;
        }
        return;
    }

    max_anim = entity->data_ptr->header_byte;
    if (max_anim >= 2u) {
        if ((u32)step_interval < frame_counter && cur_anim == max_anim && (param->action_flags & 0x40u) == 0u) {
            task->action_done = 1;
            return;
        }
        if ((frame_counter % (u32)step_interval) == 0u) {
            entity->anim_frame = (u8)EgBoot_SelectNodeMaterialFrame(entity, cur_anim);
        }
    }
}

static EgActorHitEntry *eg_actor_spawn_hit_auto(
    EgActorEntity *entity,
    EgActorTask *task,
    EgActorVec4f *hit_pos,
    f32 radius
) {
    EgActorEntity *owner = task->owner;
    EgActorHitEntry *hit = NULL;

    if (owner->entity_type == 0u) {
        u32 party_idx = g_egcore_party_status.flags & 1u;
        u8 equip_id = g_egcore_party_status.member_equip_ids[party_idx][0];
        EgActorInvItem *inv = g_egscript_inventory_blocks[((u32)equip_id + 0x2BCu) * 2u + party_idx];

        task->hit_flag = 1u;
        hit = EgActor_AllocDrawPacket(
            entity,
            inv->param_41,
            inv->param_44,
            (u16)g_egcore_party_status.owner_slot_id,
            &entity->pos,
            hit_pos,
            EgField_HandleGuardHit,
            radius
        );
        if (hit != NULL) {
            hit->flags_03 |= 1u;
        }
    } else if (owner->entity_type == 3u) {
        EgActorSubParam *sub = task->sub_param;

        task->hit_flag = 1u;
        hit = EgActor_AllocDrawPacket(
            entity,
            sub->hit_param_15,
            sub->hit_param_16,
            sub->hit_param_0e,
            &entity->pos,
            hit_pos,
            EgEquip_HandleAttackHitReaction,
            radius
        );
        if (hit != NULL) {
            hit->flags_03 |= 8u;
            hit->sub_flag_35 = sub->flags_03;
        }
    }
    return hit;
}

static EgActorHitEntry *eg_actor_spawn_beam_hit(
    EgActorEntity *entity,
    EgActorTask *task,
    const EgActorBeamParam *param,
    EgActorVec4f *hit_pos,
    u32 hit_param_a,
    u32 hit_param_b
) {
    s32 host_mode = task->host_mode;
    EgActorHitCallback cb = NULL;
    EgActorHitEntry *hit;

    task->hit_flag = param->hit_flag_byte;
    if (host_mode == 0) {
        cb = EgField_HandleGuardHit;
    } else if (host_mode == 3) {
        cb = EgEquip_HandleAttackHitReaction;
    }

    hit = EgActor_AllocDrawPacket(
        entity,
        hit_param_a,
        (u16)(hit_param_b | param->hit_flag_byte),
        param->hit_param_cc,
        &entity->pos,
        hit_pos,
        cb,
        (f32)param->hit_radius
    );
    if (hit == NULL) {
        return NULL;
    }

    if (host_mode == 0) {
        hit->flags_03 |= 1u;
    } else if (host_mode == 3) {
        hit->flags_03 |= 8u;
    } else if (host_mode == 2) {
        hit->flags_03 |= 4u;
    } else if (host_mode == 1) {
        hit->flags_03 |= 2u;
    }
    return hit;
}

static s32 eg_actor_update_beam_phase_flag(EgActorEntity *entity, EgActorTask *task) {
    s32 ready = 0;

    if (task->phase_flag != 0) {
        return 0;
    }
    {
        EgActorEntity *owner = task->owner;

        if (owner->entity_type == 0u) {
            u8 kind = owner->model_info->kind_byte;

            if (kind == 6u || kind == 7u || kind == 4u || kind == 5u ||
                kind == 10u || kind == 11u || kind == 12u || kind == 13u || kind == 17u) {
                ready = 1;
                task->phase_flag = 1;
            }
        } else if (owner->entity_type == 3u) {
            s16 spec_idx = owner->slot_id;
            u8 kind = g_egcore_model_specs[spec_idx].header_byte_08;

            if (kind == 9u || (kind >= 16u && kind <= 20u) || (kind >= 23u && kind <= 27u)) {
                ready = 1;
            }
            if (g_egcore_model_specs[spec_idx].active_id == g_egequip_default_state_id) {
                ready = 1;
                task->phase_flag = 1;
            }
        } else if (owner->entity_type == 5u) {
            s16 owner_slot = owner->slot_id;

            if (owner_slot < entity->slot_id) {
                if (g_egmenu_tasks[owner_slot].active_id == g_egequip_default_state_id) {
                    ready = 1;
                    task->phase_flag = 1;
                }
            } else {
                if (g_egmenu_tasks[owner_slot].active_id == (g_egequip_default_state_id - 1)) {
                    ready = 1;
                    task->phase_flag = 1;
                }
            }
        }
    }
    return ready;
}

static f32 eg_actor_eval_beam_phase1(
    EgActorEntity *entity,
    EgActorTask *task,
    const EgActorBeamParam *param,
    u32 frame_counter,
    s32 ready_flag,
    s32 *out_phase_idx
) {
    f32 scale;
    f32 alpha;

    if (frame_counter == 0u) {
        entity->color.x = (f32)param->color1_r;
        entity->color.y = (f32)param->color1_g;
        entity->color.z = (f32)param->color1_b;
        scale = param->phase1_scale_start;
        alpha = param->phase1_alpha_start;
    } else {
        f32 t = (f32)frame_counter;
        f32 step = (param->phase1_scale_end - param->phase1_scale_start) / (f32)param->phase1_dur;

        scale = param->phase1_scale_start + (step * t);
        alpha = param->phase1_alpha_start + (param->phase1_alpha_step * t);
    }
    eg_actor_set_alpha(entity, alpha);
    if (param->phase1_trigger_flag != 0u && ready_flag == 1) {
        task->phase_flag = (s8)ready_flag;
    }
    *out_phase_idx = 0;
    return scale;
}

static f32 eg_actor_eval_beam_phase2(
    EgActorEntity *entity,
    EgActorTask *task,
    const EgActorBeamParam *param,
    u32 frame_counter,
    u32 phase1_end,
    s32 ready_flag,
    s32 *out_phase_idx
) {
    f32 scale;
    f32 alpha;

    if (frame_counter == phase1_end) {
        entity->color.x = (f32)param->color2_r;
        entity->color.y = (f32)param->color2_g;
        entity->color.z = (f32)param->color2_b;
        scale = param->phase2_scale_start;
        alpha = param->phase2_alpha_start;
    } else {
        f32 dur = (f32)param->phase2_dur;
        f32 step = (param->phase2_scale_end - param->phase2_scale_start) / dur;
        f32 dt_scale = (f32)(u32)(frame_counter - (u32)param->phase1_dur);
        f32 dt_alpha = (f32)(u32)(frame_counter - phase1_end);

        scale = param->phase2_scale_start + (step * dt_scale);
        alpha = param->phase2_alpha_start + (param->phase2_alpha_step * dt_alpha);
    }
    eg_actor_set_alpha(entity, alpha);
    if (param->phase2_trigger_flag != 0u && ready_flag == 1) {
        task->phase_flag = (s8)ready_flag;
    }
    *out_phase_idx = 1;
    return scale;
}

static f32 eg_actor_eval_beam_phase3(
    EgActorEntity *entity,
    const EgActorBeamParam *param,
    u32 frame_counter,
    u32 phase2_end,
    s32 *out_phase_idx
) {
    f32 scale;
    f32 alpha;

    if (frame_counter == phase2_end) {
        entity->color.x = (f32)param->color3_r;
        entity->color.y = (f32)param->color3_g;
        entity->color.z = (f32)param->color3_b;
        scale = param->phase3_scale_start;
        alpha = param->phase3_alpha_start;
    } else {
        f32 dur = (f32)param->phase3_dur;
        f32 step = (param->phase3_scale_end - param->phase3_scale_start) / dur;
        f32 dt = (f32)(u32)(frame_counter - phase2_end);

        scale = param->phase3_scale_start + (step * dt);
        alpha = param->phase3_alpha_start + (param->phase3_alpha_step * dt);
    }
    eg_actor_set_alpha(entity, alpha);
    *out_phase_idx = 2;
    return scale;
}

void EgActor_UpdateAimedProjectileEffect(EgActorEntity *entity, EgActorTask *task) {
    EgActorAimedParam *param = eg_actor_task_aimed_param(task);
    EgActorAimedPayload *payload = &task->payload.aimed;
    EgActorVec4f prev_pos;
    EgActorVec4f scale_base = g_egmenu_fx_default_scale;
    f32 scale = 1.0f;
    s32 move_mode = payload->move_mode;
    f32 dy;
    f32 prev_dist_xz;
    f32 curr_dist_xz;
    f32 dist_diff;
    f32 aim_angle;
    u32 frame;
    u32 p1;
    u32 p2;
    u32 p3;
    u32 next_frame;

    eg_actor_clear_vec4(&prev_pos);
    prev_pos.w = 1.0f;

    if (move_mode == 1) {
        f32 speed = param->speed;

        prev_pos = entity->pos;
        entity->pos.x += sinf(payload->yaw) * speed;
        entity->pos.z += CRT__cosf(payload->yaw) * speed;
        entity->pos.w = 1.0f;
        EgField_UpdateAndResolveCollisions(entity, &entity->push_work, speed, speed);
    } else if (move_mode > 0 && move_mode < 4) {
        f32 speed = param->speed;

        EgField_UpdateAndResolveCollisions(entity, &entity->push_work, speed, speed);
    } else {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    entity->pos.y = entity->push_work.ground_y;
    dy = prev_pos.y - entity->pos.y;
    if (dy < 0.0f) {
        dy = -dy;
    }
    prev_dist_xz = sqrtf((prev_pos.x * prev_pos.x) + (prev_pos.z * prev_pos.z));
    curr_dist_xz = sqrtf((entity->pos.x * entity->pos.x) + (entity->pos.z * entity->pos.z));
    dist_diff = prev_dist_xz - curr_dist_xz;
    if (dist_diff < 0.0f) {
        dist_diff = -dist_diff;
    }

    aim_angle = eg_actor_wrap_angle_step(atan2f(dy, dist_diff));
    if (!(aim_angle >= 0.0f) && !((-aim_angle) >= 0.0f)) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }
    if (aim_angle < 0.0f) {
        aim_angle = -aim_angle;
    }
    if (!(aim_angle <= g_egactor_w7_aim_angle_limit)) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    eg_actor_apply_rot_mode(entity, param->rot_mode);

    frame = payload->frame_counter;
    p1 = param->phase1_frames;
    p2 = param->phase2_frames;
    p3 = param->phase3_frames;

    if (frame < p1) {
        f32 alpha = eg_actor_get_alpha(entity) + param->alpha_inc;

        scale = param->scale_start + (((param->scale_mid - param->scale_start) / (f32)p1) * (f32)frame);
        if (alpha > 128.0f) {
            alpha = 128.0f;
        }
        eg_actor_set_alpha(entity, alpha);
    }
    if (p1 < frame && frame < (p1 + p2)) {
        f32 alpha = eg_actor_get_alpha(entity) + param->alpha_inc;

        scale = param->scale_mid;
        if (alpha > 128.0f) {
            alpha = 128.0f;
        }
        eg_actor_set_alpha(entity, alpha);
    }
    if ((p1 + p2) <= frame) {
        f32 alpha = eg_actor_get_alpha(entity) - param->alpha_dec;
        f32 step = (param->scale_end - param->scale_mid) / (f32)(s32)p3;
        f32 dt = (f32)(u32)(frame - (p1 + p2));

        scale = param->scale_end + (step * dt);
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        eg_actor_set_alpha(entity, alpha);
    }

    entity->scale = eg_actor_vec4_scale_xyz(scale_base, scale);
    entity->scale.w = 1.0f;

    {
        u8 max_anim = entity->data_ptr->header_byte;
        u8 cur_anim = entity->anim_frame;
        s32 step_mode = param->anim_step_mode;
        s32 do_step = 0;

        if (step_mode == 0) {
            if (cur_anim != max_anim || frame < 2u || param->anim_loop_flag == 1) {
                do_step = 1;
            }
        } else {
            if ((cur_anim != max_anim || (u32)step_mode < frame || param->anim_loop_flag == 1) &&
                (frame % (u32)step_mode) == 0u) {
                if (cur_anim == max_anim && (u32)step_mode < frame) {
                    if (param->anim_loop_flag == 1) {
                        do_step = 1;
                    }
                } else {
                    do_step = 1;
                }
            }
        }
        if (do_step != 0) {
            entity->anim_frame = (u8)EgBoot_SelectNodeMaterialFrame(entity, cur_anim);
        }
        next_frame = payload->frame_counter + 1u;
        payload->frame_counter = next_frame;
    }

    if ((p1 + p2 + p3) < next_frame) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
    }
}

void EgActor_UpdateOrbitingProjectileEffect(EgActorEntity *entity, EgActorTask *task) {
    EgActorOrbitParam *param = eg_actor_task_orbit_param(task);
    EgActorOrbitPayload *payload = &task->payload.orbit;
    EgActorVec4f scale_base = g_egmenu_fx_default_scale;
    f32 scale = 1.0f;
    s32 p1;
    s32 p2;
    s32 p3;
    s32 frame;
    s32 next_frame;

    if (task->phase_flag == 0) {
        EgActorEntity *owner = task->owner;

        if (owner->entity_type == 0u) {
            if (param->action_mode_match == g_egequip_global_action_mode) {
                task->phase_flag = 1;
            }
        } else if (owner->entity_type == 3u) {
            s16 spec_idx = owner->slot_id;

            if (g_egcore_model_specs[spec_idx].active_id == g_egequip_default_state_id) {
                task->phase_flag = 2;
            }
            if (param->action_mode_match == g_egcore_model_specs[spec_idx].header_byte_08) {
                task->phase_flag = 1;
            }
        } else if (owner->entity_type == 5u) {
            s16 owner_slot = owner->slot_id;

            if (g_egmenu_tasks[owner_slot].active_id == g_egequip_default_state_id) {
                task->phase_flag = 2;
            }
        }
    }

    p1 = payload->phase1_frames;
    p2 = payload->phase2_frames;
    p3 = payload->phase3_frames;
    frame = param->frame_counter;
    if ((p1 + p2 + p3) < frame) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    if (task->phase_flag == 0 && (payload->chase_start_frame - 1) <= frame) {
        if (task->owner->entity_type != 0u) {
            param->target_host_idx = 0;
        } else {
            param->target_host_idx = EgRender_FindNthNearestStaticHost(&entity->pos, 0);
        }
        if (param->target_host_idx != -1) {
            if (task->owner->entity_type == 0u) {
                EgActorStaticNode220 *node = &g_egboot_static_nodes_220[param->target_host_idx];
                param->target_pos = node->pos;
                param->target_y_offset = node->height_offset;
            } else {
                param->target_pos = g_egfield_spawn_pos.pos;
                param->target_y_offset = g_egfield_spawn_pos.height_offset;
            }
        }
    }

    if (payload->chase_start_frame < frame && param->stopped_flag == 0) {
        s32 host_idx = param->target_host_idx;
        s32 chase_timer = param->chase_timer;

        if (host_idx != -1 && chase_timer == -1) {
            f32 turn_limit;

            if (task->owner->entity_type == 0u) {
                param->target_pos = g_egboot_static_nodes_220[host_idx].pos;
                turn_limit = g_egactor_w7_turn_rate_default;
            } else {
                param->target_pos = g_egfield_spawn_pos.pos;
                turn_limit = (((f32)task->sub_param->speed_pct / 100.0f) * 1.5f) * g_egactor_w7_turn_rate_scale;
            }
            eg_actor_step_homing_steering(
                entity,
                &param->target_pos,
                param->target_y_offset,
                &param->dir_vec,
                turn_limit,
                payload->speed
            );
        } else if (host_idx == -1 && chase_timer == -1) {
            f32 speed = payload->speed;

            entity->pos.x += sinf(param->angle_deg) * speed;
            entity->pos.z += CRT__cosf(param->angle_deg) * speed;
        }

        host_idx = param->target_host_idx;
        if (host_idx != -1 && task->owner->entity_type == 0u) {
            if (g_egcore_model_specs[host_idx].active_id == g_egequip_default_state_id) {
                param->delta_vec = eg_actor_vec4_sub_xyz(g_egboot_static_nodes_220[host_idx].pos, entity->pos);
                param->target_host_idx = -1;
            }
        }

        if (param->hit_handle != NULL && task->mode == 1) {
            param->chase_timer = payload->chase_duration;
            param->target_pos = eg_actor_vec4_sub_xyz(entity->pos, param->hit_handle->pos_10);
        }

        if (param->chase_timer == -1) {
            EgActorVec4f hit_pos;

            eg_actor_clear_vec4(&hit_pos);
            param->hit_handle = eg_actor_spawn_hit_auto(entity, task, &hit_pos, param->hit_radius);
        } else {
            entity->pos = eg_actor_vec4_add_xyz(param->hit_handle->pos_10, param->target_pos);
            param->chase_timer--;
            if (param->chase_timer == -1) {
                Entity_ResetSlot((u32)(s32)task->slot_id);
                return;
            }
        }
    } else {
        f32 rad;
        s32 next_deg;

        if (param->stopped_flag != 0) {
            f32 alpha = eg_actor_get_alpha(entity) - 4.0f;

            if (alpha <= 0.0f) {
                eg_actor_set_alpha(entity, 0.0f);
                param->frame_counter = p1 + p2 + p3;
            } else {
                eg_actor_set_alpha(entity, alpha);
            }
        }

        if (task->phase_flag == 0) {
            if (param->attach_part_id == 0xFF) {
                param->base_pos = task->owner->pos;
            } else {
                EgCore_EvalEntityPartTransformA(task->owner, param->attach_data, param->attach_part_id, &param->base_pos, NULL);
            }
        } else {
            param->stopped_flag = 1;
        }

        rad = param->angle_deg * g_egactor_w7_deg_to_rad;
        entity->pos.x = param->base_pos.x + (sinf(rad) * param->radius_x);
        entity->pos.y = param->base_pos.y - param->offset_y;
        entity->pos.z = param->base_pos.z + (CRT__cosf(rad) * param->radius_z);

        next_deg = (s32)(param->angle_deg + param->angle_step);
        param->angle_deg = (f32)(next_deg % 360);
        param->angle_step += payload->angle_accel;

        if (param->orbit_stopped == 0u) {
            if (task->owner->entity_type == 0u) {
                if (param->action_mode_match != g_egequip_global_action_mode) {
                    param->orbit_stopped = 1u;
                }
            } else {
                s16 spec_idx = task->owner->slot_id;
                if (param->action_mode_match != g_egcore_model_specs[spec_idx].header_byte_08) {
                    param->orbit_stopped = 1u;
                }
            }
        }
    }

    entity->rot = g_egmenu_fx_zero_vec;
    entity->rot.z = 0.0f;
    entity->rot.w = 1.0f;
    entity->pos.w = 1.0f;

    frame = param->frame_counter;
    next_frame = frame + 1;
    param->frame_counter = next_frame;

    if (frame < p1) {
        f32 alpha = eg_actor_get_alpha(entity) + payload->alpha_inc;

        scale = payload->scale_start + (((payload->scale_mid - payload->scale_start) / (f32)p1) * (f32)next_frame);
        if (alpha > 128.0f) {
            alpha = 128.0f;
        }
        eg_actor_set_alpha(entity, alpha);
    }
    if (p1 < next_frame && next_frame < (p1 + p2)) {
        f32 alpha = eg_actor_get_alpha(entity) + payload->alpha_inc;

        scale = payload->scale_mid;
        if (alpha > 128.0f) {
            alpha = 128.0f;
        }
        eg_actor_set_alpha(entity, alpha);
    }
    if ((p1 + p2) <= next_frame) {
        f32 alpha = eg_actor_get_alpha(entity) - payload->alpha_dec;
        f32 step = (payload->scale_end - payload->scale_mid) / (f32)p3;
        f32 dt = (f32)(next_frame - (p1 + p2));

        scale = payload->scale_end + (step * dt);
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        eg_actor_set_alpha(entity, alpha);
    }

    entity->scale = eg_actor_vec4_scale_xyz(scale_base, scale);
    entity->scale.w = 1.0f;

    {
        u8 max_anim = entity->data_ptr->header_byte;
        u8 cur_anim = entity->anim_frame;
        s32 step_mode = payload->anim_step_mode;
        s32 do_step = 0;

        if (step_mode == 0) {
            if (cur_anim != max_anim || next_frame < 2 || payload->anim_loop_flag == 1) {
                do_step = 1;
            }
        } else {
            if (cur_anim == max_anim && step_mode < next_frame) {
                if (payload->anim_loop_flag == 1 && (next_frame % step_mode) == 0) {
                    do_step = 1;
                }
            } else if ((next_frame % step_mode) == 0) {
                do_step = 1;
            }
        }

        if (do_step != 0) {
            entity->anim_frame = (u8)EgBoot_SelectNodeMaterialFrame(entity, cur_anim);
        }
    }
}

s32 EgActor_SpawnAttachedEffect(
    s32 owner_slot_id,
    s32 part_id,
    EgActorAttachedSpawnParam *param,
    EgActorEntity *entity
) {
    EgActorVec4f spawn_pos;
    EgActorVec4f rot_vec = g_egactor_w7_default_rot_vec;
    EgActorVec4f scale_vec;
    EgActorEntity *free_entity = NULL;
    EgActorTask *free_task = NULL;
    EgActorAttachedPayload *payload = NULL;
    s32 slot_idx = 0;
    s32 found = 0;
    EgActorEntity *ref_entity;
    s32 render_idx;

    eg_actor_clear_vec4(&spawn_pos);
    eg_actor_clear_vec4(&scale_vec);

    while (slot_idx < EG_ACTOR_W7_ENTITY_COUNT) {
        if (g_egmenu_entities[slot_idx].data_ptr == NULL &&
            g_egmenu_tasks[slot_idx].active_id != g_egequip_default_state_id) {
            if (param == NULL) {
                return -1;
            }
            free_entity = &g_egmenu_entities[slot_idx];
            free_task = &g_egmenu_render_slots[slot_idx];
            payload = &free_task->payload.attached;
            free_task->param = param;
            free_task->slot_id = (s16)slot_idx;
            found = 1;
            break;
        }
        slot_idx++;
    }

    if (!found) {
        return -1;
    }

    if (entity->entity_type == 0u) {
        EgActorEntityData *ent_data = entity->data_ptr;
        s32 equip_idx = 0;

        ref_entity = eg_actor_spawn_pos_as_entity();
        free_task->owner = ref_entity;
        if (ent_data == g_egfield_equip_slots[0].data_ptr) {
            free_task->target_id = 0;
        } else {
            for (equip_idx = 1; equip_idx < EG_ACTOR_W7_EQUIP_SLOT_COUNT; equip_idx++) {
                if (ent_data == g_egfield_equip_slots[equip_idx].data_ptr) {
                    free_task->target_id = (s16)equip_idx;
                    break;
                }
            }
        }
    } else {
        ref_entity = entity;
        free_task->owner = entity;
    }

    payload->spawn_pos = ref_entity->pos;
    if (part_id == 0xFD) {
        EgActorVec4f cam_off = g_egmenu_state_counter->offset;
        EgActorVec4f target = g_egmenu_fx_target_pos;

        spawn_pos = eg_actor_vec4_add_xyz(cam_off, target);
        payload->target_pos = target;
    } else if (part_id == 0xFC) {
        spawn_pos = g_egmenu_fx_target_pos;
    } else if (part_id == 0xFF) {
        spawn_pos = ref_entity->pos;
    } else {
        EgCore_EvalEntityPartTransformA(ref_entity, entity->data_ptr, part_id, &spawn_pos, NULL);
    }

    scale_vec = g_egmenu_fx_zero_vec;
    scale_vec.w = 1.0f;
    rot_vec.w = 1.0f;
    spawn_pos.w = 1.0f;

    if (entity->entity_type == 0u) {
        for (render_idx = 0; render_idx < EG_ACTOR_W7_LOOKUP_COUNT; render_idx++) {
            if (g_egactor_lookup_table_b[render_idx] != -1 &&
                g_egscript_render_slot_pool[render_idx].effect_id == (s16)owner_slot_id) {
                break;
            }
        }
    } else {
        for (render_idx = 0; render_idx < EG_ACTOR_W7_LOOKUP_COUNT; render_idx++) {
            s8 lut_val = g_egactor_lookup_table_b[render_idx];

            if (lut_val != -1 &&
                g_egscript_render_slot_pool[render_idx].effect_id == (s16)owner_slot_id &&
                (u8)lut_val < 2u) {
                break;
            }
        }
    }

    if (render_idx >= EG_ACTOR_W7_LOOKUP_COUNT) {
        Entity_ResetSlot((u32)(s32)free_task->slot_id);
        return -1;
    }

    EgCore_InitEntitySlot(free_entity, &g_egscript_render_slot_pool[render_idx], 5, &spawn_pos, &scale_vec, &rot_vec);

    free_entity->anim_frame = free_entity->data_ptr->header_byte;
    free_task->callback = g_egactor_w7_callback_2ebdec;
    free_entity->color.x = param->color_r;
    free_entity->color.y = param->color_g;
    free_entity->color.z = param->color_b;
    free_entity->color.w = 0.0f;
    free_entity->slot_id = free_task->slot_id;
    free_task->reset_pending_341 = 0u;
    free_task->locked = 0u;
    free_task->state_id = g_egequip_default_state_id;

    if (param->range_x_max == 0.0f) {
        payload->pos_off_x = 0.0f;
    } else {
        payload->pos_off_x = eg_actor_rand_in_range(&param->range_x_max, &param->range_x_min);
        free_entity->pos.x += payload->pos_off_x;
    }

    if (param->range_y_max == 0.0f) {
        payload->pos_off_y = 0.0f;
    } else {
        payload->pos_off_y = eg_actor_rand_in_range(&param->range_y_max, &param->range_y_min);
        free_entity->pos.y += payload->pos_off_y;
    }

    if (param->range_z_max == 0.0f) {
        payload->pos_off_z = 0.0f;
    } else {
        payload->pos_off_z = eg_actor_rand_in_range(&param->range_z_max, &param->range_z_min);
        free_entity->pos.z += payload->pos_off_z;
    }

    payload->rot_off_x = eg_actor_rand_signed_offset(payload->pos_off_x, param->rot_range_x);
    payload->rot_off_y = eg_actor_rand_signed_offset(payload->pos_off_y, param->rot_range_y);
    payload->rot_off_z = eg_actor_rand_signed_offset(payload->pos_off_z, param->rot_range_x);

    payload->part_id = part_id;
    payload->data_ptr = entity->data_ptr;
    payload->state_78 = 0;
    payload->frame_counter = 0;
    free_task->phase_flag = 0;
    return (s32)free_task->slot_id;
}

void EgActor_UpdateHomingProjectileEffect(EgActorEntity *entity, EgActorTask *task) {
    EgActorHomingParam *param = eg_actor_task_homing_param(task);
    EgActorHomingPayload *payload = &task->payload.homing;
    EgActorVec4f scale_base = g_egmenu_fx_default_scale;
    f32 scale = 1.0f;
    s32 p1 = param->phase1_frames;
    s32 p2 = param->phase2_frames;
    s32 p3 = param->phase3_frames;
    s32 frame = payload->frame_counter;
    s32 next_frame;

    if ((p1 + p2 + p3) < frame) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    if (payload->target_host_idx != -1) {
        EgActorEntity *owner = task->owner;
        f32 turn_limit;

        if (owner->entity_type == 0u) {
            payload->target_pos = g_egboot_static_nodes_220[payload->target_host_idx].pos;
            turn_limit = g_egactor_w7_homing_turn_default;
        } else {
            payload->target_pos = g_egfield_spawn_pos.pos;
            turn_limit = (((f32)task->sub_param->speed_pct / 100.0f) * 1.5f) * g_egactor_w7_homing_turn_scale;
        }

        eg_actor_step_homing_steering(
            entity,
            &payload->target_pos,
            payload->target_y_off,
            &payload->dir,
            turn_limit,
            param->speed
        );
    } else {
        f32 yaw = payload->last_target_delta.y;
        f32 speed = payload->speed_alt;

        entity->pos.x += sinf(yaw) * speed;
        entity->pos.z += CRT__cosf(yaw) * speed;
    }

    eg_actor_apply_rot_mode(entity, param->anim_loop_flag);

    next_frame = frame + 1;
    payload->frame_counter = next_frame;

    if (frame < p1) {
        f32 alpha = eg_actor_get_alpha(entity) + param->alpha_inc;

        scale = (param->scale_start / (f32)p1) * (f32)next_frame;
        if (alpha > 128.0f) {
            alpha = 128.0f;
        }
        eg_actor_set_alpha(entity, alpha);
    }
    if (p1 < next_frame && next_frame < (p1 + p2)) {
        f32 alpha = eg_actor_get_alpha(entity) + param->alpha_inc;

        scale = param->scale_start;
        if (alpha > 128.0f) {
            alpha = 128.0f;
        }
        eg_actor_set_alpha(entity, alpha);
    }
    if ((p1 + p2) <= next_frame) {
        f32 alpha = eg_actor_get_alpha(entity) - param->alpha_dec;
        f32 step = (param->scale_end - param->scale_start) / (f32)p3;
        f32 dt = (f32)(next_frame - (p1 + p2));

        scale = param->scale_end - (step * dt);
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        eg_actor_set_alpha(entity, alpha);
    }

    entity->scale = eg_actor_vec4_scale_xyz(scale_base, scale);
    entity->scale.w = 1.0f;

    {
        s32 step_mode = param->anim_step_mode;
        u8 cur_anim = entity->anim_frame;
        u8 max_anim = entity->data_ptr->header_byte;
        s32 do_step = 0;

        if (step_mode == 0) {
            if (cur_anim != max_anim || next_frame < 2 || param->anim_loop_flag == 1) {
                do_step = 1;
            }
        } else {
            if (cur_anim == max_anim && step_mode < next_frame) {
                if (param->anim_loop_flag == 1 && (next_frame % step_mode) == 0) {
                    do_step = 1;
                }
            } else if ((next_frame % step_mode) == 0) {
                do_step = 1;
            }
        }
        if (do_step != 0) {
            entity->anim_frame = (u8)EgBoot_SelectNodeMaterialFrame(entity, cur_anim);
        }
    }

    {
        EgActorEntity *owner = task->owner;
        EgActorVec4f hit_pos;

        eg_actor_clear_vec4(&hit_pos);
        if (owner->entity_type == 0u || owner->entity_type == 3u) {
            payload->hit_handle = eg_actor_spawn_hit_auto(entity, task, &hit_pos, payload->hit_radius);
        }
    }

    if (task->mode != 1 && payload->target_host_idx != -1) {
        EgActorStaticNode220 *node = &g_egboot_static_nodes_220[payload->target_host_idx];

        if (node == payload->hit_handle->owner_node_08 || node->data_ptr == NULL) {
            payload->target_host_idx = -1;
            payload->last_target_delta.x = node->pos.x - entity->pos.x;
            payload->last_target_delta.y = node->pos.y - entity->pos.y;
            payload->last_target_delta.z = node->pos.z - entity->pos.z;
        }
    }
}

void EgActor_UpdateBeamSweepEffect(EgActorEntity *entity, EgActorTask *task) {
    EgActorBeamParam *param = eg_actor_task_beam_param(task);
    EgActorBeamSweepPayload *payload = &task->payload.beam_sweep;
    EgActorVec4f scratch_pos;
    EgActorVec4f scale_base = g_egrender_w7_default_scale_vec;
    f32 scale = 1.0f;
    s32 ready_flag;
    s32 phase_idx = 0;
    s32 move_mode;
    u32 frame_counter;
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    s8 phase_flag;

    eg_actor_clear_vec4(&scratch_pos);
    scratch_pos.w = 1.0f;

    ready_flag = eg_actor_update_beam_phase_flag(entity, task);

    {
        u8 rot_mode = param->rot_mode_byte & 0x0Fu;

        if (rot_mode <= 2u || rot_mode == 8u) {
            entity->rot = g_egmenu_fx_zero_vec;
        }
    }

    entity->scale.w = 1.0f;
    entity->rot.w = 1.0f;

    move_mode = payload->move_mode;
    if (move_mode == 1) {
        f32 speed = param->speed_70;
        f32 diam = (f32)param->hit_radius;

        scratch_pos = entity->pos;
        entity->pos.x += sinf(payload->yaw) * speed;
        entity->pos.z += CRT__cosf(payload->yaw) * speed;
        entity->scale.w = 1.0f;
        EgField_ResolveActorCollisions(entity, &entity->push_work, diam, diam);
        entity->pos.y = entity->push_work.ground_y;
    } else if (move_mode > 0 && move_mode < 4) {
        f32 speed = param->speed_70;

        EgField_UpdateAndResolveCollisions(entity, &entity->push_work, speed, speed);
        entity->pos.y = entity->push_work.ground_y;
    } else {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    frame_counter = payload->frame_counter;
    phase1_end = payload->phase1_end_frame;
    phase2_end = payload->phase2_end_frame;
    phase3_end = payload->phase3_end_frame;
    phase_flag = task->phase_flag;

    if (phase_flag == 0) {
        if (param->phase1_dur < 0) {
            if (phase1_end <= frame_counter) {
                payload->frame_counter = 0u;
                frame_counter = 0u;
            }
            scale = eg_actor_eval_beam_phase1(entity, task, param, frame_counter, ready_flag, &phase_idx);
        } else if (frame_counter < phase1_end) {
            scale = eg_actor_eval_beam_phase1(entity, task, param, frame_counter, ready_flag, &phase_idx);
        } else {
            if (param->phase2_dur < 0) {
                if (phase2_end <= frame_counter) {
                    payload->frame_counter = phase1_end;
                    frame_counter = phase1_end;
                }
                scale = eg_actor_eval_beam_phase2(entity, task, param, frame_counter, phase1_end, ready_flag, &phase_idx);
            } else if (frame_counter < phase2_end) {
                scale = eg_actor_eval_beam_phase2(entity, task, param, frame_counter, phase1_end, ready_flag, &phase_idx);
            } else {
                phase_flag = task->phase_flag;
                if (phase_flag == 1 && frame_counter < phase2_end) {
                    payload->frame_counter = phase2_end;
                    frame_counter = phase2_end;
                }
                if (frame_counter < phase2_end || phase3_end <= frame_counter) {
                    Entity_ResetSlot((u32)(s32)task->slot_id);
                    return;
                }
                scale = eg_actor_eval_beam_phase3(entity, param, frame_counter, phase2_end, &phase_idx);
                if (param->phase3_trigger_flag == 0u && ready_flag == 1) {
                    payload->frame_counter = phase3_end;
                    frame_counter = phase3_end;
                }
                if (phase3_end <= frame_counter) {
                    Entity_ResetSlot((u32)(s32)task->slot_id);
                    return;
                }
            }
        }
    } else {
        if (phase_flag == 1 && frame_counter < phase2_end) {
            payload->frame_counter = phase2_end;
            frame_counter = phase2_end;
        }
        if (frame_counter < phase2_end || phase3_end <= frame_counter) {
            Entity_ResetSlot((u32)(s32)task->slot_id);
            return;
        }
        scale = eg_actor_eval_beam_phase3(entity, param, frame_counter, phase2_end, &phase_idx);
    }

    {
        f32 alpha = eg_actor_get_alpha(entity);

        if (alpha > 128.0f) {
            eg_actor_set_alpha(entity, 128.0f);
        } else if (alpha < 0.0f) {
            eg_actor_set_alpha(entity, 0.0f);
        }
    }

    entity->scale = eg_actor_vec4_scale_xyz(scale_base, scale);
    entity->scale.w = 1.0f;

    eg_actor_step_beam_anim(entity, task, param, frame_counter);

    payload->frame_counter = frame_counter + 1u;

    if (task->phase_flag == 1 || task->mode == 1) {
        return;
    }

    {
        u8 hit_mask = param->hit_trigger_mask;
        s32 trigger_hit = 0;

        if ((hit_mask & 0x80u) != 0u && phase_idx == 0) {
            trigger_hit = 1;
        } else if ((hit_mask & 0x40u) != 0u && phase_idx == 1) {
            trigger_hit = 1;
        } else if ((hit_mask & 0x20u) != 0u && phase_idx == 2) {
            trigger_hit = 1;
        }

        if (trigger_hit != 0) {
            payload->hit_handle = eg_actor_spawn_beam_hit(
                entity,
                task,
                param,
                &payload->hit_pos,
                payload->hit_param_70,
                payload->hit_param_74
            );
        } else if (task->owner->entity_type != 5u) {
            payload->hit_handle = eg_actor_spawn_hit_auto(entity, task, &payload->hit_pos, (f32)param->hit_radius);
        }
    }
}

void EgActor_UpdateChainedBeamEffect(EgActorEntity *entity, EgActorTask *task) {
    EgActorBeamParam *param = eg_actor_task_beam_param(task);
    EgActorChainedBeamPayload *payload = &task->payload.chained_beam;
    EgActorVec4f scale_base = g_egrender_w7_default_scale_vec;
    f32 scale = 1.0f;
    s32 ready_flag;
    s32 phase_idx = 0;
    u32 frame_counter;
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    s8 phase_flag;

    ready_flag = eg_actor_update_beam_phase_flag(entity, task);

    {
        u8 rot_mode = param->rot_mode_byte & 0x0Fu;

        if (rot_mode <= 2u || rot_mode == 8u) {
            entity->rot = g_egmenu_fx_zero_vec;
        }
    }

    entity->rot.w = 1.0f;
    entity->pos.w = 1.0f;

    frame_counter = payload->frame_counter;
    phase1_end = payload->phase1_end_frame;
    phase2_end = payload->phase2_end_frame;
    phase3_end = payload->phase3_end_frame;
    phase_flag = task->phase_flag;

    if (phase_flag == 0) {
        if (param->phase1_dur < 0) {
            if (phase1_end <= frame_counter) {
                payload->frame_counter = 0u;
                frame_counter = 0u;
            }
            scale = eg_actor_eval_beam_phase1(entity, task, param, frame_counter, ready_flag, &phase_idx);
        } else if (frame_counter < phase1_end) {
            scale = eg_actor_eval_beam_phase1(entity, task, param, frame_counter, ready_flag, &phase_idx);
        } else {
            if (param->phase2_dur < 0) {
                if (phase2_end <= frame_counter) {
                    payload->frame_counter = phase1_end;
                    frame_counter = phase1_end;
                }
                scale = eg_actor_eval_beam_phase2(entity, task, param, frame_counter, phase1_end, ready_flag, &phase_idx);
            } else if (frame_counter < phase2_end) {
                scale = eg_actor_eval_beam_phase2(entity, task, param, frame_counter, phase1_end, ready_flag, &phase_idx);
            } else {
                phase_flag = task->phase_flag;
                if (phase_flag == 1 && frame_counter < phase2_end) {
                    payload->frame_counter = phase2_end;
                    frame_counter = phase2_end;
                }
                if (frame_counter < phase2_end || phase3_end <= frame_counter) {
                    Entity_ResetSlot((u32)(s32)task->slot_id);
                    return;
                }
                scale = eg_actor_eval_beam_phase3(entity, param, frame_counter, phase2_end, &phase_idx);
                if (param->phase3_trigger_flag == 0u && ready_flag == 1) {
                    payload->frame_counter = phase3_end;
                    frame_counter = phase3_end;
                }
                if (phase3_end <= frame_counter) {
                    Entity_ResetSlot((u32)(s32)task->slot_id);
                    return;
                }
            }
        }
    } else {
        if (phase_flag == 1 && frame_counter < phase2_end) {
            payload->frame_counter = phase2_end;
            frame_counter = phase2_end;
        }
        if (frame_counter < phase2_end || phase3_end <= frame_counter) {
            Entity_ResetSlot((u32)(s32)task->slot_id);
            return;
        }
        scale = eg_actor_eval_beam_phase3(entity, param, frame_counter, phase2_end, &phase_idx);
    }

    if (task->mode == 1) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    {
        f32 alpha = eg_actor_get_alpha(entity);

        if (alpha > 128.0f) {
            eg_actor_set_alpha(entity, 128.0f);
        } else if (alpha < 0.0f) {
            eg_actor_set_alpha(entity, 0.0f);
        }
    }

    entity->scale = eg_actor_vec4_scale_xyz(scale_base, scale);
    entity->scale.w = 1.0f;

    eg_actor_step_beam_anim(entity, task, param, frame_counter);

    if (payload->target_host_idx != -1) {
        f32 turn_limit;

        if (task->host_mode == 0) {
            payload->target_pos = g_egboot_static_nodes_220[payload->target_host_idx].pos;
            turn_limit = g_egactor_w7_beam_turn_default;
        } else {
            payload->target_pos = g_egfield_spawn_pos.pos;
            turn_limit = (((f32)task->sub_param->speed_pct / 100.0f) * 1.75f) * g_egactor_w7_beam_turn_scale;
        }

        eg_actor_step_homing_steering(
            entity,
            &payload->target_pos,
            payload->target_y_off,
            &payload->dir,
            turn_limit,
            param->speed_68
        );
    } else {
        f32 yaw = payload->hit_pos.y;
        f32 speed = payload->speed_alt;

        entity->pos.x += sinf(yaw) * speed;
        entity->pos.z += CRT__cosf(yaw) * speed;
    }

    payload->frame_counter = frame_counter + 1u;

    if (task->phase_flag == 1 || task->mode == 1) {
        return;
    }

    {
        u8 hit_mask = param->hit_trigger_mask;
        s32 trigger_hit = 0;

        if ((hit_mask & 0x80u) != 0u && phase_idx == 0) {
            trigger_hit = 1;
        } else if ((hit_mask & 0x40u) != 0u && phase_idx == 1) {
            trigger_hit = 1;
        } else if ((hit_mask & 0x20u) != 0u && phase_idx == 2) {
            trigger_hit = 1;
        }

        if (trigger_hit != 0) {
            payload->hit_handle = eg_actor_spawn_beam_hit(
                entity,
                task,
                param,
                &payload->hit_pos,
                payload->hit_param_98,
                payload->hit_param_9c
            );
        } else if (task->owner->entity_type != 5u) {
            payload->hit_handle = eg_actor_spawn_hit_auto(entity, task, &payload->hit_pos, (f32)param->hit_radius);
        }
    }
}
