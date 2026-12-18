#include "boot/node_transform_write.h"

/* 0x00102688 */
void EgBoot_WriteGsRegPacked4x16(s32 reg, s32 val_a, s32 val_b, s32 val_c, s32 val_d) {
    volatile EgBootW12GsAdPacket *pkt = EGBOOT_W12_PKT_PACKED4X16_UNCACHED;
    u64 packed_data;

    packed_data = (u64)(u32)val_a
        | ((u64)(u32)val_b << 16)
        | ((u64)(u32)val_c << 32)
        | ((u64)(u32)val_d << 48);

    pkt->gif_lo = 0x8001U;
    pkt->gif_hi = 0x10000000U;
    pkt->reg_lo = 0xEU;
    pkt->reg_hi = 0U;
    pkt->data = packed_data;
    pkt->addr = (u64)(u32)reg;

    while ((*EGBOOT_W12_GIF_D2_CHCR & EGBOOT_W12_DMAC_CHCR_ACTIVE) != 0U) {
    }
    *EGBOOT_W12_GIF_D2_QWC = 2U;
    *EGBOOT_W12_GIF_D2_MADR = EGBOOT_W12_PKT_PACKED4X16_PHYS;
    *EGBOOT_W12_GIF_D2_CHCR = EGBOOT_W12_DMAC_CHCR_ACTIVE;
    while ((*EGBOOT_W12_GIF_D2_CHCR & EGBOOT_W12_DMAC_CHCR_ACTIVE) != 0U) {
    }
}

/* 0x00106650 */
void EgBoot_UploadNodeEquipTexture(EgBootW12SceneNode *node) {
    EgBootW12RigPart *meta = node->skel_meta;

    if (meta->tex_ptr_30 == NULL) {
        return;
    }

    switch (node->cull_render_mode_141) {
        case 0U:
        case 6U:
            EgBoot_UploadGsTexture(g_egfield_camera_ptr->tex_ptr_30, 0x1E40, 0, 0, 0x100, 0x20, 0);
            EgBoot_UploadGsTexture(g_egmenu_w6_equip_bg_tex, 0x1EC0, 0, 0, 0x700, 0x20, 0);
            break;
        case 1U:
        case 2U:
            break;
        case 3U: {
            u8 sub_mode = egboot_w12_node_sub_mode(node);
            if (sub_mode == 0U) {
                EgBoot_UploadGsTexture(
                    meta->tex_ptr_30,
                    0x1E40,
                    0,
                    0,
                    (s32)meta->flags_24->width_shift_131 << 6,
                    0x20,
                    0);
            } else if (sub_mode < 3U) {
                EgBoot_UploadGsTexture(g_egfield_camera_ptr->tex_ptr_30, 0x1E40, 0, 0, 0x100, 0x20, 0);
                EgBoot_UploadGsTexture(g_egmenu_w6_equip_bg_tex, 0x1EC0, 0, 0, 0x700, 0x20, 0);
            }
            break;
        }
        case 4U:
            EgBoot_UploadGsTexture(
                meta->tex_ptr_30,
                0x1E40,
                0,
                0,
                (s32)meta->flags_24->width_shift_18 << 6,
                0x20,
                0);
            break;
        case 5U:
            EgBoot_UploadGsTexture(
                meta->tex_ptr_30,
                0x1E40,
                0,
                0,
                (s32)meta->flags_24->width_shift_00 << 6,
                0x20,
                0);
            break;
        default:
            break;
    }
}

/* 0x00109360 */
void EgBoot_UpdateNodeTransformYReflect(EgBootW12SceneNode *node) {
    EgBootW12Vec4 offset;
    f32 angle;
    f32 pos_y;
    f32 y_delta;

    angle = EgUtil_WrapAngle(node->rot.y);
    sceVu0RotMatrixY(&node->local_matrix, &g_egfield_identity_matrix, angle);

    pos_y = node->pos.y;
    y_delta = (g_egfield_w8_cam_pos.y - pos_y) * g_egboot_w12_y_reflect_scale;
    offset.x = node->pos.x - g_egfield_w8_cam_pos.x;
    offset.y = pos_y - y_delta;
    offset.z = node->pos.z - g_egfield_w8_cam_pos.z;
    offset.w = 0.0f;

    node->local_matrix.cols[3] = egboot_w12_vu0_add_xyz(node->local_matrix.cols[3], offset);
    node->model_view_matrix = egboot_w12_vu0_mul_mat44(&g_egfield_env_matrices.mat_40, &node->local_matrix);
}

