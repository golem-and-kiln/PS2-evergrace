#include "actor/effect_spawn_impact.h"

void EgActor_SpawnImpactEffect(EgActorEntity *attacker, EgActorEntity *defender, EgActorHitInfo *hit_info, EgActorEntity *effect_host) {
    u8 def_type = defender->entity_type;
    u8 atk_type = attacker->entity_type;
    s32 tier = 1;
    s32 mode_a = 0;
    s32 mode_b = 0;
    s32 mode_c = 0;
    s32 slot_idx;
    u32 bit;
    u16 flags;
    u8 sub_kind;
    u32 high_flag;
    s32 tier_offset;

    if (def_type == 5) {
        return;
    }

    if (atk_type == 3) {
        if (def_type == 0) {
            flags = hit_info->flags;
            tier = flags & 3;
            if ((u32)(tier - 1) >= 3u) {
                tier = 1;
            }
        } else {
            if (def_type >= 3) {
                return;
            }
            mode_a = 1;
            tier = 1;
            mode_b = 0;
            mode_c = 2;
        }
    } else if (atk_type < 4) {
        if (atk_type != 0) {
            return;
        }
        if (def_type == 0) {
            return;
        }
        if (def_type < 3) {
            mode_a = 1;
            tier = 1;
            mode_b = 0;
            mode_c = 2;
            for (slot_idx = 0; slot_idx < EG_ACTOR_ENTITY_COUNT; slot_idx++) {
                if (g_egmenu_tasks[slot_idx].callback == EgMenu_UpdateTrailEffect) {
                    Entity_ResetSlot((u32)slot_idx);
                    def_type = defender->entity_type;
                    break;
                }
            }
        } else if (def_type == 3) {
            u32 party_bit = g_egcore_party_status.status_word & 1u;
            u8 main_slot = g_egcore_party_status.slots[party_bit].main_slot;
            EffectSpawnImpactEgActorInvItem *item = g_egscript_inventory_blocks[(u32)main_slot * 2u + party_bit];

            tier = (s32)item->effect_tier;
            if ((u32)(tier - 1) >= 3u) {
                tier = 1;
            }
        } else {
            return;
        }
    } else if (atk_type == 5) {
        EgActorTask *atk_task = &g_egmenu_tasks[attacker->slot_id];

        atk_task->aux_state = 1;
        def_type = defender->entity_type;
        if (def_type == 0 || def_type == 3) {
            tier = (s32)atk_task->sub_byte_26;
            if ((u32)(tier - 1) >= 3u) {
                tier = 1;
            }
        } else {
            tier = 1;
        }
    } else {
        return;
    }

    if (def_type == 0) {
        flags = hit_info->flags;
        tier_offset = tier - 1;
        sub_kind = hit_info->sub_kind;
        bit = 4;
        while (bit != 0) {
            if (((s32)hit_info->flags >> (12u - bit)) & 1) {
                break;
            }
            bit--;
        }
        high_flag = (u32)flags >> 15;
        eg_actor_dispatch_effect_host(
            ((s32)high_flag * 105 + (s32)sub_kind) + ((s32)bit * 7 + tier_offset * 35),
            effect_host,
            0xFE,
            hit_info,
            attacker);
        return;
    }

    if (def_type == 3) {
        flags = hit_info->flags;
        tier_offset = tier - 1;
        sub_kind = hit_info->sub_kind;
        bit = 4;
        while (bit != 0) {
            if (((s32)hit_info->flags >> (12u - bit)) & 1) {
                break;
            }
            bit--;
        }
        high_flag = (u32)flags >> 15;
        if (high_flag == 0 && tier_offset == 1 && bit == 4 && (s32)hit_info->sub_kind == tier_offset) {
            eg_actor_dispatch_effect_host((s32)sub_kind + 0x3F, effect_host, 0xFE, hit_info, defender);
            return;
        }
        eg_actor_dispatch_effect_host(
            ((s32)high_flag * 105 + (s32)sub_kind) + ((s32)bit * 7 + tier_offset * 35),
            effect_host,
            0xFE,
            hit_info,
            attacker);
        return;
    }

    if (attacker->entity_type == 5) {
        flags = hit_info->flags;
        sub_kind = hit_info->sub_kind;
        bit = 4;
        while (bit != 0) {
            if (((s32)hit_info->flags >> (12u - bit)) & 1) {
                break;
            }
            bit--;
        }
        high_flag = (u32)flags >> 15;
        eg_actor_dispatch_effect_host(
            ((s32)high_flag * 105 + (s32)bit * 7) + (s32)sub_kind,
            effect_host,
            0xFE,
            hit_info,
            attacker);
        return;
    }

    tier_offset = tier - 1;
    eg_actor_dispatch_effect_host(
        (mode_a * 105 + mode_c) + (mode_b * 7 + tier_offset * 35),
        effect_host,
        0xFE,
        hit_info,
        defender);
}

