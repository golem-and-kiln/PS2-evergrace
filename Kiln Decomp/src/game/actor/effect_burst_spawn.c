#include "actor/effect_burst_spawn.h"

static void eg_actor_w8_step_alpha_up(EgActorW8Entity *entity, f32 alpha_inc) {
    f32 alpha = entity->color.w + alpha_inc;

    if (128.0f < alpha) {
        alpha = 128.0f;
    }
    entity->color.w = alpha;
}

static void eg_actor_w8_step_alpha_down(EgActorW8Entity *entity, f32 alpha_dec) {
    f32 alpha = entity->color.w - alpha_dec;

    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    entity->color.w = alpha;
}

static void eg_actor_w8_apply_rot_mode(EgActorW8Entity *entity, s32 rot_mode) {
    if (rot_mode == 3) {
        entity->rot = g_egmenu_fx_zero_vec;
        entity->rot.x = 0.0f;
        entity->rot.z = 0.0f;
    } else if (rot_mode != 0 && rot_mode != 2) {
        entity->rot = g_egmenu_fx_zero_vec;
        entity->rot.z = 0.0f;
    }
    entity->pos.w = 1.0f;
    entity->rot.w = 1.0f;
}

static f32 eg_actor_w8_rand_in_range(f32 *max_val, f32 *min_val) {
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
        val = hi - (r * hi) * EG_ACTOR_W8_RAND_INV_SCALE;
    } while (val < lo || hi < val);
    return val;
}

static s32 eg_actor_w8_find_free_task_slot(void) {
    s32 i;

    for (i = 0; i < EG_ACTOR_W8_TASK_COUNT; i++) {
        if (g_egmenu_task_entities[i].data_ptr == NULL &&
            g_egmenu_tasks[i].active_id != g_egequip_default_state_id) {
            return i;
        }
    }
    return -1;
}

static s32 eg_actor_w8_find_render_entry(s32 effect_id, u8 entity_type) {
    s32 i;

    for (i = 0; i < EG_ACTOR_W8_LOOKUP_COUNT; i++) {
        s8 lut_val = g_egactor_lookup_table_b[i];

        if (lut_val == -1) {
            continue;
        }
        if (g_egscript_render_slot_pool[i].effect_id != (s16)effect_id) {
            continue;
        }
        if (entity_type == 0u || (u8)lut_val < 2u) {
            return i;
        }
    }
    return -1;
}

static void eg_actor_w8_assign_parent(EgActorW8Task *task, EgActorW8Entity *entity) {
    if (entity->entity_type == 0u) {
        EgActorW8EntityData *ent_data = entity->data_ptr;
        s32 i;

        task->parent_entity = &g_egfield_spawn_pos;
        if (ent_data == g_egfield_equip_slots[0].data_ptr) {
            task->sub_index = 0;
        } else {
            for (i = 1; i < EG_ACTOR_W8_EQUIP_SLOT_COUNT; i++) {
                if (ent_data == g_egfield_equip_slots[i].data_ptr) {
                    task->sub_index = (s16)i;
                    break;
                }
            }
        }
    } else {
        task->parent_entity = entity;
    }
}

static void eg_actor_w8_step_anim_with_step(
    EgActorW8Entity *entity,
    s32 next_frame,
    s32 anim_step,
    s32 anim_loop_flag
) {
    u8 cur_anim = entity->anim_frame;
    u8 max_anim = entity->data_ptr->header_byte;

    if (cur_anim != max_anim || next_frame <= anim_step || anim_loop_flag == 1) {
        if ((next_frame % anim_step) == 0) {
            entity->anim_frame = (u8)EgBoot_SelectNodeMaterialFrame(entity, cur_anim);
        }
    }
}

static void eg_actor_w8_activate_if_parent_idle(EgActorW8Task *task, EgActorW8Entity *parent) {
    if (parent->entity_type == 3u && task->active == 0) {
        if (g_egcore_model_specs[parent->slot_id].active_id == g_egequip_default_state_id) {
            task->active = 1;
        }
    }
}

