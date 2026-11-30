#ifndef EG_RENDER_NODE_MOTION_ALLOC_H
#define EG_RENDER_NODE_MOTION_ALLOC_H

#include "common.h"
#include "render/node_slot_effect.h"

typedef struct EgRenderFullScriptSlot {
    u8 active;
    u8 reserved01;
    s16 script_id;
    u8 wait_flag;
    u8 immediate_flag;
    u8 reserved06[2];
    s32 owner_handle;
    u32 *pc;
    u32 *saved_pc;
    u32 param;
    u8 reserved18[8];
    u32 regs_a[16];
    u32 regs_b[16];
    EgRenderScriptNode nodes[16];
} EgRenderFullScriptSlot;

typedef struct EgRenderVec3 {
    f32 x;
    f32 y;
    f32 z;
} EgRenderVec3;

typedef struct EgRenderEmitterFlags {
    u8 reserved00[0x2C];
    u32 field2C;
    u8 reserved30[0x310];
    s8 flag340;
} EgRenderEmitterFlags;

typedef struct EgRenderSlotDesc {
    s8 sub_id;
    u8 sub_count;
    u8 table_idx;
    u8 reserved03;
} EgRenderSlotDesc;

typedef struct EgRenderSlotTemplate {
    u8 reserved00[0x2C];
    EgRenderSlotDesc **entries;
    u8 reserved30[0x10];
} EgRenderSlotTemplate;

typedef struct EgRenderSlotHost {
    u8 reserved000[0x04];
    f32 yaw_04;
    u8 reserved008[0x1C];
    f32 field24;
    u8 reserved028[0xE8];
    EgRenderSlotTemplate *active_ptr;
    u8 reserved114[0x2D];
    u8 mode;
    u8 reserved142;
    u8 skip_flag;
    u8 reserved144[0x0C];
    s16 flag150;
    u8 reserved152[0x3E];
    s16 slot_ids[8];
    u8 reserved1A0[0x04];
    f32 yaw_1A4;
} EgRenderSlotHost;

typedef struct EgRenderSlotDispatchEntry {
    u32 pass_param;
    u32 target;
} EgRenderSlotDispatchEntry;

typedef struct EgRenderParticlePhys {
    EgRenderVec4 pos;
    u8 reserved010[0x10];
    f32 angle_x;
    f32 angle_y;
    u8 reserved028[0x128];
    EgRenderVec4 vel;
    u8 reserved160[0x04];
    s16 life_frames;
} EgRenderParticlePhys;

typedef struct EgRenderAnimChannel {
    void *target;
    s8 current_anim;
    u8 looping;
    u8 reserved06[0x0D];
    s8 queue[16];
    u8 reserved23;
} EgRenderAnimChannel;

typedef struct EgRenderAnimTarget {
    u8 reserved000[0x118];
    EgRenderEffectBankHeader *header_ptr;
} EgRenderAnimTarget;

typedef struct EgRenderMotionAnimNode {
    u32 target_kind;
    u32 target_id;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    s32 remaining_frames;
    s32 motion_mode;
    s32 anim_id;
    u8 reserved20[0x20];
    s32 active;
} EgRenderMotionAnimNode;

typedef struct EgRenderYawAnimNode {
    u32 target_kind;
    u32 target_id;
    f32 delta_yaw;
    s32 remaining_frames;
    s32 anim_id;
    u8 reserved14[0x2C];
    s32 active;
} EgRenderYawAnimNode;

typedef struct EgRenderCameraState {
    u8 reserved000[0x04];
    f32 field04;
    f32 field08;
    f32 field0C;
    u8 reserved010[0x08];
    void *ptr18;
    void *ptr1C;
    u8 reserved020[0x20];
    u8 flag40;
    u8 reserved041[0x03];
    f32 field44;
    f32 field48;
    u8 reserved04C[0x24];
    s8 flag70;
    u8 reserved071[0xCF];
    u8 flag140;
    u8 reserved141[0x07];
    f32 field148;
    u8 reserved14C[0x7A];
    s8 flag1C6;
} EgRenderCameraState;

typedef struct EgRenderTargetLookupNode {
    u32 target_kind;
    u32 target_id;
    u8 reserved08[0x38];
    s32 active;
} EgRenderTargetLookupNode;

extern u32 g_egrender_script_count;
extern u32 *g_egrender_script_table;
extern f32 g_egrender_invalid_dist;
extern f32 g_egrender_invalid_dist_end;
extern EgRenderSlotHost g_egrender_primary_host;
extern EgRenderSlotTemplate g_egrender_primary_templates[10];
extern EgRenderSlotTemplate g_egrender_secondary_templates[10];
extern EgRenderSlotDispatchEntry g_egrender_slot_dispatch_table[];
extern f32 g_egrender_rot_scale;
extern EgRenderAnimChannel g_egrender_anim_channels[16];
extern EgRenderCameraState g_egrender_camera_state;
extern f32 g_egrender_camera_scale;

extern f64 EgRender_Sqrt(f64 value);
extern s32 EgRender_AllocRenderSlot(s32 mode, u32 pass_param, s32 sub_id, void *target, void *host);
extern s32 EgRender_UpdateChannelAnim(void *target, s8 anim_id, s32 reset);
extern s32 EgRender_StepTargetAnim(void *target, s32 anim_id, s32 loop_flag);
extern void EgRender_ResetHostState(EgRenderSlotHost *host, s32 param);

s32 EgRender_AllocScriptSlot(s16 script_id, u32 param_val);
EgRenderActorSlot *EgRender_FindNthNearestActor(EgRenderVec3 *origin, s32 rank_index);
s32 EgRender_UpdateTargetMotionNode(void *unused_ctx, EgRenderMotionNode *motion_node);
void EgRender_AssignObjectSlots(EgRenderSlotHost *render_host);
void EgRender_UpdateParticlePhysics(void);
void EgRender_UpdateAnimChannels(void);
s32 EgRender_StepMotionAnimNode(void *ctx, EgRenderMotionAnimNode *motion_anim_node);
s32 EgRender_StepYawAnimNode(void *ctx, EgRenderYawAnimNode *yaw_anim_node);
s32 EgRender_ResetCameraAndHost(void *unused_ctx, EgRenderValueNode *value_node);
s32 EgRender_BindAnimChannel(void *unused_ctx, EgRenderTargetLookupNode *lookup_node);

#endif /* EG_RENDER_NODE_MOTION_ALLOC_H */
