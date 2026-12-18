#include "common.h"
#include "world/fade_flag_channel.h"

s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step) {
    f32 current = *value;
    f32 delta;

    if (current == target) {
        return -1;
    }

    delta = target - current;
    if (delta > 0.0f) {
        if (delta <= step) {
            *value = target;
            return 1;
        }
    } else {
        if (-delta <= step) {
            *value = target;
            return 1;
        }
    }

    if (delta < 0.0f) {
        *value = current + (-step);
    } else {
        *value = current + step;
    }
    return 0;
}

void EgWorld_StartFadeOut(EgWorldFadeTask *task) {
    task->callback = EgWorld_StepFadeOut;
    task->current_color = task->target_color;
    task->state = 2;
}

void EgWorld_EnqueuePendingEntry(u8 kind, s16 param) {
    s32 i;

    if (((g_egcore_party_status.flags >> 1) & 1U) == 0U) {
        return;
    }
    if (g_egrender_command_pending != 0) {
        return;
    }

    for (i = 0; i < 32; i++) {
        if (g_egworld_pending_entries[i].value <= 0) {
            break;
        }
    }

    if (i == 32) {
        return;
    }

    g_egworld_pending_entries[i].value = param;
    g_egworld_pending_entries[i].kind = kind;
}

void EgWorld_ResetSlotGlobals(void) {
    g_egworld_slot_value_00 = 0;
    g_egworld_slot_value_01 = 0;
    g_egworld_slot_value_02 = 0;
    g_egworld_slot_value_03 = 0;
    g_egworld_slot_value_04 = 0;
    g_egworld_slot_value_05 = 0;
    g_egworld_slot_value_06 = 0;
    g_egworld_slot_value_07 = 0;
    g_egworld_slot_value_08 = 0;
    g_egworld_slot_value_09 = 0;
    g_egworld_slot_value_10 = 0;
    g_egworld_slot_value_11 = 0;
    g_egworld_slot_value_12 = 0;
    g_egworld_slot_value_13 = 0;
}

s32 EgWorld_GetSlotFlagBit(s32 bit_index) {
    EgWorldFlagContext *flag_context = g_eganim_texture_bank;
    s32 word_index = bit_index / 32;
    u32 bit_word = flag_context->slots[flag_context->active_slot].bit_words[word_index];

    return (s32)((bit_word >> (bit_index & 31)) & 1U);
}

s32 EgWorld_InitRecordPool(EgWorldPoolRecord *records) {
    s32 i;

    if (records == NULL) {
        return 0;
    }

    g_egworld_record_pool = records;
    for (i = 0; i < 1024; i++) {
        records[i].active = 0;
    }
    return 1;
}

void EgWorld_AdvanceChannelFlag(u32 channel_index) {
    u32 flags;

    if (channel_index >= 64U) {
        return;
    }

    flags = g_egworld_channel_slots[channel_index].flags;
    if ((flags & 0x8U) != 0U) {
        flags |= 0x10U;
    } else {
        flags |= 0x8U;
    }
    g_egworld_channel_slots[channel_index].flags = flags;
}

void EgWorld_ResetDefaultWeights(void) {
    g_egscript_gs_packet_table[0] = 100;
    g_egscript_gs_packet_table[15] = 100;
    g_egscript_gs_packet_table[1] = 100;
    g_egscript_gs_packet_table[2] = 100;
    g_egscript_gs_packet_table[3] = 100;
    g_egscript_gs_packet_table[4] = 100;
    g_egscript_gs_packet_table[5] = 100;
    g_egscript_gs_packet_table[6] = 100;
    g_egscript_gs_packet_table[7] = 100;
    g_egscript_gs_packet_table[8] = 100;
    g_egscript_gs_packet_table[9] = 100;
    g_egscript_gs_packet_table[10] = 100;
    g_egscript_gs_packet_table[11] = 100;
    g_egscript_gs_packet_table[12] = 100;
    g_egscript_gs_packet_table[13] = 100;
    g_egscript_gs_packet_table[14] = 100;
}

void EgWorld_SetChannelFlagBit5(u32 channel_index) {
    if (channel_index >= 64U) {
        return;
    }

    g_egworld_channel_slots[channel_index].flags |= 0x20U;
}

void EgWorld_PushPendingItem(s16 item_id) {
    s32 queue_count;

    if (item_id == 0) {
        return;
    }

    queue_count = g_egequip_alert_entry_count;
    if (queue_count == 4) {
        return;
    }

    g_egequip_alert_entry_count = queue_count + 1;
    g_egequip_alert_entries[queue_count].item_id = item_id;
}

s32 EgWorld_IsChannelFlagSet(u32 channel_index) {
    if (channel_index >= 65U) {
        return -1;
    }
    if (g_egworld_channel_slots[channel_index].handle == 0U) {
        return 2;
    }
    return (g_egworld_channel_slots[channel_index].flags & 0x2U) != 0U;
}

void EgWorld_CheckChildStarted(EgWorldParentTask *task) {
    if (task->child->state != 0) {
        task->callback = EgWorld_ParentTaskNextStep;
    }
}

void EgWorld_StepFadeOut(EgWorldFadeTask *task) {
    s32 current_alpha = task->current_color.alpha;

    if (current_alpha > 0) {
        if (current_alpha < 20) {
            task->current_color.alpha = 0;
        } else {
            task->current_color.alpha = current_alpha - 20;
        }
        return;
    }

    task->callback = NULL;
    task->state = 3;
}

void EgWorld_FinishParentFadeTask(EgWorldParentTask *task) {
    EgWorldFadeTask *child = task->child;

    if (child->state == 2) {
        return;
    }
    if (child != NULL) {
        child->done_flag = 1;
    }
    if (task != NULL) {
        task->done_flag = 1;
    }
}

void EgWorld_FinishSequenceFade(EgWorldSequenceTask *task) {
    EgWorldFadeTask *fade_child = task->body.fade_child;

    if (fade_child->state != 3) {
        return;
    }
    if (fade_child != NULL) {
        fade_child->done_flag = 1;
    }
    task->body.completed_flag = 1;
    task->callback = NULL;
}

void EgWorld_StepFadeIn(EgWorldFadeTask *task) {
    s32 current_alpha = task->current_color.alpha;
    s32 target_alpha = task->target_color.alpha;

    if (current_alpha < target_alpha) {
        if ((target_alpha - current_alpha) < 20) {
            task->current_color.alpha = target_alpha;
        } else {
            task->current_color.alpha = current_alpha + 20;
        }
        return;
    }

    task->callback = NULL;
    task->state = 1;
}
