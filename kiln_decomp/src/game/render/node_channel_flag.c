#include "common.h"
#include "render/node_channel_flag.h"

s32 EgRender_PollAnimChannelStop(void *ctx, EgRenderTargetLookupNode *lookup_node) {
    void *resolved_target = EgRender_ResolveTarget(lookup_node->target_kind, lookup_node->target_id, ctx);
    s32 i;

    for (i = 0; i < 16; i++) {
        if (g_egrender_anim_channels[i].target != NULL && g_egrender_anim_channels[i].target == resolved_target) {
            break;
        }
    }
    if (i < 16 && g_egrender_anim_channels[i].looping == 0) {
        lookup_node->active = 0;
    }
    return 0;
}

s32 EgRender_UpdateMaskFlagNode(void *unused_ctx, EgRenderMaskOpNode *mask_node) {
    (void)unused_ctx;

    if (mask_node->enable == 1) {
        if (mask_node->bit_index == 0) {
            g_egboot_active_layer_mask = 0xFFFFFFFFU;
        } else {
            g_egboot_active_layer_mask |= 1U << (mask_node->bit_index - 1U);
        }
    } else if (mask_node->enable == 0) {
        if (mask_node->bit_index == 0) {
            g_egboot_active_layer_mask = 0;
        } else {
            g_egboot_active_layer_mask &= ~(1U << (mask_node->bit_index - 1U));
        }
    }

    g_egboot_scene_dirty_flag = 1;
    EgBoot_UpdateSceneNodeVisibility();
    mask_node->active = 0;
    return 0;
}

s32 EgRender_CompareTargetFacing(void *ctx, EgRenderTargetPairNode *pair_node) {
    EgRenderFacingTarget *primary_target = EgRender_ResolveTarget(pair_node->first_kind, pair_node->first_id, ctx);
    void *secondary_target = EgRender_ResolveTarget(pair_node->second_kind, pair_node->second_id, ctx);
    s32 match_state = 0;

    if (pair_node->first_kind == 0 || pair_node->first_kind == 3) {
        if (primary_target->target_ptr == secondary_target) {
            if (primary_target->yaw_04 == primary_target->yaw_1A4) {
                match_state = 2;
            } else {
                match_state = 1;
            }
        }
    }

    pair_node->active = 0;
    return match_state;
}

s32 EgRender_ReadBoneTransformNode(EgRenderScriptCtx *script_ctx, EgRenderBoneTransformNode *bone_node) {
    EgRenderModelTarget *model_target = EgRender_ResolveTarget(bone_node->target_kind, bone_node->target_id, script_ctx);
    EgRenderBoneEntry *bone_entry = &model_target->model_header->bones[bone_node->bone_index];
    EgRenderVec4f bone_pos;
    EgRenderVec4f bone_rot;

    EgField_ComputeBoneWorldTransform(model_target, bone_entry->joint_id, &bone_pos, &bone_rot);
    script_ctx->float_regs[bone_node->reg_indices[0]] = bone_pos.x;
    script_ctx->float_regs[bone_node->reg_indices[1]] = bone_pos.y;
    script_ctx->float_regs[bone_node->reg_indices[2]] = bone_pos.z;
    script_ctx->float_regs[bone_node->reg_indices[3]] = bone_rot.x;
    script_ctx->float_regs[bone_node->reg_indices[4]] = bone_rot.y;
    script_ctx->float_regs[bone_node->reg_indices[5]] = bone_rot.z;
    bone_node->active = 0;
    return 0;
}

s32 EgRender_QueueChannelAnimNode(void *ctx, EgRenderAnimQueueNode *queue_node) {
    void *resolved_target = EgRender_ResolveTarget(queue_node->target_kind, queue_node->target_id, ctx);
    s32 i;

    for (i = 0; i < 16; i++) {
        if (g_egrender_anim_channels[i].target != NULL && g_egrender_anim_channels[i].target == resolved_target) {
            break;
        }
    }

    if (queue_node->queue_slot == 0) {
        if (i < 16) {
            g_egrender_anim_channels[i].current_anim = (s8)queue_node->anim_id;
        }
        EgCore_SelectModelAnimClip(resolved_target, queue_node->anim_id);
    } else if (i < 16) {
        g_egrender_anim_channels[i].queue[queue_node->queue_slot - 1] = (s8)queue_node->anim_id;
    }

    if (i < 16) {
        g_egrender_anim_channels[i].looping = 0;
    }
    queue_node->active = 0;
    return 0;
}

s32 EgRender_SetHostSkipFlagNode(void *unused_ctx, EgRenderHostModeNode *mode_node) {
    s32 i;

    (void)unused_ctx;

    if (mode_node->target_kind == 2) {
        for (i = 0; i < g_egboot_entity_b_count; i++) {
            if (g_egboot_entity_b_list[i].target_id == mode_node->target_id) {
                g_egboot_entity_b_list[i].skip_flag = (u8)mode_node->mode_value;
            }
        }
    } else if (mode_node->target_kind == 3) {
        for (i = 0; i < 32; i++) {
            if (g_egboot_static_nodes_220[i].active_ptr != NULL &&
                g_egboot_static_nodes_220[i].target_id == mode_node->target_id) {
                g_egboot_static_nodes_220[i].skip_flag = (u8)mode_node->mode_value;
                EgRender_ClearObjectSlots(&g_egboot_static_nodes_220[i]);
            }
        }
    }

    mode_node->active = 0;
    return 0;
}

