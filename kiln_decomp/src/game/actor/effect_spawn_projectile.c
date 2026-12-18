#include "actor/effect_spawn_projectile.h"

static f32 eg_actor_w9_rand_wrapped_rad(void) {
    const f32 pi = 3.1415925f;
    const f32 two_pi = 6.283185f;
    f32 deg = 360.0f - ((f32)rand() * 360.0f * EG_ACTOR_W9_RAND_INV_SCALE);
    f32 rad = (deg * pi) / 180.0f;

    if (rad > pi) {
        rad -= two_pi;
    }
    return rad;
}

static s32 eg_actor_w9_find_free_task_slot(void) {
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < EG_ACTOR_W9_TASK_COUNT; slot_idx++) {
        if (g_egmenu_task_entities[slot_idx].data_ptr == NULL &&
            g_egmenu_tasks[slot_idx].active_id != g_egequip_default_state_id) {
            return slot_idx;
        }
    }
    return -1;
}

static s32 eg_actor_w9_find_render_entry(s32 effect_id, s32 host_mode) {
    s32 entry_idx;

    if (host_mode == 0) {
        for (entry_idx = 0; entry_idx < EG_ACTOR_W9_LOOKUP_COUNT; entry_idx++) {
            if (g_egactor_lookup_table_b[entry_idx] != -1 &&
                (s32)g_egscript_render_slot_pool[entry_idx].effect_id == effect_id) {
                return entry_idx;
            }
        }
    } else {
        for (entry_idx = 0; entry_idx < EG_ACTOR_W9_LOOKUP_COUNT; entry_idx++) {
            s8 tag = g_egactor_lookup_table_b[entry_idx];

            if (tag != -1 &&
                (s32)g_egscript_render_slot_pool[entry_idx].effect_id == effect_id &&
                (u8)tag < 2U) {
                return entry_idx;
            }
        }
    }
    return -1;
}

static s32 eg_actor_w9_alloc_work_buffer(u8 **out_saved_cursor) {
    s32 work_idx;

    for (work_idx = 0; work_idx < EG_ACTOR_W9_WORK_BUFFER_COUNT; work_idx++) {
        if (g_egmenu_work_buffers[work_idx].terminator == 0U) {
            g_egmenu_work_buffers[work_idx].terminator = 1U;
            *out_saved_cursor = g_egcore_draw_slice_cursor;
            g_egcore_draw_slice_cursor = eg_actor_w9_work_buf_ptr(work_idx);
            return work_idx;
        }
    }
    return -1;
}

static s32 eg_actor_w9_setup_player_host(
    EgActorW9Task *task,
    EgActorW9Entity *parent_entity,
    EgActorW9ProjectileParam *param,
    s32 part_id) {
    EgActorW9ProjectilePayload *payload = &task->payload;
    u8 tag = param->tag_03;
    s32 sub_idx;

    task->host_mode = 0;
    task->owner = &g_egfield_spawn_pos;

    if (tag == 0xFBU || tag == 0xFFU) {
        EgActorW9EntityData *data_ptr = parent_entity->data_ptr;
        payload->part_id = 0xFF;
        payload->data_ptr = data_ptr;
        payload->data_id = data_ptr->id;
    } else if (tag == 0xFDU) {
        EgActorW9EntityData *data_ptr = parent_entity->data_ptr;
        payload->part_id = (s32)tag;
        payload->data_ptr = data_ptr;
        payload->data_id = data_ptr->id;
    } else if (tag == 0x64U || tag == 0x65U) {
        EgActorW9EntityData *data_ptr = parent_entity->data_ptr;
        payload->part_id = (part_id == 0x0A) ? 0xFF : part_id;
        payload->data_ptr = data_ptr;
        payload->data_id = data_ptr->id;
    } else {
        u32 slot_eq = (u32)tag / 10U;
        EgActorW9EntityData *eq_data = g_egfield_equip_slots[slot_eq].data_ptr;

        payload->part_id = (s32)((u32)tag % 10U);
        payload->data_ptr = eq_data;
        payload->data_id = eq_data->id;
    }

    for (sub_idx = 0; sub_idx < EG_ACTOR_W9_EQUIP_SLOT_COUNT; sub_idx++) {
        if (g_egfield_equip_slots[sub_idx].data_ptr == parent_entity->data_ptr) {
            task->target_id = (s16)sub_idx;
            break;
        }
    }

    payload->data_id = parent_entity->data_ptr->id;
    return payload->part_id;
}

