#include "render/op_target_slots.h"

s32 EgRender_DispatchSlotEntries(s32 unused_param, void *arg_a, EgRenderW6SceneSlotDesc *scene_desc, void *arg_b) {
    s32 i;

    (void)unused_param;

    for (i = 0; i < scene_desc->entry_count; i++) {
        if (EgRender_DispatchEffectSlot(0, 0x68, arg_a, scene_desc, arg_b) == -1) {
            break;
        }
    }

    return -1;
}

void EgRender_ResetActorTaskAndSlots(s32 task_index) {
    EgRenderW6TaskSlotsView *task_view = (EgRenderW6TaskSlotsView *)&g_egmenu_tasks[task_index];
    s32 i;

    for (i = 0; i < 350; i++) {
        s16 slot_id = task_view->slot_ids[i];
        if (slot_id != -1) {
            Entity_ResetSlot((u32)(s32)slot_id);
            task_view->slot_ids[i] = -1;
        }
    }

    Entity_ResetSlot((u32)task_index);
}

void EgRender_ProcessScriptSlots(void) {
    s32 ran_count;
    s32 i;

    EgRender_UpdateCommandOverlay();

    do {
        ran_count = 0;
        for (i = 0; i < 32; i++) {
            EgRenderW6CmdSlotView *slot = (EgRenderW6CmdSlotView *)&g_egrender_command_slots[i];

            if (slot->active != 0U && slot->last_state != g_egequip_default_state_id) {
                slot->last_state = g_egequip_default_state_id;
                EgRender_RunScriptSlot((EgRenderScriptSlot *)slot);
                ran_count++;
            }
        }
    } while (ran_count != 0);

    EgRender_UpdateAnimChannels();
}

s32 EgRender_OpFlushHostChannels(void *unused_ctx, EgRenderHostModeNode *node) {
    s32 i;

    (void)unused_ctx;

    for (i = 0; i < 32; i++) {
        const EgRenderW6StaticHostView *host = (const EgRenderW6StaticHostView *)&g_egboot_static_nodes_220[i];

        if (host->active_ptr != NULL && host->channel_active != 0U) {
            EgWorld_AdvanceChannelFlag(host->channel_index);
        }
    }

    g_egcore_overlay_locked = (s32)node->target_kind;
    node->active = 0;
    return 0;
}

s32 EgRender_OpCopyTargetPos(EgRenderScriptCtx *script_ctx, EgRenderW6Vec3RegOp *node) {
    const EgRenderW6TargetBody *target = (const EgRenderW6TargetBody *)EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);

    script_ctx->float_regs[node->reg_x] = target->pos.x;
    script_ctx->float_regs[node->reg_y] = target->pos.y;
    script_ctx->float_regs[node->reg_z] = target->pos.z;
    node->active = 0;
    return 0;
}

s32 EgRender_OpCopyTargetRot(EgRenderScriptCtx *script_ctx, EgRenderW6Vec3RegOp *node) {
    const EgRenderW6TargetBody *target = (const EgRenderW6TargetBody *)EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);

    script_ctx->float_regs[node->reg_x] = target->rot.x;
    script_ctx->float_regs[node->reg_y] = target->rot.y;
    script_ctx->float_regs[node->reg_z] = target->rot.z;
    node->active = 0;
    return 0;
}

s32 EgRender_OpWrapTargetAngles(void *script_ctx, EgRenderW6Vec3AngleOp *node) {
    EgRenderW6TargetBody *target = (EgRenderW6TargetBody *)EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);

    target->rot.x = EgUtil_WrapAngle(node->x);
    target->rot.y = EgUtil_WrapAngle(node->y);
    target->rot.z = EgUtil_WrapAngle(node->z);
    node->active = 0;
    return 0;
}

