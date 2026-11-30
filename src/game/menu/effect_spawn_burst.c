#include "common.h"
#include "menu/effect_spawn_burst.h"

s32 EgMenu_SpawnBurstEffect(s32 effect_id, s32 attach_node, EgMenuFxBurstParam *burst_param, EgMenuFxEntity *parent_entity) {
    EgMenuFxVec4 spawn_pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    EgMenuFxVec4 spawn_scale = g_egmenu_fx_default_scale;
    EgMenuFxVec4 spawn_rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    EgMenuFxEntity *entity_slot = NULL;
    EgMenuFxTask *task_slot = NULL;
    s32 slot_index;
    s32 entry_index;
    f32 rand_sample;

    for (slot_index = 0; slot_index < EG_MENU_FX_ENTITY_COUNT; slot_index++) {
        if (g_egmenu_fx_entities[slot_index].data_ptr == NULL &&
            g_egmenu_fx_tasks[slot_index].alloc_tag != g_egmenu_fx_active_id) {
            if (burst_param == NULL) {
                return -1;
            }
            entity_slot = &g_egmenu_fx_entities[slot_index];
            task_slot = &g_egmenu_fx_tasks[slot_index];
            task_slot->param = burst_param;
            task_slot->slot_id = (s16)slot_index;
            break;
        }
    }

    if (slot_index >= EG_MENU_FX_ENTITY_COUNT) {
        return -1;
    }

    if (attach_node == 0xFF) {
        spawn_pos = parent_entity->pos;
    } else {
        EgMenu_GetAttachTransform(parent_entity, parent_entity->data_ptr, attach_node, &spawn_pos, &spawn_rot);
    }

    spawn_rot = g_egmenu_fx_zero_vec;
    spawn_scale.w = 1.0f;
    spawn_rot.z = 0.0f;
    spawn_pos.w = 1.0f;
    spawn_rot.w = 1.0f;

    if (parent_entity->entity_type == 0) {
        for (entry_index = 0; entry_index < EG_MENU_FX_TABLE_COUNT; entry_index++) {
            if (g_egmenu_fx_slot_flags[entry_index] != -1 &&
                g_egmenu_fx_effect_table[entry_index].effect_id == effect_id) {
                EgMenu_InitEntityEffect(entity_slot, &g_egmenu_fx_effect_table[entry_index], 5, &spawn_pos, &spawn_rot, &spawn_scale);
                break;
            }
        }
    } else {
        for (entry_index = 0; entry_index < EG_MENU_FX_TABLE_COUNT; entry_index++) {
            if (g_egmenu_fx_slot_flags[entry_index] != -1 &&
                g_egmenu_fx_effect_table[entry_index].effect_id == effect_id &&
                (u8)g_egmenu_fx_slot_flags[entry_index] < 2) {
                EgMenu_InitEntityEffect(entity_slot, &g_egmenu_fx_effect_table[entry_index], 5, &spawn_pos, &spawn_rot, &spawn_scale);
                break;
            }
        }
    }

    if (entry_index >= EG_MENU_FX_TABLE_COUNT) {
        EgMenu_ReleaseEffectSlot(task_slot->slot_id);
        return -1;
    }

    entity_slot->slot_id = task_slot->slot_id;
    entity_slot->first_data_byte = entity_slot->data_ptr->header_byte;
    task_slot->last_active_id = g_egmenu_fx_active_id;
    task_slot->flag_active_ext = 0;
    entity_slot->alpha = 0.0f;
    task_slot->callback = g_egmenu_fx_burst_callback;
    task_slot->locked = (burst_param->lock_mode == 1) ? 1 : 0;
    task_slot->payload.burst.attach_node = attach_node;

    if (parent_entity->entity_type != 0) {
        task_slot->parent_entity = parent_entity;
        task_slot->payload.burst.saved_pos = parent_entity->pos;
    } else {
        task_slot->parent_entity = &g_egmenu_fx_fallback_entity;
        task_slot->payload.burst.saved_pos = g_egmenu_fx_fallback_entity.pos;
        for (entry_index = 0; entry_index < EG_MENU_FX_SUB_COUNT; entry_index++) {
            if (parent_entity->data_ptr == g_egmenu_fx_sub_entities[entry_index].data_ptr) {
                task_slot->sub_index = (s16)entry_index;
                break;
            }
        }
    }

    task_slot->payload.burst.parent_data_ptr = parent_entity->data_ptr;
    task_slot->payload.burst.state = 1;
    task_slot->payload.burst.base_pos = entity_slot->pos;
    task_slot->payload.burst.counter = 0;

    do {
        rand_sample = burst_param->range_x_max - ((f32)rand() * burst_param->range_x_max * EG_MENU_FX_RAND_INV_SCALE);
        task_slot->payload.burst.rand_x = rand_sample;
    } while (rand_sample < burst_param->range_x_min || rand_sample > burst_param->range_x_max);

    do {
        rand_sample = burst_param->range_y_max - ((f32)rand() * burst_param->range_y_max * EG_MENU_FX_RAND_INV_SCALE);
        task_slot->payload.burst.rand_y = rand_sample;
    } while (rand_sample < burst_param->range_y_min || rand_sample > burst_param->range_y_max);

    task_slot->payload.burst.init_x = task_slot->payload.burst.rand_x;
    task_slot->payload.burst.rand_angle = 360.0f - ((f32)rand() * 360.0f * EG_MENU_FX_RAND_INV_SCALE);
    task_slot->aux_state = 0;
    task_slot->active = 0;

    return task_slot->slot_id;
}

