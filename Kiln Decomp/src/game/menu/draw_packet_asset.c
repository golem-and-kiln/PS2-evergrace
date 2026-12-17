#include "common.h"
#include "menu/draw_packet_asset.h"

u8 *EgMenu_InitAssetTables(u8 *cursor, s32 table_type) {
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    if (table_type == 0) {
        s32 slot_idx = 0;

        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 5; k++) {
                    for (n = 0; n < 7; n++) {
                        const EgMenuRecordHeader *header = (const EgMenuRecordHeader *)cursor;

                        cursor += sizeof(EgMenuRecordHeader);
                        if (header->tag == -1) {
                            g_egmenu_asset_table_a[slot_idx].data = NULL;
                        } else {
                            g_egmenu_asset_table_a[slot_idx].data = cursor;
                            cursor += 0x3A0;
                        }
                        slot_idx += 1;
                    }
                }
            }
        }
        return cursor;
    }

    if (table_type == 1) {
        for (i = 0; i < EG_MENU_ASSET_TABLE_B_COUNT; i++) {
            const EgMenuRecordHeader *header = (const EgMenuRecordHeader *)cursor;

            cursor += sizeof(EgMenuRecordHeader);
            if (header->tag == -1) {
                g_egmenu_asset_table_b[i].sentinel = -1;
            } else {
                g_egmenu_asset_table_b[i].data = cursor;
                cursor += 0x100;
            }
        }
        return cursor;
    }

    if (table_type == 2) {
        for (i = 0; i < EG_MENU_EFFECT_DESC_COUNT; i++) {
            const EgMenuRecordHeader *header = (const EgMenuRecordHeader *)cursor;

            cursor += sizeof(EgMenuRecordHeader);
            if (header->tag == -1) {
                g_egmenu_effect_desc_table[i].sentinel = -1;
            } else {
                g_egmenu_effect_desc_table[i].data = cursor;
                cursor += 0xD0;
            }
        }
        return cursor;
    }

    return cursor;
}

void EgMenu_ResetAllState(void) {
    u32 step_val;
    s32 i;

    g_egmenu_active_slot = -1;
    g_egmenu_free_slot_count = EG_MENU_ENTITY_COUNT;
    g_egmenu_state_counter = 0;

    for (i = 0; i < EG_MENU_TASK_COUNT; i++) {
        EgMenuEntityFull *entity = &g_egmenu_task_entities[i];
        EgMenuTaskExtended *task = (EgMenuTaskExtended *)&g_egmenu_tasks[i];

        entity->visible = 0;
        entity->kind = 5;
        entity->slot_id = (s16)i;
        entity->active = 0;

        task->parent_entity = NULL;
        task->callback = NULL;
        task->locked = 0;
        task->flag_cleared = 0;
        task->active = 0;
        task->last_index = -0xFF;
        task->max_count = -0xFF;
        task->pad_flag = 1;
        task->dirty = 0;
        task->field_state = 0xFF;
    }

    for (i = 0; i < EG_MENU_WORK_BUFFER_COUNT; i++) {
        g_egmenu_work_buffers[i].terminator = 0;
    }

    for (i = 0; i < EG_MENU_RENDER_SLOT_COUNT; i++) {
        EgMenuEntityFull *entity = (EgMenuEntityFull *)&g_egmenu_entities[i];
        EgMenuTaskExtended *slot = (EgMenuTaskExtended *)&g_egmenu_render_slots[i];

        entity->visible = 0;
        entity->slot_id = (s16)i;
        entity->active = 0;
        entity->kind = 5;

        slot->parent_entity = NULL;
        slot->locked = 0;
        slot->last_index = -0xFF;
        slot->max_count = -0xFF;
        slot->active = 0;
        slot->callback = NULL;
        slot->dirty = 0;
    }

    for (step_val = 0, i = 0; step_val < 0x79U; step_val += 4U, i++) {
        g_egmenu_step_float_lut[i] = (f32)step_val;
    }

    g_egmenu_render_config.mode_e = 1;
    g_egmenu_render_config.enabled = 1;
    g_egmenu_render_config.min_range = 20.0f;
    g_egmenu_render_config.step_range = 10.0f;
    g_egmenu_render_config.max_clip = 8000.0f;
    g_egmenu_render_config.alt_scale = g_egmenu_default_scale;
    g_egmenu_render_config.near_fade = 4.0f;
    g_egmenu_render_config.mid_fade = 15.0f;
    g_egmenu_render_config.view_width = 500.0f;
    g_egmenu_render_config.view_height = 600.0f;
    g_egmenu_render_config.frame_rate = 60;
    g_egmenu_render_config.fog_density = 128.0f;
    g_egmenu_render_config.gamma = 1.0f;
    g_egmenu_render_config.far_clip = 8000.0f;
    g_egmenu_render_config.base_scale = g_egmenu_default_scale;
    g_egmenu_render_config.color_red = 128.0f;
    g_egmenu_render_config.color_green = 128.0f;
    g_egmenu_render_config.color_blue = 128.0f;
    g_egmenu_render_config.mode_a = 1;
    g_egmenu_render_config.alpha_scale = 1.0f;
    g_egmenu_render_config.aspect_ratio = 1.0f;
    g_egmenu_render_config.mode_b = 1;
    g_egmenu_render_config.mode_c = 1;
    g_egmenu_render_config.mode_d = 1;
}

