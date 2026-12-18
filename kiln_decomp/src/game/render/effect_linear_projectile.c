#include "render/effect_linear_projectile.h"

static s32 eg_render_w8_is_type0_trigger_kind(u8 kind_byte) {
    switch (kind_byte) {
        case 4u:
        case 5u:
        case 6u:
        case 7u:
        case 10u:
        case 11u:
        case 12u:
        case 13u:
        case 17u:
            return 1;
        default:
            return 0;
    }
}

static s32 eg_render_w8_is_type3_trigger_spec(u8 spec_byte) {
    switch (spec_byte) {
        case 9u:
        case 16u:
        case 17u:
        case 18u:
        case 19u:
        case 20u:
        case 23u:
        case 24u:
        case 25u:
        case 26u:
        case 27u:
            return 1;
        default:
            return 0;
    }
}

static s32 eg_render_w8_update_phase_trigger(
    const EgRenderW8Entity *entity,
    EgRenderW8Task *task,
    s32 set_flag_on_type3_spec
) {
    EgRenderW8Entity *owner;
    u8 entity_type;

    if (task->phase_flag != 0) {
        return 0;
    }

    owner = task->owner;
    entity_type = owner->entity_type;
    if (entity_type == 0u) {
        return eg_render_w8_is_type0_trigger_kind(owner->model_info->kind_byte);
    }

    if (entity_type == 3u) {
        s16 owner_rec = owner->record_index;
        s32 trigger_ready = 0;

        if (eg_render_w8_is_type3_trigger_spec(g_egcore_model_specs[owner_rec].header_byte_08) != 0) {
            if (set_flag_on_type3_spec != 0) {
                task->phase_flag = 1;
            } else {
                trigger_ready = 1;
            }
        }
        if (g_egcore_model_specs[owner_rec].active_id == g_egequip_default_state_id) {
            task->phase_flag = 1;
            trigger_ready = 1;
        }
        return trigger_ready;
    }

    if (entity_type == 5u) {
        s16 owner_rec = owner->record_index;
        s32 target_active;

        if (owner_rec < entity->record_index) {
            target_active = g_egequip_default_state_id;
        } else {
            target_active = g_egequip_default_state_id - 1;
        }
        if (g_egmenu_tasks[owner_rec].active_id == target_active) {
            task->phase_flag = 1;
            return 1;
        }
    }

    return 0;
}

static void eg_render_w8_apply_rot_mode(
    EgRenderW8Entity *entity,
    const EgRenderW8EffectParam *param
) {
    u8 rot_mode = param->rot_mode_byte & 0x0Fu;

    if (rot_mode <= 2u || rot_mode == 8u) {
        entity->rot = g_egmenu_fx_zero_vec;
    }
}

static f32 eg_render_w8_apply_phase_start(
    EgRenderW8Entity *entity,
    const EgRenderW8PhaseParam *phase
) {
    entity->color.x = (f32)phase->color_r;
    entity->color.y = (f32)phase->color_g;
    entity->color.z = (f32)phase->color_b;
    entity->color.w = phase->alpha_start;
    return phase->scale_start;
}

static f32 eg_render_w8_eval_phase_step(
    EgRenderW8Entity *entity,
    const EgRenderW8PhaseParam *phase,
    f32 scale_dt,
    f32 alpha_dt
) {
    f32 scale_rate = (phase->scale_end - phase->scale_start) / (f32)phase->dur;

    entity->color.w = phase->alpha_start + (phase->alpha_step * alpha_dt);
    return phase->scale_start + (scale_rate * scale_dt);
}

static void eg_render_w8_clamp_alpha_and_scale(
    EgRenderW8Entity *entity,
    EgRenderW8Vec4 scale_base,
    f32 scale
) {
    f32 alpha = entity->color.w;

    if (alpha > 128.0f) {
        entity->color.w = 128.0f;
        alpha = 128.0f;
    }
    if (alpha < 0.0f) {
        entity->color.w = 0.0f;
    }
    entity->scale = eg_render_w8_vec4_scale_xyz(scale_base, scale);
    entity->scale.w = 1.0f;
}

