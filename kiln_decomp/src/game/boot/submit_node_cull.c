#include "common.h"
#include "boot/submit_node_cull.h"

static void EgBoot_MulMatrix4x4(EgBootW5Matrix4x4 *dst, const EgBootW5Matrix4x4 *lhs, const EgBootW5Matrix4x4 *rhs) {
    s32 col;

    for (col = 0; col < 4; col++) {
        f32 rhs_x = rhs->cols[col].x;
        f32 rhs_y = rhs->cols[col].y;
        f32 rhs_z = rhs->cols[col].z;
        f32 rhs_w = rhs->cols[col].w;

        dst->cols[col].x = (lhs->cols[0].x * rhs_x) + (lhs->cols[1].x * rhs_y) + (lhs->cols[2].x * rhs_z) + (lhs->cols[3].x * rhs_w);
        dst->cols[col].y = (lhs->cols[0].y * rhs_x) + (lhs->cols[1].y * rhs_y) + (lhs->cols[2].y * rhs_z) + (lhs->cols[3].y * rhs_w);
        dst->cols[col].z = (lhs->cols[0].z * rhs_x) + (lhs->cols[1].z * rhs_y) + (lhs->cols[2].z * rhs_z) + (lhs->cols[3].z * rhs_w);
        dst->cols[col].w = (lhs->cols[0].w * rhs_x) + (lhs->cols[1].w * rhs_y) + (lhs->cols[2].w * rhs_z) + (lhs->cols[3].w * rhs_w);
    }
}

static void EgBoot_FinishFrameSync(void) {
    EgWorld_UpdateSoundChannels();
    g_egequip_default_state_id += 1;
    sceGsSyncPath(0, 0);
    FlushCache(0);
    while ((EGBOOT_DMAC_GIF_CHCR->chcr & EGBOOT_DMAC_CHCR_ACTIVE) != 0U) {
    }
}

static void EgBoot_ComputeFrustumCone(
    EgBootFrustumCone *cone,
    f32 pitch_limit,
    f32 fov_base,
    f32 back_offset) {
    f32 pitch = g_egfield_env_matrices.pitch;
    f32 abs_pitch = (pitch > 0.0f) ? pitch : -pitch;
    f32 half_fov = abs_pitch + fov_base;
    f32 yaw = g_egfield_env_matrices.yaw;

    cone->enable_cone_cull = (abs_pitch <= pitch_limit) ? 1 : 0;
    cone->origin_x = g_egfield_env_matrices.view.camera_pos.x - (sinf(yaw) * back_offset);
    cone->origin_z = g_egfield_env_matrices.view.camera_pos.z - (CRT__cosf(yaw) * back_offset);
    cone->left_sin = sinf(yaw - half_fov);
    cone->left_cos = CRT__cosf(yaw - half_fov);
    cone->right_sin = sinf(yaw + half_fov);
    cone->right_cos = CRT__cosf(yaw + half_fov);
}

static s32 EgBoot_IsNodeInsideFrustum(const EgBootRenderEntityCommon *node, const EgBootFrustumCone *cone) {
    f32 delta_x = node->pos.x - g_egfield_env_matrices.view.camera_pos.x;
    f32 delta_y = node->pos.y - g_egfield_env_matrices.view.camera_pos.y;
    f32 delta_z = node->pos.z - g_egfield_env_matrices.view.camera_pos.z;
    f32 draw_dist = g_egboot_cull_draw_distance;

    if (delta_x < 0.0f) {
        delta_x = -delta_x;
    }
    if (delta_y < 0.0f) {
        delta_y = -delta_y;
    }
    if (delta_z < 0.0f) {
        delta_z = -delta_z;
    }

    if ((draw_dist < delta_x) || (draw_dist < delta_y) || (draw_dist < delta_z)) {
        return 0;
    }

    if (cone->enable_cone_cull != 0) {
        f32 rel_x = node->pos.x - cone->origin_x;
        f32 rel_z = node->pos.z - cone->origin_z;

        if ((cone->left_cos * rel_x) < (cone->left_sin * rel_z)) {
            return 0;
        }
        if ((cone->right_sin * rel_z) < (cone->right_cos * rel_x)) {
            return 0;
        }
    }

    return 1;
}