void EgMenu_UpdateTrailEffect(EgMenuFxEntity *entity, EgMenuFxTask *task) {
    EgMenuFxVec4 pos_a = { 0.0f, 0.0f, 0.0f, 1.0f };
    EgMenuFxVec4 pos_b = { 0.0f, 0.0f, 0.0f, 1.0f };
    s32 i;

    if (g_egmenu_fx_trail_state.active_slot_id != entity->slot_id) {
        EgMenu_ReleaseEffectSlot(entity->slot_id);
        return;
    }

    if (task->active == 0) {
        u8 action_state = g_egmenu_fx_player_state->action_state;
        if ((action_state >= 4 && action_state <= 7) ||
            (action_state >= 10 && action_state <= 13) ||
            action_state == 17) {
            task->payload.trail.step = task->payload.trail.max_step;
            task->active = 1;
        }
    }

    if (task->payload.trail.step < task->payload.trail.max_step) {
        s32 point_count;
        s32 max_sample;

        if (task->payload.trail.step + 1 == task->payload.trail.max_step) {
            EgMenu_SampleSubSlotPos(&g_egmenu_fx_sub_entities[0], g_egmenu_fx_sub_entities[0].data_ptr, 0, &pos_a, NULL);
            point_count = g_egmenu_fx_trail_state.point_count;
            g_egmenu_fx_trail_state.ctrl_x_a[point_count] = pos_a.x;
            g_egmenu_fx_trail_state.ctrl_y_a[point_count] = pos_a.y;
            g_egmenu_fx_trail_state.ctrl_z_a[point_count] = pos_a.z;
            g_egmenu_fx_trail_state.ctrl_x_b[point_count] = pos_a.x;
            g_egmenu_fx_trail_state.ctrl_y_b[point_count] = pos_a.y;
            g_egmenu_fx_trail_state.ctrl_z_b[point_count] = pos_a.z;
            g_egmenu_fx_trail_state.point_count = point_count + 1;
        } else {
            EgMenu_SampleSubSlotPos(&g_egmenu_fx_sub_entities[0], g_egmenu_fx_sub_entities[0].data_ptr, 0, &pos_a, NULL);
            EgMenu_SampleSubSlotPos(&g_egmenu_fx_sub_entities[0], g_egmenu_fx_sub_entities[0].data_ptr, 1, &pos_b, NULL);
            point_count = g_egmenu_fx_trail_state.point_count;
            g_egmenu_fx_trail_state.ctrl_x_a[point_count] = pos_a.x;
            g_egmenu_fx_trail_state.ctrl_y_a[point_count] = pos_a.y;
            g_egmenu_fx_trail_state.ctrl_z_a[point_count] = pos_a.z;
            g_egmenu_fx_trail_state.ctrl_x_b[point_count] = pos_b.x;
            g_egmenu_fx_trail_state.ctrl_y_b[point_count] = pos_b.y;
            g_egmenu_fx_trail_state.ctrl_z_b[point_count] = pos_b.z;
            g_egmenu_fx_trail_state.point_count = point_count + 1;
        }

        max_sample = (g_egmenu_fx_trail_state.point_count - 1) * 4;
        for (i = 0; i <= max_sample; i++) {
            f32 sample_pos = (f32)i;
            g_egmenu_fx_trail_state.points_a[i].x = EgMenu_EvalTrailSpline(&g_egmenu_fx_spline_ctx, g_egmenu_fx_trail_state.ctrl_x_a, g_egmenu_fx_trail_state.point_count, sample_pos);
            g_egmenu_fx_trail_state.points_a[i].y = EgMenu_EvalTrailSpline(&g_egmenu_fx_spline_ctx, g_egmenu_fx_trail_state.ctrl_y_a, g_egmenu_fx_trail_state.point_count, sample_pos);
            g_egmenu_fx_trail_state.points_a[i].z = EgMenu_EvalTrailSpline(&g_egmenu_fx_spline_ctx, g_egmenu_fx_trail_state.ctrl_z_a, g_egmenu_fx_trail_state.point_count, sample_pos);
            g_egmenu_fx_trail_state.points_a[i].w = 1.0f;
            g_egmenu_fx_trail_state.points_b[i].x = EgMenu_EvalTrailSpline(&g_egmenu_fx_spline_ctx, g_egmenu_fx_trail_state.ctrl_x_b, g_egmenu_fx_trail_state.point_count, sample_pos);
            g_egmenu_fx_trail_state.points_b[i].y = EgMenu_EvalTrailSpline(&g_egmenu_fx_spline_ctx, g_egmenu_fx_trail_state.ctrl_y_b, g_egmenu_fx_trail_state.point_count, sample_pos);
            g_egmenu_fx_trail_state.points_b[i].z = EgMenu_EvalTrailSpline(&g_egmenu_fx_spline_ctx, g_egmenu_fx_trail_state.ctrl_z_b, g_egmenu_fx_trail_state.point_count, sample_pos);
            g_egmenu_fx_trail_state.points_b[i].w = 1.0f;
        }
    }

    task->payload.trail.step += 1;
    if (task->payload.trail.step >= task->payload.trail.max_step * 4 + 12) {
        EgMenu_ReleaseEffectSlot(task->slot_id);
        g_egmenu_fx_trail_state.active_slot_id = -1;
    }
}

