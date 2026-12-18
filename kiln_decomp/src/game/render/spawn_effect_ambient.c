#include "render/spawn_effect_ambient.h"

static s32 eg_render_w11_alloc_task_slot(
    EgRenderW11Entity **out_entity,
    EgRenderW11Task **out_task
) {
    s32 i;

    for (i = 0; i < EGRENDER_W11_ENTITY_COUNT; i++) {
        if (g_egmenu_task_entities[i].data_ptr == NULL &&
            g_egmenu_tasks[i].active_id != g_egequip_default_state_id) {
            *out_entity = &g_egmenu_task_entities[i];
            *out_task = &g_egmenu_tasks[i];
            return i;
        }
    }

    return -1;
}

static s32 eg_render_w11_init_spawn_target(
    EgRenderW11Task *task,
    EgRenderW11Entity *source_entity,
    const EgRenderW11EffectParam *param,
    s32 attach_id,
    EgRenderW11EntityData **out_data_ptr,
    u32 *out_part_id,
    s16 *out_owner_id
) {
    u8 entity_type = source_entity->entity_type;

    switch (entity_type) {
        case 0u: {
            u8 target_id = param->target_id_03;
            EgRenderW11EntityData *src_data;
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
            for (i = 0; i < EGRENDER_W11_EQUIP_SLOT_COUNT; i++) {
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
            EgRenderW11EntityData *src_data = source_entity->data_ptr;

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
            EgRenderW11EntityData *src_data = source_entity->data_ptr;
            EgRenderW11Task *parent_task = &g_egmenu_tasks[source_entity->record_index];
            EgRenderW11Entity *parent_owner = parent_task->owner;
            u8 parent_type = parent_owner->entity_type;

            task->owner = source_entity;
            *out_data_ptr = src_data;
            *out_owner_id = src_data->id_02;
            task->host_mode = (s32)parent_type;

            if (parent_type == 0u) {
                task->sub_slot_0a = parent_task->sub_slot_0a;
            } else if (parent_type == 5u) {
                EgRenderW11Task *grand_task = &g_egmenu_tasks[parent_owner->record_index];
                EgRenderW11Entity *grand_owner = grand_task->owner;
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

static void eg_render_w11_resolve_spawn_transform(
    EgRenderW11Task *task,
    const EgRenderW11Entity *source_entity,
    const EgRenderW11EffectParam *param,
    const EgRenderW11EntityData *data_ptr,
    u32 part_id,
    s32 allow_fa_bypass,
    EgRenderW11Vec4 *out_pos,
    EgRenderW11Vec4 *out_rot
) {
    s32 use_bone = 0;

    if (param->target_id_03 == 0x65u ||
        (source_entity->entity_type == 5u && (source_entity->data_ptr->flags_01 & 1u) != 0u)) {
        use_bone = 1;
    }
    if (allow_fa_bypass != 0 && param->target_id_03 == 0xFAu) {
        use_bone = 0;
    }

    if (use_bone != 0) {
        EgField_ComputeBoneWorldTransform(
            task->owner,
            eg_render_w11_bone_ptr(task->owner, part_id),
            out_pos,
            NULL
        );
    } else if (part_id == 0xFDu) {
        *out_pos = source_entity->pos_160;
        *out_rot = source_entity->rot;
    } else if (part_id == 0xFFu) {
        *out_pos = source_entity->pos;
    } else {
        EgCore_EvalEntityPartTransformA(
            task->owner,
            data_ptr,
            (s32)part_id,
            out_pos,
            NULL
        );
    }
}

static u32 eg_render_w11_compute_hit_flags(const EgRenderW11EffectParam *param) {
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

static u32 eg_render_w11_abs_dur_f32_u32(s32 dur) {
    f32 fdur = (f32)dur;
    if (fdur < 0.0f) {
        fdur = -fdur;
    }
    return (u32)fdur;
}

static u32 eg_render_w11_abs_dur_i32_u32(s32 dur) {
    return (u32)((dur < 0) ? -dur : dur);
}

s32 EgRender_SpawnEmitterEffect(
    s32 unused0,
    s32 attach_id,
    EgRenderW11EffectParam *param,
    EgRenderW11Entity *source_entity
) {
    EgRenderW11Vec4 pos;
    EgRenderW11Vec4 rot;
    EgRenderW11Vec4 scale;
    EgRenderW11Vec4 *rot_ptr = &rot;
    EgRenderW11Entity *entity = NULL;
    EgRenderW11Task *task = NULL;
    EgRenderW11EmitterPayload *payload;
    s32 slot_idx;

    (void)unused0;

    memset(&pos, 0, sizeof(pos));
    pos.w = 1.0f;
    memset(&rot, 0, sizeof(rot));
    rot.w = 1.0f;
    scale = g_egrender_w7_default_scale_vec;

    slot_idx = eg_render_w11_alloc_task_slot(&entity, &task);
    if (slot_idx < 0) {
        return -1;
    }

    task->slot_id = (s16)slot_idx;
    task->param = param;
    payload = &task->payload.emitter;

    if (eg_render_w11_init_spawn_target(
            task,
            source_entity,
            param,
            attach_id,
            &payload->data_ptr,
            &payload->part_id,
            &payload->owner_id_3c
        ) == 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    eg_render_w11_resolve_spawn_transform(
        task,
        source_entity,
        param,
        payload->data_ptr,
        payload->part_id,
        0,
        &pos,
        rot_ptr
    );

    scale.w = 1.0f;
    pos.w = 1.0f;
    rot.w = 1.0f;

    entity->pos = pos;
    entity->rot = *rot_ptr;
    entity->scale = scale;
    entity->entity_type = 5u;
    entity->data_ptr = source_entity->data_ptr;
    memset(&entity->color, 0, sizeof(entity->color));
    entity->record_index = task->slot_id;

    task->emitter_active_341 = 1u;
    task->reset_flag_27 = 0u;
    task->callback = EgRender_UpdateEmitterEffect;
    task->mode = 0;
    task->state_20 = g_egequip_default_state_id;
    task->chained_active_340 = 0u;
    task->action_done = 0;

    payload->phase1_end = ((param->flags_02 & 4u) != 0u) ? eg_render_w11_abs_dur_f32_u32(param->phases[0].dur) : 0u;
    payload->phase2_end = ((param->flags_02 & 2u) != 0u) ? eg_render_w11_abs_dur_f32_u32(param->phases[1].dur) : 0u;
    payload->phase3_end = ((param->flags_02 & 1u) != 0u) ? eg_render_w11_abs_dur_i32_u32(param->phases[2].dur) : 0u;
    payload->phase2_end += payload->phase1_end;
    payload->phase3_end += payload->phase2_end;
    payload->hit_pos = task->owner->pos;
    payload->hit_handle = NULL;
    payload->frame_counter = 0u;
    task->phase_flag = 0;
    payload->hit_param_b = eg_render_w11_compute_hit_flags(param);
    payload->hit_param_a = (u32)param->hit_param_ce;

    return (s32)task->slot_id;
}

s32 EgRender_SpawnAttachedHitEffect(
    s32 unused0,
    s32 attach_id,
    EgRenderW11EffectParam *param,
    EgRenderW11Entity *source_entity
) {
    EgRenderW11Vec4 pos;
    EgRenderW11Vec4 rot;
    EgRenderW11Vec4 scale;
    EgRenderW11Vec4 *rot_ptr = &rot;
    EgRenderW11Entity *entity = NULL;
    EgRenderW11Task *task = NULL;
    EgRenderW11AttachedHitPayload *payload;
    s32 slot_idx;

    (void)unused0;

    memset(&pos, 0, sizeof(pos));
    pos.w = 1.0f;
    memset(&rot, 0, sizeof(rot));
    rot.w = 1.0f;
    scale = g_egrender_w7_default_scale_vec;

    slot_idx = eg_render_w11_alloc_task_slot(&entity, &task);
    if (slot_idx < 0) {
        return -1;
    }

    task->slot_id = (s16)slot_idx;
    task->param = param;
    payload = &task->payload.attached_hit;

    if (eg_render_w11_init_spawn_target(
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

    eg_render_w11_resolve_spawn_transform(
        task,
        source_entity,
        param,
        payload->data_ptr,
        payload->part_id,
        1,
        &pos,
        rot_ptr
    );

    task->mode = 0;
    scale.w = 1.0f;
    pos.w = 1.0f;
    rot.w = 1.0f;
    task->emitter_active_341 = 1u;
    task->reset_flag_27 = 0u;
    task->state_20 = g_egequip_default_state_id;

    entity->pos = pos;
    entity->rot = *rot_ptr;
    entity->scale = scale;
    entity->record_index = task->slot_id;
    entity->data_ptr = task->owner->data_ptr;

    task->callback = EgRender_UpdateAttachedHitEffect;
    task->mode = 0;
    task->chained_active_340 = 0u;
    task->action_done = 0;

    payload->phase1_end = ((param->flags_02 & 4u) != 0u) ? eg_render_w11_abs_dur_f32_u32(param->phases[0].dur) : 0u;
    payload->phase2_end = ((param->flags_02 & 2u) != 0u) ? eg_render_w11_abs_dur_f32_u32(param->phases[1].dur) : 0u;
    payload->phase3_end = ((param->flags_02 & 1u) != 0u) ? eg_render_w11_abs_dur_i32_u32(param->phases[2].dur) : 0u;
    payload->phase2_end += payload->phase1_end;
    payload->phase3_end += payload->phase2_end;
    payload->owner_pos = task->owner->pos;
    payload->frame_counter = 0u;
    payload->hit_handle = NULL;
    task->phase_flag = 0;
    payload->hit_param_b = eg_render_w11_compute_hit_flags(param);
    payload->hit_param_a = (u32)param->hit_param_ce;

    return (s32)task->slot_id;
}

static s32 eg_render_w11_select_emit_params(
    const EgRenderW11Entity *actor,
    u8 *out_kind,
    f32 *out_dist_xy,
    f32 *out_max_h,
    f32 *out_min_h
) {
    const EgRenderW11EntitySub24 *sub = actor->data_ptr->sub_24;
    u8 mode13 = sub->emit_mode_13;

    if (mode13 == 2u) {
        if ((rand() & 3) == 0) {
            return 0;
        }
        *out_kind = 2u;
        *out_dist_xy = 200.0f;
        *out_max_h = 2000.0f;
        *out_min_h = 200.0f;
        return 1;
    }

    if (mode13 == 1u) {
        s32 reward;
        if ((rand() % 75) != 0) {
            return 0;
        }
        reward = g_egequip_reward_table;
        if (reward == 8 || reward == 19 || reward == 37) {
            *out_kind = 4u;
        } else {
            *out_kind = 0u;
        }
        *out_dist_xy = 2000.0f;
        *out_max_h = g_egrender_w11_emit_max_height_type1;
        *out_min_h = g_egrender_w11_emit_min_height_type1;
        return 1;
    }

    if (mode13 == 4u) {
        *out_kind = 1u;
        *out_dist_xy = 800.0f;
        *out_max_h = 4000.0f;
        *out_min_h = 4000.0f;
        return 1;
    }

    if (sub->emit_mode_12 == 2u) {
        *out_kind = 3u;
        *out_dist_xy = 2000.0f;
        *out_max_h = 2000.0f;
        *out_min_h = 200.0f;
        return 1;
    }

    return 0;
}

static void eg_render_w11_spawn_pool_entry(
    EgRenderW11SlotPool *pool,
    EgRenderW11SlotEntry *entry,
    const EgRenderW11Entity *actor,
    u8 kind,
    f32 dist_xy,
    f32 max_h,
    f32 min_h
) {
    f32 rand_inv_31 = eg_render_w11_bits_to_f32(0x30000000u);
    f32 r_scaled = ((f32)rand() * 44.0f) * rand_inv_31;
    f32 angle = r_scaled / 7.0f;
    f32 s = sinf(angle);
    f32 c = CRT__cosf(angle);

    entry->kind = kind;
    entry->active = 1u;
    entry->pos.x = actor->pos.x + (dist_xy * s);
    entry->pos.z = actor->pos.z + (dist_xy * c);
    entry->pos.y = (actor->pos.y - min_h) - (((max_h - min_h) * r_scaled) / 44.0f);

    entry->rot.x = ((((f32)rand() * g_egrender_w11_emit_angle_scale_a) * rand_inv_31) / 53.0f) - g_egrender_w11_emit_pi_a;
    entry->rot_speed = ((f32)rand() * g_egrender_w11_emit_speed_scale) * rand_inv_31;
    entry->dir_sign = (s8)(1 - ((rand() & 1) << 1));

    if (entry->kind == 1u) {
        entry->rot.y = atan2f(s, c);
        entry->timer_06 = 0u;
    } else {
        entry->rot.y = ((((f32)rand() * g_egrender_w11_emit_angle_scale_a) * rand_inv_31) / 53.0f) - g_egrender_w11_emit_pi_a;
    }

    entry->rot.z = ((((f32)rand() * g_egrender_w11_emit_angle_scale_b) * rand_inv_31) / 53.0f) - g_egrender_w11_emit_pi_b;
    entry->alpha_0c = 1u;

    if ((entry->kind == 0u || entry->kind == 4u) && pool->count != 0) {
        entry->sub_mode = 3u;
    }
}

void EgRender_EmitAmbientSlotPool(EgRenderW11SlotPool *pool) {
    s32 actor_idx;

    for (actor_idx = 0; actor_idx < g_egboot_entity_b_count; actor_idx++) {
        const EgRenderW11Entity *actor = eg_render_w11_entity_b_at(g_egboot_entity_b_list, actor_idx);
        u8 kind = 0u;
        f32 dist_xy = 0.0f;
        f32 max_h = 0.0f;
        f32 min_h = 0.0f;
        f32 dx;
        f32 dz;
        f32 abs_dx;
        f32 abs_dz;
        s32 slot_idx;

        if (eg_render_w11_select_emit_params(actor, &kind, &dist_xy, &max_h, &min_h) == 0) {
            continue;
        }

        dx = actor->pos.x - g_egfield_env_matrices.pos_x_c0;
        abs_dx = (0.0f <= dx) ? dx : -dx;
        if (20480.0f < abs_dx) {
            continue;
        }

        dz = actor->pos.z - g_egfield_env_matrices.pos_z_c8;
        abs_dz = (0.0f <= dz) ? dz : -dz;
        if (20480.0f < abs_dz) {
            continue;
        }

        if (g_egrender_w11_emit_fov_half_angle < EgUtil_AngleAbsDiff(atan2f(dx, dz), g_egfield_env_matrices.yaw_d4)) {
            continue;
        }

        for (slot_idx = 0; slot_idx < EGRENDER_W11_AMBIENT_SLOT_COUNT; slot_idx++) {
            EgRenderW11SlotEntry *entry = &pool->entries[slot_idx];
            if (entry->active == 0u) {
                eg_render_w11_spawn_pool_entry(pool, entry, actor, kind, dist_xy, max_h, min_h);
                break;
            }
        }
    }
}

static void eg_render_w11_send_init_gif_setup(void) {
    u32 buf_idx = g_egcore_gif_buffer_index;
    EgRenderW11GifQword *pkt = eg_render_w11_gif_qword_buf(buf_idx);

    eg_render_w11_write_gif_qword_u32(&pkt[0], 0x8003u, 0x10000000u, 0xEu, 0u);
    pkt[1].lo = 0x48ULL;
    pkt[1].hi = 0x42ULL;
    pkt[2].lo = 0x73001ULL;
    pkt[2].hi = 0x47ULL;
    pkt[3].lo = 0ULL;
    pkt[3].hi = 0x8ULL;

    GifDma_SendScratchpadChain((u32)(uintptr_t)pkt, 4u);
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1u) ? 1u : 0u;
}

static s32 eg_render_w11_cull_and_project_slot(
    EgRenderW11SlotEntry *entry,
    s32 pass,
    f32 cull_x,
    f32 cull_z,
    f32 sin_left,
    f32 cos_left,
    f32 sin_right,
    f32 cos_right,
    EgRenderW11Vec4 verts[3],
    EgRenderW11Vec4i out_screen[3]
) {
    f32 dx = entry->pos.x - cull_x;
    f32 dz = entry->pos.z - cull_z;
    EgRenderW11Vec4 abs_diff;
    EgRenderW11Mat44 rot_mat;
    EgRenderW11Mat44 mvp_mat;
    EgRenderW11Vec4 rel_pos;
    s32 sx;
    s32 sy;
    s32 i;

    if ((cos_left * dx) < (sin_left * dz)) {
        entry->active = 0u;
        return 0;
    }
    if ((cos_right * dz) < (sin_right * dx)) {
        entry->active = 0u;
        return 0;
    }

    abs_diff = eg_render_w11_vec4_abs_xyz(
        eg_render_w11_vec4_sub_xyz_zero_w(entry->pos, g_egfield_w8_cam_pos)
    );
    if (g_egrender_w11_cull_max_dist < abs_diff.x ||
        g_egrender_w11_cull_max_dist < abs_diff.y ||
        g_egrender_w11_cull_max_dist < abs_diff.z) {
        entry->active = 0u;
        return 0;
    }

    if ((pass & 0xFF) == 3) {
        verts[0].x = -150.0f;
        verts[0].y = -150.0f;
        verts[1].x = 0.0f;
        verts[1].y = 150.0f;
        verts[2].x = 150.0f;
        verts[2].y = -150.0f;
    }

    sceVu0RotMatrixZ(&rot_mat, &g_egfield_identity_matrix, entry->rot.z);
    sceVu0RotMatrixX(&rot_mat, &rot_mat, entry->rot.x);
    sceVu0RotMatrixY(&rot_mat, &rot_mat, entry->rot.y);

    rel_pos = eg_render_w11_vec4_sub_xyz_zero_w(entry->pos, g_egfield_w8_cam_pos);
    rot_mat.cols[3] = eg_render_w11_vec4_add_xyz(rot_mat.cols[3], rel_pos);

    eg_render_w11_mat44_mul(&mvp_mat, &g_egboot_camera_view.view_matrix, &rot_mat);
    for (i = 0; i < 3; i++) {
        out_screen[i] = eg_render_w11_vec4_project_ftoi4(
            eg_render_w11_mat44_mul_vec4(&mvp_mat, verts[i])
        );
    }

    sx = (out_screen[0].x >> 4) - 0x6C0;
    if ((u32)sx >= 0x281u) {
        entry->active = 0u;
        return 0;
    }

    sy = (out_screen[0].y >> 4) - 0x790;
    if (sy < 0 || sy >= 0x1C1) {
        entry->active = 0u;
        return 0;
    }

    if (out_screen[0].z < 0) {
        entry->active = 0u;
        return 0;
    }

    return 1;
}

static void eg_render_w11_emit_slot_triangle(
    EgRenderW11GifQword *dst,
    const EgRenderW11SlotEntry *entry,
    s32 slot_idx,
    const EgRenderW11Vec4 stqs[3],
    const EgRenderW11ColorI4 *base_rgbaq,
    const EgRenderW11Vec4i screen[3]
) {
    EgRenderW11Vec4 stq0 = stqs[1];
    EgRenderW11ColorI4 rgbaq = *base_rgbaq;

    rgbaq.a = entry->alpha_0c;
    switch (entry->kind) {
        case 0u:
        case 1u:
        case 4u: {
            f32 uv = (f32)(slot_idx & 1);
            stq0.x = uv;
            stq0.y = uv;
            break;
        }
        case 2u:
            stq0.x = 1.0f;
            stq0.y = 1.0f;
            break;
        case 3u:
            stq0.x = 0.0f;
            stq0.y = 0.0f;
            break;
        default:
            break;
    }

    eg_render_w11_write_tri_vertex(&dst[0], &stq0, &rgbaq, &screen[0]);
    eg_render_w11_write_tri_vertex(&dst[3], &stqs[1], &rgbaq, &screen[1]);
    eg_render_w11_write_tri_vertex(&dst[6], &stqs[2], &rgbaq, &screen[2]);
}

void EgRender_RenderAmbientSlotPool(void) {
    EgRenderW11Vec4 verts[3];
    EgRenderW11Vec4 stqs[3];
    EgRenderW11ColorI4 base_rgbaq;
    f32 abs_pitch;
    f32 fov_bias;
    f32 yaw;
    f32 cull_x;
    f32 cull_z;
    f32 sin_left;
    f32 cos_left;
    f32 sin_right;
    f32 cos_right;
    s32 pass;
    s32 i;

    for (i = 0; i < 3; i++) {
        verts[i] = g_egrender_w11_tri_verts[i];
        stqs[i] = g_egrender_w11_tri_stqs[i];
    }
    base_rgbaq = g_egrender_w11_tri_rgbaq;

    abs_pitch = g_egfield_env_matrices.pitch_d0;
    if (abs_pitch < 0.0f) {
        abs_pitch = -abs_pitch;
    }
    fov_bias = abs_pitch + g_egrender_w11_cull_fov_bias;
    yaw = g_egfield_env_matrices.yaw_d4;

    cull_x = g_egfield_env_matrices.pos_x_c0 - (sinf(yaw) * 20480.0f);
    cull_z = g_egfield_env_matrices.pos_z_c8 - (CRT__cosf(yaw) * 20480.0f);
    sin_left = sinf(yaw - fov_bias);
    cos_left = CRT__cosf(yaw - fov_bias);
    sin_right = sinf(yaw + fov_bias);
    cos_right = CRT__cosf(yaw + fov_bias);

    eg_render_w11_send_init_gif_setup();

    for (pass = 4; pass >= 0; pass--) {
        EgRenderW11GifQword *pkt = eg_render_w11_gif_qword_buf(g_egcore_gif_buffer_index);
        EgRenderW11GifQword *cur = &pkt[4];
        s32 tri_vert_count = 0;

        eg_render_w11_write_gif_qword_u32(&pkt[0], 2u, 0x10000000u, 0xEu, 0u);
        pkt[1].lo = 0x60ULL;
        pkt[1].hi = 0x14ULL;
        pkt[2].lo = g_egrender_w11_slot_tex0_table[pass];
        pkt[2].hi = 0x06ULL;
        eg_render_w11_write_gif_qword_u32(&pkt[3], 0u, 0x3029C000u, 0x412u, 0u);

        for (i = 0; i < EGRENDER_W11_AMBIENT_SLOT_COUNT; i++) {
            EgRenderW11SlotEntry *entry = &g_egrender_slot_pool.entries[i];
            EgRenderW11Vec4i screen[3];

            if (entry->active == 0u || (s32)entry->kind != pass) {
                continue;
            }
            if (eg_render_w11_cull_and_project_slot(
                    entry,
                    pass,
                    cull_x,
                    cull_z,
                    sin_left,
                    cos_left,
                    sin_right,
                    cos_right,
                    verts,
                    screen
                ) == 0) {
                continue;
            }

            tri_vert_count += 3;
            eg_render_w11_emit_slot_triangle(cur, entry, i, stqs, &base_rgbaq, screen);
            cur += 9;
        }

        if (tri_vert_count != 0) {
            u32 qwc = (u32)(cur - pkt);
            pkt[3].lo = (u64)((u32)tri_vert_count | 0x8000u) | (0x3029C000ULL << 32);
            GifDma_SendScratchpadChain((u32)(uintptr_t)pkt, qwc);
            g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1u) ? 1u : 0u;
        }
    }
}

static f32 eg_render_w11_update_heading_history(EgRenderW11SpecialEntity *entity) {
    f32 sum = 0.0f;
    s32 i;

    entity->heading_history[0] = atan2f(
        g_egfield_spawn_pos.pos.x - g_egfield_spawn_pos.prev_pos.x,
        g_egfield_spawn_pos.pos.z - g_egfield_spawn_pos.prev_pos.z
    );

    for (i = 15; i > 0; i--) {
        sum += EgUtil_AngleAbsDiff(entity->heading_history[i], entity->heading_history[i - 1]);
        entity->heading_history[i] = entity->heading_history[i - 1];
    }

    return sum;
}

static void eg_render_w11_update_special_approach(EgRenderW11SpecialEntity *entity) {
    s32 bone_idx;
    EgRenderW11Vec4 bone_pos;
    EgRenderW11Vec4 diff;
    f32 dist;

    EgField_UpdateEntityAnimAlt(&entity->base, 2, 0);
    bone_idx = g_egfield_upper_bone_indices[1];
    EgField_ComputeBoneWorldTransform(
        &g_egfield_spawn_pos,
        eg_render_w11_bone_ptr(&g_egfield_spawn_pos, (u32)bone_idx),
        &bone_pos,
        NULL
    );

    diff = eg_render_w11_vec4_sub_xyz_zero_w(bone_pos, entity->base.pos);
    diff.y -= 250.0f;
    dist = sqrtf((diff.x * diff.x) + (diff.y * diff.y) + (diff.z * diff.z));

    if (dist < 200.0f) {
        s32 i;

        entity->state_1f0 = 3u;
        entity->bone_idx_1f1 = (u8)g_egfield_upper_bone_indices[1];
        entity->angle_diff_1fc = EgUtil_AngleSignedDiff(g_egfield_spawn_pos.rot.y, entity->base.rot.y);
        entity->base.pos = bone_pos;
        entity->heading_history[0] = atan2f(
            g_egfield_spawn_pos.pos.x - g_egfield_spawn_pos.prev_pos.x,
            g_egfield_spawn_pos.pos.z - g_egfield_spawn_pos.prev_pos.z
        );
        for (i = 1; i < 16; i++) {
            entity->heading_history[i] = 0.0f;
        }
        return;
    }

    EgWorld_LerpStepWrappedAngle(
        &entity->base.rot.y,
        atan2f(diff.x, diff.z),
        0.25f,
        g_egrender_w11_entity_turn_step
    );
    entity->base.pos.x += sinf(entity->base.rot.y) * 200.0f;
    entity->base.pos.y += entity->fall_vel_1f8;
    entity->base.pos.z += CRT__cosf(entity->base.rot.y) * 200.0f;
    entity->fall_vel_1f8 += 10.0f;
}

static void eg_render_w11_update_special_attached(EgRenderW11SpecialEntity *entity) {
    EgRenderW11Vec4 bone_pos;
    EgRenderW11Vec4 bone_rot;

    EgField_UpdateEntityAnimAlt(&entity->base, 3, 0);
    EgField_ComputeBoneWorldTransform(
        &g_egfield_spawn_pos,
        eg_render_w11_bone_ptr(&g_egfield_spawn_pos, entity->bone_idx_1f1),
        &bone_pos,
        &bone_rot
    );
    entity->base.pos = bone_pos;

    EgUtil_StepAngleVec3Linear(
        eg_render_w11_vec4_as_vec3(&bone_rot),
        eg_render_w11_vec4_as_vec3(&entity->base.rot),
        1.0f,
        g_egrender_w11_entity_bone_angle_step
    );

    if ((g_egequip_default_state_id & 3) == 0) {
        f32 turn_sum = eg_render_w11_update_heading_history(entity);
        if (entity->turn_thresh_204 < (turn_sum * g_egrender_w11_rad_to_deg)) {
            entity->state_1f0 = 4u;
        }
    }

    if (((u32)(rand() & 0xFFFF) * 60u) >> 16 == 0u) {
        u32 pending_idx = ((u32)(rand() & 0xFFFF) * (u32)entity->entry_count_200) >> 16;
        EgWorld_EnqueuePendingEntry((u8)pending_idx, 4);
        if (((u32)(rand() & 0xFFFF) >> 13) == 0u) {
            EgAnim_ApplyStatusTimerMask(0x80u);
        }
    }

    if (g_egfield_spawn_pos.hit_flags_150 != 0u) {
        entity->state_1f0 = 4u;
    }
}

void EgRender_UpdateSpecialBossEntity(EgRenderW11SpecialEntity *entity) {
    if (entity->state_1f0 >= 3u) {
        entity->link_1f4->link_active_1f0 = 0;
    }

    switch (entity->state_1f0) {
        case 0u:
            if (EgField_UpdateEntityAnimAlt(&entity->base, 0, 0) != 0) {
                entity->state_1f0 = 1u;
                entity->fall_vel_1f8 = -100.0f;
            }
            break;
        case 1u: {
            EgRenderW11Vec4 diff;
            EgRenderW11Vec4 sq;
            f32 dist;

            EgField_UpdateEntityAnimAlt(&entity->base, 1, 1);
            diff = eg_render_w11_vec4_sub_xyz_zero_w(g_egfield_spawn_pos.pos, entity->base.pos);
            entity->base.rot.y = atan2f(diff.x, diff.z);
            sq = eg_render_w11_vec4_sq_xyz(diff);
            dist = sqrtf(sq.x + sq.y + sq.z);
            if (dist < 2000.0f && g_egequip_global_action_mode != 0u) {
                entity->state_1f0 = 2u;
            }
            break;
        }
        case 2u:
            eg_render_w11_update_special_approach(entity);
            break;
        case 3u:
            eg_render_w11_update_special_attached(entity);
            break;
        case 4u:
            g_egequip_crest_spawn_flag = 0u;
            entity->state_1f0 = 5u;
            break;
        case 5u:
            entity->base.pos.y -= 250.0f;
            EgRender_DispatchEffectSlot(
                0,
                g_egfield_gauge_cfg.special_effect_id_60,
                0xFB,
                &g_egfield_gauge_cfg.special_effect_slot_64,
                entity
            );
            entity->state_1f0 = 6u;
            entity->timer_208 = 300.0f;
            entity->base.dead_flag_143 = 1u;
            break;
        case 6u: {
            f32 t = entity->timer_208;
            entity->timer_208 = t - 1.0f;
            if (t < 0.0f) {
                entity->base.data_ptr = NULL;
            }
            break;
        }
        default:
            break;
    }
}