static s32 eg_actor_w9_setup_child_host(
    EgActorW9Task *task,
    EgActorW9Entity *parent_entity,
    EgActorW9ProjectileParam *param) {
    EgActorW9ProjectilePayload *payload = &task->payload;
    EgActorW9EntityData *data_ptr = parent_entity->data_ptr;
    EgActorW9Task *owner_task = &g_egmenu_tasks[parent_entity->slot_id];
    EgActorW9Entity *grandparent = owner_task->owner;
    u8 gp_type = grandparent->entity_type;

    task->owner = parent_entity;
    payload->data_ptr = data_ptr;
    payload->data_id = data_ptr->id;
    task->host_mode = (s32)gp_type;

    if (gp_type == 0U) {
        task->target_id = owner_task->target_id;
    } else if (gp_type == 5U) {
        EgActorW9Task *gp_task = &g_egmenu_tasks[grandparent->slot_id];
        EgActorW9Entity *ggp = gp_task->owner;
        u8 ggp_type = ggp->entity_type;

        task->host_mode = (s32)ggp_type;
        if (ggp_type == 0U) {
            task->target_id = gp_task->target_id;
        }
    }

    if ((parent_entity->data_ptr->flags_01 & 1U) != 0U && param->tag_03 != 0xFAU) {
        payload->part_id = 0;
        return 0;
    }

    payload->part_id = 0xFF;
    return 0xFF;
}

static void eg_actor_w9_aim_at_player_target(
    EgActorW9Entity *entity_slot,
    EgActorW9Vec4 *saved_rot) {
    EgActorW9TargetNode *target = g_egfield_player_status.target_f8;
    f32 target_y = target->pos.y - target->height_offset;
    f32 dy = target_y - entity_slot->pos.y;
    f32 abs_dy = (dy >= 0.0f) ? dy : -dy;
    f32 dx = target->pos.x - entity_slot->pos.x;
    f32 dz = target->pos.z - entity_slot->pos.z;
    f32 dist_sq = (dx * dx) + (dz * dz);
    f32 horiz_dist = sqrtf(dist_sq);
    f32 pitch_raw = atan2f(abs_dy, horiz_dist);
    f32 signed_pitch;

    if (entity_slot->pos.y < target_y) {
        signed_pitch = (pitch_raw >= 0.0f) ? -pitch_raw : pitch_raw;
    } else {
        signed_pitch = (pitch_raw >= 0.0f) ? pitch_raw : -pitch_raw;
    }

    entity_slot->rot.x = signed_pitch;
    saved_rot->x = signed_pitch;
    saved_rot->y = entity_slot->rot.y;
}

static s32 eg_actor_w9_assign_type3_sub_param(
    EgActorW9Task *task,
    EgActorW9Entity *parent_entity) {
    u8 kind = parent_entity->model_info->kind_byte;
    u8 *bone_table = parent_entity->data_ptr->bone_table;

    if (kind == 0xCU) {
        task->sub_param = bone_table + 0x80;
    } else if (kind == 0xDU) {
        task->sub_param = bone_table + 0x98;
    } else if (kind == 0xEU) {
        task->sub_param = bone_table + 0xB0;
    } else if (kind == 0xFU) {
        task->sub_param = bone_table + 0xC8;
    } else {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return 0;
    }
    task->state_id = 0;
    return 1;
}

static u32 eg_actor_w9_build_hit_mask(u8 hit_flag) {
    u32 hi_bits = (u32)(hit_flag & 0x18U);
    u32 lo_bits = (u32)(hit_flag & 7U);
    u32 mask;

    if (hi_bits == 0x00U) {
        mask = 0x200U;
    } else if (hi_bits == 0x08U) {
        mask = 0x400U;
    } else if (hi_bits == 0x10U) {
        mask = 0x100U;
    } else if (hi_bits == 0x18U) {
        mask = 0x800U;
    } else {
        mask = 2U;
    }

    if (lo_bits == 1U) {
        mask |= 0x20U;
    } else if (lo_bits == 2U) {
        mask |= 0x40U;
    } else if (lo_bits == 3U) {
        mask |= 0x80U;
    } else if (lo_bits == 4U) {
        mask |= 0x10U;
    }
    return mask;
}

