#include "common.h"
#include "engine_helpers.h"

void Entity_ResetSlot(u32 slot_index) {
    if (slot_index >= EG_ENTITY_SLOT_COUNT) {
        return;
    }

    EgEntitySlot *entity_slot = &g_egmenu_task_entities[slot_index];
    if (entity_slot->active_flag == 0U) {
        return;
    }

    entity_slot->status_flag = 0U;
    entity_slot->active_flag = 0U;

    EgEntityControl *control = &g_egmenu_tasks[slot_index];
    u32 sub_slot_index = control->sub_slot_index;
    control->reset_flag_27 = 0U;
    control->chained_active_340 = 0U;
    control->control_flags_18 = 0U;
    control->phase_flag_24 = 0U;
    control->control_state_00 = 0U;
    control->action_done_25 = 0U;

    if (sub_slot_index != EG_INVALID_SUB_SLOT) {
        control->sub_slot_index = EG_INVALID_SUB_SLOT;
        g_egmenu_work_buffers[sub_slot_index].active_byte = 0U;
    }

    s32 timer_value = g_egequip_default_state_id;
    control->reset_pending = 1U;
    control->timer_current = timer_value;
    control->timer_previous = timer_value - 1;
}

void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc) {
    while ((EG_EE_D2_CHCR & EG_EE_DMAC_STR_BIT) != 0U) {
    }

    EG_EE_D2_QWC = qwc;
    EG_EE_D2_MADR = (scratchpad_addr & EG_EE_SPR_ADDR_MASK) | EG_EE_SPR_ADDR_BIT;
    EG_EE_D2_TADR = (u32)(u64)g_egboot_gif_default_tag;
    EG_EE_D2_CHCR = EG_EE_GIF_CHCR_CHAIN_START;
}

EgPoolSlotAlpha *PoolAlpha_AllocSlot(void) {
    EgPoolSlotAlpha *pool_slot = g_egworld_record_pool;
    for (u32 i = 0; i < EG_POOL_SLOT_COUNT; i++) {
        if (pool_slot[i].in_use == 0) {
            pool_slot[i].slot_active_07 = 1U;
            pool_slot[i].in_use = 1;
            pool_slot[i].slot_header_00 = 0U;
            pool_slot[i].slot_mode_06 = 0U;
            return &pool_slot[i];
        }
    }

    return NULL;
}

s32 FlagTable_GetBit(s32 group_index, s32 bit_index) {
    s32 word_index = bit_index / 32;
    u32 word_value = g_egworld_save_chunk_b[group_index][word_index];
    return (s32)((word_value >> ((u32)bit_index & 31U)) & 1U);
}

s32 ActiveVoice_IsPresent(s32 target_id) {
    for (u32 i = 0; i < EG_ACTIVE_VOICE_COUNT; i++) {
        if (g_egrender_command_slots[i].is_active != 0U && (s32)g_egrender_command_slots[i].entry_id == target_id) {
            return 1;
        }
    }

    return 0;
}

EgPoolSlotBeta *PoolBeta_AllocSlot(void) {
    EgPoolSlotBeta *pool_slot = g_egcombat_slot_pool;
    for (u32 i = 0; i < EG_POOL_SLOT_COUNT; i++) {
        if (pool_slot[i].in_use == 0) {
            pool_slot[i].slot_active_0b = 1U;
            pool_slot[i].in_use = 1;
            pool_slot[i].slot_header_00 = 0U;
            pool_slot[i].slot_param_04 = 0U;
            pool_slot[i].slot_mode_0a = 0U;
            return &pool_slot[i];
        }
    }

    return NULL;
}

void GifDma_SendDefaultChain(void) {
    while ((EG_EE_D2_CHCR & EG_EE_DMAC_STR_BIT) != 0U) {
    }

    EG_EE_D2_QWC = 0U;
    EG_EE_D2_MADR = 0U;
    EG_EE_D2_TADR = (u32)(u64)g_egboot_gif_default_chain;
    EG_EE_D2_CHCR = EG_EE_GIF_CHCR_CHAIN_START;

    while ((EG_EE_D2_CHCR & EG_EE_DMAC_STR_BIT) != 0U) {
    }
}

s32 PackedLookup_FindValueIndex(s32 slot_group, s32 slot_number, s32 target_value) {
    u32 packed_entry = g_egactor_group_table->groups[slot_group].entries[slot_number];
    if (packed_entry == 0U) {
        return -1;
    }

    u32 data_offset = packed_entry & 0xFFFFU;
    s32 base_value = (s16)(packed_entry >> 16);
    const u8 *entries_cursor = &g_egactor_group_table->bytes[data_offset];

    for (u32 i = 0; entries_cursor[i] != 0xFFU; i++) {
        if ((s32)entries_cursor[i] == target_value) {
            return (s32)i + base_value;
        }
    }

    return -1;
}

void TaskNode_ResetTransform(EgTaskNode *task) {
    u32 initial_x = task->initial_x;
    u32 initial_y = task->initial_y;
    u32 initial_z = task->initial_z;

    task->update_fn = EgWorld_StepFadeIn;
    task->current_x = initial_x;
    task->current_y = initial_y;
    task->current_z = initial_z;
    task->reserved_1c = 0U;
    task->state_flag = 0U;
}

const char *StringTable_GetEntry(s32 category, s32 string_index) {
    (void)category;

    if ((u32)string_index >= EG_STRING_TABLE_COUNT) {
        return g_egutil_empty_string;
    }

    const char *cursor = g_egutil_string_table;
    for (s32 i = 0; i < string_index; i++) {
        while (*cursor++ != '\0') {
        }
    }

    return cursor;
}

void FlagTable_SetBit(s32 group_index, s32 bit_index, s32 enabled) {
    s32 word_index = bit_index / 32;
    u32 bit_mask = 1U << ((u32)bit_index & 31U);

    if (enabled != 0) {
        g_egworld_save_chunk_b[group_index][word_index] |= bit_mask;
    } else {
        g_egworld_save_chunk_b[group_index][word_index] &= ~bit_mask;
    }
}

s32 AsyncRequest_Submit(u32 mode, u32 sub_mode) {
    if (g_egutil_card_state.is_busy != 0U) {
        return 1;
    }

    if (mode >= EG_ASYNC_MAX_MODE || sub_mode >= EG_ASYNC_MAX_SUB_MODE) {
        return -1;
    }

    g_egutil_card_state.sub_mode = sub_mode;
    g_egutil_card_state.is_busy = 3U;
    g_egutil_card_state.mode = mode;
    g_egutil_card_state.result_code = 0;
    return 0;
}
