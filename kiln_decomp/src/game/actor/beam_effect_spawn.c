#include "actor/beam_effect_spawn.h"

static f32 eg_actor_w10_rand_wrapped_rad(void) {
    const f32 pi = 3.1415925f;
    const f32 two_pi = 6.283185f;
    f32 deg = 360.0f - ((f32)rand() * 360.0f * EG_ACTOR_W10_RAND_INV_SCALE);
    f32 rad = (deg * pi) / 180.0f;

    if (rad > pi) {
        rad -= two_pi;
    }
    return rad;
}

static s32 eg_actor_w10_find_free_task_slot(void) {
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < EG_ACTOR_W10_TASK_COUNT; slot_idx++) {
        if (g_egmenu_task_entities[slot_idx].data_ptr == NULL &&
            g_egmenu_tasks[slot_idx].active_id != g_egequip_default_state_id) {
            return slot_idx;
        }
    }
    return -1;
}

static s32 eg_actor_w10_find_render_entry(s32 effect_id, s32 host_mode) {
    s32 entry_idx;

    if (host_mode == 0) {
        for (entry_idx = 0; entry_idx < EG_ACTOR_W10_LOOKUP_COUNT; entry_idx++) {
            if (g_egactor_lookup_table_b[entry_idx] != -1 &&
                (s32)g_egscript_render_slot_pool[entry_idx].effect_id == effect_id) {
                return entry_idx;
            }
        }
    } else {
        for (entry_idx = 0; entry_idx < EG_ACTOR_W10_LOOKUP_COUNT; entry_idx++) {
            s8 tag = g_egactor_lookup_table_b[entry_idx];

            if (tag != -1 &&
                (s32)g_egscript_render_slot_pool[entry_idx].effect_id == effect_id &&
                (u8)tag < 2u) {
                return entry_idx;
            }
        }
    }
    return -1;
}

static s32 eg_actor_w10_alloc_work_buffer(u8 **out_saved_cursor) {
    s32 work_idx;

    for (work_idx = 0; work_idx < EG_ACTOR_W10_WORK_BUFFER_COUNT; work_idx++) {
        if (g_egmenu_work_buffers[work_idx].terminator == 0u) {
            g_egmenu_work_buffers[work_idx].terminator = 1u;
            *out_saved_cursor = g_egcore_draw_slice_cursor;
            g_egcore_draw_slice_cursor = eg_actor_w10_work_buf_ptr(work_idx);
            return work_idx;
        }
    }
    return -1;
}

static u32 eg_actor_w10_build_hit_mask(u8 hit_flag) {
    u32 hi_bits = (u32)(hit_flag & 0x18u);
    u32 lo_bits = (u32)(hit_flag & 7u);
    u32 mask;

    if (hi_bits == 0x00u) {
        mask = 0x200u;
    } else if (hi_bits == 0x08u) {
        mask = 0x400u;
    } else if (hi_bits == 0x10u) {
        mask = 0x100u;
    } else if (hi_bits == 0x18u) {
        mask = 0x800u;
    } else {
        mask = 2u;
    }

    if (lo_bits == 1u) {
        mask |= 0x20u;
    } else if (lo_bits == 2u) {
        mask |= 0x40u;
    } else if (lo_bits == 3u) {
        mask |= 0x80u;
    } else if (lo_bits == 4u) {
        mask |= 0x10u;
    }
    return mask;
}

static s32 eg_actor_w10_assign_type3_sub_param(
    EgActorW10Task *task,
    EgActorW10Entity *parent_entity
) {
    u8 kind = parent_entity->model_info->kind_byte;
    u8 *bone_table = parent_entity->data_ptr->bone_table;

    if (kind == 0xCu) {
        task->sub_param = bone_table + 0x80;
    } else if (kind == 0xDu) {
        task->sub_param = bone_table + 0x98;
    } else if (kind == 0xEu) {
        task->sub_param = bone_table + 0xB0;
    } else if (kind == 0xFu) {
        task->sub_param = bone_table + 0xC8;
    } else {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return 0;
    }
    return 1;
}

static s32 eg_actor_w10_setup_child_host(
    EgActorW10Task *task,
    EgActorW10Entity *parent_entity,
    const EgActorW10BeamParam *param,
    EgActorW10EntityData **out_data_ptr,
    s16 *out_data_id_16,
    s32 *out_data_id_32
) {
    EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
    EgActorW10Task *owner_task = &g_egmenu_tasks[parent_entity->slot_id];
    EgActorW10Entity *grandparent = owner_task->owner;
    u8 gp_type = grandparent->entity_type;

    task->owner = parent_entity;
    *out_data_ptr = data_ptr;
    if (out_data_id_16 != NULL) {
        *out_data_id_16 = data_ptr->id;
    }
    if (out_data_id_32 != NULL) {
        *out_data_id_32 = (s32)data_ptr->id;
    }
    task->host_mode = (s32)gp_type;

    if (gp_type == 0u) {
        task->target_id = owner_task->target_id;
    } else if (gp_type == 5u) {
        EgActorW10Task *gp_task = &g_egmenu_tasks[grandparent->slot_id];
        EgActorW10Entity *ggp = gp_task->owner;
        u8 ggp_type = ggp->entity_type;

        task->host_mode = (s32)ggp_type;
        if (ggp_type == 0u) {
            task->target_id = gp_task->target_id;
        }
    }

    if ((parent_entity->data_ptr->flags_01 & 1u) != 0u && param->tag_03 != 0xFAu) {
        return 0;
    }
    return 0xFF;
}