void EgActor_UpdateBurstEffect(EgActorW8Entity *entity, EgActorW8Task *task) {
    EgActorW8Vec4 default_scale = g_egmenu_fx_default_scale;
    EgActorW8BurstPayload *payload = &task->payload.burst;
    EgActorW8BurstParam *param = eg_actor_w8_task_burst_param(task);
    EgActorW8SubParam *sub_param = task->sub_param;
    f32 scale_factor = 1.0f;
    s32 frame;
    s32 p1;
    s32 p2;
    s32 next_frame;
    s32 anim_step;

    if (task->aux_mode == 1) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }
    if (param->phase1_frames + param->phase2_frames + param->phase3_frames < payload->frame_counter) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    entity->pos.x += sinf(payload->dir_angles.y) * payload->speed;
    entity->pos.y -= sinf(payload->dir_angles.x) * payload->speed;
    entity->pos.z += CRT__cosf(payload->dir_angles.y) * payload->speed;
    entity->pos.w = 1.0f;

    eg_actor_w8_apply_rot_mode(entity, param->rot_mode);
    entity->scale.w = 1.0f;

    frame = payload->frame_counter;
    p1 = param->phase1_frames;
    p2 = param->phase2_frames;

    if (frame < p1) {
        eg_actor_w8_step_alpha_up(entity, param->alpha_inc);
        scale_factor = param->scale_start + ((param->scale_mid - param->scale_start) / (f32)p1) * (f32)frame;
    }
    if (p1 < frame && frame < p1 + p2) {
        eg_actor_w8_step_alpha_up(entity, param->alpha_inc);
        scale_factor = param->scale_mid;
    }
    if (p1 + p2 <= frame) {
        eg_actor_w8_step_alpha_down(entity, param->alpha_dec);
        scale_factor = param->scale_end +
            ((param->scale_end - param->scale_mid) / (f32)param->phase3_frames) * (f32)(frame - (p1 + p2));
    }

    next_frame = frame + 1;
    payload->frame_counter = next_frame;

    entity->scale = eg_actor_w8_vec4_scale_xyz(default_scale, scale_factor);
    entity->scale.w = 1.0f;

    anim_step = param->anim_step_frames;
    if (anim_step == 0) {
        u8 cur_anim = entity->anim_frame;
        u8 max_anim = entity->data_ptr->header_byte;

        if (cur_anim != max_anim || next_frame < 2 || param->anim_loop_flag == 1) {
            entity->anim_frame = (u8)EgBoot_SelectNodeMaterialFrame(entity, cur_anim);
        }
    } else {
        eg_actor_w8_step_anim_with_step(entity, next_frame, anim_step, param->anim_loop_flag);
    }

    if (payload->hit_entry == NULL || task->aux_mode != 1) {
        if (0.0f < entity->color.w) {
            EgActorW8Entity *parent = task->parent_entity;
            u8 parent_type = parent->entity_type;

            if (parent_type == 0u) {
                u32 party_idx = g_egcore_party_status.flags & 1u;
                EgActorW8HitEntry *hit;

                task->sub_byte_26 = 1u;
                if (param->hit_enable_flag == 1) {
                    u8 equip_id = g_egcore_party_status.slots[party_idx].main_slot;
                    EgActorW8InvItem *inv = g_egscript_inventory_blocks[(u32)equip_id * 2u + party_idx];

                    hit = EgActor_AllocDrawPacket(
                        entity,
                        1u,
                        inv->param_44,
                        (u16)g_egcore_party_status.owner_slot_id,
                        &entity->pos,
                        &payload->dir_angles,
                        EgField_HandleGuardHit,
                        payload->hit_radius
                    );
                } else {
                    u8 equip_id = g_egcore_party_status.slots[party_idx].alt_slot;
                    EgActorW8InvItem *inv = g_egscript_inventory_blocks[((u32)equip_id + 0x2BCu) * 2u + party_idx];

                    hit = EgActor_AllocDrawPacket(
                        entity,
                        inv->param_41,
                        inv->param_44,
                        (u16)g_egcore_party_status.owner_slot_id,
                        &entity->pos,
                        &payload->dir_angles,
                        EgField_HandleGuardHit,
                        payload->hit_radius
                    );
                }
                payload->hit_entry = hit;
                if (hit != NULL) {
                    hit->flags_03 |= 1u;
                }
            } else if (parent_type == 3u && task->active != 1) {
                EgActorW8HitEntry *hit;

                task->sub_byte_26 = 1u;
                hit = EgActor_AllocDrawPacket(
                    entity,
                    sub_param->hit_param_15,
                    sub_param->hit_param_16,
                    sub_param->hit_param_0e,
                    &entity->pos,
                    &payload->dir_angles,
                    EgEquip_HandleAttackHitReaction,
                    payload->hit_radius
                );
                payload->hit_entry = hit;
                if (hit != NULL) {
                    hit->flags_03 |= 8u;
                    hit->sub_flag_35 = sub_param->flags_03;
                }
            }
        }
    }

    if (param->bob_end_frame < payload->frame_counter) {
        entity->pos.y -= payload->bob_vel_y;
        payload->bob_vel_y += param->bob_accel_y;
    }
}

