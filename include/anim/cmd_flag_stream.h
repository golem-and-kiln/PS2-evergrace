#ifndef EG_ANIM_CMD_FLAG_STREAM_H
#define EG_ANIM_CMD_FLAG_STREAM_H

#include <math.h>
#include "common.h"

typedef struct EgAnimW15Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgAnimW15Vec4;

typedef struct EgAnimW15EnvMatrices {
    u8 pad_00[0xC0];
    EgAnimW15Vec4 cam_pos;
    f32 pitch;
    f32 yaw;
    f32 roll;
    u32 pad_dc;
} EgAnimW15EnvMatrices;

typedef struct EgAnimW15PartyStatus {
    u32 flags_00;
} EgAnimW15PartyStatus;

typedef struct EgAnimW15StageWorkB {
    u8 state_00;
    u8 state_01;
    u8 flag_02;
    u8 pad_03;
} EgAnimW15StageWorkB;

typedef struct EgAnimW15ScriptCtx {
    u8 header[0x20];
    s32 regs[16];
    f32 float_regs[16];
} EgAnimW15ScriptCtx;

typedef struct EgAnimW15FloatUnaryOp {
    f32 value;
    s32 dst_reg;
    u8 pad_08[0x38];
    s32 active;
} EgAnimW15FloatUnaryOp;

typedef struct EgAnimW15WordOp {
    s32 value;
    u8 pad_04[0x3C];
    s32 active;
} EgAnimW15WordOp;

typedef struct EgAnimW15U32Op {
    u32 value;
    u8 pad_04[0x3C];
    s32 active;
} EgAnimW15U32Op;

typedef struct EgAnimW15ChannelOp {
    u32 channel;
    u8 pad_04[0x3C];
    s32 active;
} EgAnimW15ChannelOp;

typedef struct EgAnimW15ChannelParamOp {
    u32 channel;
    s32 value;
    u8 pad_08[0x38];
    s32 active;
} EgAnimW15ChannelParamOp;

typedef struct EgAnimW15SlotActionOp {
    s32 slot_group;
    s32 slot_number;
    s32 action_id;
    u8 pad_0c[0x34];
    s32 active;
} EgAnimW15SlotActionOp;

typedef struct EgAnimW15FlagBitOp {
    s32 group_index;
    s32 bit_index;
    s32 enabled;
    u8 pad_0c[0x34];
    s32 active;
} EgAnimW15FlagBitOp;

typedef struct EgAnimW15SlotMaskFloatOp {
    s32 group_index;
    s32 entry_index;
    f32 value;
    u8 pad_0c[0x34];
    s32 active;
} EgAnimW15SlotMaskFloatOp;

typedef struct EgAnimW15PendingWorldOp {
    s32 kind;
    s32 param;
    u8 pad_08[0x38];
    s32 active;
} EgAnimW15PendingWorldOp;

typedef struct EgAnimW15SlotQueryOp {
    s32 slot_group;
    s32 slot_number;
    u8 pad_08[0x38];
    s32 active;
} EgAnimW15SlotQueryOp;

typedef struct EgAnimW15Vec3Op {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0c[0x34];
    s32 active;
} EgAnimW15Vec3Op;

STATIC_ASSERT(sizeof(EgAnimW15Vec4) == 0x10, "EgAnimW15Vec4 size");
STATIC_ASSERT(sizeof(EgAnimW15EnvMatrices) == 0xE0, "EgAnimW15EnvMatrices size");
STATIC_ASSERT(offsetof(EgAnimW15EnvMatrices, cam_pos) == 0xC0, "EgAnimW15EnvMatrices cam_pos offset");
STATIC_ASSERT(offsetof(EgAnimW15EnvMatrices, pitch) == 0xD0, "EgAnimW15EnvMatrices pitch offset");
STATIC_ASSERT(offsetof(EgAnimW15StageWorkB, flag_02) == 0x02, "EgAnimW15StageWorkB flag_02 offset");
STATIC_ASSERT(sizeof(EgAnimW15ScriptCtx) == 0xA0, "EgAnimW15ScriptCtx size");
STATIC_ASSERT(sizeof(EgAnimW15FloatUnaryOp) == 0x44, "EgAnimW15FloatUnaryOp size");
STATIC_ASSERT(sizeof(EgAnimW15WordOp) == 0x44, "EgAnimW15WordOp size");
STATIC_ASSERT(sizeof(EgAnimW15U32Op) == 0x44, "EgAnimW15U32Op size");
STATIC_ASSERT(sizeof(EgAnimW15ChannelOp) == 0x44, "EgAnimW15ChannelOp size");
STATIC_ASSERT(sizeof(EgAnimW15ChannelParamOp) == 0x44, "EgAnimW15ChannelParamOp size");
STATIC_ASSERT(sizeof(EgAnimW15SlotActionOp) == 0x44, "EgAnimW15SlotActionOp size");
STATIC_ASSERT(sizeof(EgAnimW15FlagBitOp) == 0x44, "EgAnimW15FlagBitOp size");
STATIC_ASSERT(sizeof(EgAnimW15SlotMaskFloatOp) == 0x44, "EgAnimW15SlotMaskFloatOp size");
STATIC_ASSERT(sizeof(EgAnimW15PendingWorldOp) == 0x44, "EgAnimW15PendingWorldOp size");
STATIC_ASSERT(sizeof(EgAnimW15SlotQueryOp) == 0x44, "EgAnimW15SlotQueryOp size");
STATIC_ASSERT(sizeof(EgAnimW15Vec3Op) == 0x44, "EgAnimW15Vec3Op size");

