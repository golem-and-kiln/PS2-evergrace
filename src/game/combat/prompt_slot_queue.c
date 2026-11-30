#include "common.h"
#include "combat/prompt_slot_queue.h"

static u32 EgCombat_GetPrimaryQueueOffset(s32 index) {
    if (index == 0) {
        return g_egcombat_queue_offsets.primary_base;
    }
    if (index <= 4) {
        return g_egcombat_queue_offsets.reserved_offsets[index - 1];
    }
    return g_egcombat_queue_offsets.secondary_base;
}

void EgCombat_SwapQueueBankPair(s32 row_index) {
    EgCombatQueueRow *front_row = &g_egcombat_queue_banks[0].rows[row_index];
    EgCombatQueueRow *back_row = &g_egcombat_queue_banks[1].rows[row_index];
    u32 primary_offset = EgCombat_GetPrimaryQueueOffset(row_index);
    u32 alt_offset = g_egcombat_queue_alt_offsets[row_index];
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
            prev_back_value += primary_offset - alt_offset;
        }
        if (prev_front_value != 0U) {
            prev_front_value += alt_offset - primary_offset;
        }

        back_row->values[i] = prev_front_value;
        front_row->values[i] = prev_back_value;
    }
}

u32 EgCombat_AllocAltRenderSlot(u8 index, u8 channel, u8 priority) {
    s32 slot_key = (s32)index;
    EgCombatRenderSlot *slot;
    u32 start_x;
    u32 start_y;
    s32 i;

    for (i = 0; i < EGCOMBAT_RENDER_SLOT_COUNT; i++) {
        if (g_egcombat_render_slots[i].free_flag == 1) {
            break;
        }
    }

    slot = &g_egcombat_render_slots[i];
    start_x = g_egcombat_queue_alt_x_offsets[slot_key];
    start_y = g_egcombat_queue_alt_offsets[slot_key];

    slot->slot_key = index;
    slot->channel = channel;
    slot->priority = priority;
    slot->free_flag = 0;
    slot->active_mode = 0U;
    slot->flag_a = 1U;
    slot->flag_b = 1U;
    slot->start_x = start_x;
    slot->cur_x = start_x;
    slot->end_x = g_egcombat_queue_alt_x_offsets[slot_key + 1];
    slot->start_y = start_y;
    slot->cur_y = start_y;
    slot->end_y = g_egcombat_queue_alt_offsets[slot_key + 1];

    return slot->active_mode;
}

u32 EgCombat_AllocRenderSlot(u8 index, u8 channel, u8 priority) {
    s32 slot_key = (s32)index;
    EgCombatRenderSlot *slot;
    u32 start_x;
    u32 start_y;
    s32 i;

    for (i = 0; i < EGCOMBAT_RENDER_SLOT_COUNT; i++) {
        if (g_egcombat_render_slots[i].free_flag == 1) {
            break;
        }
    }

    slot = &g_egcombat_render_slots[i];
    start_x = g_egcombat_queue_x_offsets[slot_key];
    start_y = EgCombat_GetPrimaryQueueOffset(slot_key);

    slot->slot_key = index;
    slot->channel = channel;
    slot->priority = priority;
    slot->free_flag = 0;
    slot->active_mode = 0U;
    slot->flag_a = 0U;
    slot->flag_b = 0U;
    slot->start_x = start_x;
    slot->cur_x = start_x;
    slot->end_x = g_egcombat_queue_x_offsets[slot_key + 1];
    slot->start_y = start_y;
    slot->cur_y = start_y;
    slot->end_y = EgCombat_GetPrimaryQueueOffset(slot_key + 1);
    g_egcombat_slot_counters[slot_key] = 0U;

    return slot->active_mode;
}

void EgCombat_DecayColorSlotPeaks(void) {
    s32 i;
    s32 j;

    for (i = 0; i < EGCOMBAT_COLOR_SLOT_COUNT; i++) {
        for (j = 0; j < EGCOMBAT_COLOR_PRIMARY_COUNT; j++) {
            if (g_egcombat_color_slots[i].primary_levels[j] == EGCOMBAT_COLOR_PEAK_LEVEL) {
                g_egcombat_color_slots[i].primary_levels[j] -= EGCOMBAT_COLOR_DECAY_STEP;
            }
        }
        for (j = 0; j < EGCOMBAT_COLOR_SECONDARY_COUNT; j++) {
            if (g_egcombat_color_slots[i].secondary_levels[j] == EGCOMBAT_COLOR_PEAK_LEVEL) {
                g_egcombat_color_slots[i].secondary_levels[j] -= EGCOMBAT_COLOR_DECAY_STEP;
            }
        }
    }
}

void EgCombat_CancelMultiEffectTask(EgCombatMultiEffectTask *task) {
    if (task->state == 0) {
        return;
    }
    if (task->primary_task != NULL) {
        task->primary_task->cancel_flag = 1U;
    }
    if (task->secondary_task != NULL) {
        task->secondary_task->cancel_flag = 1U;
    }
    if (task->tertiary_task != NULL) {
        task->tertiary_task->cancel_flag = 1U;
    }
    if (task != NULL) {
        task->cancel_flag = 1U;
    }
}