s32 EgActor_SpawnProjectileEffectTask(
    s32 unused_id,
    s32 part_id,
    EgActorW9ProjectileParam *param,
    EgActorW9Entity *parent_entity) {
    EgActorW9Vec4 local_pos;
    EgActorW9Vec4 saved_rot;
    EgActorW9Vec4 local_rot;
    EgActorW9Vec4 local_scale;
    EgActorW9Entity *entity_slot;
    EgActorW9Task *task;
    EgActorW9ProjectilePayload *payload;
    s32 slot_idx;
    s32 resolved_part_id;
    s32 entry_idx;
    s32 work_idx = 0;
    u8 *saved_cursor = NULL;
    u8 rot_sel;
    u8 jitter_mode;
    u8 flags_02;

    (void)unused_id;

    memset(&local_pos, 0, sizeof(local_pos));
    local_pos.w = 1.0f;
    memset(&local_rot, 0, sizeof(local_rot));
    local_rot.w = 1.0f;
    local_scale = g_egrender_w7_default_scale_vec;

    slot_idx = eg_actor_w9_find_free_task_slot();
    if (slot_idx < 0) {
        return -1;
    }

    entity_slot = &g_egmenu_task_entities[slot_idx];
    task = &g_egmenu_tasks[slot_idx];
    payload = &task->payload;
    task->slot_id = (s16)slot_idx;
    task->param = param;

    switch (parent_entity->entity_type) {
    case 0:
        resolved_part_id = eg_actor_w9_setup_player_host(task, parent_entity, param, part_id);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 9: {
        EgActorW9EntityData *data_ptr = parent_entity->data_ptr;
        u8 tag = param->tag_03;

        task->owner = parent_entity;
        task->host_mode = (s32)parent_entity->entity_type;
        payload->data_id = data_ptr->id;
        payload->data_ptr = data_ptr;
        if (tag == 0x64U || tag == 0x65U) {
            if (part_id == 0xFB) {
                resolved_part_id = 0xFF;
                payload->part_id = 0xFF;
            } else {
                resolved_part_id = part_id;
                payload->part_id = part_id;
            }
        } else {
            resolved_part_id = (s32)tag;
            payload->part_id = (s32)tag;
        }
        break;
    }
    case 5:
        resolved_part_id = eg_actor_w9_setup_child_host(task, parent_entity, param);
        break;
    case 6:
    case 7:
    case 8:
    default:
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    if (param->tag_03 == 0x65U ||
        (parent_entity->entity_type == 5U && (parent_entity->data_ptr->flags_01 & 1U) != 0U)) {
        u8 *bone_ptr = task->owner->model_info->bone_data + (resolved_part_id * 0xC0);

        EgField_ComputeBoneWorldTransform(task->owner, bone_ptr, &entity_slot->pos, NULL);
        local_rot = parent_entity->rot;
    } else if (resolved_part_id == 0xFD) {
        local_pos = parent_entity->push_work;
        local_rot = parent_entity->rot;
    } else if (resolved_part_id == 0xFF) {
        local_pos = parent_entity->pos;
        local_rot = parent_entity->rot;
    } else {
        EgCore_EvalEntityPartTransformA(task->owner, payload->data_ptr, resolved_part_id, &local_pos, &local_rot);
    }

    saved_rot = local_rot;

    rot_sel = (u8)(param->flags_05 & 0xFU);
    if (rot_sel == 2U || rot_sel == 4U || rot_sel == 8U) {
        local_rot = g_egmenu_fx_zero_vec;
    } else if (rot_sel == 1U) {
        local_rot = parent_entity->rot;
    } else {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    task->state_id = 0;
    local_scale.w = 1.0f;
    local_pos.w = 1.0f;
    local_rot.w = 1.0f;
    task->reset_pending_341 = 0U;
    task->locked = 0U;
    task->alloc_tag = g_egequip_default_state_id;

    jitter_mode = (u8)(param->flags_02 & 0x30U);
    if (jitter_mode == 0x10U) {
        local_rot.y = eg_actor_w9_rand_wrapped_rad();
    } else if (jitter_mode == 0x20U) {
        local_rot.z = eg_actor_w9_rand_wrapped_rad();
    } else if (jitter_mode == 0x30U) {
        local_rot.y = eg_actor_w9_rand_wrapped_rad();
        local_rot.z = eg_actor_w9_rand_wrapped_rad();
    }

    entry_idx = eg_actor_w9_find_render_entry((s32)param->effect_id_04, task->host_mode);
    if (entry_idx < 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    if ((g_egscript_render_slot_pool[entry_idx].flags_01 & 1U) != 0U) {
        work_idx = eg_actor_w9_alloc_work_buffer(&saved_cursor);
        if (work_idx < 0) {
            Entity_ResetSlot((u32)(s32)entity_slot->slot_id);
            return -1;
        }
        task->work_buf_id = work_idx;
    }

    EgCore_InitEntitySlot(entity_slot, &g_egscript_render_slot_pool[entry_idx], 5, &local_pos, &local_rot, &local_scale);

    if ((g_egscript_render_slot_pool[entry_idx].flags_01 & 1U) != 0U) {
        EgCore_UpdateModelMatrixAndQuad(entity_slot, 0);
        if (eg_actor_w9_cursor_within_work_buf(g_egcore_draw_slice_cursor, work_idx) == 0) {
            Entity_ResetSlot((u32)(s32)task->slot_id);
            return -1;
        }
        g_egcore_draw_slice_cursor = saved_cursor;
    } else {
        entity_slot->anim_frame = entity_slot->data_ptr->header_byte;
    }

    if (task->owner->entity_type == 0U) {
        u8 act = g_egmenu_fx_player_state->action_state;

        if ((u8)(act - 0x32U) < 4U || act == 0x37U) {
            task->callback = EgRender_UpdateLinearProjectileEffect;
            entity_slot->rot.x = saved_rot.x;
            entity_slot->rot.y = saved_rot.y;
        } else if (g_egfield_player_status.lock_flag_e0 == 1U && (u8)(act - 0x20U) < 3U) {
            eg_actor_w9_aim_at_player_target(entity_slot, &saved_rot);
            saved_rot.y = entity_slot->rot.y;
            task->callback = EgRender_UpdateDirectionalTrailEffect;
        } else {
            task->callback = EgRender_UpdateLinearProjectileEffect;
            entity_slot->rot.y = saved_rot.y;
        }
    } else {
        task->callback = EgRender_UpdateLinearProjectileEffect;
        entity_slot->rot.y = saved_rot.y;
    }

    task->state_id = 0;
    if (parent_entity->entity_type == 3U) {
        if (eg_actor_w9_assign_type3_sub_param(task, parent_entity) == 0) {
            return -1;
        }
    }

    payload->rot = saved_rot;
    payload->rot.x = EgUtil_WrapAngle(payload->rot.x);
    payload->rot.y = EgUtil_WrapAngle(payload->rot.y);
    payload->rot.z = 0.0f;
    payload->rot.w = 1.0f;
    payload->hit_radius_raw = (u32)param->hit_radius_cc;
    payload->speed = param->speed_68;
    entity_slot->slot_id = task->slot_id;
    payload->zero_34 = 0U;
    task->chained_active_340 = 1U;
    task->state_id = 0;
    task->action_done = 0;

    flags_02 = param->flags_02;
    payload->phase1_end_frame = ((flags_02 & 4U) != 0U) ? param->phase1_dur : 0U;
    payload->phase2_end_frame = ((flags_02 & 2U) != 0U) ? param->phase2_dur : 0U;
    payload->phase3_end_frame = ((flags_02 & 1U) != 0U) ? param->phase3_dur : 0U;
    payload->phase2_end_frame += payload->phase1_end_frame;
    payload->phase3_end_frame += payload->phase2_end_frame;

    payload->hit_pos = task->owner->pos;
    payload->frame_counter = 0U;
    payload->zero_34 = 0U;
    task->phase_flag = 0;

    if (task->owner->entity_type == 0U) {
        u8 kind = task->owner->model_info->kind_byte;
        payload->non_projectile_kind_53 = ((u8)(kind - 0x20U) < 3U) ? 0U : 1U;
    }

    if ((flags_02 & 8U) != 0U) {
        payload->mask_5c = eg_actor_w9_build_hit_mask(param->hit_flag_c8);
    } else {
        payload->mask_5c = 0x8000U;
    }

    payload->param_58 = (u32)param->param_ce;
    return (s32)task->slot_id;
}

void EgActor_RenderTrailEffect(void) {
    EgActorW9TrailPacket packet;
    EgActorW9Mat44 rot_mat;
    s32 active_slot = g_egmenu_fx_trail_state.active_slot_id;
    s32 span_count;
    s32 vertex_count = 0;
    s32 idx;
    s32 qwc;

    if (active_slot == -1 || active_slot >= 351) {
        return;
    }

    packet.dma.tag_word = 0x70000000U;
    packet.dma.addr = 0U;
    packet.dma.pad_08 = 0U;
    packet.dma.pad_0c = 0U;

    packet.ad_tag.lo = 0x2026400000000001ULL;
    packet.ad_tag.hi = 0xFFFFFFFFFFFFFFEEULL;
    packet.test_1.data = 0x0000000000071001ULL;
    packet.test_1.reg = 0x0000000000000047ULL;
    packet.alpha_1.data = 0x0000000000000048ULL;
    packet.alpha_1.reg = 0x0000000000000042ULL;
    packet.strip_tag.lo = 0x3026400000008000ULL;
    packet.strip_tag.hi = 0xFFFFFFFFFFFFF441ULL;

    sceVu0RotMatrixZ(&rot_mat, &g_egfield_identity_matrix, EgUtil_WrapAngle(g_egmenu_fx_trail_state.base_rot.z));
    sceVu0RotMatrixX(&rot_mat, &rot_mat, EgUtil_WrapAngle(g_egmenu_fx_trail_state.base_rot.x));
    sceVu0RotMatrixY(&rot_mat, &rot_mat, EgUtil_WrapAngle(g_egmenu_fx_trail_state.base_rot.y));

    (void)(g_egfield_spawn_pos.pos.x - g_egfield_w8_cam_pos.x);
    (void)(g_egfield_spawn_pos.pos.y - g_egfield_w8_cam_pos.y);
    (void)(g_egfield_spawn_pos.pos.z - g_egfield_w8_cam_pos.z);

    rot_mat = eg_actor_w9_vu0_mul_mat44(&g_egboot_camera_view.view_matrix, &rot_mat);

    span_count = ((g_egmenu_fx_trail_state.point_count - 1) << 2) + 1;
    for (idx = 0; idx < span_count; idx++) {
        if (g_egmenu_fx_trail_state.colors[idx].a > 0) {
            packet.verts[vertex_count].color = g_egmenu_fx_trail_state.colors[idx];
            packet.verts[vertex_count].xyz_a =
                eg_actor_w9_vu0_project_ftoi4(&rot_mat, g_egmenu_fx_trail_state.ctrl_pts_a[idx]);
            packet.verts[vertex_count].xyz_b =
                eg_actor_w9_vu0_project_ftoi4(&rot_mat, g_egmenu_fx_trail_state.ctrl_pts_b[idx]);
            vertex_count++;
        }
    }

    qwc = (vertex_count * 3) + 4;
    packet.strip_tag.lo = (packet.strip_tag.lo & ~0x7FFFULL) | (u64)(u32)(vertex_count & 0x7FFF);
    packet.dma.tag_word |= (u32)qwc;

    FlushCache(0);
    sceGsSyncPath(0, 0);
    EG_ACTOR_W9_DMAC_D2_QWC = 0U;
    EG_ACTOR_W9_DMAC_D2_TADR = eg_actor_w9_dma_phys_addr(&packet);
    FlushCache(0);
    EG_ACTOR_W9_DMAC_D2_CHCR = 0x145U;
    sceGsSyncPath(0, 0);

    g_egmenu_fx_trail_state.step_counter++;
    for (idx = 0; idx < g_egmenu_fx_trail_state.step_counter; idx++) {
        s32 alpha = g_egmenu_fx_trail_state.colors[idx].a;

        if ((alpha - 1) >= 0) {
            g_egmenu_fx_trail_state.colors[idx].a = alpha - 4;
        }
    }
}