static void EgBoot_SubmitCulledNode(
    EgBootRenderEntityCommon *node,
    f32 depth_scale,
    s32 check_split_flag,
    s32 use_flag_133) {
    s32 ot_bucket;
    s32 use_table_b;

    if (node->skel_meta->cull_box != NULL) {
        if (EgField_IsCullBoxVisible(node->skel_meta->cull_box) == 0) {
            return;
        }
    }

    node->vis_stage += 1;
    EgCore_CollectTaskSlotContacts(node, node->user_data);

    ot_bucket = (s32)(node->model_view_matrix.cols[3].z / depth_scale) + 2;
    node->ot_bucket = ot_bucket;
    if ((ot_bucket < EGBOOT_OT_MIN_BUCKET) || (ot_bucket >= EGBOOT_OT_MAX_BUCKET)) {
        node->vis_stage = 0;
        return;
    }

    if ((check_split_flag != 0) && (ot_bucket < EGBOOT_OT_SPLIT_BUCKET)) {
        if (node->skel_meta->flags_24->split_ot_bucket_13b != 0U) {
            node->ot_split_mode_13e = 1U;
        }
    }

    node->cb_124 = EgBoot_TransformProjectClipVerts;
    node->cb_128 = NULL;
    node->cb_12c = EgBoot_LightClampVerts;
    node->cb_130 = EgBoot_SubmitMeshGifTextured;

    use_table_b = 0;
    if (node->ot_list_flag != 0U) {
        use_table_b = 1;
    } else if (use_flag_133 != 0) {
        if (node->skel_meta->flags_24->alt_ot_table_b_133 != 0U) {
            use_table_b = 1;
        }
    } else if ((node->skel_meta->flags_24 != NULL) && (node->skel_meta->flags_24->force_ot_table_b_1a != 0U)) {
        use_table_b = 1;
    }

    if (use_table_b != 0) {
        node->ot_next = g_egboot_slot_id_table_b[ot_bucket];
        g_egboot_slot_id_table_b[ot_bucket] = node;
    } else {
        node->ot_next = g_egboot_slot_id_table_a[ot_bucket];
        g_egboot_slot_id_table_a[ot_bucket] = node;
    }
}

void EgBoot_UpdateViewScreenMatrices(s32 use_shake_offset) {
    if (use_shake_offset == 0) {
        sceVu0ViewScreenMatrix(
            &g_egfield_proj_basis_a,
            g_eganim_shared_scalar,
            1.0f,
            g_egboot_aspect_y_a,
            EGBOOT_SCREEN_CENTER_XY,
            EGBOOT_SCREEN_CENTER_XY,
            EGBOOT_VIEW_ZMIN,
            g_egboot_zmax_a,
            EGBOOT_VIEW_NEARZ,
            EGBOOT_VIEW_FARZ);
        sceVu0ViewScreenMatrix(
            &g_egfield_proj_basis_b,
            g_eganim_shared_scalar,
            1.0f,
            g_egboot_aspect_y_a,
            EGBOOT_SCREEN_CENTER_XY,
            EGBOOT_SCREEN_CENTER_XY,
            0.0f,
            g_egboot_zmax_b,
            EGBOOT_VIEW_NEARZ,
            EGBOOT_VIEW_FARZ);
    } else {
        f32 offset_x = g_egboot_screen_offset_x + EGBOOT_SCREEN_CENTER_XY;
        f32 offset_y = g_egboot_screen_offset_y + EGBOOT_SCREEN_CENTER_XY;

        sceVu0ViewScreenMatrix(
            &g_egfield_proj_basis_a,
            g_eganim_shared_scalar,
            1.0f,
            g_egboot_aspect_y_b,
            offset_x,
            offset_y,
            EGBOOT_VIEW_ZMIN,
            g_egboot_zmax_c,
            EGBOOT_VIEW_NEARZ,
            EGBOOT_VIEW_FARZ);
        sceVu0ViewScreenMatrix(
            &g_egfield_proj_basis_b,
            g_eganim_shared_scalar,
            1.0f,
            g_egboot_aspect_y_b,
            offset_x,
            offset_y,
            0.0f,
            g_egboot_zmax_d,
            EGBOOT_VIEW_NEARZ,
            EGBOOT_VIEW_FARZ);
        g_egboot_screen_offset_x = 0.0f;
        g_egboot_screen_offset_y = 0.0f;
    }
}

