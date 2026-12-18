#include "render/effect_spawn_orbit.h"

static s32 eg_render_w10_is_type0_trigger_kind(u8 kind_byte) {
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

static s32 eg_render_w10_is_type3_trigger_spec(u8 spec_byte) {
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

static s32 eg_render_w10_update_phase_trigger(
    const EgRenderW10Entity *entity,
    EgRenderW10Task *task
) {
    EgRenderW10Entity *owner;
    u8 entity_type;

    if (task->phase_flag != 0) {
        return 0;
    }

    owner = task->owner;
    entity_type = owner->entity_type;
    if (entity_type == 0u) {
        return eg_render_w10_is_type0_trigger_kind(owner->model_info->kind_byte);
    }

    if (entity_type == 3u) {
        s16 owner_rec = owner->record_index;
        s32 trigger_ready = 0;

        if (eg_render_w10_is_type3_trigger_spec(g_egcore_model_specs[owner_rec].header_byte_08) != 0) {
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

static s32 eg_render_w10_alloc_task_slot(
    EgRenderW10Entity **out_entity,
    EgRenderW10Task **out_task
) {
    s32 i;

    for (i = 0; i < EGRENDER_W10_ENTITY_COUNT; i++) {
        if (g_egmenu_task_entities[i].data_ptr == NULL &&
            g_egmenu_tasks[i].active_id != g_egequip_default_state_id) {
            *out_entity = &g_egmenu_task_entities[i];
            *out_task = &g_egmenu_tasks[i];
            return i;
        }
    }

    return -1;
}

static s32 eg_render_w10_init_spawn_target(
    EgRenderW10Task *task,
    EgRenderW10Entity *source_entity,
    const EgRenderW10EffectParam *param,
    s32 attach_id,
    EgRenderW10EntityData **out_data_ptr,
    u32 *out_part_id,
    s16 *out_owner_id
) {
    u8 entity_type = source_entity->entity_type;

    switch (entity_type) {
        case 0u: {
            u8 target_id = param->target_id_03;
            EgRenderW10EntityData *src_data;
            s32 i;

            task->host_mode = 0;
            task->owner = &g_egfield_spawn_pos;

            if (target_id == 0xFBu || target_id == 0xFFu) {
                *out_data_ptr = source_entity->data_ptr;
                *out_owner_id = (*out_data_ptr)->id_02;
                *out_part_id = 0xFFu;
            } else if (target_id == 0xFDu) {
                *out_data_ptr = source_entity->data_ptr;
                *out_owner_id = (*out_data_ptr)->id_02;
                *out_part_id = 0xFDu;
            } else if (target_id == 0x64u || target_id == 0x65u) {
                *out_part_id = (attach_id == 0xFB) ? 0xFFu : (u32)attach_id;
                *out_data_ptr = source_entity->data_ptr;
                *out_owner_id = (*out_data_ptr)->id_02;
            } else {
                u32 eq_idx = (u32)target_id / 10u;
                *out_part_id = (u32)target_id % 10u;
                *out_data_ptr = g_egfield_equip_slots[eq_idx].data_ptr;
                *out_owner_id = (*out_data_ptr)->id_02;
            }

            src_data = source_entity->data_ptr;
            for (i = 0; i < EGRENDER_W10_EQUIP_SLOT_COUNT; i++) {
                if (g_egfield_equip_slots[i].data_ptr == src_data) {
                    task->sub_slot_0a = (s16)i;
                    break;
                }
            }
            *out_owner_id = src_data->id_02;
            return 1;
        }
        case 1u:
        case 2u:
        case 3u:
        case 4u:
        case 9u: {
            EgRenderW10EntityData *src_data = source_entity->data_ptr;

            task->owner = source_entity;
            task->host_mode = (s32)entity_type;
            *out_data_ptr = src_data;
            *out_owner_id = src_data->id_02;
            if (param->target_id_03 == 0x64u || param->target_id_03 == 0x65u) {
                *out_part_id = (attach_id == 0xFB) ? 0xFFu : (u32)attach_id;
            } else {
                *out_part_id = (u32)param->target_id_03;
            }
            return 1;
        }
        case 5u: {
            EgRenderW10EntityData *src_data = source_entity->data_ptr;
            EgRenderW10Task *parent_task = &g_egmenu_tasks[source_entity->record_index];
            EgRenderW10Entity *parent_owner = parent_task->owner;
            u8 parent_type = parent_owner->entity_type;

            task->owner = source_entity;
            *out_data_ptr = src_data;
            *out_owner_id = src_data->id_02;
            task->host_mode = (s32)parent_type;

            if (parent_type == 0u) {
                task->sub_slot_0a = parent_task->sub_slot_0a;
            } else if (parent_type == 5u) {
                EgRenderW10Task *grand_task = &g_egmenu_tasks[parent_owner->record_index];
                EgRenderW10Entity *grand_owner = grand_task->owner;
                u8 grand_type = grand_owner->entity_type;

                task->host_mode = (s32)grand_type;
                if (grand_type == 0u) {
                    task->sub_slot_0a = grand_task->sub_slot_0a;
                }
            }

            if ((source_entity->data_ptr->flags_01 & 1u) != 0u && param->target_id_03 != 0xFAu) {
                *out_part_id = 0u;
            } else {
                *out_part_id = 0xFFu;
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

static s32 eg_render_w10_bind_render_slot(
    EgRenderW10Entity *entity,
    EgRenderW10Task *task,
    const EgRenderW10EffectParam *param,
    EgRenderW10Vec4 *pos,
    EgRenderW10Vec4 *rot,
    EgRenderW10Vec4 *scale
) {
    s32 pool_idx = -1;
    s32 work_idx = -1;
    void *saved_cursor = NULL;
    s32 i;

    if (task->host_mode == 0) {
        for (i = 0; i < EGRENDER_W10_RENDER_SLOT_COUNT; i++) {
            if (g_egactor_lookup_table_b[i] != -1 &&
                g_egscript_render_slot_pool[i].slot_id == (s16)(u16)param->render_slot_id) {
                pool_idx = i;
                break;
            }
        }
    } else {
        for (i = 0; i < EGRENDER_W10_RENDER_SLOT_COUNT; i++) {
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
        return 0;
    }

    if ((g_egscript_render_slot_pool[pool_idx].flags_01 & 1u) != 0u) {
        for (i = 0; i < EGRENDER_W10_WORK_BUFFER_COUNT; i++) {
            if (g_egmenu_work_buffers[i].in_use == 0u) {
                work_idx = i;
                break;
            }
        }
        if (work_idx < 0) {
            Entity_ResetSlot((u32)(s32)entity->record_index);
            return 0;
        }
        g_egmenu_work_buffers[work_idx].in_use = 1u;
        saved_cursor = g_egcore_draw_slice_cursor;
        g_egcore_draw_slice_cursor = &g_egmenu_work_buffers[work_idx];
        task->work_buf_index = work_idx;
    }

    EgCore_InitEntitySlot(entity, &g_egscript_render_slot_pool[pool_idx], 5, pos, rot, scale);

    if ((g_egscript_render_slot_pool[pool_idx].flags_01 & 1u) != 0u) {
        EgCore_UpdateModelMatrixAndQuad(entity);
        if (eg_render_w10_work_buf_in_bounds(g_egcore_draw_slice_cursor, &g_egmenu_work_buffers[work_idx]) == 0) {
            Entity_ResetSlot((u32)(s32)task->slot_id);
            return 0;
        }
        g_egcore_draw_slice_cursor = saved_cursor;
    } else {
        entity->anim_frame = entity->data_ptr->header_byte;
    }

    return 1;
}

static f32 eg_render_w10_sample_range(
    f32 *max_val,
    f32 *min_val,
    s32 unit_rand_on_zero
) {
    f32 rand_inv_scale = eg_render_w10_bits_to_f32(0x30800000u);
    f32 hi = *max_val;
    f32 lo = *min_val;

    if (hi < lo) {
        *max_val = lo;
        *min_val = hi;
        hi = lo;
        lo = *min_val;
    }

    if (hi == 0.0f) {
        if (unit_rand_on_zero != 0) {
            return 1.0f - ((f32)rand() * rand_inv_scale);
        }
        return 0.0f;
    }

    for (;;) {
        f32 sample = hi - (((f32)rand() * hi) * rand_inv_scale);
        if (sample >= lo && sample <= hi) {
            return sample;
        }
    }
}

static u32 eg_render_w10_compute_hit_flags(const EgRenderW10EffectParam *param) {
    u32 hit_flags;
    u8 mask;

    if ((param->flags_02 & 8u) == 0u) {
        return 0x8000u;
    }

    mask = param->hit_trigger_mask;
    switch (mask & 0x18u) {
        case 0x00u:
            hit_flags = 0x200u;
            break;
        case 0x08u:
            hit_flags = 0x400u;
            break;
        case 0x10u:
            hit_flags = 0x100u;
            break;
        case 0x18u:
            hit_flags = 0x800u;
            break;
        default:
            hit_flags = 2u;
            break;
    }

    switch (mask & 0x07u) {
        case 1u:
            hit_flags |= 0x20u;
            break;
        case 2u:
            hit_flags |= 0x40u;
            break;
        case 3u:
            hit_flags |= 0x80u;
            break;
        case 4u:
            hit_flags |= 0x10u;
            break;
        default:
            break;
    }

    return hit_flags;
}

static void eg_render_w10_apply_delta_from_owner(
    EgRenderW10Entity *entity,
    const EgRenderW10Entity *owner,
    EgRenderW10Vec4 *owner_pos
) {
    EgRenderW10Vec4 delta = eg_render_w10_vec4_sub_xyz_zero_w(owner->pos, *owner_pos);

    entity->pos = eg_render_w10_vec4_add_xyz(entity->pos, delta);
    *owner_pos = owner->pos;
}

static void eg_render_w10_follow_owner_pos(
    EgRenderW10Entity *entity,
    const EgRenderW10Task *task,
    const EgRenderW10EffectParam *param,
    EgRenderW10Vec4 *owner_pos,
    const EgRenderW10EntityData *data_ptr,
    u32 part_id,
    s16 owner_id
) {
    EgRenderW10Entity *owner;

    if (param->follow_flag_06 != 0u || part_id == 0xFDu) {
        return;
    }

    owner = task->owner;
    switch (owner->entity_type) {
        case 0u:
            if (param->target_id_03 == 0x65u) {
                EgField_ComputeBoneWorldTransform(
                    owner,
                    eg_render_w10_bone_ptr(owner, part_id),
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
                eg_render_w10_apply_delta_from_owner(entity, owner, owner_pos);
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
                    eg_render_w10_bone_ptr(owner, part_id),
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
                eg_render_w10_apply_delta_from_owner(entity, owner, owner_pos);
            }
            break;
        case 5u:
            if (task->phase_flag == 1) {
                break;
            }
            if ((data_ptr->flags_01 & 1u) != 0u) {
                EgField_ComputeBoneWorldTransform(
                    owner,
                    eg_render_w10_bone_ptr(owner, part_id),
                    &entity->pos,
                    NULL
                );
            } else {
                eg_render_w10_apply_delta_from_owner(entity, owner, owner_pos);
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

static s32 eg_render_w10_eval_attached_timeline(
    EgRenderW10Task *task,
    const EgRenderW10EffectParam *param,
    EgRenderW10AttachedHitPayload *payload,
    s32 trigger_ready,
    s32 *out_phase_idx
) {
    u32 phase1_end = payload->phase1_end;
    u32 phase2_end = payload->phase2_end;
    u32 phase3_end = payload->phase3_end;
    u32 frame = payload->frame_counter;
    s32 phase_idx = 0;

    if (task->phase_flag == 0) {
        if (param->phases[0].dur < 0) {
            if (phase1_end <= frame) {
                payload->frame_counter = 0u;
                frame = 0u;
            }
            if (param->phases[0].trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            phase_idx = 0;
        } else if (frame < phase1_end) {
            if (param->phases[0].trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            phase_idx = 0;
        } else if (param->phases[1].dur < 0) {
            if (phase2_end <= frame) {
                payload->frame_counter = phase1_end;
                frame = phase1_end;
            }
            if (param->phases[1].trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            phase_idx = 1;
        } else if (frame < phase2_end) {
            if (param->phases[1].trigger_flag != 0u && trigger_ready == 1) {
                task->phase_flag = 1;
            }
            phase_idx = 1;
        }
    }

    if (task->phase_flag == 1 && frame < phase2_end) {
        payload->frame_counter = phase2_end;
        frame = phase2_end;
    }

    if (frame >= phase2_end) {
        if (frame >= phase3_end) {
            *out_phase_idx = phase_idx;
            return 0;
        }
        phase_idx = 2;
        if (param->phases[2].trigger_flag == 0u && trigger_ready == 1) {
            payload->frame_counter = phase3_end;
            frame = phase3_end;
        }
    }

    *out_phase_idx = phase_idx;
    if (frame < phase3_end && task->mode != 1) {
        payload->frame_counter = frame + 1u;
        return 1;
    }

    return 0;
}

static EgRenderW10HitEntry *eg_render_w10_spawn_triggered_hit(
    EgRenderW10Entity *entity,
    EgRenderW10Task *task,
    const EgRenderW10EffectParam *param,
    EgRenderW10Vec4 *hit_pos,
    u32 hit_param_a,
    u32 hit_param_b
) {
    s32 host_mode = task->host_mode;
    EgRenderW10HitCallback cb = NULL;
    EgRenderW10HitEntry *hit;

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

static s32 eg_render_w10_should_trigger_hit(u8 hit_mask, s32 phase_idx) {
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

static void eg_render_w10_step_ambient_submode(
    EgRenderW10SlotPool *pool,
    EgRenderW10SlotEntry *entry,
    f32 dist
) {
    if (entry->sub_mode == 3u) {
        return;
    }

    if (entry->sub_mode == 2u && entry->timer_06 != 0u) {
        entry->timer_06 -= 1u;
    } else if (dist < g_egrender_w10_ambient_chase_dist && 2000.0f < pool->weight) {
        entry->sub_mode = 2u;
        entry->timer_06 = (u16)(s32)(pool->weight * 0.5f);
        return;
    } else {
        entry->timer_06 -= 1u;
    }

    if (entry->timer_06 == 0u) {
        u16 new_timer = (u16)(s32)(pool->weight / 30.0f);
        entry->sub_mode = (u8)(rand() & 1);
        entry->timer_06 = (new_timer < 240u) ? 240u : new_timer;
    }
}

s32 EgRender_SpawnOrbitEffect(
    s32 unused0,
    s32 attach_id,
    EgRenderW10EffectParam *param,
    EgRenderW10Entity *source_entity
) {
    EgRenderW10Vec4 pos;
    EgRenderW10Vec4 rot;
    EgRenderW10Vec4 scale;
    EgRenderW10Entity *entity = NULL;
    EgRenderW10Task *task = NULL;
    EgRenderW10OrbitPayload *payload;
    s32 slot_idx;
    u8 rot_mode;
    u8 jitter_mode;
    f32 rand_inv_scale = eg_render_w10_bits_to_f32(0x30800000u);

    (void)unused0;

    memset(&pos, 0, sizeof(pos));
    pos.w = 1.0f;
    memset(&rot, 0, sizeof(rot));
    rot.w = 1.0f;
    scale = g_egrender_w7_default_scale_vec;

    slot_idx = eg_render_w10_alloc_task_slot(&entity, &task);
    if (slot_idx < 0) {
        return -1;
    }

    task->slot_id = (s16)slot_idx;
    task->param = param;
    payload = &task->payload.orbit;

    if (eg_render_w10_init_spawn_target(
            task,
            source_entity,
            param,
            attach_id,
            &payload->data_ptr,
            &payload->part_id,
            &payload->owner_id_60
        ) == 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    if (param->target_id_03 == 0x65u ||
        (source_entity->entity_type == 5u && (source_entity->data_ptr->flags_01 & 1u) != 0u)) {
        EgField_ComputeBoneWorldTransform(
            task->owner,
            eg_render_w10_bone_ptr(task->owner, payload->part_id),
            &entity->pos,
            NULL
        );
    } else if (payload->part_id == 0xFDu) {
        pos = source_entity->pos_160;
        rot = source_entity->rot;
    } else if (payload->part_id == 0xFFu) {
        pos = source_entity->pos;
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
        f32 angle = ((360.0f - scaled) * g_egrender_w10_pi_a) / 180.0f;
        rot.y = (g_egrender_w10_pi_a < angle) ? (angle - g_egrender_w10_two_pi_a) : angle;
    } else if (jitter_mode == 0x20u) {
        f32 scaled = ((f32)rand() * 360.0f) * rand_inv_scale;
        f32 angle = ((360.0f - scaled) * g_egrender_w10_pi_b) / 180.0f;
        rot.z = (g_egrender_w10_pi_b < angle) ? (angle - g_egrender_w10_two_pi_c) : angle;
    } else if (jitter_mode == 0x30u) {
        f32 scaled_y = ((f32)rand() * 360.0f) * rand_inv_scale;
        f32 angle_y = ((360.0f - scaled_y) * g_egrender_w10_pi_c) / 180.0f;
        f32 scaled_z = ((f32)rand() * 360.0f) * rand_inv_scale;
        f32 angle_z = ((360.0f - scaled_z) * g_egrender_w10_pi_c) / 180.0f;

        rot.y = (g_egrender_w10_pi_c < angle_y) ? (angle_y - g_egrender_w10_two_pi_b) : angle_y;
        rot.z = (g_egrender_w10_pi_c < angle_z) ? (angle_z - g_egrender_w10_two_pi_c) : angle_z;
    }

    if (eg_render_w10_bind_render_slot(entity, task, param, &pos, &rot, &scale) == 0) {
        return -1;
    }

    entity->record_index = task->slot_id;
    task->mode = 0;
    task->callback = EgRender_UpdateOrbitEffect;
    task->chained_active_340 = 0u;
    task->action_done = 0;

    payload->phase1_end = ((param->flags_02 & 4u) != 0u) ? (u32)param->phases[0].dur : 0u;
    payload->phase2_end = ((param->flags_02 & 2u) != 0u) ? (u32)param->phases[1].dur : 0u;
    payload->phase3_end = ((param->flags_02 & 1u) != 0u) ? (u32)param->phases[2].dur : 0u;
    payload->phase2_end += payload->phase1_end;
    payload->phase3_end += payload->phase2_end;
    payload->hit_handle = NULL;
    payload->owner_pos = task->owner->pos;
    payload->frame_counter = 0u;
    task->phase_flag = 0;
    payload->center_pos = entity->pos;

    payload->radius = eg_render_w10_sample_range(&param->param_68, &param->param_6c, 1);
    payload->y_offset = eg_render_w10_sample_range(&param->param_70, &param->param_74, 1);
    payload->angle_deg = 360.0f - (((f32)rand() * 360.0f) * rand_inv_scale);

    payload->hit_param_b = eg_render_w10_compute_hit_flags(param);
    payload->hit_param_a = (u32)param->hit_param_ce;

    return (s32)task->slot_id;
}

s32 EgRender_SpawnArcingScatterEffect(
    s32 unused0,
    s32 attach_id,
    EgRenderW10EffectParam *param,
    EgRenderW10Entity *source_entity
) {
    EgRenderW10Vec4 pos;
    EgRenderW10Vec4 rot;
    EgRenderW10Vec4 scale;
    EgRenderW10Entity *entity = NULL;
    EgRenderW10Task *task = NULL;
    EgRenderW10ArcingPayload *payload;
    s32 slot_idx;
    f32 rand_inv_scale = eg_render_w10_bits_to_f32(0x30800000u);
    f32 spread_max;
    f32 probe;
    f32 deg;
    f32 dy;
    f32 dx;
    f32 pitch;

    (void)unused0;

    memset(&pos, 0, sizeof(pos));
    pos.w = 1.0f;
    memset(&rot, 0, sizeof(rot));
    rot.w = 1.0f;
    scale = g_egrender_w7_default_scale_vec;

    slot_idx = eg_render_w10_alloc_task_slot(&entity, &task);
    if (slot_idx < 0) {
        return -1;
    }

    task->slot_id = (s16)slot_idx;
    task->param = param;
    payload = &task->payload.arcing;

    if (eg_render_w10_init_spawn_target(
            task,
            source_entity,
            param,
            attach_id,
            &payload->data_ptr,
            &payload->part_id,
            &payload->owner_id_48
        ) == 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    if (param->target_id_03 == 0x65u ||
        (source_entity->entity_type == 5u && (source_entity->data_ptr->flags_01 & 1u) != 0u)) {
        EgField_ComputeBoneWorldTransform(
            task->owner,
            eg_render_w10_bone_ptr(task->owner, payload->part_id),
            &pos,
            NULL
        );
    } else if (payload->part_id == 0xFDu) {
        pos = source_entity->pos_160;
        rot = source_entity->rot;
    } else if (payload->part_id == 0xFFu) {
        pos = source_entity->pos;
    } else {
        EgCore_EvalEntityPartTransformA(
            task->owner,
            payload->data_ptr,
            (s32)payload->part_id,
            &pos,
            &rot
        );
    }

    scale.w = 1.0f;
    pos.w = 1.0f;
    rot.w = 1.0f;
    payload->angles = rot;
    task->reset_pending_341 = 0u;
    task->reset_flag_27 = 0u;
    task->mode = 0;
    task->state_20 = g_egequip_default_state_id;

    if (eg_render_w10_bind_render_slot(entity, task, param, &pos, &rot, &scale) == 0) {
        return -1;
    }

    entity->record_index = task->slot_id;
    task->callback = EgRender_UpdateArcingScatterEffect;
    task->chained_active_340 = 1u;
    task->mode = 0;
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
    task->phase_flag = 0;
    payload->hit_handle = NULL;

    spread_max = param->param_70;
    if (spread_max == 0.0f) {
        payload->spread_dist = 0.0f;
    } else {
        f32 sample;
        do {
            sample = spread_max - (((f32)rand() * spread_max) * rand_inv_scale);
        } while (spread_max < sample);
        payload->spread_dist = sample;
    }

    payload->y_offset = eg_render_w10_sample_range(&param->param_74, &param->param_78, 0);
    entity->pos.y -= payload->y_offset;

    probe = 360.0f - (((f32)rand() * 360.0f) * rand_inv_scale);
    deg = 360.0f - (((f32)rand() * 360.0f) * rand_inv_scale);
    if (probe < 0.0f) {
        deg = -deg;
    }
    payload->angle_50 = EgUtil_WrapAngle(deg * g_egrender_w10_deg_to_rad);

    dy = g_egfield_spawn_pos.pos.y - entity->pos.y;
    if (dy < 0.0f) {
        dy = -dy;
    }
    dx = payload->spread_dist;
    if (dx < 0.0f) {
        dx = -dx;
    }
    pitch = -EgUtil_WrapAngle(atan2f(dy, dx));
    payload->angles.x = pitch;
    payload->angles.y = payload->angle_50;
    payload->vel_y = param->param_68 * sinf(pitch);
    payload->vel_x = param->param_68 * sinf(payload->angle_50);
    payload->vel_z = param->param_68 * CRT__cosf(payload->angle_50);

    entity->rot.x = payload->angles.x;
    entity->rot.z = 0.0f;
    entity->rot.y = payload->angles.y;
    payload->arc_flag_29 = 0u;

    payload->hit_param_b = eg_render_w10_compute_hit_flags(param);
    payload->hit_param_a = (u32)param->hit_param_ce;

    return (s32)task->slot_id;
}

void EgRender_UpdateAttachedHitEffect(EgRenderW10Entity *entity, EgRenderW10Task *task) {
    const EgRenderW10EffectParam *param = task->param;
    EgRenderW10AttachedHitPayload *payload = &task->payload.attached_hit;
    EgRenderW10Vec4 scale_base = g_egrender_w7_default_scale_vec;
    s32 trigger_ready;
    s32 phase_idx = 0;
    u8 rot_mode;
    EgRenderW10StaticNode *node;

    (void)scale_base;

    trigger_ready = eg_render_w10_update_phase_trigger(entity, task);

    if (param->follow_flag_06 == 0u) {
        eg_render_w10_follow_owner_pos(
            entity,
            task,
            param,
            &payload->owner_pos,
            payload->data_ptr,
            payload->part_id,
            payload->owner_id_48
        );
    }

    rot_mode = (u8)(param->rot_mode_byte & 0x0Fu);
    if (rot_mode == 2u || rot_mode == 8u) {
        entity->rot = g_egmenu_fx_zero_vec;
    }
    entity->rot.w = 1.0f;
    entity->pos.w = 1.0f;

    if (eg_render_w10_eval_attached_timeline(task, param, payload, trigger_ready, &phase_idx) == 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    if (task->phase_flag == 1 || task->mode == 1) {
        return;
    }

    if (eg_render_w10_should_trigger_hit(param->hit_trigger_mask, phase_idx) != 0) {
        payload->hit_handle = eg_render_w10_spawn_triggered_hit(
            entity,
            task,
            param,
            &payload->hit_pos,
            payload->hit_param_a,
            payload->hit_param_b
        );
    }

    for (node = &g_egboot_static_nodes_220[0];
         node < &g_egboot_static_nodes_220[EGRENDER_W10_STATIC_NODE_COUNT];
         node++) {
        f32 dx;
        f32 dy;
        f32 dz;
        f32 dist;

        if (node->data_ptr == NULL) {
            continue;
        }

        dx = node->pos.x - entity->pos.x;
        if (dx < 0.0f) {
            dx = -dx;
        }
        dy = node->pos.y - entity->pos.y;
        if (dy < 0.0f) {
            dy = -dy;
        }
        dz = node->pos.z - entity->pos.z;
        if (dz < 0.0f) {
            dz = -dz;
        }

        dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
        if (dist <= param->param_68 && node->data_ptr->sub_24->skip_hit_flash_134 == 0u) {
            EgEquip_SetEntityRecordFlags(node, 2u, (u8)param->param_6c);
        }
    }
}

void EgRender_UpdateAmbientSlotPool(EgRenderW10SlotPool *pool) {
    EgRenderW10SlotEntry *entry = &pool->entries[0];
    EgRenderW10SlotEntry *end = &pool->entries[EGRENDER_W10_AMBIENT_SLOT_COUNT];

    while (entry != end) {
        f32 dx;
        f32 dz;
        s32 should_fade = 0;

        if (entry->active == 0u) {
            entry++;
            continue;
        }

        dx = entry->pos.x - g_egfield_env_matrices.pos_x_c0;
        if (dx < 0.0f) {
            dx = -dx;
        }
        if (20480.0f < dx) {
            entry->active = 0u;
            entry++;
            continue;
        }

        dz = entry->pos.z - g_egfield_env_matrices.pos_z_c8;
        if (dz < 0.0f) {
            dz = -dz;
        }
        if (20480.0f < dz) {
            entry->active = 0u;
            entry++;
            continue;
        }

        if (entry->alpha_0c < 0x7Eu) {
            entry->alpha_0c += 2u;
        }

        if (entry->kind == 1u) {
            f32 s = sinf(entry->rot.y);
            f32 rx = (0.0f <= entry->rot.x) ? entry->rot.x : -entry->rot.x;
            f32 c;
            f32 next_y;

            entry->pos.x += (rx * 8.0f) * s;
            c = CRT__cosf(entry->rot.y);
            rx = (0.0f <= entry->rot.x) ? entry->rot.x : -entry->rot.x;
            entry->pos.z += (rx * 8.0f) * c;

            next_y = entry->pos.y + (((f32)entry->timer_06 * g_egrender_w10_ambient_fall_speed) / 10.0f);
            entry->pos.y = next_y;
            entry->timer_06 += 4u;
            if ((g_egfield_spawn_pos.pos.y - 100.0f) < next_y) {
                should_fade = 1;
            }
        } else if (entry->kind == 2u || entry->kind == 3u) {
            f32 next_y;
            f32 c;
            f32 dy;

            entry->rot.y = EgUtil_WrapAngle(entry->rot.y + g_egrender_w10_ambient_turn_step_a);
            entry->pos.x += sinf(entry->rot.y) * 10.0f;
            entry->pos.z += CRT__cosf(entry->rot.y) * 10.0f;

            c = CRT__cosf(entry->rot.y);
            if (0.0f <= c) {
                dy = CRT__cosf(entry->rot.y) * g_egrender_w10_ambient_fall_speed;
            } else {
                dy = (-CRT__cosf(entry->rot.y)) * g_egrender_w10_ambient_fall_speed;
            }
            next_y = entry->pos.y - dy;
            entry->pos.y = next_y;
            if (next_y < (g_egfield_spawn_pos.pos.y - 1000.0f)) {
                should_fade = 1;
            }
        } else {
            EgRenderW10Vec4 diff = eg_render_w10_vec4_sub_xyz_zero_w(entry->pos, pool->target_pos);
            EgRenderW10Vec4 sq = eg_render_w10_vec4_sq_xyz(diff);
            f32 dist = (f32)sqrt((f64)(sq.x + sq.y + sq.z));

            eg_render_w10_step_ambient_submode(pool, entry, dist);

            switch (entry->sub_mode) {
                case 0u: {
                    f32 step = (pool->weight * 20.0f) / dist;
                    entry->pos.x += step * sinf(entry->rot.y - pool->dir_angles.y);
                    entry->pos.z += step * CRT__cosf(entry->rot.y - pool->dir_angles.y);
                    entry->pos.y -= (pool->weight / dist) * 0.5f;
                    entry->rot.y = EgUtil_WrapAngle(
                        entry->rot.y + (entry->rot_speed * (f32)entry->dir_sign)
                    );
                    break;
                }
                case 1u: {
                    f32 step = (pool->weight * 20.0f) / dist;
                    u32 phase_rem;
                    f32 cos_val;
                    f32 y_step;

                    if (((entry->timer_06 / 44u) & 1u) != 0u) {
                        entry->pos.x += step * sinf(entry->rot.y - pool->dir_angles.y);
                        entry->pos.z += step * CRT__cosf(entry->rot.y - pool->dir_angles.y);
                    } else {
                        entry->pos.x -= step * sinf(entry->rot.y - pool->dir_angles.y);
                        entry->pos.z -= step * CRT__cosf(entry->rot.y - pool->dir_angles.y);
                    }

                    phase_rem = (u32)entry->timer_06 % 88u;
                    cos_val = CRT__cosf((f32)phase_rem / 14.0f);
                    if (0.0f <= cos_val) {
                        y_step = pool->weight * CRT__cosf((f32)phase_rem / 14.0f);
                    } else {
                        y_step = pool->weight * (-CRT__cosf((f32)phase_rem / 14.0f));
                    }
                    entry->pos.y -= (y_step / dist) * 0.5f;

                    if ((entry->timer_06 & 1u) != 0u) {
                        entry->rot.x = EgUtil_WrapAngle(
                            entry->rot.x + ((entry->rot_speed + entry->rot_speed) * (f32)entry->dir_sign)
                        );
                    }
                    EgWorld_StepFloatTowards(&entry->rot.x, 0.0f, g_egrender_w10_ambient_pitch_step);
                    break;
                }
                case 2u: {
                    f32 step_xz = (pool->weight * 150.0f) / dist;
                    f32 step_y = (pool->weight * 4.0f) / dist;

                    entry->pos.x += step_xz * sinf(entry->rot.y - pool->dir_angles.y);
                    entry->pos.z += step_xz * CRT__cosf(entry->rot.y - pool->dir_angles.y);
                    entry->pos.y -= step_y * sinf(entry->rot.x);
                    entry->rot.x = EgUtil_WrapAngle(
                        entry->rot.x + ((entry->rot_speed * 0.5f) * (f32)entry->dir_sign)
                    );
                    entry->rot.y = EgUtil_WrapAngle(
                        entry->rot.y + (entry->rot_speed * (f32)entry->dir_sign)
                    );
                    break;
                }
                case 3u: {
                    f32 c;
                    f32 dy;

                    entry->pos.x += sinf(entry->rot.y - pool->dir_angles.y) * 5.0f;
                    entry->pos.z += CRT__cosf(entry->rot.y - pool->dir_angles.y) * 5.0f;
                    entry->rot.y = EgUtil_WrapAngle(entry->rot.y + g_egrender_w10_ambient_turn_step_b);
                    c = CRT__cosf(entry->rot.y);
                    if (0.0f <= c) {
                        dy = CRT__cosf(entry->rot.y) * g_egrender_w10_ambient_fall_speed;
                    } else {
                        dy = (-CRT__cosf(entry->rot.y)) * g_egrender_w10_ambient_fall_speed;
                    }
                    entry->pos.y -= dy;
                    entry->rot.x = EgUtil_WrapAngle(
                        entry->rot.x + (entry->rot_speed * (f32)entry->dir_sign)
                    );
                    break;
                }
                default:
                    break;
            }

            if (entry->pos.y < g_egfield_spawn_pos.pos.y) {
                entry->pos.y += g_egrender_w10_ambient_fall_speed;
            }
            if ((g_egfield_spawn_pos.pos.y - 250.0f) < entry->pos.y) {
                should_fade = 1;
            }
        }

        if (should_fade != 0) {
            u32 next_alpha = entry->alpha_0c - 6u;
            entry->alpha_0c = next_alpha;
            if (next_alpha < 6u) {
                entry->active = 0u;
            }
        }

        entry++;
    }
}