void EgMenu_UpdateScaleEffect(EgMenuFxEntity *entity, EgMenuFxTask *task) {
    EgMenuFxScaleParam *scale_param = (EgMenuFxScaleParam *)task->param;
    EgMenuFxVec4 local_vec = { 0.0f, 0.0f, 0.0f, 1.0f };
    EgMenuFxVec4 base_scale = g_egmenu_fx_default_scale;
    EgMenuFxEntity *parent_entity = task->parent_entity;
    f32 cur_scale = 1.0f;
    s32 prev_timer;
    s32 cur_timer;

    (void)local_vec;

    if (parent_entity->entity_type == 3 && task->active == 0) {
        if (g_egmenu_fx_actor_slots[parent_entity->slot_id].active_id == g_egmenu_fx_active_id) {
            task->active = 1;
        }
    }

    if (scale_param->follow_mode != 1 && task->active == 0) {
        s32 attach_mode = task->payload.scale.attach_mode;
        if (attach_mode == 0xFF || attach_mode == 0xFD) {
            EgMenuFxVec4 delta_pos;
            delta_pos.x = parent_entity->pos.x - task->payload.scale.saved_pos.x;
            delta_pos.y = parent_entity->pos.y - task->payload.scale.saved_pos.y;
            delta_pos.z = parent_entity->pos.z - task->payload.scale.saved_pos.z;
            delta_pos.w = 0.0f;
            entity->pos.x += delta_pos.x;
            entity->pos.y += delta_pos.y;
            entity->pos.z += delta_pos.z;
            task->payload.scale.saved_pos = parent_entity->pos;
        } else {
            EgMenu_GetAttachTransform(parent_entity, task->payload.scale.parent_data_ptr, attach_mode, &entity->pos, NULL);
        }
    }

    switch (scale_param->rot_mode) {
        case 0:
        case 2:
            break;
        case 3:
            entity->rot = g_egmenu_fx_zero_vec;
            entity->rot.x = 0.0f;
            entity->rot.z = 0.0f;
            break;
        default:
            entity->rot = g_egmenu_fx_zero_vec;
            entity->rot.z = 0.0f;
            break;
    }

    entity->rot.w = 1.0f;
    entity->pos.w = 1.0f;

    prev_timer = task->payload.scale.timer;
    cur_timer = prev_timer + 1;
    task->payload.scale.timer = cur_timer;

    if (prev_timer < scale_param->fade_in_frames) {
        cur_scale = (scale_param->peak_scale / (f32)scale_param->fade_in_frames) * (f32)cur_timer;
        entity->alpha += scale_param->alpha_inc;
        if (entity->alpha > 128.0f) {
            entity->alpha = 128.0f;
        }
    }

    if (cur_timer > scale_param->fade_in_frames &&
        cur_timer < scale_param->fade_in_frames + scale_param->hold_frames) {
        entity->alpha += scale_param->alpha_inc;
        cur_scale = scale_param->peak_scale;
        if (entity->alpha > 128.0f) {
            entity->alpha = 128.0f;
        }
    }

    if (cur_timer >= scale_param->fade_in_frames + scale_param->hold_frames) {
        s32 fade_out_step = cur_timer - scale_param->hold_frames - scale_param->fade_in_frames;
        entity->alpha -= scale_param->alpha_dec;
        cur_scale = scale_param->peak_scale - ((scale_param->peak_scale - scale_param->end_scale) / (f32)scale_param->fade_out_frames) * (f32)fade_out_step;
        if (entity->alpha < 0.0f) {
            entity->alpha = 0.0f;
        }
    }

    if (cur_timer > scale_param->fade_in_frames + scale_param->hold_frames + scale_param->fade_out_frames) {
        EgMenu_ReleaseEffectSlot(task->slot_id);
        return;
    }

    entity->scale.x = base_scale.x * cur_scale;
    entity->scale.y = base_scale.y * cur_scale;
    entity->scale.z = base_scale.z * cur_scale;
    entity->scale.w = 1.0f;

    if (scale_param->finish_mode == 1) {
        EgMenu_UpdateEntityEffect(entity, 1);
    } else if (EgMenu_UpdateEntityEffect(entity, 0) == 1) {
        EgMenu_ReleaseEffectSlot(task->slot_id);
    }
}

