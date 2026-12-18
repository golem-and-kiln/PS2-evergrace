#include "anim/cmd_reg_item.h"

s32 EgAnim_CmdOpenDialog(void *ctx, EgAnimW13DialogOp *op) {
    (void)ctx;

    if (op->bgm_id != -1) {
        EgWorld_PlayAreaBgm(op->bgm_id, 0x3FFFU, 0x3FFFU);
    }

    EgAnim_InitStreamDialogBox(
        eganim_w13_u32_as_u8_ptr(op->text_addr),
        (u8)op->param_a,
        (u8)op->param_b,
        (u8)op->param_c,
        0U);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdOpenDialogAndWait(void *ctx, EgAnimW13DialogOp *op) {
    (void)ctx;

    if (op->started == 0) {
        if (op->bgm_id != -1) {
            EgWorld_PlayAreaBgm(op->bgm_id, 0x3FFFU, 0x3FFFU);
        }

        EgAnim_InitStreamDialogBox(
            eganim_w13_u32_as_u8_ptr(op->text_addr),
            (u8)op->param_a,
            (u8)op->param_b,
            (u8)op->param_c,
            0U);
        op->started = 1;
        return 0;
    }

    if ((g_eganim_stream_monitor.flags_00 & 0x4U) != 0U) {
        op->active = 0;
    }

    return 0;
}

s32 EgAnim_CmdCheckSubAreaDigit(void *ctx, EgAnimW13SubAreaOp *op) {
    s32 value;
    s32 mode;

    (void)ctx;
    value = op->value;
    g_egscript_overlay_config.active_10 = (u8)(value % 10);
    mode = op->value / 10;

    if ((mode != 1) || ((s32)g_egscript_overlay_config.mode_flag_11 == mode)) {
        op->active = 0;
    }

    return 0;
}

s32 EgAnim_CmdInitAmbientParticles(void *ctx, EgAnimW13AmbientParticlesOp *op) {
    (void)ctx;

    EgStage_InitAmbientParticles(
        op->count,
        op->max_alpha,
        op->speed_param,
        op->wind_scale,
        op->spawn_prob,
        op->rgba0,
        op->rgba1,
        op->rgba2,
        op->rgba3);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdPlayGsSound(void *ctx, EgAnimW13GsSoundOp *op) {
    s32 voice_handle;
    s32 result;

    (void)ctx;
    voice_handle = g_egscript_gs_packet_table[op->handle_idx];
    if (g_egrender_command_pending != 0) {
        op->active = 0;
        return 0;
    }

    result = EgWorld_PlaySoundEffect(
        voice_handle,
        op->slot,
        op->volume,
        op->pan,
        op->pitch,
        op->flags);
    op->active = 0;
    return result;
}

s32 EgAnim_CmdQueryItemSlotCount(void *ctx, EgAnimW13ItemSlotOp *op) {
    s32 side;
    s32 encoded_id;

    (void)ctx;
    side = op->side;
    if (side == -1) {
        side = (s32)(g_egcore_party_status.flags_00 & 1U);
    }

    encoded_id = op->category * 1000 + op->item_id * 10 + side;
    op->active = 0;
    return EgAi_UpdateSlotEntryCount(encoded_id, 0, 2);
}

s32 EgAnim_CmdSetItemSlotCount(void *ctx, EgAnimW13ItemSlotOp *op) {
    s32 side;
    s32 encoded_id;
    s32 value;

    (void)ctx;
    side = op->side;
    if (side == -1) {
        side = (s32)(g_egcore_party_status.flags_00 & 1U);
    }

    encoded_id = op->category * 1000 + op->item_id * 10 + side;
    value = op->value;
    op->active = 0;
    return EgAi_UpdateSlotEntryCount(encoded_id, value, 0);
}

s32 EgAnim_CmdGiveItemSlot(void *ctx, EgAnimW13ItemSlotOp *op) {
    s32 side;
    s32 encoded_id;

    (void)ctx;
    side = op->side;
    if (side == -1) {
        side = (s32)(g_egcore_party_status.flags_00 & 1U);
    }

    encoded_id = op->category * 1000 + op->item_id * 10 + side;
    op->active = 0;
    EgScript_SetOrIncrementItemSlot(encoded_id);
    return 0;
}

s32 EgAnim_CmdAllocTaskSlot64(void *ctx, EgAnimW13TaskSlotOp *op) {
    EgAnimW13Vec4 vec_a;
    EgAnimW13Vec4 vec_b;

    (void)ctx;
    vec_a.x = op->pos_x;
    vec_a.y = op->pos_y;
    vec_a.z = op->pos_z;
    vec_a.w = 0.0F;
    vec_b.x = op->vel_x;
    vec_b.y = op->vel_y;
    vec_b.z = op->vel_z;
    vec_b.w = 0.0F;

    EgCore_AllocTaskSlot64(
        0,
        &vec_a,
        NULL,
        &vec_b,
        (u8)op->kind,
        (u8)op->flags,
        op->val_18);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdSpawnEffectParticles(void *ctx, EgAnimW13EffectParticlesOp *op) {
    void *target = EgRender_ResolveTarget(op->target_kind, op->target_id, ctx);
    EgAnimW13Vec4 pos;

    pos.x = op->pos_x;
    pos.y = op->pos_y;
    pos.z = op->pos_z;
    pos.w = 1.0F;

    EgRender_SpawnEffectParticles(
        target,
        &pos,
        op->count,
        op->effect_idx,
        op->mode_param,
        op->scale,
        op->param);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdSpawnEmitterTask(void *ctx, EgAnimW13EmitterOp *op) {
    void *target = EgRender_ResolveTarget(op->target_kind, op->target_id, ctx);

    EgRender_SpawnEmitterTask(
        target,
        op->param_a,
        op->param_b,
        op->pos_x,
        op->pos_y,
        op->pos_z,
        op->base_angle,
        op->jitter);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdAtan2fReg(EgAnimW13ScriptCtx *ctx, EgAnimW13FloatBinaryOp *op) {
    ctx->float_regs[op->dst_reg] = atan2f(op->val_a, op->val_b);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdSqrtfReg(EgAnimW13ScriptCtx *ctx, EgAnimW13FloatUnaryOp *op) {
    ctx->float_regs[op->dst_reg] = sqrtf(op->value);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdWrapAngleReg(EgAnimW13ScriptCtx *ctx, EgAnimW13FloatUnaryOp *op) {
    ctx->float_regs[op->dst_reg] = EgUtil_WrapAngle(op->value);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdAngleDiffReg(EgAnimW13ScriptCtx *ctx, EgAnimW13FloatBinaryOp *op) {
    ctx->float_regs[op->dst_reg] = EgUtil_AngleSignedDiff(op->val_a, op->val_b);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdRandFloatReg(EgAnimW13ScriptCtx *ctx, EgAnimW13FloatUnaryOp *op) {
    f32 rand_val = (f32)rand();
    f32 inv_scale = eganim_w13_f32_from_bits(0x30000000U);

    ctx->float_regs[op->dst_reg] = (rand_val * op->value) * inv_scale;
    op->active = 0;
    return 0;
}

void EgAnim_EnqueueTexUpload(u32 src_addr, s16 tbp, s16 dsax, s16 dsay, s16 width, s16 height) {
    s32 count = g_eganim_draw_queue_count;
    EgAnimW13DrawQueueEntry *entry;

    if (count >= 17) {
        return;
    }

    g_eganim_draw_queue_count = count + 1;
    entry = &g_eganim_w7_draw_queue[count];
    entry->src_10 = src_addr;
    entry->mode_00 = 1U;
    entry->tbp_04 = tbp;
    entry->w_08 = dsax;
    entry->h_0a = dsay;
    entry->stride_0c = width;
    entry->lines_0e = height;
}

void EgAnim_EnqueueTexBlit(
    s16 tbp,
    s16 val_06,
    s16 dsax,
    s16 dsay,
    s16 width,
    s16 height,
    s16 src_x,
    s16 src_y) {
    s32 count = g_eganim_draw_queue_count;
    EgAnimW13DrawQueueEntry *entry;

    if (count >= 17) {
        return;
    }

    g_eganim_draw_queue_count = count + 1;
    entry = &g_eganim_w7_draw_queue[count];
    entry->s16_pair.val_12 = src_y;
    entry->mode_00 = 2U;
    entry->tbp_04 = tbp;
    entry->val_06 = val_06;
    entry->w_08 = dsax;
    entry->h_0a = dsay;
    entry->stride_0c = width;
    entry->lines_0e = height;
    entry->s16_pair.val_10 = src_x;
}

void EgAnim_UpdateCommandWaitFade(EgAnimW13CommandWaitWidget *widget) {
    if (widget->body.fade_active_08 == 0) {
        return;
    }

    if (widget->body.sub_task != NULL) {
        widget->body.sub_task->done_flag = 1U;
    }

    EgWorld_StartFadeOut(widget->body.panel);
    widget->header.callback = eganim_w13_dismiss_callback_ptr();
}
