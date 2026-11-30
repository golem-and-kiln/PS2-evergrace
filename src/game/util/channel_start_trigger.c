#include "common.h"
#include "util/channel_start_trigger.h"

f32 EgUtil_WrapAngle(f32 angle) {
    if (g_egutil_half_turn_rad < angle) {
        s32 turns = (s32)((angle + g_egutil_half_turn_rad) / g_egutil_full_turn_pos_rad);
        angle -= (f32)turns * g_egutil_full_turn_pos_rad;
    }
    if (angle <= g_egutil_neg_half_turn_rad) {
        s32 turns = (s32)((-angle + g_egutil_half_turn_rad) / g_egutil_full_turn_neg_rad);
        angle += (f32)turns * g_egutil_full_turn_neg_rad;
    }
    return angle;
}

u32 EgUtil_NextCounter(void) {
    g_egutil_counter += 1U;
    return g_egutil_counter;
}

void EgUtil_SetChannelMode(s32 group, s32 slot, u32 mode) {
    EgUtilChannelSlot *channel = &g_egutil_channel_slots[group][slot];
    u8 masked_mode = (u8)(mode & 0xFFU);

    if (masked_mode != 0U) {
        channel->active = 1U;
    } else {
        channel->active = 0U;
    }
    channel->mode = masked_mode;
}

s32 EgUtil_ValidateCardIndex(s32 bank, s32 slot, u32 index) {
    s32 limit = g_egutil_card_state.slot_counts[bank][slot] - 2;

    if (limit <= 0) {
        g_egutil_card_state.error_code = EGUTIL_CARD_ERR_NO_SLOTS;
        return -1;
    }
    if ((u32)limit < index) {
        g_egutil_card_state.error_code = EGUTIL_CARD_ERR_BAD_INDEX;
        return -2;
    }
    return (s32)index;
}

void *EgUtil_GetChannelSubBlock(s32 group, s32 slot) {
    return &g_egutil_channel_subblocks[group][slot];
}

s32 EgUtil_IsThresholdReached(const EgUtilThresholdState *state) {
    return state->current_value >= state->minimum_value;
}

void EgUtil_SetTargetCoords(EgUtilTargetHolder *holder, s32 coord_x, s32 coord_y, s32 coord_z) {
    EgUtilTargetCoords *coords = holder->coords;

    coords->coord_z = coord_z;
    coords->coord_x = coord_x;
    coords->coord_y = coord_y;
}

void EgUtil_ResetRingBuffer(EgUtilRingBuffer *ring) {
    ring->capacity = EGUTIL_RING_BUFFER_CAPACITY;
    ring->read_offset = 0U;
    ring->write_offset = 0U;
}

u32 EgUtil_GetChannelState(s32 group, s32 slot) {
    return g_egutil_channel_slots[group][slot].state;
}

s32 EgUtil_SetSlotValue(u32 slot_index, s32 slot_value) {
    if (slot_index >= EGUTIL_SLOT_TABLE_COUNT) {
        return -1;
    }
    g_egutil_slot_table[slot_index].value = slot_value;
    return 0;
}

void EgUtil_StartGifDma(u32 tag_addr) {
    *EGUTIL_DMAC_GIF_TADR = tag_addr & EGUTIL_DMAC_ADDR_MASK;
    *EGUTIL_DMAC_GIF_CHCR = EGUTIL_DMAC_CHCR_START_CHAIN;
}

void EgUtil_FillWords(u32 *dst, u32 fill_value, u32 word_count) {
    u32 i;

    for (i = 0U; i < word_count; i++) {
        dst[i] = fill_value;
    }
}

s32 EgUtil_TriggerChannelStop(s32 group, s32 slot) {
    EgUtilChannelSlot *channel = &g_egutil_channel_slots[group][slot];

    if ((channel->flags & EGUTIL_CHANNEL_FLAG_CAN_STOP) == 0U) {
        return 0;
    }
    channel->pending_cmd = 2U;
    return 1;
}

s32 EgUtil_TriggerChannelStart(s32 group, s32 slot, u8 param) {
    EgUtilChannelSlot *channel = &g_egutil_channel_slots[group][slot];

    if ((channel->flags & EGUTIL_CHANNEL_FLAG_CAN_START) == 0U) {
        return 0;
    }
    channel->param_byte = param;
    channel->pending_cmd = 1U;
    return 1;
}
