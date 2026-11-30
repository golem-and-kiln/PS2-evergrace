#ifndef EG_RENDER_NODE_CHANNEL_FLAG_H
#define EG_RENDER_NODE_CHANNEL_FLAG_H

#include "render/node_motion_alloc.h"

typedef struct EgRenderMaskOpNode {
    u32 bit_index;
    s32 enable;
    u8 reserved08[0x38];
    s32 active;
} EgRenderMaskOpNode;

typedef struct EgRenderFacingTarget {
    u8 reserved000[0x04];
    f32 yaw_04;
    u8 reserved008[0x198];
    void *target_ptr;
    f32 yaw_1A4;
} EgRenderFacingTarget;

typedef struct EgRenderTargetPairNode {
    u32 first_kind;
    u32 first_id;
    u32 second_kind;
    u32 second_id;
    u8 reserved10[0x30];
    s32 active;
} EgRenderTargetPairNode;

typedef struct EgRenderVec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgRenderVec4f;

typedef struct EgRenderScriptCtx {
    u8 reserved00[0x60];
    f32 float_regs[32];
} EgRenderScriptCtx;

typedef struct EgRenderBoneTransformNode {
    u32 target_kind;
    u32 target_id;
    s32 bone_index;
    s32 reg_indices[6];
    u8 reserved24[0x1C];
    s32 active;
} EgRenderBoneTransformNode;

typedef struct EgRenderBoneEntry {
    u8 reserved00[0xA8];
    s32 joint_id;
    u8 reservedAC[0x14];
} EgRenderBoneEntry;

typedef struct EgRenderModelHeader {
    EgRenderBoneEntry *bones;
} EgRenderModelHeader;

typedef struct EgRenderModelTarget {
    u8 reserved000[0x118];
    EgRenderModelHeader *model_header;
} EgRenderModelTarget;

typedef struct EgRenderAnimQueueNode {
    u32 target_kind;
    u32 target_id;
    s32 anim_id;
    s32 queue_slot;
    u8 reserved10[0x30];
    s32 active;
} EgRenderAnimQueueNode;

typedef struct EgRenderHostModeNode {
    u32 target_kind;
    u32 target_id;
    s32 mode_value;
    u8 reserved0C[0x34];
    s32 active;
} EgRenderHostModeNode;

typedef struct EgRenderDynamicHost {
    u8 reserved000[0x24];
    f32 yaw;
    u8 reserved028[0x11B];
    u8 skip_flag;
    u8 reserved144[0x9C];
    u8 target_id;
    u8 reserved1E1[0x1F];
} EgRenderDynamicHost;

typedef struct EgRenderStaticHost {
    u8 reserved000[0x24];
    f32 yaw;
    u8 reserved028[0xE8];
    void *active_ptr;
    u8 reserved114[0x2F];
    u8 skip_flag;
    u8 reserved144[0xAC];
    u8 target_id;
    u8 reserved1F1[0x2F];
} EgRenderStaticHost;

typedef struct EgRenderTargetWarpNode {
    u32 target_kind;
    u32 target_id;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 reserved14[0x2C];
    s32 active;
} EgRenderTargetWarpNode;

typedef struct EgRenderWarpTarget {
    EgRenderVec4f pos;
    EgRenderVec4f prev_pos;
    u8 reserved020[0x121];
    u8 entity_kind;
    u8 reserved142[0x1E];
    u8 sub_state_160[0x40];
    u8 sub_state_1A0[0x64];
    f32 radius_204;
    f32 height_208;
} EgRenderWarpTarget;

extern u32 g_egrender_layer_mask;
extern s32 g_egrender_layer_mask_dirty;
extern EgRenderDynamicHost *g_egrender_dynamic_hosts;
extern s32 g_egrender_dynamic_host_count;
extern EgRenderStaticHost g_egrender_static_hosts[32];

extern void *EgRender_ResolveTarget(u32 target_kind, u32 target_id, void *ctx);
extern void EgRender_SyncFlush(void);
extern void EgRender_SyncBegin(void);
extern void EgRender_GetBoneTransform(void *target, s32 joint_id, EgRenderVec4f *out_pos, EgRenderVec4f *out_rot);
extern void EgRender_StartChannelAnim(void *target, s32 anim_id);
extern void EgRender_RefreshStaticHost(EgRenderStaticHost *host);
extern void EgRender_SyncPrimaryTarget(void *target);
extern void EgRender_UpdateTargetPlacement(void *target, void *sub_state, f32 height, f32 radius);
extern void EgRender_ResetTargetBounds(void *target, void *sub_state, f32 width, f32 height);
extern f32 EgRender_WrapAngle(f32 angle);

s32 EgRender_PollAnimChannelStop(void *ctx, EgRenderTargetLookupNode *lookup_node);
s32 EgRender_UpdateMaskFlagNode(void *unused_ctx, EgRenderMaskOpNode *mask_node);
s32 EgRender_CompareTargetFacing(void *ctx, EgRenderTargetPairNode *pair_node);
s32 EgRender_ReadBoneTransformNode(EgRenderScriptCtx *script_ctx, EgRenderBoneTransformNode *bone_node);
s32 EgRender_QueueChannelAnimNode(void *ctx, EgRenderAnimQueueNode *queue_node);
s32 EgRender_SetHostSkipFlagNode(void *unused_ctx, EgRenderHostModeNode *mode_node);
s32 EgRender_TeleportTargetNode(void *ctx, EgRenderTargetWarpNode *warp_node);
s32 EgRender_StepDynamicStaticYaw(void *unused_ctx, EgRenderYawAnimNode *yaw_anim_node);
s32 EgRender_StepDynamicStaticYawAnim(void *unused_ctx, EgRenderYawAnimNode *yaw_anim_node);

#endif /* EG_RENDER_NODE_CHANNEL_FLAG_H */