s32 EgMenu_SpawnOffsetEffect(s32 effect_id, s32 attach_node, EgMenuFxOffsetParam *effect_param, EgMenuFxEntity *parent_entity) {
    EgMenuFxVec4 spawn_pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    EgMenuFxVec4 spawn_rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    EgMenuFxVec4 spawn_scale = g_egmenu_fx_default_scale;
    EgMenuFxEntity *entity_slot = NULL;
    EgMenuFxTask *task_slot = NULL;
    s32 slot_index;
    s32 entry_index;

    for (slot_index = 0; slot_index < EG_MENU_FX_ENTITY_COUNT; slot_index++) {
        if (g_egmenu_fx_entities[slot_index].data_ptr == NULL &&
            g_egmenu_fx_tasks[slot_index].alloc_tag != g_egmenu_fx_active_id) {
            if (effect_param == NULL) {
                return -1;
            }
            entity_slot = &g_egmenu_fx_entities[slot_index];
            task_slot = &g_egmenu_fx_tasks[slot_index];
            task_slot->slot_id = (s16)slot_index;
            task_slot->param = effect_param;
            break;
        }
    }

    if (slot_index >= EG_MENU_FX_ENTITY_COUNT) {
        return -1;
    }

    if (parent_entity->entity_type == 0) {
        task_slot->parent_entity = &g_egmenu_fx_fallback_entity;
        for (entry_index = 0; entry_index < EG_MENU_FX_SUB_COUNT; entry_index++) {
            if (parent_entity->data_ptr == g_egmenu_fx_sub_entities[entry_index].data_ptr) {
                task_slot->sub_index = (s16)entry_index;
                break;
            }
        }
    } else {
        task_slot->parent_entity = parent_entity;
    }

    if (attach_node == 0xFF) {
        spawn_pos = task_slot->parent_entity->pos;
    } else {
        EgMenu_GetAttachTransform(task_slot->parent_entity, parent_entity->data_ptr, attach_node, &spawn_pos, NULL);
    }

    switch (effect_param->rot_mode) {
        case 1:
            spawn_rot = g_egmenu_fx_zero_vec;
            spawn_rot.z = 0.0f;
            break;
        case 2:
            spawn_rot = parent_entity->rot;
            spawn_rot.x = 0.0f;
            spawn_rot.z = 0.0f;
            break;
        default:
            spawn_rot = g_egmenu_fx_zero_vec;
            spawn_rot.x = 0.0f;
            spawn_rot.z = 0.0f;
            break;
    }

    spawn_scale.w = 1.0f;
    spawn_pos.w = 1.0f;
    spawn_rot.w = 1.0f;

    if (parent_entity->entity_type == 0) {
        for (entry_index = 0; entry_index < EG_MENU_FX_TABLE_COUNT; entry_index++) {
            if (g_egmenu_fx_slot_flags[entry_index] != -1 &&
                g_egmenu_fx_effect_table[entry_index].effect_id == effect_id) {
                EgMenu_InitEntityEffect(entity_slot, &g_egmenu_fx_effect_table[entry_index], 5, &spawn_pos, &spawn_rot, &spawn_scale);
                break;
            }
        }
    } else {
        for (entry_index = 0; entry_index < EG_MENU_FX_TABLE_COUNT; entry_index++) {
            if (g_egmenu_fx_slot_flags[entry_index] != -1 &&
                g_egmenu_fx_effect_table[entry_index].effect_id == effect_id &&
                (u8)g_egmenu_fx_slot_flags[entry_index] < 2) {
                EgMenu_InitEntityEffect(entity_slot, &g_egmenu_fx_effect_table[entry_index], 5, &spawn_pos, &spawn_rot, &spawn_scale);
                break;
            }
        }
    }

    if (entry_index >= EG_MENU_FX_TABLE_COUNT) {
        EgMenu_ReleaseEffectSlot(task_slot->slot_id);
        return -1;
    }

    entity_slot->alpha = 0.0f;
    entity_slot->pos.y -= 1000.0f;
    entity_slot->first_data_byte = entity_slot->data_ptr->header_byte;
    task_slot->last_active_id = g_egmenu_fx_active_id;
    task_slot->callback = g_egmenu_fx_offset_callback;
    task_slot->flag_active_ext = 0;
    task_slot->aux_state = 0;
    entity_slot->slot_id = task_slot->slot_id;
    task_slot->locked = (effect_param->lock_mode == 1) ? 1 : 0;
    task_slot->payload.offset.state = 1;
    task_slot->payload.offset.rot_y = parent_entity->rot.y;
    task_slot->payload.offset.counter = 0;
    task_slot->payload.offset.state_zero = 0;

    return task_slot->slot_id;
}