void EgMenu_ProcessDrawPacketStage2(EgMenuDrawPacketFull *packet) {
    EgMenuVec4 stack_vec;
    s32 i;

    for (i = 0; i < EG_MENU_VIEWPORT_COUNT; i++) {
        EgMenuViewportEntry *viewport = &g_egboot_static_nodes_220[i];
        s32 pass;

        if (viewport->owner == NULL) {
            continue;
        }
        if (viewport->flag_disabled != 0) {
            continue;
        }
        if (viewport->owner->sub_info->flag_hidden != 0) {
            continue;
        }
        if ((u32)(viewport->state_ptr->mode - 8U) < 2U) {
            continue;
        }

        for (pass = 0; pass <= 0; pass++) {
            u32 kind = packet->tag.parts.flags_byte & 0x7F;

            if (kind >= 6) {
                if (kind != 7) {
                    continue;
                }
                if (packet->entity->kind == 3 && packet->entity == (EgMenuEntityFull *)viewport) {
                    continue;
                }
            }

            if (EgEquip_TestCylinderSegment(
                    &packet->vec_primary,
                    (EgMenuRootContext *)viewport,
                    &packet->vec_primary,
                    &stack_vec,
                    packet->depth,
                    viewport->scale_b,
                    viewport->scale_a) == 0) {
                continue;
            }

            if (viewport->cmd.last_limit < (u32)(g_egequip_default_state_id - 1)) {
                s8 best_attr = 0;
                u16 mask = packet->tag.parts.half_lo;

                packet->tag.parts.attr_byte = 0;
                for (pass = 6; pass != -1; pass--) {
                    if (((mask >> (14 - pass)) & 0x01) != 0) {
                        u8 attr_val = viewport->owner->sub_info->attr_table[pass];

                        if ((s32)best_attr < (s32)attr_val) {
                            packet->tag.parts.attr_byte = attr_val;
                            best_attr = (s8)attr_val;
                        }
                    }
                }

                if (best_attr != 2) {
                    EgMenu_BuildRenderCommand(packet, (EgMenuRootContext *)viewport, &viewport->cmd);
                    viewport->flag_stage2 = g_egfield_player_status.value;
                    packet->tag.parts.mode_byte = 1;
                    if (packet->callback != NULL) {
                        packet->callback(packet->entity, (EgMenuRootContext *)viewport, packet);
                    }
                    if ((s8)packet->tag.parts.attr_byte != 3) {
                        EgActor_SpawnImpactEffect(packet->entity, (EgMenuRootContext *)viewport, packet, &stack_vec);
                    }
                }

                EgEquip_SetPrimaryCrestFlag(viewport->owner->owner_id);
            }

            viewport->cmd.last_limit = (u32)g_egequip_default_state_id;
        }
    }
}