static void eg_render_w8_step_anim(
    EgRenderW8Entity *entity,
    EgRenderW8Task *task,
    const EgRenderW8EffectParam *param,
    u32 frame,
    s32 unsigned_div
) {
    const EgRenderW8EntityData *data_ptr;
    u8 max_anim;

    if (task->action_done != 0 || param->anim_step_byte == 0u) {
        return;
    }

    data_ptr = entity->data_ptr;
    if ((data_ptr->flags_01 & 1u) != 0u) {
        if ((param->flags_02 & 0x40u) != 0u) {
            EgField_CancelActiveEntityAction(entity, 1);
        } else if (EgField_CancelActiveEntityAction(entity, 0) == 1) {
            task->action_done = 1;
        }
        return;
    }

    max_anim = data_ptr->header_byte;
    if (max_anim < 2u) {
        return;
    }

    if (unsigned_div != 0) {
        u32 step_u = (u32)param->anim_step_byte;
        if (step_u < frame && entity->anim_frame == max_anim && (param->flags_02 & 0x40u) == 0u) {
            task->action_done = 1;
            return;
        }
        if ((frame % step_u) == 0u) {
            entity->anim_frame = (u8)EgBoot_SelectNodeMaterialFrame(entity, (u32)entity->anim_frame);
        }
    } else {
        s32 step_s = (s32)param->anim_step_byte;
        s32 frame_s = (s32)frame;
        if (step_s < frame_s && entity->anim_frame == max_anim && (param->flags_02 & 0x40u) == 0u) {
            task->action_done = 1;
            return;
        }
        if ((frame_s % step_s) == 0) {
            entity->anim_frame = (u8)EgBoot_SelectNodeMaterialFrame(entity, (u32)entity->anim_frame);
        }
    }
}

static s32 eg_render_w8_should_trigger_hit(u8 hit_mask, s32 phase_idx) {
    if ((hit_mask & 0x80u) != 0u) {
        if (phase_idx == 0) {
            return 1;
        }
    } else if ((hit_mask & 0x40u) != 0u) {
        if (phase_idx == 1) {
            return 1;
        }
    } else if ((hit_mask & 0x20u) != 0u) {
        if (phase_idx == 2) {
            return 1;
        }
    }
    return 0;
}

static EgRenderW8HitEntry *eg_render_w8_spawn_triggered_hit(
    EgRenderW8Entity *entity,
    EgRenderW8Task *task,
    const EgRenderW8EffectParam *param,
    EgRenderW8Vec4 *hit_pos,
    u32 hit_param_a,
    u32 hit_param_b,
    s32 set_sub_flag_on_mode0
) {
    s32 host_mode = task->host_mode;
    EgRenderW8HitCallback cb = NULL;
    EgRenderW8HitEntry *hit;

    task->hit_flag = param->hit_flag_byte;
    if (host_mode == 0) {
        cb = EgField_HandleGuardHit;
    } else if (host_mode == 3) {
        cb = EgEquip_HandleAttackHitReaction;
    }

    hit = EgActor_AllocDrawPacket(
        entity,
        hit_param_a,
        (u16)(hit_param_b | (u32)param->hit_flag_byte),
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
        if (set_sub_flag_on_mode0 != 0) {
            hit->sub_flag_35 = 2u;
        }
    } else if (host_mode == 3) {
        hit->flags_03 |= 8u;
    } else if (host_mode == 2) {
        hit->flags_03 |= 4u;
    } else if (host_mode == 1) {
        hit->flags_03 |= 2u;
    }

    return hit;
}