s32 EgMenu_SpawnAnchoredEffect(s32 effect_id, s32 attach_node, EgMenuFxAnchoredParam *effect_param, EgMenuFxEntity *parent_entity) {
    EgMenuFxVec4 spawn_pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    EgMenuFxVec4 spawn_rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    EgMenuFxVec4 spawn_scale = g_egmenu_fx_default_scale;
    EgMenuFxEntity *entity_slot = NULL;
    EgMenuFxTask *task_slot = NULL;
    EgMenuFxEntity *anchor_entity;
    s32 slot_index;
    s32 entry_index;

    for (slot_index = 0; slot_index < EG_MENU_FX_ENTITY_COUNT; slot_index++) {
        if (g_egmenu_fx_entities[slot_index].data_ptr == NULL &&
            g_egmenu_fx_tasks[slot_index].alloc_tag != g_egmenu_fx_active_id) {
            if (effect_param == NULL) {
                return -1;
            }
            entity_slot = &g_egmenu_fx_entities[slot_index];
            task_slot = &g_egmenu_fx_tasks[slot_index];
            task_slot->slot_id = (s16)slot_index;
            task_slot->param = effect_param;
            break;
        }
    }

    if (slot_index >= EG_MENU_FX_ENTITY_COUNT) {
        return -1;
    }

    if (parent_entity->entity_type == 0) {
        anchor_entity = &g_egmenu_fx_fallback_entity;
        task_slot->parent_entity = anchor_entity;
        for (entry_index = 0; entry_index < EG_MENU_FX_SUB_COUNT; entry_index++) {
            if (parent_entity->data_ptr == g_egmenu_fx_sub_entities[entry_index].data_ptr) {
                task_slot->sub_index = (s16)entry_index;
                break;
            }
        }
    } else {
        anchor_entity = parent_entity;
        task_slot->parent_entity = parent_entity;
    }

    task_slot->payload.anchored.saved_pos = anchor_entity->pos;

    if (attach_node == 0xFF) {
        spawn_pos = anchor_entity->pos;
    } else if (attach_node == 0xFC) {
        spawn_pos = g_egmenu_fx_target_pos;
    } else if (attach_node == 0xFD) {
        spawn_pos.x = g_egmenu_fx_camera_state->offset.x + g_egmenu_fx_target_pos.x;
        spawn_pos.y = g_egmenu_fx_camera_state->offset.y + g_egmenu_fx_target_pos.y;
        spawn_pos.z = g_egmenu_fx_camera_state->offset.z + g_egmenu_fx_target_pos.z;
        task_slot->payload.anchored.target_pos = g_egmenu_fx_target_pos;
    } else {
        EgMenu_GetAttachTransform(task_slot->parent_entity, parent_entity->data_ptr, attach_node, &spawn_pos, NULL);
    }

    switch (effect_param->rot_mode) {
        case 1:
            spawn_rot = g_egmenu_fx_zero_vec;
            spawn_rot.z = 0.0f;
            break;
        case 2:
            spawn_rot = parent_entity->rot;
            spawn_rot.x = 0.0f;
            spawn_rot.z = 0.0f;
            break;
        default:
            spawn_rot = g_egmenu_fx_zero_vec;
            spawn_rot.x = 0.0f;
            spawn_rot.z = 0.0f;
            break;
    }

    spawn_scale.w = 1.0f;
    spawn_pos.w = 1.0f;
    spawn_rot.w = 1.0f;

    if (parent_entity->entity_type == 0) {
        for (entry_index = 0; entry_index < EG_MENU_FX_TABLE_COUNT; entry_index++) {
            if (g_egmenu_fx_slot_flags[entry_index] != -1 &&
                g_egmenu_fx_effect_table[entry_index].effect_id == effect_id) {
                EgMenu_InitEntityEffect(entity_slot, &g_egmenu_fx_effect_table[entry_index], 5, &spawn_pos, &spawn_rot, &spawn_scale);
                break;
            }
        }
    } else {
        for (entry_index = 0; entry_index < EG_MENU_FX_TABLE_COUNT; entry_index++) {
            if (g_egmenu_fx_slot_flags[entry_index] != -1 &&
                g_egmenu_fx_effect_table[entry_index].effect_id == effect_id &&
                (u8)g_egmenu_fx_slot_flags[entry_index] < 2) {
                EgMenu_InitEntityEffect(entity_slot, &g_egmenu_fx_effect_table[entry_index], 5, &spawn_pos, &spawn_rot, &spawn_scale);
                break;
            }
        }
    }

    if (entry_index >= EG_MENU_FX_TABLE_COUNT) {
        EgMenu_ReleaseEffectSlot(task_slot->slot_id);
        return -1;
    }

    entity_slot->alpha = 0.0f;
    entity_slot->first_data_byte = entity_slot->data_ptr->header_byte;
    task_slot->callback = g_egmenu_fx_anchored_callback;
    entity_slot->slot_id = task_slot->slot_id;
    task_slot->flag_active_ext = 0;
    task_slot->locked = 0;
    task_slot->active = 0;
    task_slot->last_active_id = g_egmenu_fx_active_id;
    task_slot->payload.anchored.attach_node = attach_node;
    task_slot->payload.anchored.parent_data_ptr = parent_entity->data_ptr;
    task_slot->payload.anchored.timer = 0;

    return task_slot->slot_id;
}