/* Existing canonical globals */
extern u8 g_egequip_global_action_mode;
extern u8 g_egfield_spawn_slots_c[];
extern s32 g_egworld_slot_value_09;
extern EgAnimW15PartyStatus g_egcore_party_status;
extern f32 g_egactor_slot_masks_b[40][16];
extern EgAnimW15StageWorkB g_egfield_stage_work_b;
extern u32 g_egequip_default_state_id;
extern EgAnimW15EnvMatrices g_egfield_env_matrices;
extern void *g_eganim_bg_tex_arena;
extern void *g_eganim_tex_slots;
extern s32 g_eganim_default_area;
extern s32 g_eganim_draw_queue_count;

/* Existing canonical and unnamed callees */
extern f32 CRT__cosf(f32 angle);
extern s32 EgScript_ConsumeSlotActionCharge(s32 slot_group, s32 slot_number, s32 action_id);
extern void FlagTable_SetBit(s32 group_index, s32 bit_index, s32 enabled);
extern s32 FlagTable_GetBit(s32 group_index, s32 bit_index);
extern void func_001A8840(u32 channel_index, s32 value);
extern void EgWorld_EnqueuePendingEntry(u8 kind, s16 param);
extern void EgWorld_ReleaseChannelSlot(u32 channel_index);
extern void EgWorld_SetChannelFlagBit5(u32 channel_index);
extern void EgWorld_SetSoundModeFlag(s32 mode);
extern void EgField_ResetStageVisualState(void);
extern void EgAnim_ApplyStatusTimerMask(u32 flags);
extern void EgEquip_SetPrimaryCrestFlag(s32 flag_index);
extern s32 EgScript_GetOrSetSlotByte04(s32 slot_number, s32 target_value, s32 value);
extern void EgField_RebuildAllPlayerRenderSlots(void);
extern void EgRender_StopAllEmitterSlots(void);
extern void EgUtil_StartCdRead(s32 channel, u32 buf_addr, u32 offset, u32 size);
extern s32 EgUtil_PollCdStream(s32 wait_until_done);
extern void EgAnim_UpdateStreamMonitor(void);

/* Pure inline helpers (keep raw casts out of .c) */
static inline u32 eganim_w15_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

/* Wave 15 lifted functions */
s32 EgAnim_CmdSinfReg(EgAnimW15ScriptCtx *ctx, EgAnimW15FloatUnaryOp *op);
s32 EgAnim_CmdCosfReg(EgAnimW15ScriptCtx *ctx, EgAnimW15FloatUnaryOp *op);
s32 EgAnim_CmdConsumeSpawnSlotFlag(void *ctx, EgAnimW15WordOp *op);
s32 EgAnim_CmdConsumeSlotActionCharge(void *ctx, EgAnimW15SlotActionOp *op);
s32 EgAnim_CmdSetFlagTableBit(void *ctx, EgAnimW15FlagBitOp *op);
s32 EgAnim_CmdSetVoiceChannelParam(void *ctx, EgAnimW15ChannelParamOp *op);
s32 EgAnim_CmdSetActorSlotMaskFloat(void *ctx, EgAnimW15SlotMaskFloatOp *op);
s32 EgAnim_CmdEnqueuePendingWorldEntry(void *ctx, EgAnimW15PendingWorldOp *op);
s32 EgAnim_CmdReleaseVoiceChannel(void *ctx, EgAnimW15ChannelOp *op);
s32 EgAnim_CmdSetVoiceChannelFlagBit5(void *ctx, EgAnimW15ChannelOp *op);
s32 EgAnim_CmdSetSoundModeFlag(void *ctx, EgAnimW15WordOp *op);
s32 EgAnim_CmdResetStageVisualState(void *ctx, EgAnimW15WordOp *op);
s32 EgAnim_CmdPollStageFlag02(void *ctx, EgAnimW15WordOp *op);
s32 EgAnim_CmdApplyStatusTimerMask(void *ctx, EgAnimW15U32Op *op);
s32 EgAnim_CmdTestFrameModulus(void *ctx, EgAnimW15U32Op *op);
s32 EgAnim_CmdSetPrimaryCrestFlag(void *ctx, EgAnimW15WordOp *op);
s32 EgAnim_CmdSetEnvCamPos(void *ctx, EgAnimW15Vec3Op *op);
s32 EgAnim_CmdSetEnvCamRot(void *ctx, EgAnimW15Vec3Op *op);
s32 EgAnim_CmdGetSlotByte04(void *ctx, EgAnimW15SlotQueryOp *op);
s32 EgAnim_CmdRebuildPlayerRenderSlots(void *ctx, EgAnimW15WordOp *op);
s32 EgAnim_CmdStopAllEmitterSlots(void *ctx, EgAnimW15WordOp *op);
void EgAnim_StartBgTexStreamLoad(s32 layer_idx);
s32 EgAnim_CmdGetFlagTableBit(void *ctx, EgAnimW15FlagBitOp *op);
s32 EgAnim_PollTexSlotsStream(void);
s32 EgAnim_PollBgTexStream(void);
void EgAnim_StartTexSlotsStreamLoad(void);
s32 EgAnim_CmdGetDefaultArea(void *ctx, EgAnimW15WordOp *op);
void EgAnim_StepStreamMonitor(void);
void EgAnim_ResetDrawQueueCount(void);

#endif /* EG_ANIM_CMD_FLAG_STREAM_H */
