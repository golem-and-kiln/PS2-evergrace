#include "anim/cmd_flag_stream.h"

s32 EgAnim_CmdSinfReg(EgAnimW15ScriptCtx *ctx, EgAnimW15FloatUnaryOp *op) {
    ctx->float_regs[op->dst_reg] = sinf(op->value);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdCosfReg(EgAnimW15ScriptCtx *ctx, EgAnimW15FloatUnaryOp *op) {
    ctx->float_regs[op->dst_reg] = CRT__cosf(op->value);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdConsumeSpawnSlotFlag(void *ctx, EgAnimW15WordOp *op) {
    s32 result = 0;

    (void)ctx;
    if (g_egfield_spawn_slots_c[g_egequip_global_action_mode] == 1U) {
        if (g_egworld_slot_value_09 == 1) {
            result = 1;
        }
    }

    op->active = 0;
    g_egworld_slot_value_09 = 0;
    return result;
}

s32 EgAnim_CmdConsumeSlotActionCharge(void *ctx, EgAnimW15SlotActionOp *op) {
    s32 slot_group = op->slot_group;
    s32 slot_number = op->slot_number;
    s32 action_id = op->action_id;

    (void)ctx;
    if (slot_group == -1) {
        slot_group = (s32)(g_egcore_party_status.flags_00 & 1U);
    }

    op->active = 0;
    return EgScript_ConsumeSlotActionCharge(slot_group, slot_number, action_id);
}

s32 EgAnim_CmdSetFlagTableBit(void *ctx, EgAnimW15FlagBitOp *op) {
    (void)ctx;
    FlagTable_SetBit(op->group_index, op->bit_index, op->enabled);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdSetVoiceChannelParam(void *ctx, EgAnimW15ChannelParamOp *op) {
    (void)ctx;
    func_001A8840(op->channel, op->value);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdSetActorSlotMaskFloat(void *ctx, EgAnimW15SlotMaskFloatOp *op) {
    (void)ctx;
    g_egactor_slot_masks_b[op->group_index][op->entry_index] = op->value;
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdEnqueuePendingWorldEntry(void *ctx, EgAnimW15PendingWorldOp *op) {
    (void)ctx;
    EgWorld_EnqueuePendingEntry((u8)op->kind, (s16)op->param);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdReleaseVoiceChannel(void *ctx, EgAnimW15ChannelOp *op) {
    (void)ctx;
    EgWorld_ReleaseChannelSlot(op->channel);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdSetVoiceChannelFlagBit5(void *ctx, EgAnimW15ChannelOp *op) {
    (void)ctx;
    EgWorld_SetChannelFlagBit5(op->channel);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdSetSoundModeFlag(void *ctx, EgAnimW15WordOp *op) {
    (void)ctx;
    EgWorld_SetSoundModeFlag(op->value);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdResetStageVisualState(void *ctx, EgAnimW15WordOp *op) {
    (void)ctx;
    EgField_ResetStageVisualState();
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdPollStageFlag02(void *ctx, EgAnimW15WordOp *op) {
    (void)ctx;
    if (op->value == 0) {
        op->active = 0;
        return (s32)g_egfield_stage_work_b.flag_02;
    }

    if (g_egfield_stage_work_b.flag_02 != 0U) {
        op->active = 0;
    }

    return 0;
}

s32 EgAnim_CmdApplyStatusTimerMask(void *ctx, EgAnimW15U32Op *op) {
    (void)ctx;
    EgAnim_ApplyStatusTimerMask(op->value);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdTestFrameModulus(void *ctx, EgAnimW15U32Op *op) {
    u32 divisor = op->value;

    (void)ctx;
    op->active = 0;
    if (divisor == 0U) {
        return (s32)g_egequip_default_state_id;
    }

    return ((g_egequip_default_state_id % divisor) != 0U) ? 1 : 0;
}

s32 EgAnim_CmdSetPrimaryCrestFlag(void *ctx, EgAnimW15WordOp *op) {
    (void)ctx;
    EgEquip_SetPrimaryCrestFlag(op->value);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdSetEnvCamPos(void *ctx, EgAnimW15Vec3Op *op) {
    (void)ctx;
    op->active = 0;
    g_egfield_env_matrices.cam_pos.x = op->x;
    g_egfield_env_matrices.cam_pos.y = op->y;
    g_egfield_env_matrices.cam_pos.z = op->z;
    return 0;
}

s32 EgAnim_CmdSetEnvCamRot(void *ctx, EgAnimW15Vec3Op *op) {
    (void)ctx;
    op->active = 0;
    g_egfield_env_matrices.pitch = op->x;
    g_egfield_env_matrices.yaw = op->y;
    g_egfield_env_matrices.roll = op->z;
    return 0;
}

s32 EgAnim_CmdGetSlotByte04(void *ctx, EgAnimW15SlotQueryOp *op) {
    s32 slot_group = op->slot_group;
    s32 slot_number = op->slot_number;

    (void)ctx;
    op->active = 0;
    return EgScript_GetOrSetSlotByte04(slot_group, slot_number, 5);
}

s32 EgAnim_CmdRebuildPlayerRenderSlots(void *ctx, EgAnimW15WordOp *op) {
    (void)ctx;
    EgField_RebuildAllPlayerRenderSlots();
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdStopAllEmitterSlots(void *ctx, EgAnimW15WordOp *op) {
    (void)ctx;
    EgRender_StopAllEmitterSlots();
    op->active = 0;
    return 0;
}

void EgAnim_StartBgTexStreamLoad(s32 layer_idx) {
    u32 dst_addr = eganim_w15_ptr_to_u32(g_eganim_bg_tex_arena);

    if (layer_idx != 0) {
        dst_addr += 0x000A0540U;
    }

    EgUtil_StartCdRead(10, dst_addr, (u32)(layer_idx * 0x150 + 0xC10), 0x150U);
}

s32 EgAnim_CmdGetFlagTableBit(void *ctx, EgAnimW15FlagBitOp *op) {
    s32 group_index = op->group_index;
    s32 bit_index = op->bit_index;

    (void)ctx;
    op->active = 0;
    return FlagTable_GetBit(group_index, bit_index);
}

s32 EgAnim_PollTexSlotsStream(void) {
    return EgUtil_PollCdStream(0);
}

s32 EgAnim_PollBgTexStream(void) {
    return EgUtil_PollCdStream(0);
}

void EgAnim_StartTexSlotsStreamLoad(void) {
    EgUtil_StartCdRead(10, eganim_w15_ptr_to_u32(g_eganim_tex_slots), 0x800U, 0x410U);
}

s32 EgAnim_CmdGetDefaultArea(void *ctx, EgAnimW15WordOp *op) {
    (void)ctx;
    op->active = 0;
    return g_eganim_default_area;
}

void EgAnim_StepStreamMonitor(void) {
    EgAnim_UpdateStreamMonitor();
}

void EgAnim_ResetDrawQueueCount(void) {
    g_eganim_draw_queue_count = 0;
}