s32 EgActor_SpawnScatterEffect(
    s32 effect_id,
    s32 part_id,
    EgActorW8ScatterParam *param,
    EgActorW8Entity *entity
) {
    EgActorW8Vec4 spawn_pos;
    EgActorW8Vec4 scale_vec = g_egmenu_fx_default_scale;
    EgActorW8Vec4 rot_vec;
    s32 slot_idx;
    EgActorW8Entity *free_entity;
    EgActorW8Task *free_task;
    EgActorW8ScatterPayload *payload;
    s32 render_idx;
    f32 angle;

    eg_actor_w8_clear_vec4(&spawn_pos);
    spawn_pos.w = 1.0f;
    eg_actor_w8_clear_vec4(&rot_vec);
    rot_vec.w = 1.0f;

    slot_idx = eg_actor_w8_find_free_task_slot();
    if (slot_idx < 0 || param == NULL) {
        return -1;
    }

    free_entity = &g_egmenu_task_entities[slot_idx];
    free_task = &g_egmenu_tasks[slot_idx];
    payload = &free_task->payload.scatter;
    free_task->param = param;
    free_task->slot_id = (s16)slot_idx;

    if (part_id == 0xFD) {
        spawn_pos = eg_actor_w8_vec4_add_xyz(g_egmenu_state_counter->offset, g_egmenu_fx_target_pos);
    } else if (part_id == 0xFF) {
        spawn_pos = entity->pos;
    } else {
        EgCore_EvalEntityPartTransformA(entity, entity->data_ptr, part_id, &spawn_pos, &rot_vec);
    }

    rot_vec = g_egmenu_fx_zero_vec;
    scale_vec.w = 1.0f;
    rot_vec.z = 0.0f;
    spawn_pos.w = 1.0f;
    rot_vec.w = 1.0f;

    render_idx = eg_actor_w8_find_render_entry(effect_id, entity->entity_type);
    if (render_idx < 0) {
        Entity_ResetSlot((u32)(s32)free_task->slot_id);
        return -1;
    }

    EgCore_InitEntitySlot(free_entity, &g_egscript_render_slot_pool[render_idx], 5, &spawn_pos, &rot_vec, &scale_vec);

    free_entity->anim_frame = free_entity->data_ptr->header_byte;
    free_task->alloc_tag = g_egequip_default_state_id;
    free_task->flag_cleared = 0u;
    free_task->callback = g_egmenu_fx_burst_callback;
    free_entity->slot_id = free_task->slot_id;
    free_entity->color.w = 0.0f;
    free_task->locked = (param->locked_flag == 1) ? 1u : 0u;
    payload->part_id = part_id;

    eg_actor_w8_assign_parent(free_task, entity);

    payload->owner_data_ptr = entity->data_ptr;
    payload->anim_step_frames = 1;
    payload->base_pos = entity->pos;
    payload->frame_counter = 0;

    if (param->range_a_max == 0.0f) {
        payload->rand_a = 1.0f - (f32)rand() * EG_ACTOR_W8_RAND_INV_SCALE;
    } else {
        payload->rand_a = eg_actor_w8_rand_in_range(&param->range_a_max, &param->range_a_min);
    }

    if (param->range_b_max == 0.0f) {
        payload->rand_b = 1.0f - (f32)rand() * EG_ACTOR_W8_RAND_INV_SCALE;
    } else {
        payload->rand_b = eg_actor_w8_rand_in_range(&param->range_b_max, &param->range_b_min);
    }

    payload->rand_c = payload->rand_a;

    angle = 360.0f - ((f32)rand() * 360.0f) * EG_ACTOR_W8_RAND_INV_SCALE;
    if (180.0f < angle) {
        angle -= 360.0f;
    }
    payload->yaw = angle;
    payload->anchor_pos = free_task->parent_entity->pos;

    return (s32)free_task->slot_id;
}

