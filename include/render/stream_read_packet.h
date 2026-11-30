#ifndef EG_RENDER_STREAM_READ_PACKET_H
#define EG_RENDER_STREAM_READ_PACKET_H

#include "common.h"

typedef struct EgRenderSlotEntry {
    u8 active;
    u8 reserved01[0x2F];
} EgRenderSlotEntry;

typedef struct EgRenderSlotPool {
    u8 reserved00[0x20];
    f32 weight;
    s32 count;
    u8 reserved28[0x08];
    EgRenderSlotEntry entries[10];
} EgRenderSlotPool;

typedef struct EgRenderStreamHeader {
    u8 tag;
    s8 sub_code;
    s16 half_value;
} EgRenderStreamHeader;

typedef struct EgRenderStreamWordChunk {
    EgRenderStreamHeader header;
    s32 word_value;
} EgRenderStreamWordChunk;

typedef struct EgRenderStreamFloatChunk {
    EgRenderStreamHeader header;
    f32 float_value;
} EgRenderStreamFloatChunk;

typedef struct EgRenderStreamBlobChunk {
    EgRenderStreamHeader header;
    u8 payload[4];
} EgRenderStreamBlobChunk;

typedef struct EgRenderStreamPacket {
    u16 flags;
    u16 word_count;
    u32 words[1];
} EgRenderStreamPacket;

typedef struct EgRenderStreamReader {
    u8 active;
    u8 has_pending;
    u8 reserved02[10];
    EgRenderStreamPacket *packet;
} EgRenderStreamReader;

typedef struct EgRenderCounterNode {
    s32 count;
    u8 reserved04[0x3C];
    s32 active;
} EgRenderCounterNode;

typedef struct EgRenderTextNode {
    const char *text;
    u8 reserved04[0x3C];
    s32 active;
} EgRenderTextNode;

typedef struct EgRenderValueNode {
    u32 value;
    u8 reserved04[0x3C];
    s32 active;
} EgRenderValueNode;

typedef struct EgRenderSceneDesc {
    u8 reserved00[0x68];
    s32 pass_count;
} EgRenderSceneDesc;

typedef struct EgRenderObjectSlots {
    u8 reserved00[0x141];
    u8 mode;
    u8 reserved142[0x4E];
    s16 slot_ids[8];
} EgRenderObjectSlots;

typedef struct EgRenderCommandSlot {
    u8 active;
    u8 reserved01[0x4DF];
} EgRenderCommandSlot;

extern EgRenderSlotPool g_egrender_slot_pool;
extern f32 g_egrender_default_slot_weight;
extern u32 g_egrender_active_command_id;
extern u32 g_egrender_command_pending;
extern void *g_egrender_sce_context;
extern EgRenderCommandSlot g_egrender_command_slots[32];
extern u32 g_egrender_command_queue_head;
extern u32 g_egrender_command_queue_tail;

extern f64 EgRender_Atof(const char *str);
extern void EgRender_SceInternalInit(void *sce_ctx);
extern s32 EgRender_DispatchScenePass(s32 mode, s32 pass_id, void *param_a, EgRenderSceneDesc *scene, void *param_b);
extern void EgRender_ReleaseSlot(s32 slot_id);
extern void EgRender_ResetCommandQueue(void);
extern void EgRender_FlushBuffersImpl(void);
extern void EgRender_InitRenderStateImpl(void);

void EgRender_ResetSlotPool(void);
EgRenderStreamPacket *EgRender_BeginStreamReader(EgRenderStreamReader *reader, u32 *out_status);
EgRenderStreamHeader *EgRender_ReadStreamWord(void *unused_ctx, EgRenderStreamWordChunk *chunk, s32 *out_value);
EgRenderStreamHeader *EgRender_ReadStreamHalf(void *unused_ctx, EgRenderStreamHeader *header, s32 *out_value);
EgRenderStreamHeader *EgRender_ReadStreamFloat(void *unused_ctx, EgRenderStreamFloatChunk *chunk, f32 *out_value);
u32 *EgRender_GetStreamPacketEnd(EgRenderStreamReader *reader);
s32 EgRender_SetActiveCommand(void *unused_ctx, EgRenderValueNode *node);
s32 EgRender_DecrementCounterNode(void *unused_ctx, EgRenderCounterNode *node);
u32 *EgRender_AdvanceStreamPacket(EgRenderStreamReader *reader);
u8 *EgRender_ReadStreamBlob(void *unused_ctx, EgRenderStreamBlobChunk *chunk, u8 **out_data);
s32 EgRender_EvalTextNode(void *unused_ctx, EgRenderTextNode *node);
s32 EgRender_RunScenePasses(void *unused_ctx, void *param_a, EgRenderSceneDesc *scene, void *param_b);
void EgRender_ClearObjectSlots(EgRenderObjectSlots *render_obj);
void EgRender_ResetCommandSlots(void);
void EgRender_FlushBuffers(void);
void EgRender_InitRenderState(void);

#endif /* EG_RENDER_STREAM_READ_PACKET_H */