/* 0x001094B0 */
void EgBoot_UpdateNodeTransformFull(EgBootW12SceneNode *node) {
    f32 angle;

    angle = EgUtil_WrapAngle(node->rot.y);
    sceVu0RotMatrixY(&node->local_matrix, &g_egfield_identity_matrix, angle);

    node->local_matrix.cols[3] = egboot_w12_vu0_sub_xyz(node->pos, g_egfield_w8_cam_pos);
    node->model_view_matrix = egboot_w12_vu0_mul_mat44(&g_egfield_env_matrices.mat_40, &node->local_matrix);
    node->world_view_matrix = egboot_w12_vu0_mul_mat44(&g_egfield_env_matrices.mat_80, &node->local_matrix);
}

/* 0x0010A8B0 */
u32 EgBoot_SelectNodeMaterialFrame(EgBootW12SceneNode *node, u32 anim_frame) {
    EgBootW12RigPart *meta = node->skel_meta;
    EgBootW12MaterialRef *mat_ref;
    u32 count;

    if (meta == NULL) {
        return 1U;
    }
    mat_ref = meta->mat_ref_08;
    if (mat_ref == NULL) {
        return 1U;
    }

    count = (u32)meta->group_count_00;
    if (anim_frame == 0xFFFFFFFFU) {
        EgBootW12MaterialEntry *mat = mat_ref->materials;
        s32 target = (s32)node->material_frame_index_146 - 1;
        u32 i;

        for (i = 0U; i < count; i++) {
            if ((s32)i == target) {
                mat[i].active_flag_38 = mat[i].default_flag_3a;
            } else {
                mat[i].active_flag_38 = 0U;
            }
        }
        return 0U;
    }

    if (count == 0U) {
        return 1U;
    }
    return (anim_frame % count) + 1U;
}

/* 0x0010B338 */
void EgBoot_SubmitSpriteOverlayGif(const EgBootW12OverlayCmd *cmd) {
    EgBootW12Qword *pkt_base = egboot_w12_gif_buf(g_egcore_gif_buffer_index);
    EgBootW12Qword *pkt = pkt_base;

    pkt->words[0] = 0x3U;
    pkt->words[1] = 0x10000000U;
    pkt->words[2] = 0xEU;
    pkt->words[3] = 0x0U;
    pkt++;

    pkt->dwords[0] = 0x0000000131000000ULL | (g_egcore_display_env.dispfb2 & 0x1FFULL);
    pkt->dwords[1] = 0x4EULL;
    pkt++;

    pkt->dwords[0] = 0x00033001ULL;
    pkt->dwords[1] = 0x47ULL;
    pkt++;

    pkt->dwords[0] = cmd->alpha_reg_08;
    pkt->dwords[1] = 0x42ULL;
    pkt++;

    pkt->words[0] = 0x8002U;
    pkt->words[1] = 0x20234000U;
    pkt->words[2] = 0x51U;
    pkt->words[3] = 0x0U;
    pkt++;

    egboot_w12_vftoi0_qword(pkt, &cmd->color_vec_30);
    pkt++;

    pkt->words[0] = 0x6C00U;
    pkt->words[1] = 0x7900U;
    pkt->words[2] = 0x0U;
    pkt->words[3] = 0x0U;
    pkt++;

    egboot_w12_vftoi0_qword(pkt, &cmd->color_vec_30);
    pkt++;

    pkt->words[0] = 0x9400U;
    pkt->words[1] = 0x8700U;
    pkt->words[2] = 0x0U;
    pkt->words[3] = 0x0U;
    pkt++;

    GifDma_SendScratchpadChain((u32)(uintptr_t)pkt_base, egboot_w12_qwc_diff(pkt, pkt_base));

    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    pkt = egboot_w12_gif_buf(g_egcore_gif_buffer_index);

    pkt->words[0] = 0x8001U;
    pkt->words[1] = 0x10000000U;
    pkt->words[2] = 0xEU;
    pkt->words[3] = 0x0U;
    pkt++;

    if (g_egcore_display_env_flag != 0) {
        pkt->dwords[0] = g_egcore_display_env.dispfb_alt;
        pkt->dwords[1] = g_egcore_display_env.display_alt;
    } else {
        pkt->dwords[0] = g_egcore_display_env.dispfb2;
        pkt->dwords[1] = g_egcore_display_env.display2;
    }
}