static s32 eg_render_w8_eval_phases_timeline(
    EgRenderW8Entity *entity,
    EgRenderW8Task *task,
    const EgRenderW8EffectParam *param,
    u32 *frame_counter_ptr,
    u32 phase1_end,
    u32 phase2_end,
    u32 phase3_end,
    s32 trigger_ready,
    s32 unsigned_phase1,
    s32 *out_phase_idx,
    f32 *out_scale
) {
    const EgRenderW8PhaseParam *p1 = &param->phases[0];
    const EgRenderW8PhaseParam *p2 = &param->phases[1];
    const EgRenderW8PhaseParam *p3 = &param->phases[2];
    u32 frame = *frame_counter_ptr;
    s8 phase_flag = task->phase_flag;

    if (phase_flag == 0) {
        if (p1->dur < 0) {
            if (phase1_end <= frame) {
                *frame_counter_ptr = 0u;
                frame = 0u;
            }
            if (frame == 0u) {
                *out_scale = eg_render_w8_apply_phase_start(entity, p1);
            } else {
                f32 dt = (unsigned_phase1 != 0) ? (f32)frame : (f32)(s32)frame;
                *out_scale = eg_render_w8_eval_phase_step(entity, p1, dt, dt);
            }
            if (p1->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 0;
            return 1;
        }

        if (frame < phase1_end) {
            if (frame == 0u) {
                *out_scale = eg_render_w8_apply_phase_start(entity, p1);
            } else {
                f32 dt = (unsigned_phase1 != 0) ? (f32)frame : (f32)(s32)frame;
                *out_scale = eg_render_w8_eval_phase_step(entity, p1, dt, dt);
            }
            if (p1->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 0;
            return 1;
        }

        if (p2->dur < 0) {
            if (phase2_end <= frame) {
                *frame_counter_ptr = phase1_end;
                frame = phase1_end;
            }
            if (frame == phase1_end) {
                *out_scale = eg_render_w8_apply_phase_start(entity, p2);
            } else {
                u32 dur_diff = frame - (u32)p1->dur;
                f32 scale_dt = (unsigned_phase1 != 0) ? (f32)dur_diff : (f32)(s32)dur_diff;
                f32 alpha_dt = (f32)(frame - phase1_end);
                *out_scale = eg_render_w8_eval_phase_step(entity, p2, scale_dt, alpha_dt);
            }
            if (p2->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 1;
            return 1;
        }

        if (frame < phase2_end) {
            if (frame == phase1_end) {
                *out_scale = eg_render_w8_apply_phase_start(entity, p2);
            } else {
                u32 dur_diff = frame - (u32)p1->dur;
                f32 scale_dt = (unsigned_phase1 != 0) ? (f32)dur_diff : (f32)(s32)dur_diff;
                f32 alpha_dt = (f32)(frame - phase1_end);
                *out_scale = eg_render_w8_eval_phase_step(entity, p2, scale_dt, alpha_dt);
            }
            if (p2->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 1;
            return 1;
        }
    } else {
        if (phase_flag == 1 && frame < phase2_end) {
            *frame_counter_ptr = phase2_end;
            frame = phase2_end;
        }
    }

    if (phase2_end <= frame && frame < phase3_end) {
        if (frame == phase2_end) {
            *out_scale = eg_render_w8_apply_phase_start(entity, p3);
        } else {
            f32 dt = (f32)(frame - phase2_end);
            *out_scale = eg_render_w8_eval_phase_step(entity, p3, dt, dt);
        }
        *out_phase_idx = 2;
        if (p3->trigger_flag == 0u && trigger_ready == 1) {
            *frame_counter_ptr = phase3_end;
            frame = phase3_end;
        }
        if (frame < phase3_end) {
            return 1;
        }
    }

    return 0;
}

static void eg_render_w8_step_linear_motion(
    EgRenderW8Entity *entity,
    const EgRenderW8EffectParam *param,
    EgRenderW8LinearPayload *payload
) {
    f32 speed = param->param_70;
    f32 dx = sinf(payload->angles.y) * speed;
    f32 dy = sinf(payload->angles.x) * speed;
    f32 dz = CRT__cosf(payload->angles.y) * speed;
    u32 frame = payload->frame_counter;

    entity->pos.x += dx;
    entity->pos.y -= dy;
    entity->pos.z += dz;
    entity->pos.w = 1.0f;

    if (param->bounce_frame_74 < (s32)frame) {
        entity->pos.y -= payload->y_offset;
        payload->y_offset += param->step_6c;
    }

    payload->frame_counter = frame + 1u;
}

void EgRender_UpdateLinearProjectileEffect(EgRenderW8Entity *entity, EgRenderW8Task *task) {
    const EgRenderW8EffectParam *param = task->param;
    EgRenderW8LinearPayload *payload = &task->payload.linear;
    EgRenderW8Vec4 scale_base = g_egrender_w7_default_scale_vec;
    EgRenderW8Vec4 hit_pos = g_egrender_w7_default_scale_vec;
    f32 scale = 1.0f;
    s32 phase_idx = 0;
    s32 trigger_ready;
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;

    if (task->mode == 1) {
        task->trail_active_341 = 1u;
        if (param->trail_effect_7c != 0) {
            if (payload->frame_counter < payload->phase3_end) {
                payload->frame_counter = payload->phase3_end;
            }
            task->phase_flag = 1;
        } else if (param->loop_mode_78 == 1) {
            task->mode = 0;
            task->trail_active_341 = 0u;
        } else {
            Entity_ResetSlot((u32)(s32)task->slot_id);
            return;
        }
    }

    trigger_ready = eg_render_w8_update_phase_trigger(entity, task, 0);
    eg_render_w8_apply_rot_mode(entity, param);
    entity->rot.w = 1.0f;
    entity->pos.w = 1.0f;

    phase1_end = payload->phase1_end;
    phase2_end = payload->phase2_end;
    phase3_end = payload->phase3_end;

    if (eg_render_w8_eval_phases_timeline(
            entity,
            task,
            param,
            &payload->frame_counter,
            phase1_end,
            phase2_end,
            phase3_end,
            trigger_ready,
            0,
            &phase_idx,
            &scale
        ) == 0) {
        u32 frame = payload->frame_counter;

        if (param->trail_effect_7c != 0 && frame == phase3_end) {
            s32 effect_slot = param->trail_effect_7c - 1;
            EgRender_DispatchEffectSlot(0, 12, 0xFF, &effect_slot, entity);
        }
        task->phase_flag = 1;
        task->trail_active_341 = 1u;
        if (frame < (phase3_end + param->post_trail_frames)) {
            payload->frame_counter = frame + 1u;
        } else {
            Entity_ResetSlot((u32)(s32)task->slot_id);
        }
        return;
    }

    eg_render_w8_clamp_alpha_and_scale(entity, scale_base, scale);
    eg_render_w8_step_anim(entity, task, param, payload->frame_counter, 0);
    eg_render_w8_step_linear_motion(entity, param, payload);

    if (task->phase_flag == 1) {
        return;
    }

    hit_pos = payload->angles;
    hit_pos.z = 0.0f;
    hit_pos.w = 1.0f;

    if (eg_render_w8_should_trigger_hit(param->hit_trigger_mask, phase_idx) != 0) {
        payload->hit_handle = eg_render_w8_spawn_triggered_hit(
            entity,
            task,
            param,
            &hit_pos,
            payload->hit_param_a,
            payload->hit_param_b,
            1
        );
        return;
    }

    if (task->owner->entity_type == 5u) {
        return;
    }

    if (task->host_mode == 0) {
        u32 party_idx = g_egcore_party_status.flags & 1u;
        u8 equip_id = g_egcore_party_status.slots[party_idx].equip_id_07;
        EgRenderW8InvItem *inv = g_egscript_inventory_blocks[((u32)equip_id + 0x2BCu) * 2u + party_idx];
        EgRenderW8HitEntry *hit;

        task->hit_flag = 1u;
        hit = EgActor_AllocDrawPacket(
            entity,
            inv->param_41,
            inv->param_44,
            (u16)g_egcore_party_status.owner_slot_id,
            &entity->pos,
            &hit_pos,
            EgField_HandleGuardHit,
            (f32)param->hit_radius
        );
        payload->hit_handle = hit;
        if (hit != NULL) {
            hit->flags_03 |= 1u;
        }
    } else if (task->host_mode == 3) {
        const EgRenderW8SubParam *sub = task->sub_param;
        EgRenderW8HitEntry *hit;

        task->hit_flag = 1u;
        hit = EgActor_AllocDrawPacket(
            entity,
            sub->hit_param_15,
            sub->hit_param_16,
            sub->hit_param_0e,
            &entity->pos,
            &hit_pos,
            EgEquip_HandleAttackHitReaction,
            (f32)param->hit_radius
        );
        payload->hit_handle = hit;
        if (hit != NULL) {
            hit->flags_03 |= 8u;
            hit->sub_flag_35 = sub->flags_03;
        }
    }
}

void EgRender_UpdateDirectionalTrailEffect(EgRenderW8Entity *entity, EgRenderW8Task *task) {
    const EgRenderW8EffectParam *param = task->param;
    EgRenderW8LinearPayload *payload = &task->payload.linear;
    EgRenderW8Vec4 scale_base = g_egrender_w7_default_scale_vec;
    f32 scale = 1.0f;
    s32 phase_idx = 0;
    s32 trigger_ready;
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;

    if (task->mode == 1) {
        if (param->trail_effect_7c != 0) {
            if (payload->frame_counter < payload->phase3_end) {
                payload->frame_counter = payload->phase3_end;
            }
            task->phase_flag = 1;
        } else if (param->loop_mode_78 == 0) {
            Entity_ResetSlot((u32)(s32)task->slot_id);
            return;
        }
    }
    task->mode = 0;

    trigger_ready = eg_render_w8_update_phase_trigger(entity, task, 0);
    eg_render_w8_apply_rot_mode(entity, param);
    entity->rot.w = 1.0f;
    entity->pos.w = 1.0f;

    phase1_end = payload->phase1_end;
    phase2_end = payload->phase2_end;
    phase3_end = payload->phase3_end;

    if (eg_render_w8_eval_phases_timeline(
            entity,
            task,
            param,
            &payload->frame_counter,
            phase1_end,
            phase2_end,
            phase3_end,
            trigger_ready,
            0,
            &phase_idx,
            &scale
        ) == 0) {
        u32 frame = payload->frame_counter;

        if (param->trail_effect_7c != 0 && frame == phase3_end) {
            s32 effect_slot = param->trail_effect_7c - 1;
            EgRender_DispatchEffectSlot(0, 12, 0xFF, &effect_slot, entity);
            task->phase_flag = 1;
        }
        task->trail_active_341 = 1u;
        if (frame < (phase3_end + param->post_trail_frames)) {
            payload->frame_counter = frame + 1u;
        } else {
            Entity_ResetSlot((u32)(s32)task->slot_id);
        }
        return;
    }

    eg_render_w8_clamp_alpha_and_scale(entity, scale_base, scale);
    eg_render_w8_step_anim(entity, task, param, payload->frame_counter, 0);
    eg_render_w8_step_linear_motion(entity, param, payload);

    if (task->phase_flag == 1) {
        return;
    }

    if (eg_render_w8_should_trigger_hit(param->hit_trigger_mask, phase_idx) != 0) {
        payload->hit_handle = eg_render_w8_spawn_triggered_hit(
            entity,
            task,
            param,
            &payload->angles,
            payload->hit_param_a,
            payload->hit_param_b,
            0
        );
        return;
    }

    if (task->owner->entity_type == 5u) {
        return;
    }

    if (task->host_mode == 0) {
        u32 party_idx = g_egcore_party_status.flags & 1u;
        u8 equip_id = g_egcore_party_status.slots[party_idx].equip_id_00;
        EgRenderW8InvItem *inv = g_egscript_inventory_blocks[((u32)equip_id + 0x2BCu) * 2u + party_idx];
        EgRenderW8HitEntry *hit;

        task->hit_flag = 1u;
        hit = EgActor_AllocDrawPacket(
            entity,
            inv->param_41,
            inv->param_44,
            (u16)g_egcore_party_status.owner_slot_id,
            &entity->pos,
            &payload->angles,
            EgActor_TriggerGuardSparkEffect,
            (f32)param->hit_radius
        );
        payload->hit_handle = hit;
        if (hit != NULL) {
            hit->flags_03 |= 1u;
        }
    }
}

void EgRender_UpdateDampedVelocityEffect(EgRenderW8Entity *entity, EgRenderW8Task *task) {
    const EgRenderW8EffectParam *param = task->param;
    EgRenderW8DampedPayload *payload = &task->payload.damped;
    EgRenderW8Vec4 scale_base = g_egrender_w7_default_scale_vec;
    f32 scale = 1.0f;
    s32 phase_idx = 0;
    s32 trigger_ready;
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    f32 damp;

    trigger_ready = eg_render_w8_update_phase_trigger(entity, task, 1);
    eg_render_w8_apply_rot_mode(entity, param);
    entity->rot.w = 1.0f;
    entity->pos.w = 1.0f;

    phase1_end = payload->phase1_end;
    phase2_end = payload->phase2_end;
    phase3_end = payload->phase3_end;

    if (eg_render_w8_eval_phases_timeline(
            entity,
            task,
            param,
            &payload->frame_counter,
            phase1_end,
            phase2_end,
            phase3_end,
            trigger_ready,
            1,
            &phase_idx,
            &scale
        ) == 0 || task->mode == 1) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    eg_render_w8_clamp_alpha_and_scale(entity, scale_base, scale);
    eg_render_w8_step_anim(entity, task, param, payload->frame_counter, 1);

    vel_x = payload->vel_x;
    damp = param->step_6c;
    if (0.0f <= vel_x) {
        f32 next_vx = vel_x - damp;
        if (0.0f < next_vx) {
            vel_x = next_vx;
            payload->vel_x = next_vx;
        }
    } else {
        f32 next_vx = vel_x + damp;
        if (next_vx < 0.0f) {
            payload->vel_x = next_vx;
            vel_x = next_vx;
        }
    }

    vel_y = payload->vel_y + param->param_70;
    payload->vel_y = vel_y;

    vel_z = payload->vel_z;
    if (0.0f <= vel_z) {
        f32 next_vz = vel_z - damp;
        if (0.0f < next_vz) {
            payload->vel_z = next_vz;
        }
    } else {
        /* Original binary checks (vel_x + damp < 0.0f) before damping vel_z. */
        if ((vel_x + damp) < 0.0f) {
            payload->vel_z = vel_z + damp;
        }
    }

    payload->frame_counter += 1u;
    entity->pos.x += vel_x;
    entity->pos.y += payload->vel_y;
    entity->pos.z += payload->vel_z;

    if (task->phase_flag == 1 || task->mode == 1) {
        return;
    }

    if (eg_render_w8_should_trigger_hit(param->hit_trigger_mask, phase_idx) != 0) {
        payload->hit_handle = eg_render_w8_spawn_triggered_hit(
            entity,
            task,
            param,
            &payload->hit_pos,
            payload->hit_param_a,
            payload->hit_param_b,
            0
        );
    }
}

void EgRender_UpdateArcingScatterEffect(EgRenderW8Entity *entity, EgRenderW8Task *task) {
    const EgRenderW8EffectParam *param = task->param;
    EgRenderW8ArcingPayload *payload = &task->payload.arcing;
    EgRenderW8Vec4 scale_base = g_egrender_w7_default_scale_vec;
    f32 scale = 1.0f;
    s32 phase_idx = 0;
    s32 trigger_ready = 0;
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    f32 speed;
    u8 *asset_entry;

    if (task->owner->data_ptr == NULL) {
        task->phase_flag = 1;
        trigger_ready = 1;
    } else {
        trigger_ready = eg_render_w8_update_phase_trigger(entity, task, 0);
    }

    entity->rot.w = 1.0f;
    entity->pos.w = 1.0f;

    phase1_end = payload->phase1_end;
    phase2_end = payload->phase2_end;
    phase3_end = payload->phase3_end;

    if (eg_render_w8_eval_phases_timeline(
            entity,
            task,
            param,
            &payload->frame_counter,
            phase1_end,
            phase2_end,
            phase3_end,
            trigger_ready,
            0,
            &phase_idx,
            &scale
        ) == 0 || task->mode == 1) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    eg_render_w8_clamp_alpha_and_scale(entity, scale_base, scale);
    eg_render_w8_step_anim(entity, task, param, payload->frame_counter, 0);

    speed = param->speed_68;
    entity->pos.x += (sinf(payload->angles.y) * speed * 2.0f) / 3.0f;
    entity->pos.z += (CRT__cosf(payload->angles.y) * speed * 2.0f) / 3.0f;
    entity->pos.y -= sinf(payload->angles.x) * speed;

    if ((g_egactor_player_pos_y + 1000.0f) < entity->pos.y) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
    }

    asset_entry = g_egmenu_asset_table_b[param->asset_id_80];
    EgRender_DispatchEffectSlot(
        0,
        (s32)g_egactor_w6_dispatch_lut[asset_entry[1]],
        0xFF,
        asset_entry,
        entity
    );

    payload->frame_counter += 1u;

    if (task->phase_flag == 1) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    if (eg_render_w8_should_trigger_hit(param->hit_trigger_mask, phase_idx) != 0) {
        payload->hit_handle = eg_render_w8_spawn_triggered_hit(
            entity,
            task,
            param,
            &payload->angles,
            payload->hit_param_a,
            payload->hit_param_b,
            0
        );
    }
}