void EgMenu_ClearOwnerEffects(EgMenuFxEntity *query_entity, EgMenuFxEntityData *target_data) {
    u8 mark_flags[EG_MENU_FX_ENTITY_COUNT];
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < EG_MENU_FX_ENTITY_COUNT; i++) {
        EgMenuFxEntity *entity_slot = &g_egmenu_fx_entities[i];
        s16 slot_id = entity_slot->slot_id;

        if (entity_slot->data_ptr == NULL) {
            mark_flags[slot_id] = 0;
            continue;
        }

        {
            EgMenuFxTask *task_slot = &g_egmenu_fx_tasks[slot_id];
            EgMenuFxEntity *parent_entity = task_slot->parent_entity;
            s32 should_mark = 0;

            if (parent_entity->data_ptr == NULL ||
                (parent_entity->entity_type == 5 &&
                 g_egmenu_fx_tasks[parent_entity->slot_id].parent_entity->data_ptr == NULL)) {
                mark_flags[slot_id] = 1;
                continue;
            }

            if (query_entity->entity_type == 0) {
                if (parent_entity->entity_type == 0) {
                    if (parent_entity == &g_egmenu_fx_fallback_entity) {
                        should_mark = (g_egmenu_fx_sub_entities[task_slot->sub_index].data_ptr == target_data);
                    } else {
                        should_mark = (g_egmenu_fx_aux_sub_entities[task_slot->sub_index].data_ptr == target_data);
                    }
                } else if (parent_entity->entity_type == 5) {
                    EgMenuFxTask *parent_task = &g_egmenu_fx_tasks[parent_entity->slot_id];
                    EgMenuFxEntity *grandparent_entity = parent_task->parent_entity;
                    if (grandparent_entity->entity_type == 0) {
                        if (grandparent_entity == &g_egmenu_fx_fallback_entity) {
                            should_mark = (g_egmenu_fx_sub_entities[parent_task->sub_index].data_ptr == target_data);
                        } else {
                            should_mark = (g_egmenu_fx_aux_sub_entities[parent_task->sub_index].data_ptr == target_data);
                        }
                    }
                }
            } else if (query_entity->entity_type == 3) {
                if (parent_entity->entity_type == 3) {
                    should_mark = (parent_entity->data_ptr == target_data);
                } else if (parent_entity->entity_type == 5) {
                    EgMenuFxEntity *grandparent_entity = g_egmenu_fx_tasks[parent_entity->slot_id].parent_entity;
                    if (grandparent_entity->entity_type == 3) {
                        should_mark = (grandparent_entity->data_ptr == target_data);
                    }
                }
            } else {
                if (parent_entity->entity_type == 5) {
                    EgMenuFxEntity *grandparent_entity = g_egmenu_fx_tasks[parent_entity->slot_id].parent_entity;
                    if (grandparent_entity->entity_type == query_entity->entity_type) {
                        should_mark = (grandparent_entity->data_ptr == target_data);
                    }
                } else if (parent_entity->entity_type == query_entity->entity_type) {
                    should_mark = (parent_entity->data_ptr == target_data);
                }
            }

            mark_flags[slot_id] = should_mark ? 1 : 0;
        }
    }

    for (i = 0; i < EG_MENU_FX_ENTITY_COUNT; i++) {
        if (mark_flags[i] == 1) {
            for (j = 0; j < EG_MENU_FX_ENTITY_COUNT; j++) {
                if (i != j &&
                    g_egmenu_fx_entities[j].data_ptr != NULL &&
                    g_egmenu_fx_tasks[j].parent_entity == &g_egmenu_fx_entities[i]) {
                    mark_flags[j] = 1;
                }
            }
        }
    }

    for (i = 0; i < EG_MENU_FX_ENTITY_COUNT; i++) {
        if (mark_flags[i] == 1 && g_egmenu_fx_entities[i].data_ptr != NULL) {
            EgMenu_ReleaseEffectSlot(i);
        }
    }

    for (k = 0; k < EG_MENU_FX_ENTITY_COUNT; k++) {
        for (i = 0; i < EG_MENU_FX_ENTITY_COUNT; i++) {
            if (g_egmenu_fx_entities[i].data_ptr != NULL &&
                g_egmenu_fx_tasks[i].parent_entity->data_ptr == NULL) {
                EgMenu_ReleaseEffectSlot(i);
            }
        }
    }

    for (i = 0; i < EG_MENU_FX_ALT_ENTITY_COUNT; i++) {
        if (g_egmenu_fx_alt_entities[i].data_ptr != NULL) {
            EgMenu_ReleaseAltSlot(i);
        }
    }
}