s32 EgRender_TeleportTargetNode(void *ctx, EgRenderTargetWarpNode *warp_node) {
    EgRenderWarpTarget *warp_target = EgRender_ResolveTarget(warp_node->target_kind, warp_node->target_id, ctx);

    warp_target->pos.x = warp_node->pos_x;
    warp_target->pos.y = warp_node->pos_y;
    warp_target->pos.z = warp_node->pos_z;
    warp_target->prev_pos = warp_target->pos;

    switch (warp_target->entity_kind) {
        case 0:
            EgBoot_MarkSceneNodesDirty();
            EgField_ProcessActorCollision(warp_target);
            EgBoot_UpdateSceneNodeVisibility();
            break;
        case 3:
            EgBoot_MarkSceneNodesDirty();
            EgField_UpdateAndResolveCollisions(warp_target, warp_target->sub_state_1A0, warp_target->height_208, warp_target->radius_204);
            EgBoot_UpdateSceneNodeVisibility();
            break;
        case 4:
            EgBoot_MarkSceneNodesDirty();
            EgField_ResolveActorCollisions(warp_target, warp_target->sub_state_160, 200.0f, 200.0f);
            EgBoot_UpdateSceneNodeVisibility();
            break;
        default:
            break;
    }

    warp_node->active = 0;
    return 0;
}

s32 EgRender_StepDynamicStaticYaw(void *unused_ctx, EgRenderYawAnimNode *yaw_anim_node) {
    s32 i;

    (void)unused_ctx;

    yaw_anim_node->remaining_frames -= 1;
    if (yaw_anim_node->remaining_frames < 0) {
        yaw_anim_node->active = 0;
        return 0;
    }

    if (yaw_anim_node->target_kind == 2) {
        for (i = 0; i < g_egboot_entity_b_count; i++) {
            if (g_egboot_entity_b_list[i].target_id == yaw_anim_node->target_id) {
                g_egboot_entity_b_list[i].yaw = EgUtil_WrapAngle(g_egboot_entity_b_list[i].yaw + yaw_anim_node->delta_yaw);
            }
        }
    } else if (yaw_anim_node->target_kind == 3) {
        for (i = 0; i < 32; i++) {
            if (g_egboot_static_nodes_220[i].active_ptr != NULL &&
                g_egboot_static_nodes_220[i].target_id == yaw_anim_node->target_id) {
                g_egboot_static_nodes_220[i].yaw = EgUtil_WrapAngle(g_egboot_static_nodes_220[i].yaw + yaw_anim_node->delta_yaw);
            }
        }
    }

    return 0;
}

s32 EgRender_StepDynamicStaticYawAnim(void *unused_ctx, EgRenderYawAnimNode *yaw_anim_node) {
    s32 i;

    (void)unused_ctx;

    yaw_anim_node->remaining_frames -= 1;
    if (yaw_anim_node->remaining_frames < 0) {
        yaw_anim_node->active = 0;
        return 0;
    }

    if (yaw_anim_node->target_kind == 2) {
        for (i = 0; i < g_egboot_entity_b_count; i++) {
            if (g_egboot_entity_b_list[i].target_id == yaw_anim_node->target_id) {
                g_egboot_entity_b_list[i].yaw = EgUtil_WrapAngle(g_egboot_entity_b_list[i].yaw + yaw_anim_node->delta_yaw);
                if (yaw_anim_node->remaining_frames == -1) {
                    if (EgField_UpdateEntityAnimAlt(&g_egboot_entity_b_list[i], yaw_anim_node->anim_id, 0) != 0) {
                        yaw_anim_node->active = 0;
                    }
                } else {
                    EgField_UpdateEntityAnimAlt(&g_egboot_entity_b_list[i], yaw_anim_node->anim_id, 1);
                }
            }
        }
    } else if (yaw_anim_node->target_kind == 3) {
        for (i = 0; i < 32; i++) {
            if (g_egboot_static_nodes_220[i].active_ptr != NULL &&
                g_egboot_static_nodes_220[i].target_id == yaw_anim_node->target_id) {
                g_egboot_static_nodes_220[i].yaw = EgUtil_WrapAngle(g_egboot_static_nodes_220[i].yaw + yaw_anim_node->delta_yaw);
                if (yaw_anim_node->remaining_frames == -1) {
                    if (EgField_UpdateEntityAnimAlt(&g_egboot_static_nodes_220[i], yaw_anim_node->anim_id, 0) != 0) {
                        yaw_anim_node->active = 0;
                    }
                } else {
                    EgField_UpdateEntityAnimAlt(&g_egboot_static_nodes_220[i], yaw_anim_node->anim_id, 1);
                }
            }
        }
    }

    return 0;
}