s32 EgRender_OpResetTargetMotionAnim(void *script_ctx, EgRenderW6ParamOp *node) {
    void *raw_target = EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);
    struct EgCoreModelUnit *target = raw_target;

    EgCore_SelectModelAnimClip(target, node->param_08);
    node->active = 0;
    return 0;
}

s32 EgRender_OpStepTargetAnimAlt(void *script_ctx, EgRenderW6AnimOp *node) {
    EgRenderW6TargetBody *target = (EgRenderW6TargetBody *)EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);
    s32 remaining = node->remaining_frames;

    if (remaining != -1) {
        remaining -= 1;
        if (remaining < 0) {
            node->active = 0;
            return 0;
        }
        node->remaining_frames = remaining;
    }

    if (node->anim_id == -1) {
        node->anim_id = (s32)target->anim_ctrl->anim_id;
    }

    if (remaining == -1) {
        if (EgField_UpdateEntityAnimAlt((struct EgFieldEntity *)target, node->anim_id, 0) != 0) {
            node->active = 0;
        }
        return 0;
    }

    EgField_UpdateEntityAnimAlt((struct EgFieldEntity *)target, node->anim_id, 1);
    return 0;
}

s32 EgRender_OpStepTargetAnim(void *script_ctx, EgRenderW6AnimOp *node) {
    struct EgFieldEntity *target = (struct EgFieldEntity *)EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);
    s32 remaining = node->remaining_frames;

    if (remaining != -1) {
        remaining -= 1;
        if (remaining < 0) {
            node->active = 0;
            return 0;
        }
        node->remaining_frames = remaining;
        if (remaining != -1) {
            EgField_UpdateEntityAnim(target, node->anim_id, 1);
            return 0;
        }
    }

    if (EgField_UpdateEntityAnim(target, node->anim_id, 0) != 0) {
        node->active = 0;
    }
    return 0;
}

s32 EgRender_OpRemoveAnimChannel(void *script_ctx, EgRenderW6TargetOp *node) {
    void *target = EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);
    s32 i;

    for (i = 0; i < 16; i++) {
        if (g_egrender_anim_channels[i].target != NULL && g_egrender_anim_channels[i].target == target) {
            g_egrender_anim_channels[i].target = NULL;
            break;
        }
    }

    node->active = 0;
    return 0;
}

s32 EgRender_OpSetTargetAlpha(void *script_ctx, EgRenderW6AlphaOp *node) {
    EgRenderW6TargetBody *target = (EgRenderW6TargetBody *)EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);

    target->alpha_13f = node->alpha;
    if (node->alpha != 0U) {
        target->fade_timer = (f32)node->fade_ticks;
    }
    node->active = 0;
    return 0;
}

s32 EgRender_OpSetTargetInactive(void *script_ctx, EgRenderW6ByteOp *node) {
    EgRenderW6TargetBody *target = (EgRenderW6TargetBody *)EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);

    target->inactive_143 = node->value;
    node->active = 0;
    if (target->state_141 == 0U || target->state_141 == 3U) {
        EgRender_ClearObjectSlots((EgRenderObjectSlots *)target);
    }
    return 0;
}

s32 EgRender_OpSetTargetRenderFlag(void *script_ctx, EgRenderW6ByteOp *node) {
    EgRenderW6TargetBody *target = (EgRenderW6TargetBody *)EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);

    if (node->target_kind == 3U) {
        target->lock_motion_211 = node->value;
        node->active = 0;
    } else if (node->target_kind == 4U) {
        target->target_active_1a0 = node->value;
        node->active = 0;
    } else {
        node->active = 0;
    }

    return 0;
}

s32 EgRender_OpSwapTargetHeightRadius(EgRenderScriptCtx *script_ctx, EgRenderW6FloatRegOp *node) {
    EgRenderW6TargetBody *target = (EgRenderW6TargetBody *)EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);

    if (node->target_kind == 3U) {
        script_ctx->float_regs[node->reg_index] = target->height_208;
        target->height_208 = node->value;
    }
    node->active = 0;
    return 0;
}
