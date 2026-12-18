#include "common.h"
#include "menu/spawn_task_draw.h"

void EgMenu_UpdateAllTasks(void) {
    s32 i;

    for (i = 0; i < EG_MENU_TASK_COUNT; i++) {
        EgMenuEntityFull *entity = &g_egmenu_task_entities[i];
        EgMenuTaskFull *task = (EgMenuTaskFull *)&g_egmenu_tasks[i];
        s32 saved_active;

        if (entity->active == 0) {
            continue;
        }
        if (task->parent_entity->active == 0) {
            task->active = 1;
        }
        entity->prev_pos = entity->pos;
        saved_active = task->parent_entity->active;
        task->callback(entity, task);
        if (entity->active != 0) {
            task->parent_entity->active = saved_active;
        }
    }

    for (i = 0; i < EG_MENU_RENDER_SLOT_COUNT; i++) {
        EgMenuEntityFull *entity = (EgMenuEntityFull *)&g_egmenu_entities[i];
        EgMenuTaskFull *slot = (EgMenuTaskFull *)&g_egmenu_render_slots[i];

        if (entity->active == 0) {
            continue;
        }
        entity->prev_pos = entity->pos;
        slot->callback(entity, slot);
    }
}

s32 EgMenu_SpawnDefaultTask(s32 unused_a, s32 unused_b, s32 param_c) {
    EgMenuTaskFull *task = NULL;
    EgMenuEntityFull *entity = NULL;
    s32 limit = g_egequip_default_state_id;
    s32 i;

    (void)unused_a;
    (void)unused_b;

    for (i = 0; i < EG_MENU_TASK_COUNT; i++) {
        EgMenuTaskFull *candidate = (EgMenuTaskFull *)&g_egmenu_tasks[i];

        if (g_egmenu_task_entities[i].active == 0 && candidate->max_count != limit) {
            if (param_c == 0) {
                return -1;
            }
            candidate->param = param_c;
            candidate->slot_id = (s16)i;
            task = candidate;
            entity = &g_egmenu_task_entities[i];
            break;
        }
    }

    if (task == NULL) {
        return -1;
    }

    entity->active = g_egfield_spawn_pos.header.active;
    entity->slot_id = task->slot_id;
    task->timer_b = 0.0f;
    task->callback = g_egmenu_default_task_cb;
    task->flag_active_ext = 1;
    task->parent_entity = (EgMenuEntityFull *)&g_egfield_spawn_pos;
    task->last_index = limit;
    task->timer_a = 0;
    task->locked = 0;
    task->timer_c = 0.0f;

    return (s32)task->slot_id;
}

s32 EgMenu_SpawnChildTask(s32 param_a, s32 unused_mode, s32 param_c, EgMenuEntityFull *parent_entity) {
    EgMenuTaskFull *task = NULL;
    EgMenuEntityFull *entity = NULL;
    s32 limit = g_egequip_default_state_id;
    s32 i;

    (void)unused_mode;

    for (i = 0; i < EG_MENU_TASK_COUNT; i++) {
        EgMenuTaskFull *candidate = (EgMenuTaskFull *)&g_egmenu_tasks[i];

        if (g_egmenu_task_entities[i].active == 0 && candidate->max_count != limit) {
            if (param_c == 0) {
                return -1;
            }
            candidate->param = param_c;
            candidate->slot_id = (s16)i;
            task = candidate;
            entity = &g_egmenu_task_entities[i];
            break;
        }
    }

    if (task == NULL) {
        return -1;
    }

    entity->active = parent_entity->active;
    entity->slot_id = task->slot_id;
    task->flag_active_ext = 1;
    task->locked = 0;

    if (parent_entity->kind != 0) {
        task->parent_entity = parent_entity;
    } else {
        s32 target_active = parent_entity->active;
        s32 j;

        task->parent_entity = (EgMenuEntityFull *)&g_egfield_spawn_pos;
        for (j = 0; j < EG_MENU_SUB_ENTITY_COUNT; j++) {
            if (g_egfield_equip_slots[j].active == target_active) {
                task->sub_index = (s16)j;
                break;
            }
        }
    }

    task->last_index = limit;
    task->extra_param = param_a;
    task->callback = g_egmenu_callback_table.callback_slot;

    return (s32)task->slot_id;
}

