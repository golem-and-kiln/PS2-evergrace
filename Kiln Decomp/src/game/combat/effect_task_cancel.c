#include "common.h"
#include "combat/effect_task_cancel.h"

void EgCombat_InitFadeTask(EgCombatFadeTask *task) {
    task->active_params = task->initial_params;
    task->update_fn = EgCombat_StepFadeTimer;
    task->state = EGCOMBAT_FADE_STATE_ACTIVE;
}

void EgCombat_DispatchUnitEvent(EgCombatUnit *unit, s32 unused_kind, s32 unused_value, const EgCombatTriggerInfo *trigger) {
    (void)unused_kind;
    (void)unused_value;

    if (trigger == NULL || trigger->active_flag == 0) {
        return;
    }
    if (unit->status->state_code == EGCOMBAT_UNIT_STATE_IMMUNE) {
        return;
    }
    g_egcombat_unit_handlers[unit->handler_index](unit);
}

void EgCombat_UpdateScreenMetrics(void) {
    u32 shifted_offset = g_egboot_main_heap_ptr + EGCOMBAT_VRAM_PAGE_OFFSET;
    u32 span = g_egcore_draw_pool_cursor;

    g_egcombat_screen_metrics.secondary_span = span;
    g_egcombat_screen_metrics.shifted_offset = shifted_offset;
    g_egcombat_screen_metrics.primary_span = span;
}

void EgCombat_ClearSlotPoolFlags(void) {
    s32 i;

    for (i = 0; i < EGCOMBAT_SLOT_POOL_COUNT; i++) {
        g_egcombat_slot_pool[i].active_flag = 0U;
    }
}

void EgCombat_ResetQueueRow(s32 bank_index, s32 row_index) {
    EgCombatQueueRow *row = &g_egcombat_queue_banks[bank_index].rows[row_index];
    s32 i;

    for (i = 0; i < EGCOMBAT_QUEUE_ROW_CAPACITY; i++) {
        row->keys[i] = 0xFFU;
        row->attrs[i] = 0U;
        row->values[i] = 0U;
    }
}

void EgCombat_SwapPrimaryQueueRows(void) {
    EgCombatQueueRow *front_row = &g_egcombat_queue_banks[0].rows[0];
    EgCombatQueueRow *back_row = &g_egcombat_queue_banks[0].rows[EGCOMBAT_QUEUE_PAIR_STRIDE];
    u32 primary_base = g_egcombat_queue_offsets.primary_base;
    s32 i;

    for (i = 0; i < EGCOMBAT_QUEUE_ROW_CAPACITY; i++) {
        u8 prev_front_key = front_row->keys[i];
        u8 prev_front_attr = front_row->attrs[i];
        u32 prev_front_value = front_row->values[i];
        u32 prev_back_value = back_row->values[i];

        front_row->keys[i] = back_row->keys[i];
        back_row->keys[i] = prev_front_key;

        front_row->attrs[i] = back_row->attrs[i];
        back_row->attrs[i] = prev_front_attr;

        if (prev_back_value != 0U) {
            prev_back_value += primary_base - g_egcombat_queue_offsets.secondary_base;
        }
        if (prev_front_value != 0U) {
            prev_front_value += g_egcombat_queue_offsets.secondary_base - primary_base;
        }

        back_row->values[i] = prev_front_value;
        front_row->values[i] = prev_back_value;
    }
}

void EgCombat_AttachEffectUpdaterA(EgCombatEffectTask *task) {
    if (task->owner->state != EGCOMBAT_EFFECT_STATE_LOCKED) {
        task->update_fn = EgMenu_StepDetailPanelClose;
    }
}

void EgCombat_AttachEffectUpdaterB(EgCombatEffectTask *task) {
    if (task->owner->state != EGCOMBAT_EFFECT_STATE_LOCKED) {
        task->update_fn = EgMenu_UpdateEffectPreviewPanel;
    }
}

void EgCombat_StepFadeTimer(EgCombatFadeTask *task) {
    if (task->active_params.timer > 0) {
        if (task->active_params.timer < EGCOMBAT_FADE_STEP) {
            task->active_params.timer = 0;
        } else {
            task->active_params.timer -= EGCOMBAT_FADE_STEP;
        }
    } else {
        task->update_fn = NULL;
        task->state = EGCOMBAT_FADE_STATE_DONE;
    }
}

void EgCombat_CancelEffectTaskA(EgCombatEffectTask *task) {
    EgCombatEffectTask *owner = task->owner;

    if (owner->state == EGCOMBAT_EFFECT_STATE_PROTECTED) {
        return;
    }
    if (owner != NULL) {
        owner->cancel_flag = 1U;
    }
    if (task != NULL) {
        task->cancel_flag = 1U;
    }
}

void EgCombat_CancelEffectTaskB(EgCombatEffectTask *task) {
    EgCombatEffectTask *owner = task->owner;

    if (owner->state == EGCOMBAT_EFFECT_STATE_PROTECTED) {
        return;
    }
    if (owner != NULL) {
        owner->cancel_flag = 1U;
    }
    if (task != NULL) {
        task->cancel_flag = 1U;
    }
}

void EgCombat_CancelEffectTaskC(EgCombatEffectTask *task) {
    EgCombatEffectTask *owner = task->owner;

    if (owner->state == EGCOMBAT_EFFECT_STATE_PROTECTED) {
        return;
    }
    if (owner != NULL) {
        owner->cancel_flag = 1U;
    }
    if (task != NULL) {
        task->cancel_flag = 1U;
    }
}

void EgCombat_CancelEffectTaskD(EgCombatEffectTask *task) {
    EgCombatEffectTask *owner = task->owner;

    if (owner->state == EGCOMBAT_EFFECT_STATE_PROTECTED) {
        return;
    }
    if (owner != NULL) {
        owner->cancel_flag = 1U;
    }
    if (task != NULL) {
        task->cancel_flag = 1U;
    }
}

void EgCombat_CancelEffectTaskE(EgCombatEffectTask *task) {
    EgCombatEffectTask *owner = task->owner;

    if (owner->state == EGCOMBAT_EFFECT_STATE_PROTECTED) {
        return;
    }
    if (owner != NULL) {
        owner->cancel_flag = 1U;
    }
    if (task != NULL) {
        task->cancel_flag = 1U;
    }
}

void EgCombat_CancelEffectTaskF(EgCombatEffectTask *task) {
    EgCombatEffectTask *owner = task->owner;

    if (owner->state == EGCOMBAT_EFFECT_STATE_PROTECTED) {
        return;
    }
    if (owner != NULL) {
        owner->cancel_flag = 1U;
    }
    if (task != NULL) {
        task->cancel_flag = 1U;
    }
}