s32 EgBoot_RunLoadOrExitMenu(void) {
    g_egcombat_submenu.mode_391 = 5U;
    g_eganim_subsys_request = 0U;
    g_egcombat_submenu.confirm_lock_4ea = 0U;
    g_egcombat_submenu.load_menu_flag_3fa = 0U;
    g_egrender_active_command_id = 0;
    EgRender_ResetCommandSlots();
    EgAnim_InitDefaultStreamLayout();
    EgAnim_SetFrameLimit(0x50);
    EgAnim_InitStreamDialogBox(g_egboot_load_exit_prompt, 0, 0, 0, 1);

    for (;;) {
        EgBoot_SyncAndSwapDisplayBuffers(0);
        EgWorld_PollPadInputsAndSyncSlots();
        EgAnim_StepStreamMonitor();
        if ((g_eganim_stream_monitor.state_46 == 0) && (g_eganim_stream_monitor.timer_3a == 0)) {
            break;
        }
        EgBoot_DrawCenterFadeOverlay(0, 0, 0);
        EgAnim_RenderStreamOverlay();
        EgBoot_FinishFrameSync();
    }

    EgAnim_SetFrameLimit(-1);
    if (g_eganim_stream_monitor.exit_flag_25 != 1U) {
        s32 keep_running = 1;

        EgBoot_UploadGsTexture(g_egboot_tex_data_ptr, 0x1E40, 0, 0, 0x700, 0x20, 0);
        EgAnim_ResetDrawQueueCount();
        EgBoot_SyncAndSwapDisplayBuffers(0);

        while (keep_running != 0) {
            s32 palette_slot;

            EgWorld_PollPadInputsAndSyncSlots();
            EgBoot_DrawCenterFadeOverlay(0, 0, 0);
            palette_slot = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
            g_egcore_gif_cursor = palette_slot;
            EgCore_EmitDmaAaLine(0x64, 0x18A, 0x1B8, 0x20, 0x40, g_egcore_hud_overlay.height_04, 4);
            EgCore_FlushGifPacket(0x14);
            EgCombat_UpdateLoadMenuOverlay(&g_egcombat_submenu);

            if (g_egcombat_submenu.mode_391 == 0xEU) {
                keep_running = 0;
                g_egscript_overlay_config.active_10 = 0U;
                g_eganim_scene_slot = (s32)(g_egcore_party_status & 1U);
            } else if (g_egcombat_submenu.mode_391 == 0U) {
                keep_running = 0;
                g_eganim_stream_monitor.exit_flag_25 = 1U;
            }

            EgBoot_FinishFrameSync();
            EgBoot_SyncAndSwapDisplayBuffers(0);
        }

        EgBoot_FlushRenderPasses(0, 0, 0);
        EgWorld_FlushFadeOutChannels();
    }

    return (s32)g_eganim_stream_monitor.exit_flag_25;
}

