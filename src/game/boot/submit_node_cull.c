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
    func_001A7808();
    g_egboot_frame_counter += 1;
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
    f32 pitch = g_egboot_camera_control.pitch;
    f32 abs_pitch = (pitch > 0.0f) ? pitch : -pitch;
    f32 half_fov = abs_pitch + fov_base;
    f32 yaw = g_egboot_camera_control.yaw;

    cone->enable_cone_cull = (abs_pitch <= pitch_limit) ? 1 : 0;
    cone->origin_x = g_egboot_camera_control.view.camera_pos.x - (sinf(yaw) * back_offset);
    cone->origin_z = g_egboot_camera_control.view.camera_pos.z - (CRT__cosf(yaw) * back_offset);
    cone->left_sin = sinf(yaw - half_fov);
    cone->left_cos = CRT__cosf(yaw - half_fov);
    cone->right_sin = sinf(yaw + half_fov);
    cone->right_cos = CRT__cosf(yaw + half_fov);
}

static s32 EgBoot_IsNodeInsideFrustum(const EgBootRenderEntityCommon *node, const EgBootFrustumCone *cone) {
    f32 delta_x = node->pos.x - g_egboot_camera_control.view.camera_pos.x;
    f32 delta_y = node->pos.y - g_egboot_camera_control.view.camera_pos.y;
    f32 delta_z = node->pos.z - g_egboot_camera_control.view.camera_pos.z;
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
        if (func_00122BF0(node->skel_meta->cull_box) == 0) {
            return;
        }
    }

    node->vis_stage += 1;
    func_00115650(node, node->user_data);

    ot_bucket = (s32)(node->model_view_matrix.cols[3].z / depth_scale) + 2;
    node->ot_bucket = ot_bucket;
    if ((ot_bucket < EGBOOT_OT_MIN_BUCKET) || (ot_bucket >= EGBOOT_OT_MAX_BUCKET)) {
        node->vis_stage = 0;
        return;
    }

    if ((check_split_flag != 0) && (ot_bucket < EGBOOT_OT_SPLIT_BUCKET)) {
        if (node->skel_meta->flags_24->flag_13b != 0U) {
            node->flag_13e = 1U;
        }
    }

    node->cb_124 = func_0010EF58;
    node->cb_128 = NULL;
    node->cb_12c = func_00108D08;
    node->cb_130 = func_0010BC38;

    use_table_b = 0;
    if (node->ot_list_flag != 0U) {
        use_table_b = 1;
    } else if (use_flag_133 != 0) {
        if (node->skel_meta->flags_24->flag_133 != 0U) {
            use_table_b = 1;
        }
    } else if ((node->skel_meta->flags_24 != NULL) && (node->skel_meta->flags_24->flag_1a != 0U)) {
        use_table_b = 1;
    }

    if (use_table_b != 0) {
        node->ot_next = g_egboot_ot_table_b[ot_bucket];
        g_egboot_ot_table_b[ot_bucket] = node;
    } else {
        node->ot_next = g_egboot_ot_table_a[ot_bucket];
        g_egboot_ot_table_a[ot_bucket] = node;
    }
}