s32 EgMenu_SpawnSubtypeEffect(s32 effect_id, s32 attach_node, EgMenuFxSubtypeParam *effect_param, EgMenuFxEntity *parent_entity) {
    EgMenuFxVec4 spawn_pos;
    EgMenuFxVec4 spawn_rot;
    EgMenuFxVec4 spawn_aux;
    EgMenuFxVec4 spawn_scale;
    EgMenuFxEntity *entity_slot = NULL;
    EgMenuFxTask *task_slot = NULL;
    s32 slot_index;
    s32 entry_index;

    for (slot_index = 0; slot_index < EG_MENU_FX_ENTITY_COUNT; slot_index++) {
        if (g_egmenu_fx_entities[slot_index].data_ptr == NULL &&
            g_egmenu_fx_tasks[slot_index].alloc_tag != g_egmenu_fx_active_id) {
            if (effect_param == NULL) {
                return -1;
            }
            entity_slot = &g_egmenu_fx_entities[slot_index];
            task_slot = &g_egmenu_fx_tasks[slot_index];
            task_slot->last_active_id = g_egmenu_fx_active_id;
            task_slot->slot_id = (s16)slot_index;
            task_slot->locked = (effect_param->lock_mode == 1) ? 1 : 0;
            task_slot->param = effect_param;
            break;
        }
    }

    if (slot_index >= EG_MENU_FX_ENTITY_COUNT) {
        return -1;
    }

    if (parent_entity->entity_type == 0) {
        task_slot->parent_entity = &g_egmenu_fx_fallback_entity;
        for (entry_index = 0; entry_index < EG_MENU_FX_SUB_COUNT; entry_index++) {
            if (parent_entity->data_ptr == g_egmenu_fx_sub_entities[entry_index].data_ptr) {
                task_slot->sub_index = (s16)entry_index;
                break;
            }
        }
    } else {
        task_slot->parent_entity = parent_entity;
    }

    if (attach_node == 0xFF) {
        spawn_pos = task_slot->parent_entity->pos;
        spawn_aux = parent_entity->rot;
    } else {
        EgMenu_GetAttachTransform(task_slot->parent_entity, parent_entity->data_ptr, attach_node, &spawn_pos, &spawn_aux);
    }

    switch (effect_param->rot_mode) {
        case 1:
            spawn_rot = g_egmenu_fx_zero_vec;
            spawn_rot.z = 0.0f;
            break;
        case 2:
            spawn_rot = parent_entity->rot;
            spawn_rot.x = 0.0f;
            spawn_rot.z = 0.0f;
            break;
        default:
            spawn_rot = g_egmenu_fx_zero_vec;
            spawn_rot.x = 0.0f;
            spawn_rot.z = 0.0f;
            break;
    }

    spawn_pos.w = 1.0f;
    spawn_rot.w = 1.0f;
    spawn_aux.w = 1.0f;
    spawn_scale.x = 1.0f;
    spawn_scale.y = 1.0f;
    spawn_scale.z = 1.0f;
    spawn_scale.w = 1.0f;

    if (parent_entity->entity_type == 0) {
        for (entry_index = 0; entry_index < EG_MENU_FX_TABLE_COUNT; entry_index++) {
            if (g_egmenu_fx_slot_flags[entry_index] != -1 &&
                g_egmenu_fx_effect_table[entry_index].effect_id == effect_id) {
                EgMenu_InitEntityEffect(entity_slot, &g_egmenu_fx_effect_table[entry_index], 5, &spawn_pos, &spawn_rot, &spawn_scale);
                break;
            }
        }
    } else {
        for (entry_index = 0; entry_index < EG_MENU_FX_TABLE_COUNT; entry_index++) {
            if (g_egmenu_fx_slot_flags[entry_index] != -1 &&
                g_egmenu_fx_effect_table[entry_index].effect_id == effect_id &&
                (u8)g_egmenu_fx_slot_flags[entry_index] < 2) {
                EgMenu_InitEntityEffect(entity_slot, &g_egmenu_fx_effect_table[entry_index], 5, &spawn_pos, &spawn_rot, &spawn_scale);
                break;
            }
        }
    }

    if (entry_index >= EG_MENU_FX_TABLE_COUNT) {
        EgMenu_ReleaseEffectSlot(task_slot->slot_id);
        return -1;
    }

    if (parent_entity->entity_type == 3) {
        switch (parent_entity->subtype_ptr[4]) {
            case 12:
                task_slot->subtype_offset = parent_entity->data_ptr->base_offset + 0x80;
                break;
            case 13:
                task_slot->subtype_offset = parent_entity->data_ptr->base_offset + 0x98;
                break;
            case 14:
                task_slot->subtype_offset = parent_entity->data_ptr->base_offset + 0xB0;
                break;
            case 15:
                task_slot->subtype_offset = parent_entity->data_ptr->base_offset + 0xC8;
                break;
            default:
                task_slot->subtype_offset = 0;
                EgMenu_ReleaseEffectSlot(task_slot->slot_id);
                return -1;
        }
    }

    entity_slot->alpha = 0.0f;
    entity_slot->first_data_byte = entity_slot->data_ptr->header_byte;
    entity_slot->slot_id = task_slot->slot_id;
    task_slot->callback = g_egmenu_fx_subtype_callback;
    task_slot->flag_active_ext = 0;
    task_slot->aux_state = 0;
    task_slot->payload.subtype.saved_rot = spawn_aux;
    task_slot->payload.subtype.saved_rot.z = 0.0f;
    task_slot->payload.subtype.saved_rot.w = 1.0f;
    task_slot->payload.subtype.parent_data_ptr = parent_entity->data_ptr;
    task_slot->payload.subtype.scale_a = effect_param->scale_a;
    task_slot->payload.subtype.scale_b = effect_param->scale_b;
    task_slot->payload.subtype.attach_node = attach_node;
    task_slot->payload.subtype.scale_c = effect_param->scale_c;
    task_slot->payload.subtype.state_b = 0;
    task_slot->payload.subtype.state_a = 0;
    task_slot->active = 0;

    return task_slot->slot_id;
}