s32 EgActor_SpawnOrbitEffect(s32 effect_id, s32 attach_node, EffectSpawnImpactEgActorOrbitParam *param, EgActorEntity *parent_entity) {
    EffectSpawnImpactEgActorVec4 tmp_pos;
    EffectSpawnImpactEgActorVec4 tmp_rot;
    EffectSpawnImpactEgActorVec4 tmp_scale;
    EffectSpawnImpactEgActorVec4 local_rot;
    EffectSpawnImpactEgActorVec4 *rot_ptr;
    EgActorTask *task = NULL;
    EgActorEntity *entity_slot = NULL;
    EffectSpawnImpactEgActorOrbitPayload *payload = NULL;
    s32 slot_index;
    s32 entry_index;
    f32 val;
    f32 max_val;
    f32 min_val;

    memset(&tmp_pos, 0, sizeof(tmp_pos));
    tmp_pos.w = 1.0f;
    memset(&tmp_rot, 0, sizeof(tmp_rot));
    tmp_rot.w = 1.0f;
    tmp_scale = g_egmenu_fx_default_scale;

    for (slot_index = 0; slot_index < EG_ACTOR_ENTITY_COUNT; slot_index++) {
        if (g_egmenu_task_entities[slot_index].data_ptr == NULL &&
            g_egmenu_tasks[slot_index].last_active_id != g_egequip_default_state_id) {
            if (param == NULL) {
                return -1;
            }
            entity_slot = &g_egmenu_task_entities[slot_index];
            task = &g_egmenu_tasks[slot_index];
            payload = &task->payload.orbit;
            task->param = param;
            task->slot_id = (s16)slot_index;
            break;
        }
    }

    if (slot_index >= EG_ACTOR_ENTITY_COUNT) {
        return -1;
    }

    if (parent_entity->entity_type == 0) {
        payload->action_mode = g_egequip_global_action_mode;
        task->parent_entity = &g_egfield_spawn_pos;
        if (parent_entity->data_ptr == g_egfield_equip_slots[0].data_ptr) {
            task->sub_index = 0;
            rot_ptr = &local_rot;
        } else {
            s32 sub_idx;
            rot_ptr = &local_rot;
            for (sub_idx = 1; sub_idx < EG_ACTOR_SUB_COUNT; sub_idx++) {
                if (parent_entity->data_ptr == g_egfield_equip_slots[sub_idx].data_ptr) {
                    task->sub_index = (s16)sub_idx;
                    break;
                }
            }
        }
    } else {
        payload->action_mode = g_egcore_model_specs[parent_entity->slot_id].header_byte_08;
        rot_ptr = &local_rot;
        task->parent_entity = parent_entity;
    }

    if (attach_node == 0xFF) {
        tmp_pos = task->parent_entity->pos;
        *rot_ptr = parent_entity->rot;
    } else {
        EgCore_EvalEntityPartTransformA(task->parent_entity, parent_entity->data_ptr, attach_node, &tmp_pos, rot_ptr);
    }

    if (parent_entity->entity_type == 3) {
        u8 mode = parent_entity->subtype_ptr[4];
        if (mode == 12) {
            task->mode_ptr = parent_entity->data_ptr->bone_table + 0x80;
        } else if (mode == 13) {
            task->mode_ptr = parent_entity->data_ptr->bone_table + 0x98;
        } else if (mode == 14) {
            task->mode_ptr = parent_entity->data_ptr->bone_table + 0xB0;
        } else if (mode == 15) {
            task->mode_ptr = parent_entity->data_ptr->bone_table + 0xC8;
        } else {
            task->mode_ptr = NULL;
            Entity_ResetSlot((u32)(s32)task->slot_id);
            return -1;
        }
    }

    tmp_rot = g_egmenu_fx_zero_vec;
    tmp_scale.w = 1.0f;
    tmp_rot.x = 0.0f;
    tmp_rot.z = 0.0f;
    tmp_pos.w = 1.0f;
    tmp_rot.w = 1.0f;

    if (parent_entity->entity_type == 0) {
        for (entry_index = 0; entry_index < EG_ACTOR_TABLE_COUNT; entry_index++) {
            if (g_egactor_lookup_table_b[entry_index] != -1 &&
                g_egscript_render_slot_pool[entry_index].effect_id == effect_id) {
                break;
            }
        }
    } else {
        for (entry_index = 0; entry_index < EG_ACTOR_TABLE_COUNT; entry_index++) {
            if (g_egactor_lookup_table_b[entry_index] != -1 &&
                g_egscript_render_slot_pool[entry_index].effect_id == effect_id &&
                (u8)g_egactor_lookup_table_b[entry_index] < 2u) {
                break;
            }
        }
    }

    if (entry_index >= EG_ACTOR_TABLE_COUNT) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return -1;
    }

    EgCore_InitEntitySlot(entity_slot, &g_egscript_render_slot_pool[entry_index], 5, &tmp_pos, &tmp_rot, &tmp_scale);

    task->alloc_tag = g_egequip_default_state_id;
    entity_slot->first_data_byte = entity_slot->data_ptr->header_byte;
    task->flag_cleared = 0;
    task->active = 0;
    task->aux_state = 0;
    task->callback = g_egmenu_callback_table.cb_54;
    entity_slot->slot_id = task->slot_id;
    entity_slot->alpha_raw = 0u;
    if (param->lock_mode == 1) {
        task->locked = (u8)param->lock_mode;
    } else {
        task->locked = 0;
    }

    payload->init_scale_128 = 128.0f;
    payload->parent_data_ptr = parent_entity->data_ptr;
    payload->param_14 = param->init_angle_step;
    payload->neg_one_74 = -1;
    payload->zero_6c = 0;
    payload->attach_node = attach_node;
    payload->zero_7c = 0;
    payload->zero_78 = 0;

    min_val = param->range_a_min;
    max_val = param->range_a_max;
    if (max_val < min_val) {
        param->range_a_min = max_val;
        param->range_a_max = min_val;
        max_val = min_val;
    }

    if (max_val == 0.0f) {
        payload->rand_a = 1.0f - (f32)rand() * EG_ACTOR_RAND_INV_SCALE;
    } else {
        do {
            val = param->range_a_max - ((f32)rand() * param->range_a_max) * EG_ACTOR_RAND_INV_SCALE;
            payload->rand_a = val;
        } while (val < param->range_a_min || param->range_a_max < val);
    }

    max_val = param->range_b_max;
    min_val = param->range_b_min;
    if (max_val < min_val) {
        param->range_b_min = max_val;
        param->range_b_max = min_val;
        max_val = min_val;
    }

    if (max_val == 0.0f) {
        payload->rand_b = 1.0f - (f32)rand() * EG_ACTOR_RAND_INV_SCALE;
    } else {
        do {
            val = param->range_b_max - ((f32)rand() * param->range_b_max) * EG_ACTOR_RAND_INV_SCALE;
            payload->rand_b = val;
        } while (val < param->range_b_min || param->range_b_max < val);
    }

    payload->init_a = payload->rand_a;
    payload->rand_angle = 360.0f - ((f32)rand() * 360.0f) * EG_ACTOR_RAND_INV_SCALE;
    payload->base_rot = *rot_ptr;
    payload->base_pos = task->parent_entity->pos;
    payload->param_14 = param->angle_step;
    payload->zero_30 = 0.0f;
    payload->zero_38 = 0.0f;
    payload->zero_34 = 0.0f;

    return (s32)task->slot_id;
}