void EgMenu_CleanupTasksByActiveId(s32 target_active) {
    u8 destroy_flags[EG_MENU_TASK_COUNT];
    s32 pass;
    s32 i;

    for (i = 0; i < EG_MENU_TASK_COUNT; i++) {
        EgMenuEntityFull *entity = &g_egmenu_task_entities[i];
        s16 slot_id = entity->slot_id;
        EgMenuTaskExtended *task;
        EgMenuEntityFull *parent;
        u8 match = 0;

        if (entity->active == 0) {
            destroy_flags[slot_id] = 0;
            continue;
        }
        if (entity->active == target_active) {
            destroy_flags[slot_id] = 1;
            continue;
        }

        task = (EgMenuTaskExtended *)&g_egmenu_tasks[slot_id];
        parent = task->parent_entity;
        if (parent->kind == 0) {
            EgMenuSubEntity *sub_list = (parent == (EgMenuEntityFull *)&g_egfield_spawn_pos)
                ? g_egfield_equip_slots
                : g_egmenu_alt_sub_entities;

            if (sub_list[task->sub_index].active == target_active) {
                match = 1;
            }
        } else if (parent->kind == 5) {
            if (parent->active == 0 || parent->active == target_active) {
                match = 1;
            } else {
                EgMenuTaskExtended *parent_task = (EgMenuTaskExtended *)&g_egmenu_tasks[parent->slot_id];
                EgMenuEntityFull *grandparent = parent_task->parent_entity;

                if (grandparent->kind == 0) {
                    EgMenuSubEntity *sub_list = (grandparent == (EgMenuEntityFull *)&g_egfield_spawn_pos)
                        ? g_egfield_equip_slots
                        : g_egmenu_alt_sub_entities;

                    if (sub_list[parent_task->sub_index].active == target_active) {
                        match = 1;
                    }
                } else if (grandparent->active == target_active) {
                    match = 1;
                }
            }
        } else if (parent->active == target_active) {
            match = 1;
        }

        destroy_flags[slot_id] = match;
    }

    for (i = 0; i < EG_MENU_TASK_COUNT; i++) {
        if (destroy_flags[i] == 1) {
            Entity_ResetSlot(i);
        }
    }

    for (pass = 1; pass < EG_MENU_TASK_COUNT; pass++) {
        for (i = 0; i < EG_MENU_TASK_COUNT; i++) {
            EgMenuTaskExtended *task = (EgMenuTaskExtended *)&g_egmenu_tasks[i];

            if (g_egmenu_task_entities[i].active != 0 && task->parent_entity->active == 0) {
                Entity_ResetSlot(i);
            }
        }
    }

    for (i = 0; i < EG_MENU_RENDER_SLOT_COUNT; i++) {
        if (g_egmenu_entities[i].active != 0) {
            EgMenu_ResetRenderSlot((u32)i);
        }
    }
}

void EgMenu_ProcessDrawPacketStage4(EgMenuDrawPacketFull *packet) {
    EgMenuVec4 base_pos;
    EgMenuVec4 delta_a;
    EgMenuVec4 delta_b;
    EgMenuVec4 test_out;
    f32 depth = packet->depth;
    u32 kind = packet->tag.parts.flags_byte & 0x7F;
    s32 i;

    if (kind >= 2 && (kind >= 6 || kind < 4)) {
        return;
    }

    base_pos = packet->vec_primary;
    for (i = 0; i < g_egboot_entity_a_count; i++) {
        EgMenuViewportEntry *entry = &g_egboot_entity_a_list[i];
        f32 dx;
        f32 dz;
        f32 max_dist;

        if (entry->flag_skip_a != 0 || entry->flag_require == 0 || entry->flag_disabled != 0) {
            continue;
        }
        if (entry->owner->active_flag == 0) {
            continue;
        }

        dx = entry->pos.x - base_pos.x;
        dz = entry->pos.z - base_pos.z;
        max_dist = depth + ((*entry->owner->radius_scale_ptr) * entry->threshold_scale);
        if ((dx > 0.0f ? dx : -dx) > max_dist) {
            continue;
        }
        if ((dz > 0.0f ? dz : -dz) > max_dist) {
            continue;
        }

        delta_a.x = base_pos.x - entry->pos.x;
        delta_a.y = base_pos.y - entry->pos.y;
        delta_a.z = base_pos.z - entry->pos.z;

        delta_b.x = packet->entity->pos.x - entry->pos.x;
        delta_b.y = delta_a.y;
        delta_b.z = packet->entity->pos.z - entry->pos.z;

        if (EgEquip_TestSphereSegmentMeshB(entry, &delta_a, &delta_b, &test_out, depth) != 0) {
            if (entry->cmd.last_limit < (u32)(g_egequip_default_state_id - 1)) {
                if (packet->callback != NULL) {
                    packet->callback(packet->entity, (EgMenuRootContext *)entry, packet);
                }
                entry->cmd.vec_primary = packet->vec_primary;
                EgActor_SpawnImpactEffect(packet->entity, (EgMenuRootContext *)entry, packet, &packet->vec_primary);
            }
            entry->cmd.last_limit = (u32)g_egequip_default_state_id;
        }
    }
}