void EgBoot_RunMemoryCardBootCheck(void) {
    s32 status_arg = g_egboot_boot_status_arg;
    s32 mc_status_0;
    s32 mc_status_1;
    s32 mc_extra;
    s32 msg_indices[2];
    s32 remaining_prompts;
    s32 prompt_step = 0;
    s32 pad_result;
    char msg_buffers[5][128];

    EgBoot_FlushRenderPasses(0, 0, 0);
    EgUtil_StartCdRead(1, status_arg, 0xAD0, 0x110);
    EgUtil_PollCdStream(1);

    mc_status_0 = EgScript_CalcSlotGroupCompletionPercent(0);
    mc_status_1 = EgScript_CalcSlotGroupCompletionPercent(1);
    mc_extra = EgScript_CalcFlagCompletionPercent();

    if (((mc_status_0 + mc_status_1) < 0xC8) && (mc_extra < 0x64)) {
        remaining_prompts = 1;
        msg_indices[0] = 0;
    } else {
        remaining_prompts = 2;
        msg_indices[0] = ((mc_status_0 + mc_status_1) < 0xC8) ? 1 : 3;
        msg_indices[1] = (mc_extra < 0x64) ? 2 : 4;
    }

    sprintf(msg_buffers[0], g_egboot_diag_fmt_0, mc_status_0, mc_status_1, mc_extra);
    sprintf(msg_buffers[1], g_egboot_diag_fmt_1, mc_status_0, mc_status_1);
    sprintf(msg_buffers[2], g_egboot_diag_fmt_2, mc_extra);
    sprintf(msg_buffers[3], "%s", g_egboot_diag_fmt_3);
    sprintf(msg_buffers[4], "%s", g_egboot_diag_fmt_4);

    g_egrender_active_command_id = 0;
    EgRender_ResetCommandSlots();
    remaining_prompts -= 1;

    while (remaining_prompts != -1) {
        s32 saved_remaining = remaining_prompts - 1;
        s32 active_msg_id = msg_indices[prompt_step];
        s32 wait_done = 0;

        EgAnim_InitDefaultStreamLayout();
        EgAnim_SetFrameLimit(0x50);
        g_eganim_stream_monitor.active_0f = 1U;
        g_eganim_stream_monitor.flags_00 |= 0x40U;
        EgAnim_InitStreamDialogBox(msg_buffers[active_msg_id], 0, 3, 0, 1);
        prompt_step += 1;
        pad_result = 0;

        for (;;) {
            EgBoot_SyncAndSwapDisplayBuffers(0);
            EgWorld_PollPadInputsAndSyncSlots();

            if (pad_result == 0x80) {
                EgAnim_StepStreamMonitor();
                if ((g_eganim_stream_monitor.state_46 == 0) && (g_eganim_stream_monitor.timer_3a == 0)) {
                    wait_done = 1;
                }
            }

            if (wait_done == 0) {
                Math_StepTowardS32(0x80, &pad_result, 8);
            } else if (Math_StepTowardS32(0, &pad_result, 8) == -1) {
                break;
            }

            EgBoot_DrawCenterFadeOverlay(0, 0, 0);
            if (active_msg_id == 3) {
                EgBoot_DrawFullscreenTextureQuad(0, status_arg, pad_result);
            } else if (active_msg_id == 4) {
                EgBoot_DrawFullscreenTextureQuad(1, status_arg + 0x40420, pad_result);
            }

            EgAnim_RenderStreamOverlay();
            EgBoot_FinishFrameSync();
        }

        remaining_prompts = saved_remaining;
    }

    g_eganim_stream_monitor.active_0f = 0U;
    g_eganim_stream_monitor.flags_00 &= ~0x40U;
    EgAnim_SetFrameLimit(-1);
    EgBoot_FlushRenderPasses(0, 0, 0);
    EgWorld_FlushFadeOutChannels();
}

void EgBoot_CullAndSubmitDynamicNodes220(void) {
    EgBootFrustumCone cone;
    s32 idx;

    EgBoot_ComputeFrustumCone(
        &cone,
        g_egboot_cull_pitch_limit_220,
        g_egboot_cull_fov_base_220,
        g_egboot_cull_back_offset_220);

    for (idx = 0; idx < EGBOOT_ENTITY_COUNT_220; idx++) {
        EgBootRenderEntity220 *entity = &g_egboot_static_nodes_220[idx];
        EgBootRenderEntityCommon *node = &entity->base;

        node->vis_stage = 0U;
        node->needs_subdiv_144 = 0U;
        node->ot_split_mode_13e = 0U;
        if (node->skel_meta == NULL) {
            continue;
        }
        if ((node->culled_flag_142 != 0U) || (node->inactive_flag != 0U)) {
            continue;
        }
        if (g_egcore_overlay_locked != 0) {
            if ((entity->signed_flag_212 == 0) || (entity->active_flag_1f0 == 0U)) {
                continue;
            }
        }
        if (EgBoot_IsNodeInsideFrustum(node, &cone) == 0) {
            continue;
        }

        node->vis_stage = 1U;
        EgBoot_UpdateNodeTransformFlip(node);
        EgBoot_SubmitCulledNode(node, g_egboot_ot_depth_scale_220, 1, 1);
    }
}

