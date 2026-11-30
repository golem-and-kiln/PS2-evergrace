#include "common.h"
#include "render/stream_read_packet.h"

void EgRender_ResetSlotPool(void) {
    s32 i;

    g_egrender_slot_pool.weight = g_egrender_default_slot_weight;
    g_egrender_slot_pool.count = 0;
    for (i = 0; i < 10; i++) {
        g_egrender_slot_pool.entries[i].active = 0;
    }
}

EgRenderStreamPacket *EgRender_BeginStreamReader(EgRenderStreamReader *reader, u32 *out_status) {
    reader->active = 0;
    *out_status = 0;
    return reader->packet;
}

EgRenderStreamHeader *EgRender_ReadStreamWord(void *unused_ctx, EgRenderStreamWordChunk *chunk, s32 *out_value) {
    (void)unused_ctx;
    *out_value = chunk->word_value;
    return &chunk[1].header;
}

EgRenderStreamHeader *EgRender_ReadStreamHalf(void *unused_ctx, EgRenderStreamHeader *header, s32 *out_value) {
    (void)unused_ctx;
    *out_value = (s32)header->half_value;
    return header + 1;
}

EgRenderStreamHeader *EgRender_ReadStreamFloat(void *unused_ctx, EgRenderStreamFloatChunk *chunk, f32 *out_value) {
    (void)unused_ctx;
    *out_value = chunk->float_value;
    return &chunk[1].header;
}

u32 *EgRender_GetStreamPacketEnd(EgRenderStreamReader *reader) {
    EgRenderStreamPacket *packet = reader->packet;
    return &packet->words[(s16)packet->word_count];
}

s32 EgRender_SetActiveCommand(void *unused_ctx, EgRenderValueNode *node) {
    (void)unused_ctx;
    g_egrender_active_command_id = node->value;
    node->active = 0;
    g_egrender_command_pending = 0;
    return 0;
}

s32 EgRender_DecrementCounterNode(void *unused_ctx, EgRenderCounterNode *node) {
    (void)unused_ctx;
    node->count -= 1;
    if (node->count < 0) {
        node->active = 0;
    }
    return 0;
}

u32 *EgRender_AdvanceStreamPacket(EgRenderStreamReader *reader) {
    EgRenderStreamPacket *packet = reader->packet;
    if (reader->has_pending != 0) {
        reader->has_pending = 0;
        return packet->words;
    }
    return &packet->words[packet->word_count];
}

u8 *EgRender_ReadStreamBlob(void *unused_ctx, EgRenderStreamBlobChunk *chunk, u8 **out_data) {
    s32 total_bytes;
    s32 aligned_bytes;

    (void)unused_ctx;
    *out_data = chunk->payload;
    total_bytes = (s32)chunk->header.half_value + (s32)chunk->header.sub_code;
    aligned_bytes = (total_bytes / 4) * 4;
    return &chunk->payload[aligned_bytes];
}

s32 EgRender_EvalTextNode(void *unused_ctx, EgRenderTextNode *node) {
    (void)unused_ctx;
    (void)EgRender_Atof(node->text);
    node->active = 0;
    return 0;
}

s32 EgRender_RunScenePasses(void *unused_ctx, void *param_a, EgRenderSceneDesc *scene, void *param_b) {
    s32 i;

    (void)unused_ctx;
    EgRender_SceInternalInit(g_egrender_sce_context);
    for (i = 0; i < scene->pass_count; i++) {
        if (EgRender_DispatchScenePass(0, 0x67, param_a, scene, param_b) == -1) {
            break;
        }
    }
    return -1;
}

void EgRender_ClearObjectSlots(EgRenderObjectSlots *render_obj) {
    s32 i;

    if (render_obj->mode == 0 || render_obj->mode == 3) {
        for (i = 0; i < 8; i++) {
            s16 slot_id = render_obj->slot_ids[i];
            if (slot_id != -1) {
                EgRender_ReleaseSlot(slot_id);
                render_obj->slot_ids[i] = -1;
            }
        }
    }
}

void EgRender_ResetCommandSlots(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        g_egrender_command_slots[i].active = 0;
    }
    EgRender_ResetCommandQueue();
    g_egrender_command_pending = 0;
    g_egrender_command_queue_head = 0;
    g_egrender_command_queue_tail = 0;
}

void EgRender_FlushBuffers(void) {
    EgRender_FlushBuffersImpl();
}

void EgRender_InitRenderState(void) {
    EgRender_InitRenderStateImpl();
}