void EgActor_ResetMatchingEquipEffects(EgActorEntity *entity, EgActorTask *task) {
    EgActorCleanupParam *param = (EgActorCleanupParam *)task->param;
    s32 kept = 0;
    s32 slot_idx;

    (void)entity;

    for (slot_idx = 0; slot_idx < EG_ACTOR_ENTITY_COUNT; slot_idx++) {
        EgActorEntity *cand_entity = &g_egmenu_task_entities[slot_idx];
        EffectSpawnImpactEgActorEntityData *data_ptr = cand_entity->data_ptr;
        EgActorTask *cand_task;
        EgActorTaskCallback cb;
        s32 free_count;
        s32 spawn_idx;

        if (data_ptr == NULL) {
            continue;
        }

        cb = g_egmenu_tasks[cand_entity->slot_id].callback;
        if (cb != g_egmenu_callback_table.cb_04 &&
            cb != g_egmenu_callback_table.cb_44 &&
            cb != g_egmenu_callback_table.cb_4c &&
            cb != g_egmenu_callback_table.cb_54 &&
            cb != g_egmenu_callback_table.cb_7c &&
            cb != g_egmenu_callback_table.cb_32c &&
            cb != g_egmenu_callback_table.cb_334) {
            continue;
        }

        cand_task = &g_egmenu_tasks[cand_entity->slot_id];
        if (cand_task->locked != 1) {
            continue;
        }
        if (cand_task->parent_entity != task->parent_entity) {
            continue;
        }
        if (data_ptr != NULL) {
            continue;
        }
        if (cand_task->alloc_tag != task->alloc_tag) {
            continue;
        }

        free_count = g_egmenu_free_slot_count;
        kept = 1;
        spawn_idx = 0;
        while (spawn_idx < param->count) {
            s32 res;
            if (free_count - 1 <= 0) {
                return;
            }
            res = EgRender_DispatchEffectSlot(
                task->payload.cleanup.arg_70,
                0x64,
                0xFF,
                task->param,
                cand_entity);
            free_count = g_egmenu_free_slot_count;
            if (res == -1) {
                break;
            }
            spawn_idx++;
            free_count--;
            g_egmenu_free_slot_count = free_count;
        }
        if (free_count - 1 <= 0) {
            return;
        }
    }

    if (kept == 0) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
    }
}