void EgBoot_CullAndSubmitStaticNodes1B0(void) {
    EgBootFrustumCone cone;
    s32 idx;

    EgBoot_ComputeFrustumCone(
        &cone,
        g_egboot_cull_pitch_limit_1b0,
        g_egboot_cull_fov_base_1b0,
        g_egboot_cull_back_offset_1b0);

    for (idx = 0; idx < EGBOOT_ENTITY_COUNT_1B0; idx++) {
        EgBootRenderEntityCommon *node = &g_egboot_static_nodes_1b0[idx];

        node->vis_stage = 0U;
        if (node->skel_meta == NULL) {
            continue;
        }
        if ((node->culled_flag_142 != 0U) || (node->inactive_flag != 0U)) {
            continue;
        }
        if (EgBoot_IsNodeInsideFrustum(node, &cone) == 0) {
            continue;
        }

        node->vis_stage = 1U;
        EgBoot_UpdateNodeTransformModeB(node);
        EgBoot_SubmitCulledNode(node, g_egboot_ot_depth_scale_1b0, 0, 0);
    }
}

void EgBoot_CullAndSubmitEntityNodes250(void) {
    EgBootFrustumCone cone;
    s32 idx;

    EgBoot_ComputeFrustumCone(
        &cone,
        g_egboot_cull_pitch_limit_250,
        g_egboot_cull_fov_base_250,
        g_egboot_cull_back_offset_250);

    for (idx = 0; idx < EGBOOT_ENTITY_COUNT_250; idx++) {
        EgBootRenderEntityCommon *node = &g_egrender_effect_slots[idx].base;

        node->vis_stage = 0U;
        node->needs_subdiv_144 = 0U;
        node->ot_split_mode_13e = 0U;
        if (node->skel_meta == NULL) {
            continue;
        }
        if ((node->culled_flag_142 != 0U) || (node->inactive_flag != 0U)) {
            continue;
        }
        if (EgBoot_IsNodeInsideFrustum(node, &cone) == 0) {
            continue;
        }

        node->vis_stage = 1U;
        EgBoot_UpdateNodeTransformYawOffset(node);
        EgBoot_SubmitCulledNode(node, g_egboot_ot_depth_scale_250, 1, 1);
    }
}

void EgBoot_UpdateNodeSkeleton(EgBootSkelNode *node) {
    EgBootSkelHeader *skel_header = node->skel_meta->header;
    EgBootBone *bones = node->bone_table->bones;
    s32 bone_idx;
    s32 chain_idx;
    s32 chain_count;

    for (bone_idx = 0; bone_idx < (s32)skel_header->bone_count; bone_idx++) {
        EgBootBone *bone = &bones[bone_idx];

        sceVu0RotMatrixX(&bone->local_matrix, &g_egfield_identity_matrix, EgUtil_WrapAngle(bone->rot.x));
        sceVu0RotMatrixZ(&bone->local_matrix, &bone->local_matrix, EgUtil_WrapAngle(bone->rot.z));
        sceVu0RotMatrixY(&bone->local_matrix, &bone->local_matrix, EgUtil_WrapAngle(bone->rot.y));
        sceVu0TransMatrix(&bone->local_matrix, &bone->local_matrix, &bone->pos);
    }

    chain_count = (s32)(*skel_header->chain_count_ptr);
    for (chain_idx = 0; chain_idx < chain_count; chain_idx++) {
        EgBootBone *cur_bone = &bones[chain_idx];

        for (;;) {
            EgBootBone *child_bone = cur_bone->first_child;
            u8 next_idx;

            while (child_bone != NULL) {
                EgBoot_MulMatrix4x4(&child_bone->local_matrix, &cur_bone->local_matrix, &child_bone->local_matrix);
                child_bone = child_bone->next_sibling;
            }

            next_idx = cur_bone->chain_next_index;
            if ((s32)next_idx == chain_idx) {
                break;
            }
            cur_bone = &bones[next_idx];
        }
    }

    for (bone_idx = 0; bone_idx < (s32)skel_header->bone_count; bone_idx++) {
        EgBootBone *bone = &bones[bone_idx];

        if ((bone->flags_hi & EGBOOT_BONE_BILLBOARD_FLAG) != 0U) {
            f32 yaw_angle = EgUtil_WrapAngle(g_egfield_env_matrices.yaw + g_egboot_billboard_yaw_offset);
            sceVu0RotMatrixY(&bone->world_matrix, &g_egfield_identity_matrix, yaw_angle);
        } else {
            EgBoot_MulMatrix4x4(&bone->world_matrix, &bone->local_matrix, &node->local_matrix);
        }
    }
}