void EgActor_UpdateOrbitingBurstEffect(EgActorW8Entity *entity, EgActorW8Task *task) {
    EgActorW8Vec4 default_scale = g_egmenu_fx_default_scale;
    EgActorW8ScatterPayload *payload = &task->payload.scatter;
    EgActorW8Entity *parent = task->parent_entity;
    EgActorW8ScatterParam *param = eg_actor_w8_task_scatter_param(task);
    f32 scale_factor = 1.0f;
    f32 angle_rad;
    s32 next_angle;
    s32 frame;
    s32 next_frame;
    s32 p1;
    s32 p2;

    eg_actor_w8_activate_if_parent_idle(task, parent);

    if (param->lock_mode != 1 && task->active == 0) {
        EgActorW8Vec4 delta = eg_actor_w8_vec4_sub_xyz(parent->pos, payload->anchor_pos);

        payload->base_pos = eg_actor_w8_vec4_add_xyz(delta, payload->base_pos);
        payload->anchor_pos = parent->pos;
    }

    angle_rad = payload->yaw * g_egactor_w8_deg_to_rad;
    entity->pos.x = payload->base_pos.x + sinf(angle_rad) * payload->rand_a;
    entity->pos.y = payload->base_pos.y - payload->rand_b;
    entity->pos.z = payload->base_pos.z + CRT__cosf(angle_rad) * payload->rand_c;

    next_angle = (s32)(payload->yaw + param->yaw_step) % 360;
    payload->yaw = (f32)next_angle;

    entity->rot = g_egmenu_fx_zero_vec;
    entity->rot.w = 1.0f;
    entity->rot.z = 0.0f;
    entity->pos.w = 1.0f;

    frame = payload->frame_counter;
    next_frame = frame + 1;
    payload->frame_counter = next_frame;
    p1 = param->phase1_frames;
    p2 = param->phase2_frames;

    if (frame < p1) {
        eg_actor_w8_step_alpha_up(entity, param->alpha_inc);
        scale_factor = param->scale_mid - ((param->scale_mid - param->scale_start) / (f32)p1) * (f32)next_frame;
    }
    if (p1 < next_frame && next_frame < p1 + p2) {
        eg_actor_w8_step_alpha_up(entity, param->alpha_inc);
        scale_factor = param->scale_mid;
    }
    if (p1 + p2 <= next_frame) {
        eg_actor_w8_step_alpha_down(entity, param->alpha_dec);
        scale_factor = param->scale_mid -
            ((param->scale_mid - param->scale_end) / (f32)param->phase3_frames) * (f32)(next_frame - (p1 + p2));
    }

    if (p1 + p2 + param->phase3_frames < next_frame) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    entity->scale = eg_actor_w8_vec4_scale_xyz(default_scale, scale_factor);
    entity->scale.w = 1.0f;

    eg_actor_w8_step_anim_with_step(entity, next_frame, payload->anim_step_frames, param->anim_loop_flag);
}