void EgMenu_ProcessDrawPacketStage3(EgMenuDrawPacketFull *packet) {
    EgMenuVec4 base_pos;
    EgMenuVec4 delta_a;
    EgMenuVec4 delta_b;
    EgMenuVec4 test_out;
    f32 depth = packet->depth;
    u32 kind = packet->tag.parts.flags_byte & 0x7F;
    s32 i;

    if (kind >= 2 && (kind >= 6 || kind < 4)) {
        return;
    }

    base_pos = packet->vec_primary;
    for (i = 0; i < g_egboot_entity_b_count; i++) {
        EgMenuStage3Entry *entry = &g_egboot_entity_b_list[i];
        f32 dx;
        f32 dz;
        f32 max_dist;

        if (entry->flag_skip_a != 0 || entry->flag_require == 0 || entry->flag_disabled != 0) {
            continue;
        }
        if ((entry->flags_ext & ((u64)0x8000 << 18)) != 0) {
            continue;
        }
        if (entry->owner->sub_info->flag_busy != 0 || entry->owner->active_flag == 0) {
            continue;
        }

        dx = entry->pos.x - base_pos.x;
        dz = entry->pos.z - base_pos.z;
        max_dist = depth + ((*entry->owner->radius_scale_ptr) * entry->threshold_scale);
        if ((dx > 0.0f ? dx : -dx) > max_dist) {
            continue;
        }
        if ((dz > 0.0f ? dz : -dz) > max_dist) {
            continue;
        }

        delta_a.x = base_pos.x - entry->pos.x;
        delta_a.y = base_pos.y - entry->pos.y;
        delta_a.z = base_pos.z - entry->pos.z;

        delta_b.x = packet->entity->pos.x - entry->pos.x;
        delta_b.y = delta_a.y;
        delta_b.z = packet->entity->pos.z - entry->pos.z;

        if (EgEquip_TestSphereSegmentMeshB(entry, &delta_a, &delta_b, &test_out, depth) != 0) {
            if (entry->cmd.last_limit < (u32)(g_egequip_default_state_id - 1)) {
                if (EgEquip_EvaluateAttackHit(packet, entry) == 0) {
                    if (packet->callback != NULL) {
                        packet->callback(packet->entity, (EgMenuRootContext *)entry, packet);
                    }
                    EgActor_SpawnImpactEffect(packet->entity, (EgMenuRootContext *)entry, packet, &packet->vec_primary);
                    entry->cmd.last_limit = (u32)g_egequip_default_state_id;
                }
            } else {
                entry->cmd.last_limit = (u32)g_egequip_default_state_id;
            }
        }
    }
}

s32 EgMenu_SpawnEffectTask(s32 unused_arg, s32 mode_param, s32 *id_ptr, EgMenuEntityFull *parent_entity) {
    EgMenuTaskExtended *task = NULL;
    EgMenuEntityFull *entity = NULL;
    s32 limit = g_egequip_default_state_id;
    EgMenuTableSlot desc_slot;
    EgMenuEntityOwnerView *owner_view;
    s32 bit_idx;
    s32 i;

    (void)unused_arg;

    for (i = 0; i < EG_MENU_TASK_COUNT; i++) {
        EgMenuTaskExtended *candidate = (EgMenuTaskExtended *)&g_egmenu_tasks[i];

        if (g_egmenu_task_entities[i].active == 0 && candidate->max_count != limit) {
            candidate->slot_id = (s16)i;
            task = candidate;
            entity = &g_egmenu_task_entities[i];
            break;
        }
    }

    if (task == NULL) {
        return -1;
    }

    task->id_param.raw_words[1] = 0;
    task->id_param.id_ptr = id_ptr;
    entity->active = parent_entity->active;
    entity->slot_id = task->slot_id;
    task->locked = 0;
    task->parent_entity = parent_entity;
    task->flag_cleared = 0;
    task->last_index = g_egequip_default_state_id;
    task->callback = g_egmenu_effect_task_cb;
    task->active = 0;

    if (parent_entity->kind == 0) {
        EgMenuSubEntity *sub_list = (parent_entity == (EgMenuEntityFull *)&g_egfield_spawn_pos)
            ? g_egfield_equip_slots
            : g_egmenu_alt_sub_entities;
        s32 j;

        for (j = 0; j < EG_MENU_SUB_ENTITY_COUNT; j++) {
            if (sub_list[j].active == parent_entity->active) {
                task->sub_index = (s16)j;
                break;
            }
        }
    }

    task->flag_active_ext = 1;
    task->effect_zero = 0;
    task->effect_mode = mode_param;

    desc_slot = g_egmenu_effect_desc_table[*id_ptr];
    task->effect_desc = desc_slot.desc;
    if (desc_slot.sentinel == -1) {
        Entity_ResetSlot(task->slot_id);
        return -1;
    }

    task->effect_bit = -1;
    task->effect_flag_clear = 0;

    owner_view = (EgMenuEntityOwnerView *)parent_entity;
    task->owner_id = (s32)owner_view->owner->owner_id;

    if (((desc_slot.desc->flags_mask >> 35) & 1) != 0) {
        task->effect_bit = 0;
    } else {
        for (bit_idx = 1; bit_idx < 36; bit_idx++) {
            if (((task->effect_desc->flags_mask >> (35 - bit_idx)) & 1) != 0) {
                task->effect_bit = bit_idx;
                break;
            }
        }
    }

    task->effect_flag_c = 0;
    for (i = EG_MENU_TASK_COUNT - 1; i >= 0; i--) {
        task->effect_indices[i] = -1;
    }

    if (mode_param == 0xFB) {
        task->vec_base = owner_view->pos;
        task->vec_alt = owner_view->vec_alt;
    }

    return (s32)task->slot_id;
}
