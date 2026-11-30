#ifndef EG_RENDER_NODE_EVAL_ASSIGN_H
#define EG_RENDER_NODE_EVAL_ASSIGN_H

#include "common.h"
#include <stdint.h>
#include <string.h>

#define EGRENDER_W13_OPCODE_COUNT 101
#define EGRENDER_W13_ANIM_CHANNEL_COUNT 16
#define EGRENDER_W13_ANIM_CHANNEL_WORDS 0x90u
#define EGRENDER_W13_SLOT_MASK_GROUPS 40
#define EGRENDER_W13_SLOT_MASK_ENTRIES 16

struct EgRenderW13ScriptSlot;
struct EgRenderW13ScriptNode;

typedef s32 (*EgRenderW13NodeCallback)(struct EgRenderW13ScriptSlot *slot, struct EgRenderW13ScriptNode *node);
typedef u8 *(*EgRenderW13OpcodeHandler)(struct EgRenderW13ScriptSlot *slot, u8 *stream, u32 *out_value);

typedef struct EgRenderW13ScriptNode {
    u32 args[16];
    EgRenderW13NodeCallback callback;
} EgRenderW13ScriptNode;

typedef struct EgRenderW13ScriptSlot {
    u8 active;
    u8 branch_skip_flag;
    u8 reserved_02[2];
    u8 wait_flag;
    u8 immediate_flag;
    u8 reserved_06[6];
    u8 *pc;
    u8 *saved_pc;
    void *target_14;
    u8 reserved_18[8];
    u32 ints_20[16];
    f32 floats_60[16];
    EgRenderW13ScriptNode nodes[16];
} EgRenderW13ScriptSlot;

typedef struct EgRenderW13AnimChannel {
    u8 raw[0x24];
} EgRenderW13AnimChannel;

STATIC_ASSERT(sizeof(EgRenderW13AnimChannel) == 0x24, "EgRenderW13AnimChannel size mismatch");

static inline f32 eg_render_w13_u32_to_f32(u32 bits) {
    f32 val;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline u16 eg_render_w13_read_u16(const u8 *ptr) {
    return (u16)((u16)ptr[0] | ((u16)ptr[1] << 8));
}

static inline u32 eg_render_w13_read_u32(const u8 *ptr) {
    return (u32)ptr[0]
        | ((u32)ptr[1] << 8)
        | ((u32)ptr[2] << 16)
        | ((u32)ptr[3] << 24);
}

static inline u32 *eg_render_w13_anim_channels_words(EgRenderW13AnimChannel *channels) {
    return (u32 *)(void *)channels;
}

extern EgRenderW13OpcodeHandler g_egrender_opcode_handlers[EGRENDER_W13_OPCODE_COUNT];
extern s32 g_egequip_reward_table;
extern s32 g_egactor_slot_masks_a[EGRENDER_W13_SLOT_MASK_GROUPS][EGRENDER_W13_SLOT_MASK_ENTRIES];
extern f32 g_egactor_slot_masks_b[EGRENDER_W13_SLOT_MASK_GROUPS][EGRENDER_W13_SLOT_MASK_ENTRIES];
extern EgRenderW13AnimChannel g_egrender_anim_channels[EGRENDER_W13_ANIM_CHANNEL_COUNT];

extern void FlagTable_SetBit(s32 group_index, s32 bit_index, s32 enabled);
extern void EgMenu_FlushPendingGsUploads(void);
extern void EgRender_EnqueueEnvLayerDraws(void);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern void EgStage_UpdateAmbientParticles(void);

u8 *EgRender_EvalAssignExpr(EgRenderW13ScriptSlot *slot, s32 *unused_running);
u8 *EgRender_EvalCondBranch(EgRenderW13ScriptSlot *slot, s32 *unused_running);
void EgRender_FlushAndEnqueueEnvLayers(void);
void EgRender_ResetAnimChannels(void);
s32 EgRender_ClearScriptNodeA(void *unused_ctx, EgRenderW13ScriptNode *node);
s32 EgRender_ClearScriptNodeB(void *unused_ctx, EgRenderW13ScriptNode *node);
void EgRender_NodeNoop(void);
void EgRender_NoopStub(void);
void EgRender_UpdateAmbientParticles(void);

#endif /* EG_RENDER_NODE_EVAL_ASSIGN_H */
