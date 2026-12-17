#ifndef EG_UTIL_CHANNEL_START_TRIGGER_H
#define EG_UTIL_CHANNEL_START_TRIGGER_H

#include "common.h"

#define EGUTIL_DMAC_GIF_CHCR ((volatile u32 *)(u64)0x1000A000U)
#define EGUTIL_DMAC_GIF_TADR ((volatile u32 *)(u64)0x1000A030U)
#define EGUTIL_DMAC_ADDR_MASK 0x0FFFFFFFU
#define EGUTIL_DMAC_CHCR_START_CHAIN 0x105U

#define EGUTIL_RING_BUFFER_CAPACITY 0x50000U
#define EGUTIL_SLOT_TABLE_COUNT 0x10U

#define EGUTIL_CHANNEL_FLAG_CAN_START 0x01U
#define EGUTIL_CHANNEL_FLAG_CAN_STOP  0x04U

#define EGUTIL_CARD_ERR_NO_SLOTS   0x1E
#define EGUTIL_CARD_ERR_BAD_INDEX  0x1F

typedef struct EgUtilChannelSlot {
    u8 reserved_head[0x174];
    u8 active;
    u8 mode;
    u8 reserved_mid[7];
    u8 flags;
    u8 state;
    u8 pending_cmd;
    u8 param_byte;
    u8 reserved_tail[0x3F];
} EgUtilChannelSlot;

typedef struct EgUtilChannelSubBlock {
    u8 payload_bytes[0x1C0];
} EgUtilChannelSubBlock;

typedef struct EgUtilCardState {
    u8 header_bytes[0x20];
    s32 slot_counts[6][4];
    u8 status_bytes[0x18];
    s32 error_code;
} EgUtilCardState;

typedef struct EgUtilThresholdState {
    u8 lead_bytes[0x48];
    s32 minimum_value;
    u8 gap_bytes[4];
    s32 current_value;
} EgUtilThresholdState;

typedef struct EgUtilTargetCoords {
    u8 lead_bytes[0x94];
    s32 coord_x;
    s32 coord_y;
    s32 coord_z;
} EgUtilTargetCoords;

typedef struct EgUtilTargetHolder {
    u8 lead_bytes[0x40];
    EgUtilTargetCoords *coords;
} EgUtilTargetHolder;

typedef struct EgUtilRingBuffer {
    u8 buffer[EGUTIL_RING_BUFFER_CAPACITY];
    u32 write_offset;
    u32 read_offset;
    u32 capacity;
} EgUtilRingBuffer;

typedef struct EgUtilSlotEntry {
    u8 lead_bytes[0xC];
    s32 value;
    u8 tail_bytes[0x10];
} EgUtilSlotEntry;

_Static_assert(sizeof(EgUtilChannelSlot) == 0x1C0, "EgUtilChannelSlot size");
_Static_assert(sizeof(EgUtilChannelSubBlock) == 0x1C0, "EgUtilChannelSubBlock size");
_Static_assert(sizeof(EgUtilCardState) == 0x9C, "EgUtilCardState size");
_Static_assert(sizeof(EgUtilThresholdState) == 0x54, "EgUtilThresholdState size");
_Static_assert(sizeof(EgUtilTargetCoords) == 0xA0, "EgUtilTargetCoords size");
_Static_assert(sizeof(EgUtilRingBuffer) == 0x5000C, "EgUtilRingBuffer size");
_Static_assert(sizeof(EgUtilSlotEntry) == 0x20, "EgUtilSlotEntry size");

extern f32 g_egutil_half_turn_rad;
extern f32 g_egutil_full_turn_pos_rad;
extern f32 g_egutil_neg_half_turn_rad;
extern f32 g_egutil_full_turn_neg_rad;
extern u32 g_egutil_counter;
extern EgUtilSlotEntry *g_egutil_slot_table;
extern EgUtilChannelSlot g_egutil_channel_slots[][4];
extern EgUtilChannelSubBlock g_egutil_channel_subblocks[][4];
extern EgUtilCardState g_egutil_card_state;

f32 EgUtil_WrapAngle(f32 angle);
u32 EgUtil_NextCounter(void);
void EgUtil_SetChannelMode(s32 group, s32 slot, u32 mode);
s32 EgUtil_ValidateCardIndex(s32 bank, s32 slot, u32 index);
void *EgUtil_GetChannelSubBlock(s32 group, s32 slot);
s32 EgUtil_IsThresholdReached(const EgUtilThresholdState *state);
void EgUtil_SetTargetCoords(EgUtilTargetHolder *holder, s32 coord_x, s32 coord_y, s32 coord_z);
void EgUtil_ResetRingBuffer(EgUtilRingBuffer *ring);
u32 EgUtil_GetChannelState(s32 group, s32 slot);
s32 EgUtil_SetSlotValue(u32 slot_index, s32 slot_value);
void EgUtil_StartGifDma(u32 tag_addr);
void EgUtil_FillWords(u32 *dst, u32 fill_value, u32 word_count);
s32 EgUtil_TriggerChannelStop(s32 group, s32 slot);
s32 EgUtil_TriggerChannelStart(s32 group, s32 slot, u8 param);

#endif /* EG_UTIL_CHANNEL_START_TRIGGER_H */