void EgActor_UpdateLinearTrailEffect(EgActorW8Entity *entity, EgActorW8Task *task) {
    EgActorW8Vec4 default_scale = g_egmenu_fx_default_scale;
    EgActorW8LinearTrailPayload *payload = &task->payload.linear_trail;
    EgActorW8Entity *parent = task->parent_entity;
    EgActorW8LinearTrailParam *param = eg_actor_w8_task_linear_trail_param(task);
    f32 scale_factor = 1.0f;
    f32 vx;
    f32 vy;
    f32 vz;
    s32 frame;
    s32 next_frame;
    s32 p1;
    s32 p2;

    if (parent->entity_type == 3u) {
        eg_actor_w8_activate_if_parent_idle(task, parent);
    } else if (task->active == 0 && parent->entity_type == 5u) {
        if (g_egmenu_tasks[parent->slot_id].active_id == g_egequip_default_state_id) {
            task->active = 1;
        }
    }

    entity->rot = g_egmenu_fx_zero_vec;
    entity->rot.z = 0.0f;
    entity->rot.w = 1.0f;
    entity->pos.w = 1.0f;

    vx = payload->vel_x;
    if (0.0f <= vx) {
        f32 next_vx = vx - param->decel;
        if (0.0f < next_vx) {
            vx = next_vx;
            payload->vel_x = next_vx;
        }
    } else {
        f32 next_vx = vx + param->decel;
        if (next_vx < 0.0f) {
            vx = next_vx;
            payload->vel_x = next_vx;
        }
    }

    vy = payload->vel_y + param->gravity_y;
    payload->vel_y = vy;

    vz = payload->vel_z;
    if (0.0f <= vz) {
        f32 next_vz = vz - param->decel;
        if (0.0f < next_vz) {
            payload->vel_z = next_vz;
        }
    } else {
        if (vx + param->decel < 0.0f) {
            payload->vel_z = vz + param->decel;
        }
    }

    entity->pos.x += vx;
    entity->pos.y += vy;
    entity->pos.z += payload->vel_z;

    frame = payload->frame_counter;
    next_frame = frame + 1;
    payload->frame_counter = next_frame;
    p1 = param->phase1_frames;
    p2 = param->phase2_frames;

    if (frame < p1) {
        eg_actor_w8_step_alpha_up(entity, param->alpha_inc);
        scale_factor = (param->scale_mid / (f32)p1) * (f32)next_frame;
    }
    if (p1 < next_frame && next_frame < p1 + p2) {
        eg_actor_w8_step_alpha_up(entity, param->alpha_inc);
        scale_factor = param->scale_mid;
    }
    if (p1 + p2 <= next_frame) {
        eg_actor_w8_step_alpha_down(entity, param->alpha_dec);
        scale_factor = param->scale_mid -
            ((param->scale_mid - param->scale_end) / (f32)param->phase3_frames) * (f32)(next_frame - (p1 + p2));
    }

    if (p1 + p2 + param->phase3_frames < next_frame) {
        EgMenu_ResetRenderSlot((u32)(s32)task->slot_id);
        return;
    }

    entity->scale = eg_actor_w8_vec4_scale_xyz(default_scale, scale_factor);
    entity->scale.w = 1.0f;

    if (entity->data_ptr->header_byte >= 2u) {
        eg_actor_w8_step_anim_with_step(entity, next_frame, param->anim_step_frames, param->anim_loop_flag);
    }
}

void EgActor_UpdateAttachedOrbitEffect(EgActorW8Entity *entity, EgActorW8Task *task) {
    EgActorW8Vec4 default_scale = g_egmenu_fx_default_scale;
    EgActorW8EffectPayload *payload = &task->payload.effect;
    EgActorW8Entity *parent = task->parent_entity;
    EgActorW8EffectParam *param = eg_actor_w8_task_effect_param(task);
    f32 scale_factor = 1.0f;
    s32 frame;
    s32 next_frame;
    s32 p1;
    s32 p2;

    eg_actor_w8_activate_if_parent_idle(task, parent);

    if (param->lock_mode != 1 && task->active == 0) {
        s32 part_id = payload->part_id;

        if (part_id == 0xFC || part_id == 0xFD || part_id == 0xFF) {
            EgActorW8Vec4 delta = eg_actor_w8_vec4_sub_xyz(parent->pos, payload->base_pos);

            entity->pos = eg_actor_w8_vec4_add_xyz(entity->pos, delta);
            payload->base_pos = parent->pos;
        } else {
            EgCore_EvalEntityPartTransformA(parent, payload->owner_data_ptr, part_id, &entity->pos, NULL);
        }
    }

    eg_actor_w8_apply_rot_mode(entity, param->rot_mode);

    frame = payload->frame_counter;
    next_frame = frame + 1;
    payload->frame_counter = next_frame;
    p1 = param->phase1_frames;
    p2 = param->phase2_frames;

    if (frame < p1) {
        eg_actor_w8_step_alpha_up(entity, param->alpha_inc);
        scale_factor = (param->scale_mid / (f32)p1) * (f32)next_frame;
    }
    if (p1 < next_frame && next_frame < p1 + p2) {
        eg_actor_w8_step_alpha_up(entity, param->alpha_inc);
        scale_factor = param->scale_mid;
    }
    if (p1 + p2 <= next_frame) {
        eg_actor_w8_step_alpha_down(entity, param->alpha_dec);
        scale_factor = param->scale_mid -
            ((param->scale_mid - param->scale_end) / (f32)param->phase3_frames) * (f32)(next_frame - (p1 + p2));
    }

    if (p1 + p2 + param->phase3_frames < next_frame) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    entity->scale = eg_actor_w8_vec4_scale_xyz(default_scale, scale_factor);
    entity->scale.w = 1.0f;

    if (entity->data_ptr->header_byte >= 2u) {
        eg_actor_w8_step_anim_with_step(entity, next_frame, param->anim_step_frames, param->rot_mode);
    }
}

