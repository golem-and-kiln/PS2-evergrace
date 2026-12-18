#include "common.h"
#include "menu/slot_task_alloc.h"

void EgMenu_ResetRenderSlot(u32 slot_index) {
    EgMenuEntityEntry *entity;
    EgMenuRenderSlot *slot;
    s32 limit;

    if (slot_index >= EG_MENU_ENTITY_COUNT) {
        return;
    }

    entity = &g_egmenu_entities[slot_index];
    if (entity->active == 0) {
        return;
    }

    limit = g_egequip_default_state_id;
    entity->visible = 0;
    g_egmenu_free_slot_count += 1;

    slot = &g_egmenu_render_slots[slot_index];
    slot->active = 0;
    entity->active = 0;
    slot->last_index = limit - 1;
    slot->max_count = limit;
    slot->state = 0;
    slot->locked = 0;
    slot->callback = NULL;
    slot->dirty = 0;
}

void EgMenu_ClearDrawPackets(void) {
    s32 i;

    for (i = EG_MENU_DRAW_PACKET_COUNT - 1; i >= 0; i--) {
        g_egmenu_draw_packets[i].active = 0;
    }
}

f32 EgMenu_LagrangeInterpolate(const f32 *x_values, const f32 *y_values, s32 count, f32 target_x) {
    f32 sum = 0.0f;
    s32 i;

    if (count <= 0) {
        return sum;
    }

    for (i = 0; i < count; i++) {
        f32 term = y_values[i];
        s32 j;

        for (j = 0; j < count; j++) {
            if (i != j) {
                f32 numer = target_x - x_values[j];
                f32 denom = x_values[i] - x_values[j];
                term = (term * numer) / denom;
            }
        }
        sum += term;
    }

    return sum;
}

s32 EgMenu_CountRemainingTaskSlots(s32 target_id, s32 required_count) {
    s32 i;

    for (i = 0; i < EG_MENU_TASK_COUNT; i++) {
        if (g_egmenu_tasks[i].slot_id == target_id) {
            required_count -= 1;
            if (required_count <= 0) {
                return -1;
            }
        }
    }

    return required_count;
}

void EgMenu_CancelDefaultTask(void) {
    s32 i;

    for (i = 0; i < EG_MENU_TASK_COUNT; i++) {
        if (g_egmenu_tasks[i].callback == EgMenu_UpdateTrailEffect) {
            Entity_ResetSlot(i);
            return;
        }
    }
}

s32 EgMenu_AllocSlotGroup101(s32 target, s32 param_b, s32 *count_ptr, s32 param_d) {
    s32 count = *count_ptr;
    s32 last_result = 0;
    s32 i;

    if (count <= 0) {
        return last_result;
    }

    for (i = 0; i < count; i++) {
        last_result = EgRender_DispatchEffectSlot(target, 0x65, param_b, count_ptr, param_d);
        if (last_result == -1) {
            return -1;
        }
    }

    return last_result;
}

s32 EgMenu_AllocSlotGroup100(s32 target, s32 param_b, s32 *count_ptr, s32 param_d) {
    s32 count = *count_ptr;
    s32 last_result = 0;
    s32 i;

    for (i = 0; i < count; i++) {
        if (g_egmenu_free_slot_count - 1 <= 0) {
            break;
        }
        last_result = EgRender_DispatchEffectSlot(target, 0x64, param_b, count_ptr, param_d);
        if (last_result == -1) {
            break;
        }
        g_egmenu_free_slot_count -= 1;
    }

    return last_result;
}