void EgBoot_UpdateViewScreenMatrices(s32 use_shake_offset) {
    if (use_shake_offset == 0) {
        sceVu0ViewScreenMatrix(
            &g_egboot_view_screen_mat_a,
            g_egboot_screen_z,
            1.0f,
            g_egboot_aspect_y_a,
            EGBOOT_SCREEN_CENTER_XY,
            EGBOOT_SCREEN_CENTER_XY,
            EGBOOT_VIEW_ZMIN,
            g_egboot_zmax_a,
            EGBOOT_VIEW_NEARZ,
            EGBOOT_VIEW_FARZ);
        sceVu0ViewScreenMatrix(
            &g_egboot_view_screen_mat_b,
            g_egboot_screen_z,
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
            &g_egboot_view_screen_mat_a,
            g_egboot_screen_z,
            1.0f,
            g_egboot_aspect_y_b,
            offset_x,
            offset_y,
            EGBOOT_VIEW_ZMIN,
            g_egboot_zmax_c,
            EGBOOT_VIEW_NEARZ,
            EGBOOT_VIEW_FARZ);
        sceVu0ViewScreenMatrix(
            &g_egboot_view_screen_mat_b,
            g_egboot_screen_z,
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
    g_egboot_menu_state.mode_391 = 5U;
    g_egboot_menu_subflag = 0U;
    g_egboot_menu_state.flag_4ea = 0U;
    g_egboot_menu_state.flag_3fa = 0U;
    g_egboot_render_active = 0;
    func_0018E060();
    func_00191C28();
    func_00191CF0(0x50);
    func_00191D10(g_egboot_load_exit_prompt, 0, 0, 0, 1);

    for (;;) {
        EgBoot_SyncAndSwapDisplayBuffers(0);
        func_001A9D40();
        func_00191FA8();
        if ((g_egboot_ui_overlay.state_46 == 0) && (g_egboot_ui_overlay.timer_3a == 0)) {
            break;
        }
        func_00103368(0, 0, 0);
        func_00191FB0();
        EgBoot_FinishFrameSync();
    }

    func_00191CF0(-1);
    if (g_egboot_ui_overlay.exit_flag_25 != 1U) {
        s32 keep_running = 1;

        func_00102E88(g_egboot_tex_data_ptr, 0x1E40, 0, 0, 0x700, 0x20, 0);
        func_00193B48();
        EgBoot_SyncAndSwapDisplayBuffers(0);

        while (keep_running != 0) {
            s32 palette_slot;

            func_001A9D40();
            func_00103368(0, 0, 0);
            palette_slot = g_egboot_menu_palette_table[g_egboot_menu_palette_idx];
            g_egboot_menu_palette_slot = palette_slot;
            func_0011A9C0(0x64, 0x18A, 0x1B8, 0x20, 0x40, g_egboot_menu_sprite_dim.height_04, 4);
            func_0011BDE8(0x14);
            func_00161808(&g_egboot_menu_state);

            if (g_egboot_menu_state.mode_391 == 0xEU) {
                keep_running = 0;
                g_egboot_menu_graphics.active_10 = 0U;
                g_egboot_load_confirm_flag = (s32)(g_egboot_menu_result_bits & 1U);
            } else if (g_egboot_menu_state.mode_391 == 0U) {
                keep_running = 0;
                g_egboot_ui_overlay.exit_flag_25 = 1U;
            }

            EgBoot_FinishFrameSync();
            EgBoot_SyncAndSwapDisplayBuffers(0);
        }

        func_001015A0(0, 0, 0);
        func_001A8B08();
    }

    return (s32)g_egboot_ui_overlay.exit_flag_25;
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

    func_001015A0(0, 0, 0);
    func_001B06B8(1, status_arg, 0xAD0, 0x110);
    func_001B0790(1);

    mc_status_0 = func_0014F338(0);
    mc_status_1 = func_0014F338(1);
    mc_extra = func_0014F438();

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

    g_egboot_render_active = 0;
    func_0018E060();
    remaining_prompts -= 1;

    while (remaining_prompts != -1) {
        s32 saved_remaining = remaining_prompts - 1;
        s32 active_msg_id = msg_indices[prompt_step];
        s32 wait_done = 0;

        func_00191C28();
        func_00191CF0(0x50);
        g_egboot_ui_overlay.active_0f = 1U;
        g_egboot_ui_overlay.flags_00 |= 0x40U;
        func_00191D10(msg_buffers[active_msg_id], 0, 3, 0, 1);
        prompt_step += 1;
        pad_result = 0;

        for (;;) {
            EgBoot_SyncAndSwapDisplayBuffers(0);
            func_001A9D40();

            if (pad_result == 0x80) {
                func_00191FA8();
                if ((g_egboot_ui_overlay.state_46 == 0) && (g_egboot_ui_overlay.timer_3a == 0)) {
                    wait_done = 1;
                }
            }

            if (wait_done == 0) {
                func_001AF270(0x80, &pad_result, 8);
            } else if (func_001AF270(0, &pad_result, 8) == -1) {
                break;
            }

            func_00103368(0, 0, 0);
            if (active_msg_id == 3) {
                func_001019D0(0, status_arg, pad_result);
            } else if (active_msg_id == 4) {
                func_001019D0(1, status_arg + 0x40420, pad_result);
            }

            func_00191FB0();
            EgBoot_FinishFrameSync();
        }

        remaining_prompts = saved_remaining;
    }

    g_egboot_ui_overlay.active_0f = 0U;
    g_egboot_ui_overlay.flags_00 &= ~0x40U;
    func_00191CF0(-1);
    func_001015A0(0, 0, 0);
    func_001A8B08();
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
        EgBootRenderEntity220 *entity = &g_egboot_render_nodes_220[idx];
        EgBootRenderEntityCommon *node = &entity->base;

        node->vis_stage = 0U;
        node->flag_144 = 0U;
        node->flag_13e = 0U;
        if (node->skel_meta == NULL) {
            continue;
        }
        if ((node->flag_142 != 0U) || (node->inactive_flag != 0U)) {
            continue;
        }
        if (g_egboot_world_clip_flag != 0) {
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
        EgBootRenderEntityCommon *node = &g_egboot_render_nodes_1b0[idx];

        node->vis_stage = 0U;
        if (node->skel_meta == NULL) {
            continue;
        }
        if ((node->flag_142 != 0U) || (node->inactive_flag != 0U)) {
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
        EgBootRenderEntityCommon *node = &g_egboot_render_nodes_250[idx].base;

        node->vis_stage = 0U;
        node->flag_144 = 0U;
        node->flag_13e = 0U;
        if (node->skel_meta == NULL) {
            continue;
        }
        if ((node->flag_142 != 0U) || (node->inactive_flag != 0U)) {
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

        sceVu0RotMatrixX(&bone->local_matrix, &g_egboot_unit_matrix, func_001B02F8(bone->rot.x));
        sceVu0RotMatrixZ(&bone->local_matrix, &bone->local_matrix, func_001B02F8(bone->rot.z));
        sceVu0RotMatrixY(&bone->local_matrix, &bone->local_matrix, func_001B02F8(bone->rot.y));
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
            f32 yaw_angle = func_001B02F8(g_egboot_camera_control.yaw + g_egboot_billboard_yaw_offset);
            sceVu0RotMatrixY(&bone->world_matrix, &g_egboot_unit_matrix, yaw_angle);
        } else {
            EgBoot_MulMatrix4x4(&bone->world_matrix, &bone->local_matrix, &node->local_matrix);
        }
    }
}