s32 EgMenu_BuildRenderCommand(EgMenuDrawPacketFull *packet, EgMenuRootContext *root_ctx, EgMenuRenderCommand *dst_cmd) {
    s32 result = EgActor_ComputeHitDamage(packet, root_ctx);
    u64 tag_val;

    dst_cmd->vec_primary = packet->vec_primary;
    dst_cmd->vec_secondary = packet->vec_secondary;

    tag_val = (dst_cmd->tag.raw & ~((u64)0x7F << 17)) | ((u64)(packet->tag.parts.flags_byte & 0x7F) << 17);
    dst_cmd->tag.raw = tag_val;
    tag_val = (tag_val & ~((u64)1 << 16)) | ((u64)(packet->tag.parts.flags_byte >> 7) << 16);
    dst_cmd->tag.raw = tag_val;

    dst_cmd->tag.parts.attr_byte = packet->tag.parts.attr_byte;
    dst_cmd->tag.parts.mode_byte = packet->mode_attr;
    dst_cmd->tag.parts.result_half = (u16)result;
    dst_cmd->tag.parts.half_lo = packet->tag.parts.half_lo;

    tag_val = dst_cmd->tag.raw;
    if ((tag_val & 0x00FE0000ULL) == 0x000E0000ULL) {
        dst_cmd->tag.raw = (tag_val & ~((u64)0x7F << 17)) | 0x00060000ULL;
    }

    return result;
}

void EgMenu_ProcessDrawPackets(void) {
    s32 i;

    for (i = 0; i < EG_MENU_DRAW_PACKET_COUNT; i++) {
        EgMenuDrawPacketFull *packet = (EgMenuDrawPacketFull *)&g_egmenu_draw_packets[i];

        if (packet->tag.parts.half_lo == 0) {
            continue;
        }
        if (g_egcore_overlay_locked != 0) {
            packet->tag.parts.half_lo = 0;
            continue;
        }

        if (packet->skip_stage1 == 0 && (packet->tag.parts.attr_byte & 0x01) == 0) {
            EgMenu_ProcessDrawPacketStage1(packet);
        }
        if ((packet->tag.parts.attr_byte & 0x08) == 0) {
            EgMenu_ProcessDrawPacketStage2(packet);
        }
        if ((packet->tag.raw & 0x06000000ULL) != 0) {
            packet->tag.parts.half_lo = 0;
            continue;
        }
        EgMenu_ProcessDrawPacketStage3(packet);
        if ((packet->tag.raw & 0x06000000ULL) != 0) {
            packet->tag.parts.half_lo = 0;
            continue;
        }
        EgMenu_ProcessDrawPacketStage4(packet);
        packet->tag.parts.half_lo = 0;
    }
}

void EgMenu_ProcessDrawPacketStage1(EgMenuDrawPacketFull *packet) {
    EgMenuVec4 stack_vec;
    u32 kind = packet->tag.parts.flags_byte & 0x7F;
    s32 render_mode;

    if (kind >= 2 && (kind >= 6 || kind < 4)) {
        return;
    }

    if (EgEquip_TestCylinderSegment(
            &packet->vec_primary,
            &g_egfield_spawn_pos,
            &packet->vec_primary,
            &stack_vec,
            packet->depth,
            g_egfield_spawn_pos.scale_b,
            g_egfield_spawn_pos.scale_a) == 0) {
        return;
    }

    if (g_egfield_spawn_pos.cmd.last_limit < (u32)(g_egequip_default_state_id - 1)) {
        EgMenu_BuildRenderCommand(packet, &g_egfield_spawn_pos, &g_egfield_spawn_pos.cmd);
        packet->tag.parts.mode_byte = 0;
        if (packet->callback != NULL) {
            packet->callback(packet->entity, &g_egfield_spawn_pos, packet);
        }
        EgActor_SpawnImpactEffect(packet->entity, &g_egfield_spawn_pos, packet, &stack_vec);

        render_mode = packet->entity->kind;
        if (render_mode == 5) {
            EgMenuTaskFull *task = (EgMenuTaskFull *)&g_egmenu_tasks[packet->entity->slot_id];
            render_mode = task->render_mode;
        }
        if (render_mode == 3) {
            EgAnim_EnqueueRenderPacket(packet);
        }
    }

    g_egfield_spawn_pos.cmd.last_limit = (u32)g_egequip_default_state_id;
}