static s32 eg_actor_w10_setup_rot_and_jitter(
    EgActorW10Vec4 *rot_vec,
    const EgActorW10Entity *parent_entity,
    const EgActorW10BeamParam *param
) {
    u8 rot_sel = (u8)(param->flags_05 & 0xFu);
    u8 jitter_mode = (u8)(param->flags_02 & 0x30u);

    if (rot_sel == 2u || rot_sel == 4u || rot_sel == 8u) {
        *rot_vec = g_egmenu_fx_zero_vec;
    } else if (rot_sel == 1u) {
        *rot_vec = parent_entity->rot;
    } else {
        return 0;
    }

    rot_vec->w = 1.0f;

    if (jitter_mode == 0x10u) {
        rot_vec->y = eg_actor_w10_rand_wrapped_rad();
    } else if (jitter_mode == 0x20u) {
        rot_vec->z = eg_actor_w10_rand_wrapped_rad();
    } else if (jitter_mode == 0x30u) {
        rot_vec->y = eg_actor_w10_rand_wrapped_rad();
        rot_vec->z = eg_actor_w10_rand_wrapped_rad();
    }
    return 1;
}

static s32 eg_actor_w10_prepare_render_entity(
    EgActorW10Entity *free_entity,
    EgActorW10Task *task,
    const EgActorW10BeamParam *param,
    EgActorW10Vec4 *spawn_pos,
    EgActorW10Vec4 *rot_vec,
    EgActorW10Vec4 *scale_vec,
    s32 reset_from_entity_on_work_fail
) {
    s32 entry_idx = eg_actor_w10_find_render_entry((s32)param->effect_id_04, task->host_mode);
    s32 work_idx = 0;
    u8 *saved_cursor = NULL;
    u8 flags_01;

    if (entry_idx < 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return 0;
    }

    flags_01 = g_egscript_render_slot_pool[entry_idx].flags_01;
    if ((flags_01 & 1u) != 0u) {
        work_idx = eg_actor_w10_alloc_work_buffer(&saved_cursor);
        if (work_idx < 0) {
            if (reset_from_entity_on_work_fail != 0) {
                Entity_ResetSlot((u32)(s32)free_entity->slot_id);
            } else {
                Entity_ResetSlot((u32)(s32)task->slot_id);
            }
            return 0;
        }
        task->work_buf_id = work_idx;
    }

    EgCore_InitEntitySlot(free_entity, &g_egscript_render_slot_pool[entry_idx], 5, spawn_pos, rot_vec, scale_vec);

    if ((g_egscript_render_slot_pool[entry_idx].flags_01 & 1u) != 0u) {
        EgCore_UpdateModelMatrixAndQuad(free_entity);
        if (eg_actor_w10_cursor_within_work_buf(g_egcore_draw_slice_cursor, work_idx) == 0) {
            Entity_ResetSlot((u32)(s32)task->slot_id);
            return 0;
        }
        g_egcore_draw_slice_cursor = saved_cursor;
    } else {
        free_entity->anim_frame = free_entity->data_ptr->header_byte;
    }

    return 1;
}

static s32 eg_actor_w10_update_ready_flag(
    EgActorW10Entity *entity,
    EgActorW10Task *task,
    s32 *out_should_reset
) {
    s32 ready_flag = 0;
    EgActorW10Entity *owner;
    u8 owner_type;

    *out_should_reset = 0;
    if (task->phase_flag != 0) {
        return 0;
    }

    owner = task->owner;
    owner_type = owner->entity_type;

    if (owner_type == 0u) {
        u8 kind = owner->model_info->kind_byte;

        if ((u8)(kind - 6u) < 2u ||
            kind == 4u || kind == 5u ||
            (kind >= 0xAu && kind <= 0xDu) ||
            kind == 0x11u) {
            ready_flag = 1;
        }
    } else if (owner_type == 3u) {
        s16 spec_idx = owner->slot_id;
        u8 spec_byte = g_egcore_model_specs[spec_idx].header_byte_08;

        if (spec_byte == 9u ||
            (spec_byte >= 0x10u && spec_byte <= 0x14u) ||
            (spec_byte >= 0x17u && spec_byte <= 0x1Bu)) {
            ready_flag = 1;
        }
        if (g_egcore_model_specs[spec_idx].active_id == g_egequip_default_state_id) {
            ready_flag = 1;
            task->phase_flag = 1;
        }
    } else if (owner_type == 5u) {
        s16 parent_slot = owner->slot_id;
        EgActorW10Task *parent_task = &g_egmenu_tasks[parent_slot];
        s32 threshold;

        if (parent_task->phase_flag == 1) {
            *out_should_reset = 1;
            return 0;
        }
        threshold = (parent_slot < entity->slot_id)
            ? g_egequip_default_state_id
            : (g_egequip_default_state_id - 1);
        if (parent_task->active_id == threshold) {
            ready_flag = 1;
            task->phase_flag = 1;
        }
    }

    return ready_flag;
}

static void eg_actor_w10_apply_owner_delta_pos(
    EgActorW10Entity *entity,
    EgActorW10AttachedBeamPayload *payload,
    EgActorW10Entity *owner
) {
    EgActorW10Vec4 delta = eg_actor_w10_vec4_sub_xyz(owner->pos, payload->base_pos);

    entity->pos = eg_actor_w10_vec4_add_xyz(entity->pos, delta);
    payload->base_pos = owner->pos;
}

