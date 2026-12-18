#ifndef MATH_AND_DATA_H
#define MATH_AND_DATA_H

#include "common.h"

#define EG_EE_D3_CHCR (*(volatile u32 *)(u64)0x1000B000U)
#define EG_EE_D4_CHCR (*(volatile u32 *)(u64)0x1000B400U)
#define EG_EE_D_ENABLER (*(volatile u32 *)(u64)0x1000F520U)
#define EG_EE_D_ENABLEW (*(volatile u32 *)(u64)0x1000F590U)
#define EG_EE_DMA_PAUSE_BIT 0x00010000U

#define EG_EE_SCRATCHPAD_VERTICES ((const EgScratchpadVertex *)(u64)0x70000000U)
#define EG_GS_COORD_MIN 16
#define EG_GS_COORD_MAX 0xFFF0

typedef struct EgModelTagEntry {
    u8 tag_id;
    u8 reserved_01[0x17];
} EgModelTagEntry;

_Static_assert(sizeof(EgModelTagEntry) == 0x18, "EgModelTagEntry must be 24 bytes");

typedef struct EgModelTagList {
    u8 count;
    u8 reserved_01[3];
    const EgModelTagEntry *entries;
} EgModelTagList;

typedef struct EgModelPartGroup {
    u8 reserved_00[0x20];
    const EgModelTagList *tag_list;
} EgModelPartGroup;

typedef struct EgModelAttachSlot {
    u32 reserved_00;
    u8 slot_type;
    u8 reserved_05;
    u16 slot_id;
} EgModelAttachSlot;

_Static_assert(sizeof(EgModelAttachSlot) == 8, "EgModelAttachSlot must be 8 bytes");

typedef struct EgActorModelState {
    u8 reserved_000[0x110];
    const EgModelPartGroup *part_group;
    u32 reserved_114;
    const EgModelAttachSlot *attach_slot;
} EgActorModelState;

typedef struct EgMovieOutQueue {
    u32 reserved_00[3];
    u32 write_index;
    u32 read_index;
} EgMovieOutQueue;

_Static_assert(sizeof(EgMovieOutQueue) == 0x14, "EgMovieOutQueue must be 20 bytes");

typedef struct EgScratchpadVertex {
    s32 x;
    s32 y;
    s32 z;
    s32 reserved_0c;
} EgScratchpadVertex;

_Static_assert(sizeof(EgScratchpadVertex) == 0x10, "EgScratchpadVertex must be 16 bytes");

typedef struct EgScratchpadPrimitive {
    u8 reserved_00;
    u8 reserved_01;
    u8 vertex_count;
    u8 reserved_03;
} EgScratchpadPrimitive;

_Static_assert(sizeof(EgScratchpadPrimitive) == 4, "EgScratchpadPrimitive must be 4 bytes");

s32 ActorModel_HasPartTag(const EgActorModelState *model_state, s32 target_tag);
s32 ActorModel_GetAttachSlotId(const EgActorModelState *model_state);
void Memory_CopyBytes(u8 *dst, const u8 *src, u32 byte_count);
void Memory_SwapWords(u32 *first, u32 *second, u32 word_count);
void IpuDma_WriteFromIpuChcr(u32 chcr_value);
void IpuDma_WriteToIpuChcr(u32 chcr_value);
s32 Math_StepTowardS8(s32 target, s8 *current, s32 step);
s32 Math_StepTowardU8(s32 target, u8 *current, s32 step);
s32 Math_StepTowardS16(s32 target, s16 *current, s32 step);
s32 Math_StepTowardS32(s32 target, s32 *current, s32 step);
s32 MovieOut_IsQueueEmpty(const EgMovieOutQueue *queue);
s32 Gs_AreScratchpadVerticesOutOfBounds(const EgScratchpadPrimitive *primitive);

#endif /* MATH_AND_DATA_H */