s32 EgActor_SpawnEntityEffectTask(
    s32 effect_id,
    s32 part_id,
    EgActorW8EffectParam *param,
    EgActorW8Entity *entity
) {
    EgActorW8Vec4 rot_vec;
    EgActorW8Vec4 spawn_pos;
    EgActorW8Vec4 scale_vec = g_egactor_w7_default_rot_vec;
    s32 slot_idx;
    EgActorW8Entity *free_entity;
    EgActorW8Task *free_task;
    EgActorW8EffectPayload *payload;
    EgActorW8Entity *ref_entity;
    s32 render_idx;
    s32 work_idx;
    u8 *prev_cursor;

    eg_actor_w8_clear_vec4(&rot_vec);
    rot_vec.w = 1.0f;

    slot_idx = eg_actor_w8_find_free_task_slot();
    if (slot_idx < 0 || param == NULL) {
        return -1;
    }

    free_entity = &g_egmenu_task_entities[slot_idx];
    free_task = &g_egmenu_tasks[slot_idx];
    payload = &free_task->payload.effect;
    free_task->param = param;
    free_task->slot_id = (s16)slot_idx;

    eg_actor_w8_assign_parent(free_task, entity);
    ref_entity = free_task->parent_entity;
    payload->base_pos = ref_entity->pos;

    if (part_id == 0xFD) {
        EgActorW8Vec4 target = g_egmenu_fx_target_pos;

        spawn_pos = eg_actor_w8_vec4_add_xyz(g_egmenu_state_counter->offset, target);
        payload->target_pos = target;
    } else if (part_id == 0xFF) {
        spawn_pos = ref_entity->pos;
    } else {
        EgCore_EvalEntityPartTransformA(ref_entity, entity->data_ptr, part_id, &spawn_pos, NULL);
    }

    if (param->rot_mode == 1) {
        rot_vec = g_egmenu_fx_zero_vec;
        rot_vec.z = 0.0f;
    } else if (param->rot_mode == 2) {
        rot_vec = entity->rot;
        rot_vec.x = 0.0f;
        rot_vec.z = 0.0f;
    } else {
        rot_vec = g_egmenu_fx_zero_vec;
        rot_vec.x = 0.0f;
        rot_vec.z = 0.0f;
    }
    scale_vec.w = 1.0f;
    spawn_pos.w = 1.0f;
    rot_vec.w = 1.0f;

    render_idx = eg_actor_w8_find_render_entry(effect_id, entity->entity_type);
    if (render_idx < 0) {
        Entity_ResetSlot((u32)(s32)free_task->slot_id);
        return -1;
    }

    for (work_idx = 0; work_idx < EG_ACTOR_W8_WORK_BUFFER_COUNT; work_idx++) {
        if (g_egmenu_work_buffers[work_idx].terminator == 0u) {
            break;
        }
    }
    if (work_idx >= EG_ACTOR_W8_WORK_BUFFER_COUNT) {
        Entity_ResetSlot((u32)(s32)free_task->slot_id);
        return -1;
    }

    g_egmenu_work_buffers[work_idx].terminator = 1u;
    prev_cursor = g_egcore_draw_slice_cursor;
    free_task->aux_state = work_idx;
    g_egcore_draw_slice_cursor = g_egmenu_work_buffers[work_idx].data;

    EgCore_InitEntitySlot(free_entity, &g_egscript_render_slot_pool[render_idx], 5, &spawn_pos, &rot_vec, &scale_vec);

    free_entity->anim_frame = 0u;
    free_entity->slot_id = free_task->slot_id;
    free_entity->color.w = 0.0f;
    free_task->locked = 0u;
    free_task->flag_cleared = 0u;
    free_task->callback = g_egactor_w8_callback_2ebddc;
    free_task->alloc_tag = g_egequip_default_state_id;
    payload->part_id = part_id;
    payload->frame_counter = 0;
    payload->owner_data_ptr = entity->data_ptr;

    EgCore_UpdateModelMatrixAndQuad(free_entity);

    if (!eg_actor_w8_cursor_within_work_buf(g_egcore_draw_slice_cursor, work_idx)) {
        Entity_ResetSlot((u32)(s32)free_task->slot_id);
        return -1;
    }

    g_egcore_draw_slice_cursor = prev_cursor;
    free_task->active = 0;
    return (s32)free_task->slot_id;
}