EgCombatPromptTask *EgCombat_CreatePromptTask(s32 panel_type) {
    EgCombatPromptModeTable local_modes = g_egcombat_prompt_modes;
    EgCombatPromptTask *task = EgCombat_AllocPromptTask();

    if (task == NULL) {
        return NULL;
    }

    task->sub_state = 0;
    task->active_flag = 1U;
    task->panel_type = panel_type;
    task->sound_handle = EGCOMBAT_SOUND_NONE;
    task->mode_param = (s32)local_modes.values[panel_type];
    task->extra_state = 0;

    if (panel_type == 7) {
        task->update_fn = EgCombat_UpdatePromptType7;
    } else if (panel_type == 6) {
        if (EgCombat_CheckFlag(0x23, 2) == 0) {
            task->sound_handle = 0x6F;
            EgCombat_PlaySoundEffect(0x6F);
            EgCombat_SetFlag(0x23, 2, 1);
        }
        EgCombat_ResetCursorState();
        task->update_fn = EgCombat_UpdatePromptType6;
    } else {
        task->handle_a = EgCombat_CreatePanelHeader(panel_type);
        task->handle_b = EgCombat_CreatePanelBody(task->panel_type);
        task->update_fn = EgCombat_UpdatePromptDefault;
    }

    return task;
}

void EgCombat_UpdatePromptChannel88(EgCombatPromptTask *task) {
    if (task->sound_handle != EGCOMBAT_SOUND_NONE) {
        if (EgCombat_IsSoundPlaying(task->sound_handle) == EGCOMBAT_SOUND_PLAYING) {
            return;
        }
    }
    task->sound_handle = 0x88;
    EgCombat_PlaySoundEffect(0x88);
    task->update_fn = EgCombat_UpdatePromptChannel88Done;
}

void EgCombat_UpdatePromptChannel7A(EgCombatPromptTask *task) {
    if (task->sound_handle != EGCOMBAT_SOUND_NONE) {
        if (EgCombat_IsSoundPlaying(task->sound_handle) == EGCOMBAT_SOUND_PLAYING) {
            return;
        }
    }
    task->sound_handle = 0x7A;
    EgCombat_PlaySoundEffect(0x7A);
    task->update_fn = EgCombat_UpdatePromptChannel7ADone;
}

void EgCombat_UpdatePromptChannel6B(EgCombatPromptTask *task) {
    EgCombatPanelContext *context = task->context;
    u8 gate_flag;

    if (task->sound_handle != EGCOMBAT_SOUND_NONE) {
        if (EgCombat_IsSoundPlaying(task->sound_handle) == EGCOMBAT_SOUND_PLAYING) {
            return;
        }
    }

    task->sound_handle = EGCOMBAT_SOUND_NONE;
    gate_flag = g_egcombat_sound_gate_flag;
    if (gate_flag == 0U) {
        task->sound_handle = 0x6B;
        EgCombat_PlaySoundEffect(0x6B);
        task->update_fn = EgCombat_UpdatePromptChannel6BNext;
    } else if (gate_flag == 1U) {
        context->confirm_state = (s32)gate_flag;
        task->update_fn = EgCombat_UpdatePromptChannel6BAlt;
    }
}

void EgCombat_UpdatePromptChannel88Done(EgCombatPromptTask *task) {
    s32 cue_id;

    if (task->sound_handle != EGCOMBAT_SOUND_NONE) {
        if (EgCombat_IsSoundPlaying(task->sound_handle) == EGCOMBAT_SOUND_PLAYING) {
            return;
        }
    }
    task->sound_handle = EGCOMBAT_SOUND_NONE;

    if ((g_egcombat_story_flags & 1U) == 0U) {
        if (EgCombat_QueryInventoryFlag(0xBE, 0, 2) > 0) {
            EgCombat_QueryInventoryFlag(0x1F90, 1, 1);
            cue_id = 0x98;
        } else {
            EgCombat_QueryInventoryFlag(0xBE, 1, 0);
            cue_id = 0x96;
        }
        EgCombat_SetFlag(0x23, 8, 1);
    } else {
        if (EgCombat_QueryInventoryFlag(0xFF1, 0, 2) > 0) {
            EgCombat_QueryInventoryFlag(0x1F91, 1, 1);
            cue_id = 0x98;
        } else {
            EgCombat_QueryInventoryFlag(0xFF1, 1, 0);
            cue_id = 0x97;
        }
        EgCombat_SetFlag(0x23, 9, 1);
    }

    task->sound_handle = cue_id;
    EgCombat_PlaySoundEffect(cue_id);
    task->update_fn = EgCombat_UpdatePromptRewardDone;
}

void EgCombat_InitDialogMenu(EgCombatDialogTask *task) {
    EgCombatDialogOwner *owner = task->owner;
    s32 i;

    if (owner->state == 1) {
        return;
    }

    for (i = 0; i < task->item_count; i++) {
        const char *label = g_egcombat_menu_labels[i];
        u32 char_width = g_egcombat_font_char_width;
        u32 text_len = (u32)strlen(label);
        u32 center_x = (u32)owner->base_x + ((char_width << 1) + 0x20U);
        u32 half_width = (text_len * char_width) >> 1;
        s32 line_x = (s32)(center_x - half_width);
        s32 line_y = owner->base_y + (i * EGCOMBAT_DIALOG_LINE_STEP) + 4;

        task->item_handles[i] = EgCombat_DrawTextLine(line_x, line_y, label, 0x7F, owner->base_depth + 1, 0x80);
    }

    task->box_handle = EgCombat_CreateMenuBox(
        g_egcombat_dialog_title,
        g_egcombat_dialog_subtitle,
        owner->base_x + 8,
        0,
        owner->base_y + 8,
        EGCOMBAT_DIALOG_LINE_STEP,
        task->color_bytes,
        0x60,
        EGCOMBAT_DIALOG_TINT_RGB,
        owner->base_depth + 1);
    task->update_fn = EgCombat_UpdateDialogMenu;
}
