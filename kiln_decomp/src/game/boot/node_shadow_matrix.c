#include "common.h"
#include "boot/node_shadow_matrix.h"

static void EgBoot_MulMatrix4x4(EgBootMatrix4x4 *dst, const EgBootMatrix4x4 *lhs, const EgBootMatrix4x4 *rhs) {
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

static void EgBoot_ApplyDrawHalfOffset(s16 half_offset) {
    EgBootGsDrawEnv *draw_a = (g_egcore_display_env_flag != 0) ? &g_egcore_display_env.draw11 : &g_egcore_display_env.draw01;
    EgBootGsDrawEnv *draw_b;

    SCE__internal_sub_001BD4F8(draw_a, EGBOOT_GS_HALF_OFFSET_CENTER, EGBOOT_GS_HALF_OFFSET_CENTER, half_offset);
    draw_b = (g_egcore_display_env_flag != 0) ? &g_egcore_display_env.draw12 : &g_egcore_display_env.draw02;
    SCE__internal_sub_001BD580(draw_b, EGBOOT_GS_HALF_OFFSET_CENTER, EGBOOT_GS_HALF_OFFSET_CENTER, half_offset);
}

static s32 EgBoot_CommitAndSwapDBuff(s32 flush_cache) {
    s32 swap_status;

    g_egboot_gs_offset_target_b->xyoffset = g_egcore_display_env.draw12.xyoffset;
    g_egboot_gs_offset_target_a->xyoffset = g_egcore_display_env.draw02.xyoffset;
    if (flush_cache != 0) {
        FlushCache(0);
    }
    swap_status = sceGsSwapDBuffDc(&g_egcore_display_env, g_egcore_display_env_flag);
    g_egcore_display_env_flag = (g_egcore_display_env_flag == 0) ? 1 : 0;
    return swap_status;
}

static void EgBoot_BuildNodeModelView(EgBootTransformNode *node, f32 base_yaw, s32 allow_flip) {
    EgBootMatrix4x4 *local_mat = &node->local_matrix;
    EgBootMatrix4x4 scaled_mat;
    s32 col;

    sceVu0RotMatrixY(local_mat, &g_egfield_identity_matrix, base_yaw);
    sceVu0RotMatrixZ(local_mat, local_mat, EgUtil_WrapAngle(node->rot.z));
    sceVu0RotMatrixX(local_mat, local_mat, EgUtil_WrapAngle(node->rot.x));
    sceVu0RotMatrixY(local_mat, local_mat, EgUtil_WrapAngle(node->rot.y));

    if ((allow_flip != 0) && (node->flip_x_flag != 0)) {
        local_mat->cols[0].x = -local_mat->cols[0].x;
        local_mat->cols[0].z = -local_mat->cols[0].z;
    }

    local_mat->cols[3].x = node->pos.x - g_egboot_camera_view.camera_pos.x;
    local_mat->cols[3].y = node->pos.y - g_egboot_camera_view.camera_pos.y;
    local_mat->cols[3].z = node->pos.z - g_egboot_camera_view.camera_pos.z;
    local_mat->cols[3].w = node->pos.w;

    for (col = 0; col < 3; col++) {
        scaled_mat.cols[col].x = local_mat->cols[col].x * node->scale.x;
        scaled_mat.cols[col].y = local_mat->cols[col].y * node->scale.y;
        scaled_mat.cols[col].z = local_mat->cols[col].z * node->scale.z;
        scaled_mat.cols[col].w = local_mat->cols[col].w;
    }
    scaled_mat.cols[3] = local_mat->cols[3];

    EgBoot_MulMatrix4x4(&node->model_view_matrix, &g_egboot_camera_view.view_matrix, &scaled_mat);

    if ((node->child_list->child_flags & EGBOOT_CHILD_FLAG_UPDATE) != 0U) {
        EgBoot_UpdateNodeSkeleton(node);
    }
}

static void EgBoot_BuildShadowMatrixCommon(
    EgBootTransformNode *node,
    const EgBootVec4 *diff_vec,
    f32 pitch_angle,
    f32 uniform_scale,
    s32 apply_node_scale) {
    EgBootVec4 trans_offset = g_egboot_shadow_offset_vec;
    EgBootMatrix4x4 work_mat;
    s32 col;

    sceVu0RotMatrixY(&work_mat, &g_egfield_identity_matrix, node->rot.y);
    sceVu0TransMatrix(&work_mat, &work_mat, diff_vec);
    sceVu0RotMatrixX(&work_mat, &work_mat, pitch_angle);

    for (col = 0; col < 4; col++) {
        work_mat.cols[col].x *= uniform_scale;
        work_mat.cols[col].y *= uniform_scale;
        work_mat.cols[col].z *= uniform_scale;
    }

    if (apply_node_scale != 0) {
        for (col = 0; col < 3; col++) {
            work_mat.cols[col].x *= node->scale.x;
            work_mat.cols[col].y *= node->scale.y;
            work_mat.cols[col].z *= node->scale.z;
        }
    }

    sceVu0TransMatrix(node->render_link->target_matrix, &work_mat, &trans_offset);
}

void EgBoot_SendVif1Packet(s32 packet_index) {
    EgBootSceDmaChan *dma_chan;

    while ((EGBOOT_DMAC_VIF1->chcr & EGBOOT_DMAC_CHCR_STR) != 0U) {
    }

    dma_chan = sceDmaGetChan(EGBOOT_DMA_CHAN_VIF1);
    dma_chan->chcr |= EGBOOT_DMAC_CHCR_TTE;

    switch (packet_index) {
        case 0:
            SCE__sceDmaSend(dma_chan, g_egboot_vif1_packet_0);
            break;
        case 1:
            SCE__sceDmaSend(dma_chan, g_egboot_vif1_packet_1);
            break;
        case 2:
            SCE__sceDmaSend(dma_chan, g_egboot_vif1_packet_2);
            break;
        default:
            break;
    }

    while ((EGBOOT_DMAC_VIF1->chcr & EGBOOT_DMAC_CHCR_STR) != 0U) {
    }
}

s32 EgBoot_SyncAndSwapDisplayBuffers(s32 frame_cycles) {
    if (frame_cycles <= EGBOOT_VSYNC_CYCLE_THRESHOLD) {
        g_eganim_active_buffer = (sceGsSyncV(0) == 0) ? 1 : 0;
        if (g_egboot_field_skip_count == 0) {
            EgBoot_ApplyDrawHalfOffset((s16)g_eganim_active_buffer);
        } else {
            if (g_egboot_field_skip_count > 0) {
                g_egboot_field_skip_count--;
            }
            EgBoot_ApplyDrawHalfOffset(0);
        }
    } else {
        EgBoot_ApplyDrawHalfOffset(0);
        g_egboot_field_skip_count = 0;
    }

    return EgBoot_CommitAndSwapDBuff(1);
}

s32 EgBoot_SyncAndSwapDisplayBuffersNoFlush(s32 frame_cycles) {
    if (frame_cycles <= EGBOOT_VSYNC_CYCLE_THRESHOLD) {
        g_eganim_active_buffer = (sceGsSyncV(0) == 0) ? 1 : 0;
        EgBoot_ApplyDrawHalfOffset((s16)g_eganim_active_buffer);
    } else {
        EgBoot_ApplyDrawHalfOffset(0);
    }

    return EgBoot_CommitAndSwapDBuff(0);
}

void EgBoot_UpdateNodeTransformFlip(EgBootTransformNode *node) {
    EgBoot_BuildNodeModelView(node, g_egboot_rot_yaw_offset_a, 1);
}

void EgBoot_UpdateNodeTransformModeB(EgBootTransformNode *node) {
    EgBoot_BuildNodeModelView(node, g_egboot_rot_yaw_offset_b, 0);
}

void EgBoot_UpdateNodeTransformModeC(EgBootTransformNode *node) {
    EgBoot_BuildNodeModelView(node, g_egboot_rot_yaw_offset_c, 0);
}

void EgBoot_UpdateNodeTransformYawOffset(EgBootTransformNode *node) {
    f32 adjusted_yaw = EgUtil_WrapAngle(node->extra_yaw + g_egboot_rot_yaw_offset_d);

    EgBoot_BuildNodeModelView(node, adjusted_yaw, 0);
}

void EgBoot_BuildNodeShadowMatrixScaled(EgBootTransformNode *node, const EgBootVec4 *origin_pos, f32 uniform_scale) {
    EgBootVec4 diff_vec;

    diff_vec.x = node->pos.x - origin_pos->x;
    diff_vec.y = node->pos.y - origin_pos->y;
    diff_vec.z = node->pos.z - origin_pos->z;
    diff_vec.w = 1.0f;

    EgBoot_BuildShadowMatrixCommon(node, &diff_vec, g_egboot_shadow_pitch_a, uniform_scale, 1);
}

void EgBoot_BuildNodeShadowMatrixRelative(EgBootTransformNode *node, const EgBootVec4 *origin_pos, f32 uniform_scale) {
    EgBootVec4 diff_vec;

    diff_vec.x = node->pos.x - origin_pos->x;
    diff_vec.y = node->pos.y - origin_pos->y;
    diff_vec.z = node->pos.z - origin_pos->z;
    diff_vec.w = 1.0f;

    EgBoot_BuildShadowMatrixCommon(node, &diff_vec, g_egboot_shadow_pitch_b, uniform_scale, 0);
}

void EgBoot_BuildNodeShadowMatrixHeightOnly(EgBootTransformNode *node, const EgBootVec4 *origin_pos, f32 uniform_scale) {
    EgBootVec4 diff_vec;

    diff_vec.x = 0.0f;
    diff_vec.y = node->pos.y - origin_pos->y;
    diff_vec.z = 0.0f;
    diff_vec.w = 1.0f;

    EgBoot_BuildShadowMatrixCommon(node, &diff_vec, g_egboot_shadow_pitch_c, uniform_scale, 0);
}