static void eg_actor_w10_follow_owner_pos(
    EgActorW10Entity *entity,
    EgActorW10Task *task,
    const EgActorW10BeamParam *param
) {
    EgActorW10AttachedBeamPayload *payload = &task->payload.attached_beam;
    s32 part_id;
    EgActorW10Entity *owner;

    if (param->lock_pos_flag != 0u) {
        return;
    }

    part_id = payload->part_id;
    if (part_id == 0xFD) {
        return;
    }

    owner = task->owner;
    switch (owner->entity_type) {
    case 0:
        if (param->tag_03 == 0x65u) {
            u8 *bone_ptr = owner->model_info->bone_data + (part_id * 0xC0);
            EgField_ComputeBoneWorldTransform(owner, bone_ptr, &entity->pos, NULL);
        } else if (part_id != 0xFF && payload->data_id == (s32)payload->data_ptr->id) {
            EgCore_EvalEntityPartTransformA(owner, payload->data_ptr, part_id, &entity->pos, NULL);
        } else {
            eg_actor_w10_apply_owner_delta_pos(entity, payload, owner);
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
        if (task->phase_flag == 1) {
            break;
        }
        if (param->tag_03 == 0x65u) {
            u8 *bone_ptr = owner->model_info->bone_data + (part_id * 0xC0);
            EgField_ComputeBoneWorldTransform(owner, bone_ptr, &entity->pos, NULL);
        } else if (part_id != 0xFF && payload->data_id == (s32)payload->data_ptr->id) {
            EgCore_EvalEntityPartTransformA(owner, payload->data_ptr, part_id, &entity->pos, NULL);
        } else {
            eg_actor_w10_apply_owner_delta_pos(entity, payload, owner);
        }
        break;
    case 5:
        if (task->phase_flag == 1) {
            break;
        }
        if ((payload->data_ptr->flags_01 & 1u) != 0u) {
            u8 *bone_ptr = owner->model_info->bone_data + (part_id * 0xC0);
            EgField_ComputeBoneWorldTransform(owner, bone_ptr, &entity->pos, NULL);
        } else {
            eg_actor_w10_apply_owner_delta_pos(entity, payload, owner);
        }
        break;
    case 6:
    case 7:
    case 8:
    default:
        entity->pos = owner->pos;
        break;
    }
}

static f32 eg_actor_w10_eval_phase_curve(
    EgActorW10Entity *entity,
    const EgActorW10BeamParam *param,
    s32 color_override_flag,
    u32 frame,
    u32 phase_start,
    u32 scale_base_frame,
    s32 dur,
    f32 scale_start,
    f32 scale_end,
    f32 alpha_start,
    f32 alpha_step
) {
    if (frame == phase_start) {
        if (color_override_flag != 0) {
            entity->color.x = 255.0f;
            entity->color.y = 255.0f;
            entity->color.z = 255.0f;
        } else {
            entity->color.x = (f32)param->color_r;
            entity->color.y = (f32)param->color_g;
            entity->color.z = (f32)param->color_b;
        }
        entity->color.w = alpha_start;
        return scale_start;
    }

    {
        u32 scale_dt = frame - scale_base_frame;
        u32 alpha_dt = frame - phase_start;
        f32 scale = scale_start + (((scale_end - scale_start) / (f32)dur) * (f32)scale_dt);

        entity->color.w = alpha_start + (alpha_step * (f32)alpha_dt);
        return scale;
    }
}

static void eg_actor_w10_step_attached_anim(
    EgActorW10Entity *entity,
    EgActorW10Task *task,
    const EgActorW10BeamParam *param,
    u32 frame
) {
    u8 step_interval;

    if (task->action_done != 0) {
        return;
    }
    step_interval = param->anim_step_byte;
    if (step_interval == 0u) {
        return;
    }

    if ((entity->data_ptr->flags_01 & 1u) != 0u) {
        s32 mode = ((param->flags_02 & 0x40u) != 0u) ? 1 : 0;
        s32 res = EgField_CancelActiveEntityAction(entity, mode);

        if (mode == 0 && res == 1) {
            task->action_done = 1;
        }
        return;
    }

    if (entity->data_ptr->header_byte >= 2u) {
        if ((u32)step_interval < frame &&
            entity->anim_frame == entity->data_ptr->header_byte &&
            (param->flags_02 & 0x40u) == 0u) {
            task->action_done = 1;
            return;
        }
        if ((frame % (u32)step_interval) == 0u) {
            entity->anim_frame = (u8)EgBoot_SelectNodeMaterialFrame(entity, (u32)entity->anim_frame);
        }
    }
}

static void eg_actor_w10_spawn_attached_hit(
    EgActorW10Entity *entity,
    EgActorW10Task *task,
    const EgActorW10BeamParam *param,
    s32 phase_idx
) {
    EgActorW10AttachedBeamPayload *payload = &task->payload.attached_beam;
    u8 hit_mask = param->hit_flag_c8;
    s32 trigger = 0;
    s32 host_mode;
    EgActorW10HitCallback cb = NULL;
    EgActorW10HitEntry *hit;

    if ((hit_mask & 0x80u) != 0u && phase_idx == 0) {
        trigger = 1;
    } else if ((hit_mask & 0x40u) != 0u && phase_idx == 1) {
        trigger = 1;
    } else if ((hit_mask & 0x20u) != 0u && phase_idx == 2) {
        trigger = 1;
    }

    if (trigger == 0) {
        return;
    }

    task->hit_flag = param->hit_flag_byte;
    host_mode = task->host_mode;

    if (host_mode == 0) {
        cb = EgField_HandleGuardHit;
    } else if (host_mode == 3) {
        f32 dx = g_egfield_spawn_pos.pos.x - entity->pos.x;
        f32 dy = g_egfield_spawn_pos.pos.y - entity->pos.y;
        f32 dz = g_egfield_spawn_pos.pos.z - entity->pos.z;
        f32 horiz = sqrtf((dx * dx) + (dz * dz));

        payload->hit_pos.x = -atan2f(dy, horiz);
        payload->hit_pos.y = atan2f(dx, dz);
        payload->hit_pos.z = 0.0f;
        payload->hit_pos.w = 1.0f;
        cb = EgEquip_HandleAttackHitReaction;
    }

    hit = EgActor_AllocDrawPacket(
        entity,
        payload->hit_param_18,
        (u16)(payload->hit_mask_1c | (u32)param->hit_flag_byte),
        param->hit_param_cc,
        &entity->pos,
        &payload->hit_pos,
        cb,
        (f32)param->hit_radius
    );
    payload->hit_handle = hit;

    if (hit == NULL) {
        return;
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
}

s32 EgActor_SpawnAttachedBeamEffect(
    s32 unused_id,
    s32 part_id,
    EgActorW10BeamParam *param,
    EgActorW10Entity *parent_entity
) {
    EgActorW10Vec4 spawn_pos;
    EgActorW10Vec4 rot_vec;
    EgActorW10Vec4 scale_vec = g_egrender_w7_default_scale_vec;
    s32 slot_idx;
    EgActorW10Entity *free_entity;
    EgActorW10Task *task;
    EgActorW10AttachedBeamPayload *payload;
    s32 resolved_part;
    u8 flags_02;

    (void)unused_id;

    memset(&spawn_pos, 0, sizeof(spawn_pos));
    spawn_pos.w = 1.0f;
    memset(&rot_vec, 0, sizeof(rot_vec));
    rot_vec.w = 1.0f;

    slot_idx = eg_actor_w10_find_free_task_slot();
    if (slot_idx < 0) {
        return -1;
    }

    free_entity = &g_egmenu_task_entities[slot_idx];
    task = &g_egmenu_tasks[slot_idx];
    payload = &task->payload.attached_beam;
    task->slot_id = (s16)slot_idx;
    task->param = param;

    switch (parent_entity->entity_type) {
    case 0: {
        u8 tag = param->tag_03;
        EgActorW10SubSlot *slot_table = (parent_entity == eg_actor_w10_spawn_pos_as_entity())
            ? g_egfield_equip_slots
            : g_egmenu_alt_sub_entities;
        s32 eq_idx;

        task->owner = parent_entity;
        task->host_mode = 0;
        if (tag == 0xFBu || tag == 0xFFu) {
            EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
            resolved_part = 0xFF;
            payload->part_id = 0xFF;
            payload->data_ptr = data_ptr;
            payload->data_id = (s32)data_ptr->id;
        } else if (tag == 0xFDu) {
            EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
            resolved_part = 0xFD;
            payload->part_id = 0xFD;
            payload->data_ptr = data_ptr;
            payload->data_id = (s32)data_ptr->id;
        } else if (tag == 0x64u || tag == 0x65u) {
            EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
            resolved_part = (part_id == 0xFB) ? 0xFF : part_id;
            payload->part_id = resolved_part;
            payload->data_ptr = data_ptr;
            payload->data_id = (s32)data_ptr->id;
        } else {
            u32 slot_eq = (u32)tag / 10u;
            EgActorW10EntityData *eq_data = slot_table[slot_eq].data_ptr;

            resolved_part = (s32)((u32)tag % 10u);
            payload->part_id = resolved_part;
            payload->data_ptr = eq_data;
            payload->data_id = (s32)eq_data->id;
        }

        for (eq_idx = 0; eq_idx < EG_ACTOR_W10_EQUIP_SLOT_COUNT; eq_idx++) {
            if (slot_table[eq_idx].data_ptr == parent_entity->data_ptr) {
                task->target_id = (s16)eq_idx;
                break;
            }
        }
        payload->data_id = (s32)parent_entity->data_ptr->id;
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 9: {
        EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
        u8 tag = param->tag_03;

        task->owner = parent_entity;
        task->host_mode = (s32)parent_entity->entity_type;
        payload->data_ptr = data_ptr;
        payload->data_id = (s32)data_ptr->id;
        if (tag == 0x64u || tag == 0x65u) {
            resolved_part = (part_id == 0xFB) ? 0xFF : part_id;
        } else {
            resolved_part = (s32)tag;
        }
        payload->part_id = resolved_part;
        break;
    }
    case 5:
        resolved_part = eg_actor_w10_setup_child_host(
            task, parent_entity, param, &payload->data_ptr, NULL, &payload->data_id);
        payload->part_id = resolved_part;
        break;
    case 6:
    case 7:
    case 8:
    default:
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    if (param->tag_03 == 0x65u ||
        (parent_entity->entity_type == 5u && (parent_entity->data_ptr->flags_01 & 1u) != 0u)) {
        u8 *bone_ptr = task->owner->model_info->bone_data + (resolved_part * 0xC0);

        EgField_ComputeBoneWorldTransform(task->owner, bone_ptr, &spawn_pos, NULL);
        rot_vec = parent_entity->rot;
    } else if (resolved_part == 0xFD) {
        spawn_pos = parent_entity->push_work;
        rot_vec = parent_entity->rot;
    } else if (resolved_part == 0xFF) {
        spawn_pos = parent_entity->pos;
        rot_vec = parent_entity->rot;
    } else {
        EgCore_EvalEntityPartTransformA(task->owner, payload->data_ptr, resolved_part, &spawn_pos, &rot_vec);
    }

    payload->hit_pos = rot_vec;

    if (eg_actor_w10_setup_rot_and_jitter(&rot_vec, parent_entity, param) == 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    task->state_id = 0;
    scale_vec.w = 1.0f;
    spawn_pos.w = 1.0f;
    rot_vec.w = 1.0f;
    task->reset_pending_341 = 0u;
    task->locked = 0u;
    task->chained_active_340 = 0u;
    task->alloc_tag = g_egequip_default_state_id;

    if (eg_actor_w10_prepare_render_entity(
            free_entity, task, param, &spawn_pos, &rot_vec, &scale_vec, 1) == 0) {
        return -1;
    }

    free_entity->slot_id = task->slot_id;
    task->state_id = 0;
    task->callback = EgActor_UpdateAttachedBeamEffect;
    task->action_done = 0;

    flags_02 = param->flags_02;
    payload->phase1_end_frame = ((flags_02 & 4u) != 0u)
        ? (u32)((param->phase1_dur < 0) ? -param->phase1_dur : param->phase1_dur)
        : 0u;
    payload->phase2_end_frame = ((flags_02 & 2u) != 0u)
        ? (u32)((param->phase2_dur < 0) ? -param->phase2_dur : param->phase2_dur)
        : 0u;
    payload->phase3_end_frame = ((flags_02 & 1u) != 0u)
        ? (u32)((param->phase3_dur < 0) ? -param->phase3_dur : param->phase3_dur)
        : 0u;
    payload->phase2_end_frame += payload->phase1_end_frame;
    payload->phase3_end_frame += payload->phase2_end_frame;

    payload->base_pos = task->owner->pos;
    payload->frame_counter = 0u;
    payload->hit_handle = NULL;
    task->phase_flag = 0;
    payload->color_override_flag = 0;

    if (g_egequip_reward_table == 9 &&
        task->host_mode == 0 &&
        eg_actor_w10_param_word_68(param) == 1) {
        payload->color_override_flag = 1;
    }

    if ((flags_02 & 8u) != 0u) {
        payload->hit_mask_1c = eg_actor_w10_build_hit_mask(param->hit_flag_c8);
    } else {
        payload->hit_mask_1c = 0x8000u;
    }
    payload->hit_param_18 = (u32)param->param_ce;

    return (s32)task->slot_id;
}

void EgActor_UpdateAttachedBeamEffect(EgActorW10Entity *entity, EgActorW10Task *task) {
    EgActorW10Vec4 scale_base = g_egrender_w7_default_scale_vec;
    EgActorW10Vec4 pos_a;
    EgActorW10Vec4 rot_a;
    EgActorW10BeamParam *param = eg_actor_w10_task_beam_param(task);
    EgActorW10AttachedBeamPayload *payload = &task->payload.attached_beam;
    f32 scale = 1.0f;
    s32 ready_flag;
    s32 should_reset = 0;
    s32 phase_idx = 0;
    u8 rot_sel;
    u32 frame;
    u32 p1_end;
    u32 p2_end;
    u32 p3_end;
    s32 enter_phase3 = 0;

    memset(&pos_a, 0, sizeof(pos_a));
    pos_a.w = 1.0f;
    memset(&rot_a, 0, sizeof(rot_a));
    rot_a.w = 1.0f;

    ready_flag = eg_actor_w10_update_ready_flag(entity, task, &should_reset);
    if (should_reset != 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    eg_actor_w10_follow_owner_pos(entity, task, param);

    rot_sel = (u8)(param->flags_05 & 0xFu);
    if (rot_sel == 2u || rot_sel == 8u) {
        entity->rot = g_egmenu_fx_zero_vec;
    }
    entity->rot.w = 1.0f;
    entity->pos.w = 1.0f;

    frame = payload->frame_counter;
    p1_end = payload->phase1_end_frame;
    p2_end = payload->phase2_end_frame;
    p3_end = payload->phase3_end_frame;

    if (task->phase_flag == 0) {
        if (param->phase1_dur < 0) {
            if (p1_end <= frame) {
                payload->frame_counter = 0u;
                frame = 0u;
            }
            scale = eg_actor_w10_eval_phase_curve(
                entity, param, payload->color_override_flag, frame, 0u, 0u,
                param->phase1_dur, param->phase1_scale_start, param->phase1_scale_end,
                param->phase1_alpha_start, param->phase1_alpha_step);
            if (param->phase1_trigger_flag != 0u && ready_flag == 1) {
                task->phase_flag = 1;
            }
            phase_idx = 0;
        } else if (frame < p1_end) {
            scale = eg_actor_w10_eval_phase_curve(
                entity, param, payload->color_override_flag, frame, 0u, 0u,
                param->phase1_dur, param->phase1_scale_start, param->phase1_scale_end,
                param->phase1_alpha_start, param->phase1_alpha_step);
            if (param->phase1_trigger_flag != 0u && ready_flag == 1) {
                task->phase_flag = 1;
            }
            phase_idx = 0;
        } else if (param->phase2_dur < 0) {
            if (p2_end <= frame) {
                payload->frame_counter = p1_end;
                frame = p1_end;
            }
            scale = eg_actor_w10_eval_phase_curve(
                entity, param, payload->color_override_flag, frame, p1_end, (u32)param->phase1_dur,
                param->phase2_dur, param->phase2_scale_start, param->phase2_scale_end,
                param->phase2_alpha_start, param->phase2_alpha_step);
            if (param->phase2_trigger_flag != 0u && ready_flag == 1) {
                task->phase_flag = 1;
            }
            phase_idx = 1;
        } else if (frame < p2_end) {
            scale = eg_actor_w10_eval_phase_curve(
                entity, param, payload->color_override_flag, frame, p1_end, (u32)param->phase1_dur,
                param->phase2_dur, param->phase2_scale_start, param->phase2_scale_end,
                param->phase2_alpha_start, param->phase2_alpha_step);
            if (param->phase2_trigger_flag != 0u && ready_flag == 1) {
                task->phase_flag = 1;
            }
            phase_idx = 1;
        } else {
            enter_phase3 = 1;
        }
    } else {
        enter_phase3 = 1;
    }

    if (enter_phase3 != 0) {
        if (task->phase_flag == 1 && frame < p2_end) {
            payload->frame_counter = p2_end;
            frame = p2_end;
        }
        if (frame >= p2_end) {
            if (frame >= p3_end) {
                Entity_ResetSlot((u32)(s32)task->slot_id);
                return;
            }
            scale = eg_actor_w10_eval_phase_curve(
                entity, param, payload->color_override_flag, frame, p2_end, p2_end,
                param->phase3_dur, param->phase3_scale_start, param->phase3_scale_end,
                param->phase3_alpha_start, param->phase3_alpha_step);
            phase_idx = 2;
            if (param->phase3_trigger_flag == 0u && ready_flag == 1) {
                payload->frame_counter = p3_end;
                frame = p3_end;
            }
        }
    }

    if (frame >= p3_end || task->state_id == 1) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    if (entity->color.w > 128.0f) {
        entity->color.w = 128.0f;
    } else if (entity->color.w < 0.0f) {
        entity->color.w = 0.0f;
    }

    entity->scale = eg_actor_w10_vec4_scale_xyz(scale_base, scale);
    entity->scale.w = 1.0f;

    eg_actor_w10_step_attached_anim(entity, task, param, frame);

    if (param->rot_sync_flag == 1) {
        if (param->tag_03 != 0x65u && payload->part_id != 0xFF) {
            EgCore_EvalEntityPartTransformA(task->owner, payload->data_ptr, payload->part_id, &pos_a, &rot_a);
        }
        entity->rot.x = rot_a.x;
        entity->rot.y = task->owner->rot.y;
    }

    payload->frame_counter = frame + 1u;
    if (task->phase_flag == 1) {
        return;
    }

    eg_actor_w10_spawn_attached_hit(entity, task, param, phase_idx);
}

s32 EgActor_SpawnBeamSweepEffect(
    s32 unused_id,
    s32 part_id,
    EgActorW10BeamParam *param,
    EgActorW10Entity *parent_entity
) {
    EgActorW10Vec4 spawn_pos;
    EgActorW10Vec4 rot_vec;
    EgActorW10Vec4 scale_vec = g_egrender_w7_default_scale_vec;
    s32 slot_idx;
    EgActorW10Entity *free_entity;
    EgActorW10Task *task;
    EgActorW10BeamSweepPayload *payload;
    s32 resolved_part;
    u8 flags_02;

    (void)unused_id;

    memset(&spawn_pos, 0, sizeof(spawn_pos));
    spawn_pos.w = 1.0f;
    memset(&rot_vec, 0, sizeof(rot_vec));
    rot_vec.w = 1.0f;

    slot_idx = eg_actor_w10_find_free_task_slot();
    if (slot_idx < 0) {
        return -1;
    }

    free_entity = &g_egmenu_task_entities[slot_idx];
    task = &g_egmenu_tasks[slot_idx];
    payload = &task->payload.beam_sweep;
    task->slot_id = (s16)slot_idx;
    task->param = param;

    switch (parent_entity->entity_type) {
    case 0: {
        u8 tag = param->tag_03;
        s32 eq_idx;

        task->host_mode = 0;
        task->owner = eg_actor_w10_spawn_pos_as_entity();
        if (tag == 0xFBu || tag == 0xFFu) {
            EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
            resolved_part = 0xFF;
            payload->part_id = 0xFF;
            payload->data_ptr = data_ptr;
            payload->data_id = data_ptr->id;
        } else if (tag == 0xFDu) {
            EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
            resolved_part = 0xFD;
            payload->part_id = 0xFD;
            payload->data_ptr = data_ptr;
            payload->data_id = data_ptr->id;
        } else if (tag == 0x64u || tag == 0x65u) {
            EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
            resolved_part = (part_id == 0xA) ? 0xFF : part_id;
            payload->part_id = resolved_part;
            payload->data_ptr = data_ptr;
            payload->data_id = data_ptr->id;
        } else {
            u32 slot_eq = (u32)tag / 10u;
            EgActorW10EntityData *eq_data = g_egfield_equip_slots[slot_eq].data_ptr;

            resolved_part = (s32)((u32)tag % 10u);
            payload->part_id = resolved_part;
            payload->data_ptr = eq_data;
            payload->data_id = eq_data->id;
        }

        for (eq_idx = 0; eq_idx < EG_ACTOR_W10_EQUIP_SLOT_COUNT; eq_idx++) {
            if (g_egfield_equip_slots[eq_idx].data_ptr == parent_entity->data_ptr) {
                task->target_id = (s16)eq_idx;
                break;
            }
        }
        payload->data_id = parent_entity->data_ptr->id;
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 9: {
        EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
        u8 tag = param->tag_03;

        task->owner = parent_entity;
        task->host_mode = (s32)parent_entity->entity_type;
        payload->data_ptr = data_ptr;
        payload->data_id = data_ptr->id;
        if (tag == 0x64u || tag == 0x65u) {
            resolved_part = (part_id == 0xFB) ? 0xFF : part_id;
        } else {
            resolved_part = (s32)tag;
        }
        payload->part_id = resolved_part;
        break;
    }
    case 5:
        resolved_part = eg_actor_w10_setup_child_host(
            task, parent_entity, param, &payload->data_ptr, &payload->data_id, NULL);
        payload->part_id = resolved_part;
        break;
    case 6:
    case 7:
    case 8:
    default:
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    if (param->tag_03 == 0x65u ||
        (parent_entity->entity_type == 5u && (parent_entity->data_ptr->flags_01 & 1u) != 0u)) {
        u8 *bone_ptr = task->owner->model_info->bone_data + (resolved_part * 0xC0);

        EgField_ComputeBoneWorldTransform(task->owner, bone_ptr, &free_entity->pos, NULL);
    } else if (resolved_part == 0xFD) {
        spawn_pos = parent_entity->push_work;
        rot_vec = parent_entity->rot;
    } else if (resolved_part == 0xFF) {
        spawn_pos = parent_entity->pos;
    } else {
        EgCore_EvalEntityPartTransformA(task->owner, payload->data_ptr, resolved_part, &spawn_pos, NULL);
    }

    payload->hit_pos = rot_vec;

    if (eg_actor_w10_setup_rot_and_jitter(&rot_vec, parent_entity, param) == 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    task->state_id = 0;
    scale_vec.w = 1.0f;
    spawn_pos.w = 1.0f;
    rot_vec.w = 1.0f;
    task->reset_pending_341 = 0u;
    task->locked = 0u;
    task->alloc_tag = g_egequip_default_state_id;

    if (eg_actor_w10_prepare_render_entity(
            free_entity, task, param, &spawn_pos, &rot_vec, &scale_vec, 1) == 0) {
        return -1;
    }

    free_entity->slot_id = task->slot_id;
    task->state_id = 0;
    task->chained_active_340 = 1u;
    task->action_done = 0;
    task->callback = g_egactor_w10_callback_2ebe44;

    flags_02 = param->flags_02;
    payload->phase1_end_frame = ((flags_02 & 4u) != 0u) ? (u32)param->phase1_dur : 0u;
    payload->phase2_end_frame = ((flags_02 & 2u) != 0u) ? (u32)param->phase2_dur : 0u;
    payload->phase3_end_frame = ((flags_02 & 1u) != 0u) ? (u32)param->phase3_dur : 0u;
    payload->phase2_end_frame += payload->phase1_end_frame;
    payload->phase3_end_frame += payload->phase2_end_frame;

    payload->base_pos = task->owner->pos;
    payload->hit_handle = NULL;
    payload->frame_counter = 0u;
    task->phase_flag = 0;
    payload->move_mode = 1;
    payload->yaw = parent_entity->rot.y;
    payload->zero_10 = 0u;
    free_entity->pos.y -= 250.0f;

    if (parent_entity->entity_type == 3u) {
        if (eg_actor_w10_assign_type3_sub_param(task, parent_entity) == 0) {
            return -1;
        }
    }

    if ((flags_02 & 8u) != 0u) {
        payload->hit_param_74 = eg_actor_w10_build_hit_mask(param->hit_flag_c8);
    } else {
        payload->hit_param_74 = 0x8000u;
    }
    payload->hit_param_70 = (u32)param->param_ce;

    return (s32)task->slot_id;
}

s32 EgActor_SpawnChainedBeamEffect(
    s32 unused_id,
    s32 part_id,
    EgActorW10BeamParam *param,
    EgActorW10Entity *parent_entity
) {
    EgActorW10Vec4 spawn_pos;
    EgActorW10Vec4 rot_vec;
    EgActorW10Vec4 saved_rot;
    EgActorW10Vec4 scale_vec = g_egrender_w7_default_scale_vec;
    s32 slot_idx;
    EgActorW10Entity *free_entity;
    EgActorW10Task *task;
    EgActorW10ChainedBeamPayload *payload;
    s32 resolved_part;
    u8 flags_02;

    (void)unused_id;

    memset(&spawn_pos, 0, sizeof(spawn_pos));
    spawn_pos.w = 1.0f;
    memset(&rot_vec, 0, sizeof(rot_vec));
    rot_vec.w = 1.0f;
    memset(&saved_rot, 0, sizeof(saved_rot));
    saved_rot.w = 1.0f;

    slot_idx = eg_actor_w10_find_free_task_slot();
    if (slot_idx < 0) {
        return -1;
    }

    free_entity = &g_egmenu_task_entities[slot_idx];
    task = &g_egmenu_tasks[slot_idx];
    payload = &task->payload.chained_beam;
    task->slot_id = (s16)slot_idx;
    task->param = param;

    switch (parent_entity->entity_type) {
    case 0: {
        u8 tag = param->tag_03;
        s32 eq_idx;

        task->host_mode = 0;
        task->owner = eg_actor_w10_spawn_pos_as_entity();
        if (tag == 0xFBu || tag == 0xFFu) {
            EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
            resolved_part = 0xFF;
            payload->part_id = 0xFF;
            payload->data_ptr = data_ptr;
            payload->data_id = data_ptr->id;
        } else if (tag == 0xFDu) {
            EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
            resolved_part = 0xFD;
            payload->part_id = 0xFD;
            payload->data_ptr = data_ptr;
            payload->data_id = data_ptr->id;
        } else if (tag == 0x64u || tag == 0x65u) {
            EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
            resolved_part = (part_id == 0xA) ? 0xFF : part_id;
            payload->part_id = resolved_part;
            payload->data_ptr = data_ptr;
            payload->data_id = data_ptr->id;
        } else {
            u32 slot_eq = (u32)tag / 10u;
            EgActorW10EntityData *eq_data = g_egfield_equip_slots[slot_eq].data_ptr;

            resolved_part = (s32)((u32)tag % 10u);
            payload->part_id = resolved_part;
            payload->data_ptr = eq_data;
            payload->data_id = eq_data->id;
        }

        for (eq_idx = 0; eq_idx < EG_ACTOR_W10_EQUIP_SLOT_COUNT; eq_idx++) {
            if (g_egfield_equip_slots[eq_idx].data_ptr == parent_entity->data_ptr) {
                task->target_id = (s16)eq_idx;
                break;
            }
        }
        payload->data_id = parent_entity->data_ptr->id;
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 9: {
        EgActorW10EntityData *data_ptr = parent_entity->data_ptr;
        u8 tag = param->tag_03;

        task->owner = parent_entity;
        task->host_mode = (s32)parent_entity->entity_type;
        payload->data_ptr = data_ptr;
        payload->data_id = data_ptr->id;
        if (tag == 0x64u || tag == 0x65u) {
            resolved_part = (part_id == 0xFB) ? 0xFF : part_id;
        } else {
            resolved_part = (s32)tag;
        }
        payload->part_id = resolved_part;
        break;
    }
    case 5:
        resolved_part = eg_actor_w10_setup_child_host(
            task, parent_entity, param, &payload->data_ptr, &payload->data_id, NULL);
        payload->part_id = resolved_part;
        break;
    case 6:
    case 7:
    case 8:
    default:
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    if (param->tag_03 == 0x65u ||
        (parent_entity->entity_type == 5u && (parent_entity->data_ptr->flags_01 & 1u) != 0u)) {
        u8 *bone_ptr = task->owner->model_info->bone_data + (resolved_part * 0xC0);

        EgField_ComputeBoneWorldTransform(task->owner, bone_ptr, &free_entity->pos, NULL);
        rot_vec = parent_entity->rot;
    } else if (resolved_part == 0xFD) {
        spawn_pos = parent_entity->push_work;
        rot_vec = parent_entity->rot;
    } else if (resolved_part == 0xFF) {
        spawn_pos = parent_entity->pos;
        rot_vec = parent_entity->rot;
    } else {
        EgCore_EvalEntityPartTransformA(task->owner, payload->data_ptr, resolved_part, &spawn_pos, &rot_vec);
    }

    saved_rot = parent_entity->rot;

    if (eg_actor_w10_setup_rot_and_jitter(&rot_vec, parent_entity, param) == 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    task->state_id = 0;
    scale_vec.w = 1.0f;
    spawn_pos.w = 1.0f;
    rot_vec.w = 1.0f;
    task->reset_pending_341 = 0u;
    task->locked = 0u;
    task->alloc_tag = g_egequip_default_state_id;

    if (eg_actor_w10_prepare_render_entity(
            free_entity, task, param, &spawn_pos, &rot_vec, &scale_vec, 0) == 0) {
        return -1;
    }

    free_entity->slot_id = task->slot_id;
    task->chained_active_340 = 1u;
    task->callback = EgActor_UpdateChainedBeamEffect;
    task->action_done = 0;
    task->state_id = 0;

    flags_02 = param->flags_02;
    payload->phase1_end_frame = ((flags_02 & 4u) != 0u) ? (u32)param->phase1_dur : 0u;
    payload->phase2_end_frame = ((flags_02 & 2u) != 0u) ? (u32)param->phase2_dur : 0u;
    payload->phase3_end_frame = ((flags_02 & 1u) != 0u) ? (u32)param->phase3_dur : 0u;
    payload->phase2_end_frame += payload->phase1_end_frame;
    payload->phase3_end_frame += payload->phase2_end_frame;

    payload->hit_handle = NULL;
    payload->base_pos = task->owner->pos;
    payload->frame_counter = 0u;
    task->phase_flag = 0;

    if (parent_entity->entity_type == 3u) {
        if (eg_actor_w10_assign_type3_sub_param(task, parent_entity) == 0) {
            return -1;
        }
    }

    free_entity->color.w = 0.0f;
    free_entity->slot_id = task->slot_id;
    free_entity->anim_frame = free_entity->data_ptr->header_byte;
    task->reset_pending_341 = 0u;
    task->state_id = 0;
    task->locked = 0u;
    task->alloc_tag = g_egequip_default_state_id;
    payload->target_host_idx = -1;
    payload->frame_counter = 0u;
    task->callback = g_egactor_w10_callback_2ebe54;
    payload->hit_handle = NULL;

    if (task->host_mode == 0) {
        payload->target_host_idx = EgRender_FindNthNearestStaticHost(&free_entity->pos, 0);
    } else {
        payload->target_pos = g_egfield_spawn_pos.pos;
        payload->target_y_off = g_egfield_spawn_pos.height_offset;
    }

    payload->hit_param_90 = (u32)param->hit_param_cc;
    payload->hit_radius_f = (f32)param->hit_radius;
    payload->hit_pos = saved_rot;
    payload->hit_pos.w = 1.0f;
    payload->speed_alt = param->speed_68;
    payload->dir.x = 0.0f;
    payload->dir.y = 0.0f;
    payload->dir.z = 0.0f;

    if ((flags_02 & 8u) != 0u) {
        payload->hit_param_9c = eg_actor_w10_build_hit_mask(param->hit_flag_c8);
    } else {
        payload->hit_param_9c = 0x8000u;
    }
    payload->hit_param_98 = (u32)param->param_ce;

    return (s32)task->slot_id;
}
