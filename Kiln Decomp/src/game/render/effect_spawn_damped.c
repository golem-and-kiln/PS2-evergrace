#include "render/effect_spawn_damped.h"

static s32 eg_render_w9_is_type0_trigger_kind(u8 kind_byte) {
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

static s32 eg_render_w9_is_type3_trigger_spec(u8 spec_byte) {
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

static s32 eg_render_w9_update_phase_trigger(
    const EgRenderW9Entity *entity,
    EgRenderW9Task *task
) {
    EgRenderW9Entity *owner;
    u8 entity_type;

    if (task->phase_flag != 0) {
        return 0;
    }

    owner = task->owner;
    entity_type = owner->entity_type;
    if (entity_type == 0u) {
        return eg_render_w9_is_type0_trigger_kind(owner->model_info->kind_byte);
    }

    if (entity_type == 3u) {
        s16 owner_rec = owner->record_index;
        s32 trigger_ready = 0;

        if (eg_render_w9_is_type3_trigger_spec(g_egcore_model_specs[owner_rec].header_byte_08) != 0) {
            trigger_ready = 1;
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

static void eg_render_w9_apply_delta_from_owner(
    EgRenderW9Entity *entity,
    const EgRenderW9Entity *owner,
    EgRenderW9Vec4 *owner_pos
) {
    EgRenderW9Vec4 delta = eg_render_w9_vec4_sub_xyz_zero_w(owner->pos, *owner_pos);

    entity->pos = eg_render_w9_vec4_add_xyz(entity->pos, delta);
    *owner_pos = owner->pos;
}

static void eg_render_w9_follow_owner_pos(
    EgRenderW9Entity *entity,
    const EgRenderW9Task *task,
    const EgRenderW9EffectParam *param,
    EgRenderW9Vec4 *owner_pos,
    const EgRenderW9EntityData *data_ptr,
    u32 part_id,
    s16 owner_id
) {
    EgRenderW9Entity *owner;

    if (param->follow_flag_06 != 0u || part_id == 0xFDu) {
        return;
    }

    owner = task->owner;
    switch (owner->entity_type) {
        case 0u:
            if (param->target_id_03 == 0x65u) {
                EgField_ComputeBoneWorldTransform(
                    owner,
                    eg_render_w9_bone_ptr(owner, part_id),
                    &entity->pos,
                    NULL
                );
            } else if (part_id != 0xFFu && owner_id == data_ptr->id_02) {
                EgCore_EvalEntityPartTransformA(
                    owner,
                    data_ptr,
                    (s32)part_id,
                    &entity->pos,
                    NULL
                );
            } else {
                eg_render_w9_apply_delta_from_owner(entity, owner, owner_pos);
            }
            break;
        case 1u:
        case 2u:
        case 3u:
        case 4u:
        case 9u:
            if (task->phase_flag == 1) {
                break;
            }
            if (param->target_id_03 == 0x65u) {
                EgField_ComputeBoneWorldTransform(
                    owner,
                    eg_render_w9_bone_ptr(owner, part_id),
                    &entity->pos,
                    NULL
                );
            } else if (part_id != 0xFFu && owner_id == data_ptr->id_02) {
                EgCore_EvalEntityPartTransformA(
                    owner,
                    data_ptr,
                    (s32)part_id,
                    &entity->pos,
                    NULL
                );
            } else {
                eg_render_w9_apply_delta_from_owner(entity, owner, owner_pos);
            }
            break;
        case 5u:
            if (task->phase_flag == 1) {
                break;
            }
            if ((data_ptr->flags_01 & 1u) != 0u) {
                EgField_ComputeBoneWorldTransform(
                    owner,
                    eg_render_w9_bone_ptr(owner, part_id),
                    &entity->pos,
                    NULL
                );
            } else {
                eg_render_w9_apply_delta_from_owner(entity, owner, owner_pos);
            }
            break;
        case 6u:
        case 7u:
        case 8u:
        default:
            entity->pos = owner->pos;
            break;
    }
}

static s32 eg_render_w9_should_trigger_hit(u8 hit_mask, s32 phase_idx) {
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

static EgRenderW9HitEntry *eg_render_w9_spawn_triggered_hit(
    EgRenderW9Entity *entity,
    EgRenderW9Task *task,
    const EgRenderW9EffectParam *param,
    EgRenderW9Vec4 *hit_pos,
    u32 hit_param_a,
    u32 hit_param_b
) {
    s32 host_mode = task->host_mode;
    EgRenderW9HitCallback cb = NULL;
    EgRenderW9HitEntry *hit;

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
    } else if (host_mode == 3) {
        hit->flags_03 |= 8u;
    } else if (host_mode == 2) {
        hit->flags_03 |= 4u;
    } else if (host_mode == 1) {
        hit->flags_03 |= 2u;
    }

    return hit;
}

static void eg_render_w9_step_anim(
    EgRenderW9Entity *entity,
    EgRenderW9Task *task,
    const EgRenderW9EffectParam *param,
    u32 frame
) {
    const EgRenderW9EntityData *data_ptr;
    u8 max_anim;
    u32 step_u;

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

    step_u = (u32)param->anim_step_byte;
    if (step_u < frame && entity->anim_frame == max_anim && (param->flags_02 & 0x40u) == 0u) {
        task->action_done = 1;
        return;
    }
    if ((frame % step_u) == 0u) {
        entity->anim_frame = (u8)EgBoot_SelectNodeMaterialFrame(entity, (u32)entity->anim_frame);
    }
}

static f32 eg_render_w9_sample_range(f32 *max_val, f32 *min_val) {
    f32 rand_inv_scale = eg_render_w9_bits_to_f32(0x30800000u);
    f32 hi = *max_val;
    f32 lo = *min_val;

    if (hi < lo) {
        *max_val = lo;
        *min_val = hi;
        hi = lo;
        lo = *min_val;
    }

    for (;;) {
        f32 sample = hi - (((f32)rand() * hi) * rand_inv_scale);
        if (sample >= lo && sample <= hi) {
            return sample;
        }
    }
}

static f32 eg_render_w9_sample_signed_vel(f32 dir_coord, f32 range) {
    f32 rand_inv_scale = eg_render_w9_bits_to_f32(0x30800000u);
    f32 probe = range - (((f32)rand() * range) * rand_inv_scale);
    f32 mag = range - (((f32)rand() * range) * rand_inv_scale);

    if (0.0f <= dir_coord) {
        return (0.0f <= probe) ? mag : -mag;
    }
    return (0.0f <= probe) ? -mag : mag;
}

static u32 eg_render_w9_compute_damped_hit_flags(const EgRenderW9EffectParam *param) {
    u8 mask;
    u32 flags;

    if ((param->flags_02 & 8u) == 0u) {
        return 0x8000u;
    }

    mask = param->hit_trigger_mask;
    switch (mask & 0x18u) {
        case 0x00u:
            flags = 0x200u;
            break;
        case 0x08u:
            flags = 0x400u;
            break;
        case 0x10u:
            flags = 0x100u;
            break;
        case 0x18u:
            flags = 0x800u;
            break;
        default:
            flags = 2u;
            break;
    }

    switch (mask & 7u) {
        case 1u:
            flags |= 0x20u;
            break;
        case 2u:
            flags |= 0x40u;
            break;
        case 3u:
            flags |= 0x80u;
            break;
        case 4u:
            flags |= 0x10u;
            break;
        default:
            break;
    }

    return flags;
}

static s32 eg_render_w9_init_spawn_target(
    EgRenderW9Task *task,
    EgRenderW9Entity *source_entity,
    const EgRenderW9EffectParam *param,
    s32 attach_id
) {
    EgRenderW9DampedPayload *payload = &task->payload.damped;
    u8 entity_type = source_entity->entity_type;

    switch (entity_type) {
        case 0u: {
            u8 target_id = param->target_id_03;
            u32 part_id;
            EgRenderW9EntityData *data_ptr;
            s32 i;

            task->host_mode = 0;
            task->owner = &g_egfield_spawn_pos;

            if (target_id == 0xFBu || target_id == 0xFDu || target_id == 0xFFu) {
                part_id = 0xFFu;
                data_ptr = source_entity->data_ptr;
            } else if (target_id == 100u || target_id == 101u) {
                part_id = (attach_id != 10) ? (u32)attach_id : 0xFFu;
                data_ptr = source_entity->data_ptr;
            } else {
                part_id = (u32)target_id % 10u;
                data_ptr = g_egfield_equip_slots[(u32)target_id / 10u].data_ptr;
            }

            payload->part_id = part_id;
            payload->data_ptr = data_ptr;
            for (i = 0; i < EGRENDER_W9_EQUIP_SLOT_COUNT; i++) {
                if (source_entity->data_ptr == g_egfield_equip_slots[i].data_ptr) {
                    task->sub_slot_0a = (s16)i;
                    break;
                }
            }
            payload->owner_id_54 = source_entity->data_ptr->id_02;
            return 1;
        }
        case 1u:
        case 2u:
        case 3u:
        case 4u:
        case 9u: {
            u8 target_id = param->target_id_03;
            u32 part_id;

            task->owner = source_entity;
            task->host_mode = (s32)entity_type;
            payload->data_ptr = source_entity->data_ptr;
            payload->owner_id_54 = source_entity->data_ptr->id_02;

            if (target_id == 100u || target_id == 101u) {
                part_id = (u32)target_id;
            } else if (attach_id == 0xFB) {
                part_id = 0xFFu;
            } else {
                part_id = (u32)attach_id;
            }
            payload->part_id = part_id;
            return 1;
        }
        case 5u: {
            EgRenderW9Task *parent_task = &g_egmenu_tasks[source_entity->record_index];
            EgRenderW9Entity *parent_owner = parent_task->owner;
            u8 parent_type = parent_owner->entity_type;

            task->owner = source_entity;
            payload->data_ptr = source_entity->data_ptr;
            payload->owner_id_54 = source_entity->data_ptr->id_02;
            task->host_mode = (s32)parent_type;

            if (parent_type == 0u) {
                task->sub_slot_0a = parent_task->sub_slot_0a;
            } else if (parent_type == 5u) {
                EgRenderW9Task *grand_task = &g_egmenu_tasks[parent_owner->record_index];
                EgRenderW9Entity *grand_owner = grand_task->owner;
                u8 grand_type = grand_owner->entity_type;

                task->host_mode = (s32)grand_type;
                if (grand_type == 0u) {
                    task->sub_slot_0a = grand_task->sub_slot_0a;
                }
            }

            if ((source_entity->data_ptr->flags_01 & 1u) != 0u && param->target_id_03 != 0xFAu) {
                payload->part_id = 0u;
            } else {
                payload->part_id = 0xFFu;
            }
            return 1;
        }
        case 6u:
        case 7u:
        case 8u:
        default:
            return 0;
    }
}

s32 EgRender_SpawnDampedVelocityEffect(
    s32 unused0,
    s32 attach_id,
    EgRenderW9EffectParam *param,
    EgRenderW9Entity *source_entity
) {
    EgRenderW9Vec4 pos;
    EgRenderW9Vec4 rot;
    EgRenderW9Vec4 scale;
    EgRenderW9Entity *entity = NULL;
    EgRenderW9Task *task = NULL;
    EgRenderW9DampedPayload *payload = NULL;
    s32 slot_idx = -1;
    s32 pool_idx = -1;
    s32 work_idx = -1;
    void *saved_cursor = NULL;
    u8 rot_mode;
    u8 jitter_mode;
    f32 rand_inv_scale = eg_render_w9_bits_to_f32(0x30800000u);
    s32 i;

    (void)unused0;

    memset(&pos, 0, sizeof(pos));
    pos.w = 1.0f;
    memset(&rot, 0, sizeof(rot));
    rot.w = 1.0f;
    scale = g_egrender_w7_default_scale_vec;

    for (i = 0; i < EGRENDER_W9_ENTITY_COUNT; i++) {
        if (g_egmenu_task_entities[i].data_ptr == NULL &&
            g_egmenu_tasks[i].active_id != g_egequip_default_state_id) {
            slot_idx = i;
            entity = &g_egmenu_task_entities[i];
            task = &g_egmenu_tasks[i];
            break;
        }
    }

    if (slot_idx < 0) {
        return -1;
    }

    task->slot_id = (s16)slot_idx;
    task->param = param;
    payload = &task->payload.damped;

    if (eg_render_w9_init_spawn_target(task, source_entity, param, attach_id) == 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    if (param->target_id_03 == 0x65u ||
        (source_entity->entity_type == 5u && (source_entity->data_ptr->flags_01 & 1u) != 0u)) {
        EgField_ComputeBoneWorldTransform(
            task->owner,
            eg_render_w9_bone_ptr(task->owner, payload->part_id),
            &pos,
            NULL
        );
        rot = task->owner->rot;
    } else if (payload->part_id == 0xFDu) {
        pos = source_entity->pos_160;
        rot = source_entity->rot;
    } else if (payload->part_id == 0xFFu) {
        pos = task->owner->pos;
        rot = task->owner->rot;
    } else {
        EgCore_EvalEntityPartTransformA(
            task->owner,
            payload->data_ptr,
            (s32)payload->part_id,
            &pos,
            &rot
        );
    }

    payload->hit_pos = rot;

    rot_mode = (u8)(param->rot_mode_byte & 0x0Fu);
    if (rot_mode == 2u || rot_mode == 4u || rot_mode == 8u) {
        rot = g_egmenu_fx_zero_vec;
    } else if (rot_mode == 1u) {
        rot = source_entity->rot;
    } else {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    task->mode = 0;
    scale.w = 1.0f;
    pos.w = 1.0f;
    rot.w = 1.0f;
    task->reset_pending_341 = 0u;
    task->reset_flag_27 = 0u;
    task->state_20 = g_egequip_default_state_id;

    jitter_mode = (u8)(param->flags_02 & 0x30u);
    if (jitter_mode == 0x10u) {
        f32 scaled = ((f32)rand() * 360.0f) * rand_inv_scale;
        f32 angle = ((360.0f - scaled) * g_egrender_w9_pi_a) / 180.0f;
        rot.y = (g_egrender_w9_pi_a < angle) ? (angle - g_egrender_w9_two_pi_a) : angle;
    } else if (jitter_mode == 0x20u) {
        f32 scaled = ((f32)rand() * 360.0f) * rand_inv_scale;
        f32 angle = ((360.0f - scaled) * g_egrender_w9_pi_b) / 180.0f;
        rot.z = (g_egrender_w9_pi_b < angle) ? (angle - g_egrender_w9_two_pi_c) : angle;
    } else if (jitter_mode == 0x30u) {
        f32 scaled_y = ((f32)rand() * 360.0f) * rand_inv_scale;
        f32 angle_y = ((360.0f - scaled_y) * g_egrender_w9_pi_c) / 180.0f;
        f32 scaled_z = ((f32)rand() * 360.0f) * rand_inv_scale;
        f32 angle_z = ((360.0f - scaled_z) * g_egrender_w9_pi_c) / 180.0f;

        rot.y = (g_egrender_w9_pi_c < angle_y) ? (angle_y - g_egrender_w9_two_pi_b) : angle_y;
        rot.z = (g_egrender_w9_pi_c < angle_z) ? (angle_z - g_egrender_w9_two_pi_c) : angle_z;
    }

    if (task->host_mode == 0) {
        for (i = 0; i < EGRENDER_W9_RENDER_SLOT_COUNT; i++) {
            if (g_egactor_lookup_table_b[i] != -1 &&
                g_egscript_render_slot_pool[i].slot_id == (s16)(u16)param->render_slot_id) {
                pool_idx = i;
                break;
            }
        }
    } else {
        for (i = 0; i < EGRENDER_W9_RENDER_SLOT_COUNT; i++) {
            s8 lookup = g_egactor_lookup_table_b[i];
            if (lookup != -1 &&
                g_egscript_render_slot_pool[i].slot_id == (s16)(u16)param->render_slot_id &&
                (u8)lookup < 2u) {
                pool_idx = i;
                break;
            }
        }
    }

    if (pool_idx < 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    if ((g_egscript_render_slot_pool[pool_idx].flags_01 & 1u) != 0u) {
        for (i = 0; i < EGRENDER_W9_WORK_BUFFER_COUNT; i++) {
            if (g_egmenu_work_buffers[i].in_use == 0u) {
                work_idx = i;
                break;
            }
        }
        if (work_idx < 0) {
            Entity_ResetSlot((u32)(s32)entity->record_index);
            return -1;
        }
        g_egmenu_work_buffers[work_idx].in_use = 1u;
        saved_cursor = g_egcore_draw_slice_cursor;
        g_egcore_draw_slice_cursor = &g_egmenu_work_buffers[work_idx];
        task->work_buf_index = work_idx;
    }

    EgCore_InitEntitySlot(entity, &g_egscript_render_slot_pool[pool_idx], 5, &pos, &rot, &scale);

    if ((g_egscript_render_slot_pool[pool_idx].flags_01 & 1u) != 0u) {
        EgCore_UpdateModelMatrixAndQuad(entity);
        if (eg_render_w9_work_buf_in_bounds(g_egcore_draw_slice_cursor, &g_egmenu_work_buffers[work_idx]) == 0) {
            Entity_ResetSlot((u32)(s32)task->slot_id);
            return -1;
        }
        g_egcore_draw_slice_cursor = saved_cursor;
    } else {
        entity->anim_frame = entity->data_ptr->header_byte;
    }

    entity->record_index = task->slot_id;
    task->mode = 0;
    task->callback = EgRender_UpdateDampedVelocityEffect;
    task->chained_active_340 = 0u;
    task->action_done = 0;

    if ((param->flags_02 & 4u) != 0u) {
        f32 val = (f32)param->phases[0].dur;
        payload->phase1_end = (val >= 0.0f) ? (u32)val : (u32)(-val);
    } else {
        payload->phase1_end = 0u;
    }

    if ((param->flags_02 & 2u) != 0u) {
        f32 val = (f32)param->phases[1].dur;
        payload->phase2_end = (val >= 0.0f) ? (u32)val : (u32)(-val);
    } else {
        payload->phase2_end = 0u;
    }

    if ((param->flags_02 & 1u) != 0u) {
        s32 val = param->phases[2].dur;
        payload->phase3_end = (u32)(val < 0 ? -val : val);
    } else {
        payload->phase3_end = 0u;
    }

    payload->phase2_end += payload->phase1_end;
    payload->phase3_end += payload->phase2_end;
    payload->owner_pos = task->owner->pos;
    payload->frame_counter = 0u;
    payload->hit_handle = NULL;
    task->phase_flag = 0;

    if (param->offset_xz_max == 0.0f) {
        payload->offset_x = 0.0f;
    } else {
        f32 dx = eg_render_w9_sample_range(&param->offset_xz_max, &param->offset_xz_min);
        payload->offset_x = dx;
        entity->pos.x += dx;
    }

    if (param->offset_y_max == 0.0f) {
        payload->offset_y = 0.0f;
    } else {
        f32 dy = eg_render_w9_sample_range(&param->offset_y_max, &param->offset_y_min);
        payload->offset_y = dy;
        entity->pos.y += dy;
    }

    if (param->offset_xz_max == 0.0f) {
        payload->offset_z = 0.0f;
    } else {
        f32 dz = eg_render_w9_sample_range(&param->offset_xz_max, &param->offset_xz_min);
        payload->offset_z = dz;
        entity->pos.z += dz;
    }

    payload->vel_x = eg_render_w9_sample_signed_vel(payload->offset_x, param->vel_xz_range);
    payload->vel_y = eg_render_w9_sample_signed_vel(payload->offset_y, param->vel_y_range_or_step_angle);
    payload->vel_z = eg_render_w9_sample_signed_vel(payload->offset_z, param->vel_xz_range);

    payload->hit_param_b = eg_render_w9_compute_damped_hit_flags(param);
    payload->hit_param_a = (u32)param->hit_param_ce;

    return (s32)task->slot_id;
}

static f32 eg_render_w9_apply_phase_start_alpha(
    EgRenderW9Entity *entity,
    const EgRenderW9PhaseParam *phase
) {
    entity->color.x = (f32)phase->color_r;
    entity->color.y = (f32)phase->color_g;
    entity->color.z = (f32)phase->color_b;
    entity->color.w = phase->alpha_start;
    return phase->scale_start;
}

static s32 eg_render_w9_eval_orbit_timeline(
    EgRenderW9Entity *entity,
    EgRenderW9Task *task,
    const EgRenderW9EffectParam *param,
    EgRenderW9OrbitPayload *payload,
    s32 trigger_ready,
    s32 *out_phase_idx,
    f32 *out_scale
) {
    const EgRenderW9PhaseParam *p1 = &param->phases[0];
    const EgRenderW9PhaseParam *p2 = &param->phases[1];
    const EgRenderW9PhaseParam *p3 = &param->phases[2];
    u32 phase1_end = payload->phase1_end;
    u32 phase2_end = payload->phase2_end;
    u32 phase3_end = payload->phase3_end;
    u32 frame = payload->frame_counter;
    s8 phase_flag = task->phase_flag;

    if (phase_flag == 0) {
        if (p1->dur < 0) {
            if (phase1_end <= frame) {
                payload->frame_counter = 0u;
                frame = 0u;
            }
            if (frame == 0u) {
                *out_scale = eg_render_w9_apply_phase_start_alpha(entity, p1);
            } else {
                f32 dt = (f32)frame;
                f32 rate = (p1->scale_end - p1->scale_start) / (f32)p1->dur;
                *out_scale = p1->scale_start + (rate * dt);
                entity->color.w = p1->alpha_start + (p1->alpha_step * dt);
            }
            if (p1->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 0;
            return 1;
        }

        if (frame < phase1_end) {
            if (frame == 0u) {
                *out_scale = eg_render_w9_apply_phase_start_alpha(entity, p1);
            } else {
                f32 dt = (f32)frame;
                f32 rate = (p1->scale_end - p1->scale_start) / (f32)p1->dur;
                *out_scale = p1->scale_start + (rate * dt);
                entity->color.w = p1->alpha_start + (p1->alpha_step * dt);
            }
            if (p1->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 0;
            return 1;
        }

        if (p2->dur < 0) {
            if (phase2_end <= frame) {
                payload->frame_counter = phase1_end;
                frame = phase1_end;
            }
            if (frame == phase1_end) {
                *out_scale = eg_render_w9_apply_phase_start_alpha(entity, p2);
            } else {
                f32 scale_dt = (f32)(u32)(frame - (u32)p1->dur);
                f32 alpha_dt = (f32)(u32)(frame - phase1_end);
                f32 rate = (p2->scale_end - p2->scale_start) / (f32)p2->dur;
                *out_scale = p2->scale_start + (rate * scale_dt);
                entity->color.w = p2->alpha_start + (p2->alpha_step * alpha_dt);
            }
            if (p2->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 1;
            return 1;
        }

        if (frame < phase2_end) {
            if (frame == phase1_end) {
                *out_scale = eg_render_w9_apply_phase_start_alpha(entity, p2);
            } else {
                f32 scale_dt = (f32)(u32)(frame - (u32)p1->dur);
                f32 alpha_dt = (f32)(u32)(frame - phase1_end);
                f32 rate = (p2->scale_end - p2->scale_start) / (f32)p2->dur;
                *out_scale = p2->scale_start + (rate * scale_dt);
                entity->color.w = p2->alpha_start + (p2->alpha_step * alpha_dt);
            }
            if (p2->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 1;
            return 1;
        }
    } else if (phase_flag == 1 && frame < phase2_end) {
        payload->frame_counter = phase2_end;
        frame = phase2_end;
    }

    if (phase2_end <= frame && frame < phase3_end) {
        if (frame == phase2_end) {
            *out_scale = eg_render_w9_apply_phase_start_alpha(entity, p3);
        } else {
            f32 dt = (f32)(u32)(frame - phase2_end);
            f32 rate = (p3->scale_end - p3->scale_start) / (f32)p3->dur;
            *out_scale = p3->scale_start + (rate * dt);
            entity->color.w = p3->alpha_start + (p3->alpha_step * dt);
        }
        *out_phase_idx = 2;
        if (p3->trigger_flag == 0u && trigger_ready == 1) {
            payload->frame_counter = phase3_end;
            frame = phase3_end;
        }
        if (frame < phase3_end) {
            return 1;
        }
    }

    return 0;
}

void EgRender_UpdateOrbitEffect(EgRenderW9Entity *entity, EgRenderW9Task *task) {
    const EgRenderW9EffectParam *param = task->param;
    EgRenderW9OrbitPayload *payload = &task->payload.orbit;
    EgRenderW9Vec4 scale_base = g_egrender_w7_default_scale_vec;
    f32 scale = 1.0f;
    s32 phase_idx = 0;
    s32 trigger_ready;
    u8 rot_mode;
    f32 rad;
    f32 radius;
    f32 next_angle;

    trigger_ready = eg_render_w9_update_phase_trigger(entity, task);

    if (param->follow_flag_06 == 0u && payload->part_id != 0xFDu) {
        eg_render_w9_follow_owner_pos(
            entity,
            task,
            param,
            &payload->owner_pos,
            payload->data_ptr,
            payload->part_id,
            payload->owner_id_60
        );
        payload->center_pos = entity->pos;
    }

    rot_mode = (u8)(param->rot_mode_byte & 0x0Fu);
    if (rot_mode == 2u || rot_mode == 8u) {
        entity->rot = g_egmenu_fx_zero_vec;
    }
    entity->rot.w = 1.0f;
    entity->pos.w = 1.0f;

    if (eg_render_w9_eval_orbit_timeline(
            entity,
            task,
            param,
            payload,
            trigger_ready,
            &phase_idx,
            &scale
        ) == 0 || task->mode == 1) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    if (entity->color.w > 128.0f) {
        entity->color.w = 128.0f;
    }
    if (entity->color.w < 0.0f) {
        entity->color.w = 0.0f;
    }

    entity->scale = eg_render_w9_vec4_scale_xyz(scale_base, scale);
    entity->scale.w = 1.0f;

    eg_render_w9_step_anim(entity, task, param, payload->frame_counter);

    rad = payload->angle_deg * g_egrender_w9_deg_to_rad;
    radius = payload->radius;
    entity->pos.x = payload->center_pos.x + (sinf(rad) * radius);
    entity->pos.y = payload->center_pos.y - payload->y_offset;
    entity->pos.z = payload->center_pos.z + (CRT__cosf(rad) * radius);

    next_angle = payload->angle_deg + param->vel_y_range_or_step_angle;
    payload->frame_counter += 1u;
    payload->angle_deg = (f32)((s32)next_angle % 360);

    if (task->phase_flag == 1 || task->mode == 1) {
        return;
    }

    if (eg_render_w9_should_trigger_hit(param->hit_trigger_mask, phase_idx) != 0) {
        payload->hit_handle = eg_render_w9_spawn_triggered_hit(
            entity,
            task,
            param,
            &payload->hit_pos,
            payload->hit_param_a,
            payload->hit_param_b
        );
    }
}

static f32 eg_render_w9_eval_emitter_phase_step(
    EgRenderW9Vec4 *out_color,
    const EgRenderW9PhaseParam *phase,
    u8 target_r,
    u8 target_g,
    u8 target_b,
    f32 dt
) {
    f32 dur = (f32)phase->dur;
    f32 scale = phase->scale_start + (((phase->scale_end - phase->scale_start) / dur) * dt);

    out_color->x = (f32)phase->color_r + (((f32)((s32)target_r - (s32)phase->color_r) / dur) * dt);
    out_color->y = (f32)phase->color_g + (((f32)((s32)target_g - (s32)phase->color_g) / dur) * dt);
    out_color->z = (f32)phase->color_b + (((f32)((s32)target_b - (s32)phase->color_b) / dur) * dt);
    return scale;
}

static s32 eg_render_w9_eval_emitter_timeline(
    EgRenderW9Task *task,
    const EgRenderW9EffectParam *param,
    EgRenderW9EmitterPayload *payload,
    s32 trigger_ready,
    EgRenderW9Vec4 *out_color,
    s32 *out_phase_idx,
    f32 *out_scale
) {
    const EgRenderW9PhaseParam *p1 = &param->phases[0];
    const EgRenderW9PhaseParam *p2 = &param->phases[1];
    const EgRenderW9PhaseParam *p3 = &param->phases[2];
    u32 phase1_end = payload->phase1_end;
    u32 phase2_end = payload->phase2_end;
    u32 phase3_end = payload->phase3_end;
    u32 frame = payload->frame_counter;
    s8 phase_flag = task->phase_flag;

    if (phase_flag == 0) {
        if (p1->dur < 0) {
            if (phase1_end <= frame) {
                payload->frame_counter = 0u;
                frame = 0u;
            }
            if (frame == 0u) {
                *out_scale = p1->scale_start;
                out_color->x = (f32)p1->color_r;
                out_color->y = (f32)p1->color_g;
                out_color->z = (f32)p1->color_b;
            } else {
                *out_scale = eg_render_w9_eval_emitter_phase_step(
                    out_color, p1, p2->color_r, p2->color_g, p2->color_b, (f32)frame
                );
            }
            if (p1->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 0;
            return 1;
        }

        if (frame < phase1_end) {
            if (frame == 0u) {
                *out_scale = p1->scale_start;
                out_color->x = (f32)p1->color_r;
                out_color->y = (f32)p1->color_g;
                out_color->z = (f32)p1->color_b;
            } else {
                *out_scale = eg_render_w9_eval_emitter_phase_step(
                    out_color, p1, p2->color_r, p2->color_g, p2->color_b, (f32)frame
                );
            }
            if (p1->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 0;
            return 1;
        }

        if (p2->dur < 0) {
            if (phase2_end <= frame) {
                payload->frame_counter = phase1_end;
                frame = phase1_end;
            }
            if (frame == phase1_end) {
                *out_scale = p2->scale_start;
                out_color->x = (f32)p2->color_r;
                out_color->y = (f32)p2->color_g;
                out_color->z = (f32)p2->color_b;
            } else {
                *out_scale = eg_render_w9_eval_emitter_phase_step(
                    out_color, p2, p3->color_r, p3->color_g, p3->color_b, (f32)(u32)(frame - phase1_end)
                );
            }
            if (p2->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 1;
            return 1;
        }

        if (frame < phase2_end) {
            if (frame == phase1_end) {
                *out_scale = p2->scale_start;
                out_color->x = (f32)p2->color_r;
                out_color->y = (f32)p2->color_g;
                out_color->z = (f32)p2->color_b;
            } else {
                *out_scale = eg_render_w9_eval_emitter_phase_step(
                    out_color, p2, p3->color_r, p3->color_g, p3->color_b, (f32)(u32)(frame - phase1_end)
                );
            }
            if (p2->trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            *out_phase_idx = 1;
            return 1;
        }
    } else if (phase_flag == 1 && frame < phase2_end) {
        payload->frame_counter = phase2_end;
        frame = phase2_end;
    }

    if (phase2_end <= frame && frame < phase3_end) {
        if (frame == phase2_end) {
            *out_scale = p3->scale_start;
            out_color->x = (f32)p3->color_r;
            out_color->y = (f32)p3->color_g;
            out_color->z = (f32)p3->color_b;
            out_color->w = p3->alpha_start;
        } else {
            *out_scale = eg_render_w9_eval_emitter_phase_step(
                out_color, p3, 0u, 0u, 0u, (f32)(u32)(frame - phase2_end)
            );
        }
        *out_phase_idx = 2;
        if (p3->trigger_flag == 0u && trigger_ready == 1) {
            payload->frame_counter = phase3_end;
            frame = phase3_end;
        }
        if (frame < phase3_end) {
            return 1;
        }
    }

    return 0;
}

void EgRender_UpdateEmitterEffect(EgRenderW9Entity *entity, EgRenderW9Task *task) {
    const EgRenderW9EffectParam *param = task->param;
    EgRenderW9EmitterPayload *payload = &task->payload.emitter;
    EgRenderW9Vec4 color_vec;
    f32 scale = 1.0f;
    s32 phase_idx = 0;
    s32 trigger_ready;
    f32 jitter;

    memset(&color_vec, 0, sizeof(color_vec));

    trigger_ready = eg_render_w9_update_phase_trigger(entity, task);

    eg_render_w9_follow_owner_pos(
        entity,
        task,
        param,
        &payload->owner_pos,
        payload->data_ptr,
        payload->part_id,
        payload->owner_id_3c
    );

    if (eg_render_w9_eval_emitter_timeline(
            task,
            param,
            payload,
            trigger_ready,
            &color_vec,
            &phase_idx,
            &scale
        ) == 0 || task->mode == 1) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    jitter = param->jitter_68;
    if (jitter != 0.0f) {
        (void)rand();
    }

    if (param->jitter_68 == 0.0f) {
        EgCore_AllocTaskSlot64(entity, &entity->pos, NULL, &color_vec, 1u, 0u, scale);
    } else {
        f32 emit_jitter = (phase_idx == 2) ? 0.0f : param->jitter_68;
        EgRender_SpawnEmitterTask(
            entity,
            0,
            1,
            color_vec.x,
            color_vec.y,
            color_vec.z,
            scale,
            emit_jitter
        );
    }

    payload->frame_counter += 1u;

    if (task->phase_flag == 1 || task->mode == 1) {
        return;
    }

    if (eg_render_w9_should_trigger_hit(param->hit_trigger_mask, phase_idx) != 0) {
        payload->hit_handle = eg_render_w9_spawn_triggered_hit(
            entity,
            task,
            param,
            &payload->hit_pos,
            payload->hit_param_a,
            payload->hit_param_b
        );
    }
}