s32 EgActor_SpawnTrailEffect(s32 unused_a, s32 unused_b, EgActorTrailParam *param, EgActorEntity *parent_entity) {
    EffectSpawnImpactEgActorVec4 vec_a;
    EffectSpawnImpactEgActorVec4 vec_b;
    EffectSpawnImpactEgActorVec4 vec_c;
    EffectSpawnImpactEgActorVec4 selected_color;
    EffectSpawnImpactEgActorVec4 palette_1;
    EffectSpawnImpactEgActorVec4 palette_2;
    EffectSpawnImpactEgActorVec4 palette_3;
    EffectSpawnImpactEgActorVec4 palette_4;
    s32 slot_idx;
    EgActorTask *task;
    EgActorTrailPayload *payload;
    u32 party_bit;
    u8 inv_idx;
    EffectSpawnImpactEgActorInvItem *item;
    u16 item_flags;
    s32 i;

    (void)unused_a;
    (void)unused_b;

    memset(&vec_a, 0, sizeof(vec_a));
    vec_a.w = 1.0f;
    memset(&vec_b, 0, sizeof(vec_b));
    vec_b.w = 1.0f;
    memset(&vec_c, 0, sizeof(vec_c));
    vec_c.w = 1.0f;

    selected_color = g_egactor_w6_trail_palette_vecs[0];
    palette_1 = g_egactor_w6_trail_palette_vecs[1];
    palette_2 = g_egactor_w6_trail_palette_vecs[2];
    palette_3 = g_egactor_w6_trail_palette_vecs[3];
    palette_4 = g_egactor_w6_trail_palette_vecs[4];

    for (slot_idx = 0; slot_idx < EG_ACTOR_ENTITY_COUNT; slot_idx++) {
        if (g_egmenu_task_entities[slot_idx].data_ptr != NULL &&
            g_egmenu_tasks[slot_idx].callback == EgMenu_UpdateTrailEffect) {
            Entity_ResetSlot((u32)slot_idx);
            eg_actor_zero_trail_state();
            g_egmenu_fx_trail_state.active_slot_id = -1;
            break;
        }
    }

    if (parent_entity->entity_type != 0 || param == NULL) {
        return -1;
    }

    for (slot_idx = 0; slot_idx < EG_ACTOR_ENTITY_COUNT; slot_idx++) {
        if (g_egmenu_task_entities[slot_idx].data_ptr == NULL &&
            g_egmenu_tasks[slot_idx].last_active_id != g_egequip_default_state_id) {
            break;
        }
    }

    if (slot_idx >= EG_ACTOR_ENTITY_COUNT) {
        return -1;
    }

    task = &g_egmenu_tasks[slot_idx];
    payload = &task->payload.trail;
    task->slot_id = (s16)slot_idx;
    g_egmenu_task_entities[slot_idx].data_ptr = parent_entity->data_ptr;
    g_egmenu_fx_trail_state.active_slot_id = (s32)(s16)slot_idx;
    task->parent_entity = &g_egfield_spawn_pos;
    task->callback = g_egmenu_callback_table.cb_24;
    g_egmenu_fx_trail_state.point_count = 0;
    task->param = param;
    g_egmenu_task_entities[slot_idx].slot_id = (s16)slot_idx;

    party_bit = g_egcore_party_status.status_word & 1u;
    if (g_egequip_equip_match_mode == 2) {
        inv_idx = g_egcore_party_status.slots[party_bit].alt_slot;
        item = g_egscript_inventory_blocks[((u32)inv_idx + 0x2BCu) * 2u + party_bit];
    } else {
        inv_idx = g_egcore_party_status.slots[party_bit].main_slot;
        item = g_egscript_inventory_blocks[(u32)inv_idx * 2u + party_bit];
    }

    item_flags = item->flags & 0xF00u;
    if (item_flags == 0x200u) {
        selected_color = palette_1;
    } else if (item_flags < 0x201u) {
        if (item_flags == 0x100u) {
            selected_color = palette_2;
        }
    } else if (item_flags == 0x400u) {
        selected_color = palette_3;
    } else if (item_flags == 0x800u) {
        selected_color = palette_4;
    }

    for (i = 0; i < EG_ACTOR_TRAIL_COLOR_COUNT; i++) {
        g_egmenu_fx_trail_state.colors[i] = selected_color;
    }

    EgCore_EvalEntityPartTransformB(&g_egfield_equip_slots[0], g_egfield_equip_slots[0].data_ptr, 0, &vec_a, NULL);
    g_egmenu_fx_trail_state.ctrl_x_a[0] = vec_a.x;
    g_egmenu_fx_trail_state.ctrl_y_a[0] = vec_a.y;
    g_egmenu_fx_trail_state.ctrl_z_a[0] = vec_a.z;

    EgCore_EvalEntityPartTransformB(&g_egfield_equip_slots[0], g_egfield_equip_slots[0].data_ptr, 0, &vec_a, NULL);
    g_egmenu_fx_trail_state.ctrl_x_b[0] = vec_a.x;
    g_egmenu_fx_trail_state.ctrl_y_b[0] = vec_a.y;
    g_egmenu_fx_trail_state.ctrl_z_b[0] = vec_a.z;

    g_egmenu_fx_trail_state.base_rot = g_egfield_spawn_pos.rot;
    g_egmenu_fx_trail_state.point_count = 1;
    task->flag_cleared = 1;
    task->alloc_tag = g_egequip_default_state_id;
    task->locked = 0;

    if (param->max_step < 31) {
        payload->max_step = param->max_step;
    } else {
        payload->max_step = 30;
    }

    payload->step = 0;
    g_egmenu_fx_trail_state.reserved_19ec = 0;

    return (s32)task->slot_id;
}

