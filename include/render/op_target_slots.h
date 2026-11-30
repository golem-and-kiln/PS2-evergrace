#ifndef EG_RENDER_OP_TARGET_SLOTS_H
#define EG_RENDER_OP_TARGET_SLOTS_H

#include "common.h"
#include "render/motion_static_dynamic.h"

struct EgFieldEntity;
struct EgCoreModelUnit;

typedef struct EgRenderW6SceneSlotDesc {
    u8 reserved00[0x7C];
    s32 entry_count;
} EgRenderW6SceneSlotDesc;

typedef struct EgRenderW6TaskSlotsView {
    u8 reserved00[0x50];
    s16 slot_ids[350];
    u8 reserved30c[0x44];
} EgRenderW6TaskSlotsView;

typedef struct EgRenderW6CmdSlotView {
    u8 active;
    u8 reserved01[0x07];
    u32 last_state;
    u8 reserved0c[0x4D4];
} EgRenderW6CmdSlotView;

typedef struct EgRenderW6StaticHostView {
    u8 reserved000[0x110];
    void *active_ptr;
    u8 reserved114[0x6C];
    u32 channel_active;
    u32 channel_index;
    u8 reserved188[0x98];
} EgRenderW6StaticHostView;

typedef struct EgRenderW6Vec3RegOp {
    u32 target_kind;
    u32 target_id;
    s32 reg_x;
    s32 reg_y;
    s32 reg_z;
    u8 reserved14[0x2C];
    s32 active;
} EgRenderW6Vec3RegOp;

typedef struct EgRenderW6Vec3AngleOp {
    u32 target_kind;
    u32 target_id;
    f32 x;
    f32 y;
    f32 z;
    u8 reserved14[0x2C];
    s32 active;
} EgRenderW6Vec3AngleOp;

typedef struct EgRenderW6ParamOp {
    u32 target_kind;
    u32 target_id;
    s32 param_08;
    u8 reserved0c[0x34];
    s32 active;
} EgRenderW6ParamOp;

typedef struct EgRenderW6AnimOp {
    u32 target_kind;
    u32 target_id;
    s32 anim_id;
    s32 remaining_frames;
    u8 reserved10[0x30];
    s32 active;
} EgRenderW6AnimOp;

typedef struct EgRenderW6TargetOp {
    u32 target_kind;
    u32 target_id;
    u8 reserved08[0x38];
    s32 active;
} EgRenderW6TargetOp;

typedef struct EgRenderW6AlphaOp {
    u32 target_kind;
    u32 target_id;
    u8 alpha;
    u8 reserved09[0x03];
    s32 fade_ticks;
    u8 reserved10[0x30];
    s32 active;
} EgRenderW6AlphaOp;

typedef struct EgRenderW6ByteOp {
    u32 target_kind;
    u32 target_id;
    u8 value;
    u8 reserved09[0x37];
    s32 active;
} EgRenderW6ByteOp;

typedef struct EgRenderW6FloatRegOp {
    u32 target_kind;
    u32 target_id;
    s32 reg_index;
    f32 value;
    u8 reserved10[0x30];
    s32 active;
} EgRenderW6FloatRegOp;

typedef struct EgRenderW6TargetAnimCtrl {
    u8 reserved00[0x04];
    u8 anim_id;
} EgRenderW6TargetAnimCtrl;

typedef struct EgRenderW6TargetBody {
    EgRenderVec4f pos;
    u8 reserved010[0x10];
    EgRenderVec4f rot;
    u8 reserved030[0xDC];
    f32 fade_timer;
    u8 reserved110[0x08];
    EgRenderW6TargetAnimCtrl *anim_ctrl;
    u8 reserved11c[0x23];
    u8 alpha_13f;
    u8 reserved140;
    u8 state_141;
    u8 reserved142;
    u8 inactive_143;
    u8 reserved144[0x5C];
    u8 flag_1a0;
    u8 reserved1a1[0x67];
    f32 height_208;
    u8 reserved20c[0x05];
    u8 flag_211;
} EgRenderW6TargetBody;

extern u32 g_egequip_default_state_id;
extern s32 g_egcore_overlay_locked;

extern s32 EgRender_DispatchEffectSlot(s32 mode, s32 stride, void *arg_a, void *scene_desc, void *arg_b);
extern void Entity_ResetSlot(u32 slot_index);
extern void EgWorld_AdvanceChannelFlag(u32 channel_index);
extern f32 EgUtil_WrapAngle(f32 angle);
extern void EgCore_SelectModelAnimClip(struct EgCoreModelUnit *model_unit, s32 clip_id);
extern s32 EgField_UpdateEntityAnimAlt(struct EgFieldEntity *entity, s32 anim_id, s32 step_param);
extern s32 EgField_UpdateEntityAnim(struct EgFieldEntity *entity, s32 anim_id, s32 step_param);

s32 EgRender_DispatchSlotEntries(s32 unused_param, void *arg_a, EgRenderW6SceneSlotDesc *scene_desc, void *arg_b);
void EgRender_ResetActorTaskAndSlots(s32 task_index);
void EgRender_ProcessScriptSlots(void);
s32 EgRender_OpFlushHostChannels(void *unused_ctx, EgRenderHostModeNode *node);
s32 EgRender_OpCopyTargetPos(EgRenderScriptCtx *script_ctx, EgRenderW6Vec3RegOp *node);
s32 EgRender_OpCopyTargetRot(EgRenderScriptCtx *script_ctx, EgRenderW6Vec3RegOp *node);
s32 EgRender_OpWrapTargetAngles(void *script_ctx, EgRenderW6Vec3AngleOp *node);
s32 EgRender_OpResetTargetMotionAnim(void *script_ctx, EgRenderW6ParamOp *node);
s32 EgRender_OpStepTargetAnimAlt(void *script_ctx, EgRenderW6AnimOp *node);
s32 EgRender_OpStepTargetAnim(void *script_ctx, EgRenderW6AnimOp *node);
s32 EgRender_OpRemoveAnimChannel(void *script_ctx, EgRenderW6TargetOp *node);
s32 EgRender_OpSetTargetAlpha(void *script_ctx, EgRenderW6AlphaOp *node);
s32 EgRender_OpSetTargetInactive(void *script_ctx, EgRenderW6ByteOp *node);
s32 EgRender_OpSetTargetRenderFlag(void *script_ctx, EgRenderW6ByteOp *node);
s32 EgRender_OpSwapTargetHeightRadius(EgRenderScriptCtx *script_ctx, EgRenderW6FloatRegOp *node);

#endif /* EG_RENDER_OP_TARGET_SLOTS_H */
