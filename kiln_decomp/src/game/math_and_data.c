#include "common.h"
#include "math_and_data.h"

s32 ActorModel_HasPartTag(const EgActorModelState *model_state, s32 target_tag) {
    if (model_state->attach_slot == NULL) {
        return 1;
    }

    const EgModelTagList *tag_list = model_state->part_group->tag_list;
    u32 count = tag_list->count;
    if (count == 0) {
        return -1;
    }

    const EgModelTagEntry *entries = tag_list->entries;
    for (u32 i = 0; i < count; i++) {
        if ((s32)entries[i].tag_id == target_tag) {
            return 1;
        }
    }

    return -1;
}

s32 ActorModel_GetAttachSlotId(const EgActorModelState *model_state) {
    const EgModelAttachSlot *attach_slot = model_state->attach_slot;
    if (attach_slot == NULL) {
        return 0;
    }

    if (attach_slot->slot_type == 0x7FU) {
        return -1;
    }

    return (s32)attach_slot->slot_id;
}

void Memory_CopyBytes(u8 *dst, const u8 *src, u32 byte_count) {
    for (u32 i = 0; i < byte_count; i++) {
        dst[i] = src[i];
    }
}

void Memory_SwapWords(u32 *first, u32 *second, u32 word_count) {
    for (u32 i = 0; i < word_count; i++) {
        u32 second_word = second[i];
        u32 first_word = first[i];
        first[i] = second_word;
        second[i] = first_word;
    }
}

void IpuDma_WriteFromIpuChcr(u32 chcr_value) {
    EG_EE_D_ENABLEW = EG_EE_D_ENABLER | EG_EE_DMA_PAUSE_BIT;
    EG_EE_D3_CHCR = chcr_value;
    EG_EE_D_ENABLEW = EG_EE_D_ENABLER & ~EG_EE_DMA_PAUSE_BIT;
}

void IpuDma_WriteToIpuChcr(u32 chcr_value) {
    EG_EE_D_ENABLEW = EG_EE_D_ENABLER | EG_EE_DMA_PAUSE_BIT;
    EG_EE_D4_CHCR = chcr_value;
    EG_EE_D_ENABLEW = EG_EE_D_ENABLER & ~EG_EE_DMA_PAUSE_BIT;
}

s32 Math_StepTowardS8(s32 target, s8 *current, s32 step) {
    s32 current_value = *current;
    if (current_value == target) {
        return -1;
    }

    s32 delta = target - current_value;
    s32 distance = (delta >= 0) ? delta : -delta;
    if (step < distance) {
        *current = (s8)((delta >= 0) ? (current_value + step) : (current_value - step));
        return 0;
    }

    *current = (s8)target;
    return 1;
}

s32 Math_StepTowardU8(s32 target, u8 *current, s32 step) {
    s32 current_value = (s32)*current;
    if (current_value == target) {
        return -1;
    }

    s32 delta = target - current_value;
    s32 distance = (delta >= 0) ? delta : -delta;
    if (step < distance) {
        *current = (u8)((delta >= 0) ? (current_value + step) : (current_value - step));
        return 0;
    }

    *current = (u8)target;
    return 1;
}

s32 Math_StepTowardS16(s32 target, s16 *current, s32 step) {
    s32 current_value = *current;
    if (current_value == target) {
        return -1;
    }

    s32 delta = target - current_value;
    s32 distance = (delta >= 0) ? delta : -delta;
    if (step < distance) {
        *current = (s16)((delta >= 0) ? (current_value + step) : (current_value - step));
        return 0;
    }

    *current = (s16)target;
    return 1;
}

s32 Math_StepTowardS32(s32 target, s32 *current, s32 step) {
    s32 current_value = *current;
    if (current_value == target) {
        return -1;
    }

    s32 delta = target - current_value;
    s32 distance = (delta >= 0) ? delta : -delta;
    if (step < distance) {
        *current = (delta >= 0) ? (current_value + step) : (current_value - step);
        return 0;
    }

    *current = target;
    return 1;
}

s32 MovieOut_IsQueueEmpty(const EgMovieOutQueue *queue) {
    return queue->write_index == queue->read_index;
}

s32 Gs_AreScratchpadVerticesOutOfBounds(const EgScratchpadPrimitive *primitive) {
    u32 count = primitive->vertex_count;
    const EgScratchpadVertex *vertices = EG_EE_SCRATCHPAD_VERTICES;

    for (u32 i = 0; i < count; i++) {
        if (vertices[i].x < EG_GS_COORD_MIN || vertices[i].x > EG_GS_COORD_MAX) {
            return 1;
        }
        if (vertices[i].y < EG_GS_COORD_MIN || vertices[i].y > EG_GS_COORD_MAX) {
            return 1;
        }
        if (vertices[i].z < 0) {
            return 1;
        }
    }

    return 0;
}