void EgActor_UpdateAttachedEffect(EgActorEntity *entity, EgActorTask *task) {
    EffectSpawnImpactEgActorVec4 saved_pos;
    EffectSpawnImpactEgActorVec4 saved_rot;
    EffectSpawnImpactEgActorAttachedPayload *payload = &task->payload.attached;
    s32 keep_alive = 0;
    EgActorEntity *parent_entity;
    EffectSpawnImpactEgActorEntityData *parent_data;
    EffectSpawnImpactEgActorEntityData *saved_data_ptr = NULL;
    s32 i;

    if (task->active == 1) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    parent_entity = task->parent_entity;
    parent_data = parent_entity->data_ptr;
    if (parent_data == NULL) {
        Entity_ResetSlot((u32)(s32)task->slot_id);
        return;
    }

    if (parent_entity->entity_type == 0) {
        saved_data_ptr = parent_data;
        if (parent_entity == &g_egfield_spawn_pos) {
            if (g_egfield_equip_slots[task->sub_index].data_ptr->id != payload->target_id) {
                Entity_ResetSlot((u32)(s32)task->slot_id);
                return;
            }
            parent_entity->data_ptr = entity->data_ptr;
        } else {
            if (g_egmenu_alt_sub_entities[task->sub_index].data_ptr->id != payload->target_id) {
                Entity_ResetSlot((u32)(s32)task->slot_id);
                return;
            }
            parent_entity->data_ptr = entity->data_ptr;
        }
    } else if (parent_entity->entity_type == 3) {
        if (g_egcore_model_specs[parent_entity->slot_id].active_id == g_egequip_default_state_id) {
            Entity_ResetSlot((u32)(s32)task->slot_id);
            return;
        }
    }

    if (payload->mode_or_idx == -1) {
        s32 count = payload->active_count;
        EgActorAttachedDesc *desc = payload->desc;

        for (i = 0; i < count; i++) {
            s16 child_slot = payload->child_slots[i];
            if (child_slot == -1) {
                continue;
            }
            if (child_slot < entity->slot_id) {
                if (g_egmenu_tasks[child_slot].last_active_id == g_egequip_default_state_id) {
                    payload->child_slots[i] = -1;
                } else {
                    keep_alive = 1;
                }
            } else {
                if (g_egmenu_tasks[child_slot].last_active_id != g_egequip_default_state_id - 1) {
                    keep_alive = 1;
                } else {
                    payload->child_slots[i] = -1;
                }
            }
        }

        if (payload->effect_id == 0xFB) {
            saved_pos = parent_entity->pos;
            saved_rot = parent_entity->rot;
            parent_entity->pos = payload->override_pos;
            parent_entity->rot = payload->override_rot;
        }

        for (i = 0; i < EG_ACTOR_ATTACH_SLOT_COUNT; i++) {
            u64 bit = (desc->mask >> (35 - i)) & 1u;
            if (bit != 0 && desc->timers[i] == payload->frame_counter) {
                u8 *asset_entry = g_egmenu_asset_table_b[desc->asset_ids[i]];
                s32 res = EgRender_DispatchEffectSlot(
                    0,
                    (s32)g_egactor_w6_dispatch_lut[asset_entry[1]],
                    payload->effect_id,
                    asset_entry,
                    task->parent_entity);
                s16 res16 = (s16)res;

                payload->child_slots[payload->active_count] = res16;
                if (res16 != -1) {
                    keep_alive = 1;
                    payload->active_count++;
                }
            }
        }

        parent_entity = task->parent_entity;
        if (payload->effect_id == 0xFB) {
            parent_entity->pos = saved_pos;
            parent_entity->rot = saved_rot;
        }

        if (payload->mode_or_idx == -1) {
            for (i = 0; i < EG_ACTOR_ATTACH_SLOT_COUNT; i++) {
                u64 bit = (desc->mask >> (35 - i)) & 1u;
                if (bit != 0 && payload->frame_counter < desc->timers[i]) {
                    keep_alive = 1;
                }
            }
        }
    } else {
        EgActorEntity *target_entity = payload->spawned_entity;

        if (target_entity == NULL) {
            target_entity = parent_entity;
            if (target_entity->entity_type == 0) {
                if (parent_entity == &g_egfield_spawn_pos) {
                    if (g_egfield_equip_slots[task->sub_index].data_ptr->id != payload->target_id) {
                        parent_entity->data_ptr = saved_data_ptr;
                        Entity_ResetSlot((u32)(s32)task->slot_id);
                        return;
                    }
                } else {
                    if (g_egmenu_alt_sub_entities[task->sub_index].data_ptr->id != payload->target_id) {
                        parent_entity->data_ptr = saved_data_ptr;
                        Entity_ResetSlot((u32)(s32)task->slot_id);
                        return;
                    }
                }
            } else if (target_entity->entity_type == 3) {
                if (g_egcore_model_specs[parent_entity->slot_id].active_id == g_egequip_default_state_id) {
                    Entity_ResetSlot((u32)(s32)task->slot_id);
                    return;
                }
            } else if (parent_entity->data_ptr == NULL) {
                Entity_ResetSlot((u32)(s32)task->slot_id);
                return;
            }

            {
                EgActorAttachedDesc *desc = payload->desc;
                s32 idx = payload->mode_or_idx;
                u64 bit = (desc->mask >> (35 - idx)) & 1u;

                if (bit != 0 && desc->timers[idx] == payload->frame_counter) {
                    u8 *asset_entry = g_egmenu_asset_table_b[desc->asset_ids[idx]];
                    s32 spawned_idx = EgRender_DispatchEffectSlot(
                        0,
                        (s32)g_egactor_w6_dispatch_lut[asset_entry[1]],
                        payload->effect_id,
                        asset_entry,
                        parent_entity);

                    if (spawned_idx == -1) {
                        if (task->parent_entity->entity_type == 0) {
                            task->parent_entity->data_ptr = saved_data_ptr;
                        }
                        Entity_ResetSlot((u32)(s32)task->slot_id);
                        return;
                    }

                    payload->active_count++;
                    target_entity = &g_egmenu_task_entities[spawned_idx];
                    payload->spawned_entity = target_entity;
                }
            }
        }

        if (target_entity->data_ptr == NULL) {
            if (task->parent_entity->entity_type == 0) {
                task->parent_entity->data_ptr = saved_data_ptr;
            }
            Entity_ResetSlot((u32)(s32)task->slot_id);
            return;
        }

        if (target_entity->slot_id < entity->slot_id) {
            if (g_egmenu_tasks[target_entity->slot_id].last_active_id == g_egequip_default_state_id) {
                if (task->parent_entity->entity_type == 0) {
                    task->parent_entity->data_ptr = saved_data_ptr;
                }
                Entity_ResetSlot((u32)(s32)task->slot_id);
                return;
            }
        } else {
            if (g_egmenu_tasks[target_entity->slot_id].last_active_id == g_egequip_default_state_id - 1) {
                if (task->parent_entity->entity_type == 0) {
                    task->parent_entity->data_ptr = saved_data_ptr;
                }
                Entity_ResetSlot((u32)(s32)task->slot_id);
                return;
            }
        }

        keep_alive = 1;
        if (g_egmenu_tasks[target_entity->slot_id].active == 0) {
            EgActorAttachedDesc *desc = payload->desc;

            for (i = 0; i < EG_ACTOR_ATTACH_SLOT_COUNT; i++) {
                u64 bit = (desc->mask >> (35 - i)) & 1u;
                if (bit != 0 && payload->mode_or_idx != i && desc->timers[i] == payload->frame_counter) {
                    u8 *asset_entry = g_egmenu_asset_table_b[desc->asset_ids[i]];
                    EgRender_DispatchEffectSlot(
                        0,
                        (s32)g_egactor_w6_dispatch_lut[asset_entry[1]],
                        payload->effect_id,
                        asset_entry,
                        target_entity);
                    desc = payload->desc;
                }
            }

            for (i = 0; i < EG_ACTOR_ATTACH_SLOT_COUNT; i++) {
                u64 bit = (desc->mask >> (35 - i)) & 1u;
                if (bit != 0 && payload->mode_or_idx != i) {
                    s32 timer_val = desc->timers[i];
                    if (timer_val < 0) {
                        s32 period = -timer_val;
                        if (payload->frame_counter % period == 0) {
                            u8 *asset_entry = g_egmenu_asset_table_b[desc->asset_ids[i]];
                            EgRender_DispatchEffectSlot(
                                0,
                                (s32)g_egactor_w6_dispatch_lut[asset_entry[1]],
                                payload->effect_id,
                                asset_entry,
                                target_entity);
                        }
                    }
                }
            }
        }

        parent_entity = task->parent_entity;
    }

    if (parent_entity->entity_type == 0) {
        parent_entity->data_ptr = saved_data_ptr;
    }

    if (keep_alive != 0) {
        payload->frame_counter++;
    } else {
        Entity_ResetSlot((u32)(s32)task->slot_id);
    }
}
