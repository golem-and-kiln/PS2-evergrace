#include "boot/overlay_write_gs.h"

/* 0x00102598 */
void EgBoot_WriteGsRegPacked16(s32 reg, s32 val_a, s32 val_b, s32 val_c, s32 val_d) {
    volatile EgBootW8GsAdPacket *pkt = EGBOOT_W8_PKT_FRAME_UNCACHED;
    u64 packed_data;

    packed_data = (u64)(u32)val_a
        | ((u64)(u32)val_b << 16)
        | ((u64)(u32)val_c << 24)
        | ((u64)(u32)val_d << 32);

    pkt->gif_lo = 0x8001U;
    pkt->gif_hi = 0x10000000U;
    pkt->reg_lo = 0xEU;
    pkt->reg_hi = 0U;
    pkt->data = packed_data;
    pkt->addr = (u64)(u32)reg;

    while ((*EGBOOT_W8_GIF_D2_CHCR & EGBOOT_W8_DMAC_CHCR_ACTIVE) != 0U) {
    }
    *EGBOOT_W8_GIF_D2_QWC = 2U;
    *EGBOOT_W8_GIF_D2_MADR = EGBOOT_W8_PKT_FRAME_PHYS;
    *EGBOOT_W8_GIF_D2_CHCR = EGBOOT_W8_DMAC_CHCR_ACTIVE;
    while ((*EGBOOT_W8_GIF_D2_CHCR & EGBOOT_W8_DMAC_CHCR_ACTIVE) != 0U) {
    }
}

/* 0x00103AB0 */
void EgBoot_UpdateFogMipAndOverlayState(void) {
    f32 phase_offset;
    s32 i;

    EgBoot_SetGsFogColor(
        g_egequip_env_state.fog_r,
        g_egequip_env_state.fog_g,
        g_egequip_env_state.fog_b);

    phase_offset = (f32)g_egequip_default_state_id * 2.25f;
    for (i = 0; i < EGBOOT_W8_MIP_LOD_COUNT; i++) {
        f32 angle = EgUtil_WrapAngle((g_egboot_mip_lod_table[i] + phase_offset) * g_egboot_w8_deg_to_rad);
        f32 wave = sinf(angle) * 20.0f;
        g_egboot_w8_mip_lod_int_table[i] = (s32)wave;
        g_egboot_vif_init_block_d[i].floats[1] = wave * 0.0625f;
    }

    if (g_egscript_overlay_config.active != 0U) {
        g_egscript_overlay_config.mode_flag = 1U;
        for (i = 0; i < EGBOOT_W8_FADE_CHANNEL_COUNT; i++) {
            if (EgWorld_StepFloatTowards(
                    &g_egscript_overlay_config.fade_cur[i],
                    g_egscript_overlay_config.fade_target[i],
                    g_egscript_overlay_config.fade_step[i]) != -1) {
                g_egscript_overlay_config.mode_flag = 0U;
            }
        }
    }

    if (g_egcore_overlay_locked == 0 && g_eganim_script_paused.active != 0U && g_eganim_script_paused.sub_flag == 0U) {
        g_eganim_script_paused.timer = (s16)(g_eganim_script_paused.timer + 1);
        if (g_eganim_script_paused.timer >= EGBOOT_W8_SCRIPT_PAUSE_LIMIT) {
            g_eganim_script_paused.active = 0U;
        }
    }
}

/* 0x00103EC8 */
void EgBoot_SubmitRootOverlayNodes(void) {
    s32 slot_order[EGBOOT_W8_OVERLAY_SLOT_COUNT];
    s32 flag_bits[EGBOOT_W8_OVERLAY_SLOT_COUNT];
    s32 i;

    for (i = 0; i < EGBOOT_W8_OVERLAY_SLOT_COUNT; i++) {
        slot_order[i] = g_egboot_w7_overlay_slot_order[i];
        flag_bits[i] = g_egboot_w7_overlay_flag_bits[i];
    }

    g_egboot_root_scene_node.base.dirty_state_145 = 0U;
    if (g_egboot_root_scene_node.base.model == NULL
        || g_egboot_root_scene_node.base.culled_flag_142 != 0U
        || g_egboot_root_scene_node.base.inactive_flag != 0U) {
        return;
    }

    g_egboot_root_scene_node.base.dirty_state_145 = 2U;
    EgBoot_UpdateNodeTransformPiZXY(&g_egboot_root_scene_node);

    g_egboot_root_scene_node.base.ot_index =
        (s32)(g_egboot_root_scene_node.base.matrix_40[3].floats[2] / g_egboot_w8_root_depth_step) + 2;
    EgCore_CollectTaskSlotContacts(&g_egboot_root_scene_node, g_egboot_root_scene_node.base.probe_volume);

    for (i = 0; i < EGBOOT_W8_OVERLAY_SLOT_COUNT; i++) {
        s32 slot_idx = slot_order[i];
        s32 bit_idx = flag_bits[slot_idx];

        if (((g_egscript_overlay_config.active_mask >> (u32)bit_idx) & 1U) != 0U) {
            EgBootW8SceneNode150 *dst = &g_egmenu_alt_sub_entities[slot_idx];
            s32 ot_idx = g_egboot_root_scene_node.base.ot_index;

            dst->gif_render_mode_13f = g_egboot_root_scene_node.base.gif_render_mode_13f;
            dst->color_override_qword_100 = g_egboot_root_scene_node.base.color_override_qword_100;
            dst->pos_block[0] = g_egboot_root_scene_node.base.pos_block[0];
            egboot_w8_copy_qwords(dst->matrix_40, g_egboot_root_scene_node.base.matrix_40, 4U);
            egboot_w8_copy_qwords(dst->rot_matrix, g_egboot_root_scene_node.base.rot_matrix, 4U);
            dst->render_fn = EgBoot_SubmitMeshGifTextured;
            dst->next_node = g_egboot_slot_id_table_a[ot_idx];
            g_egboot_slot_id_table_a[ot_idx] = dst;
        }
    }
}

/* 0x00100B08 */
void EgBoot_RenderSceneFrame(s32 allow_stream_overlay) {
    s32 i;

    if (g_egrender_command_pending != 0) {
        return;
    }

    if ((g_egscript_overlay_config.active_mask & 0x1U) != 0U) {
        EgBoot_UpdatePlayerOverlayNodes();
        EgBoot_SubmitRootOverlayNodes();
    }
    if ((g_egscript_overlay_config.active_mask & 0x8U) != 0U) {
        EgBoot_CullAndSubmitDynamicNodes220();
    }
    if ((g_egscript_overlay_config.active_mask & 0x10U) != 0U) {
        EgBoot_CullAndSubmitStaticNodes1B0();
    }
    if ((g_egscript_overlay_config.active_mask & 0x20U) != 0U) {
        EgBoot_CullAndSubmitMenuSceneNodes();
    }
    if ((g_egscript_overlay_config.active_mask & 0x2U) != 0U) {
        EgBoot_CullAndSubmitEntityNodes250();
        if ((g_egscript_overlay_config.active_mask & 0x2U) != 0U) {
            EgBoot_SubmitParticleDrawTasks();
        }
    }

    EgBoot_SubmitOtRenderBuckets();

    if ((g_egscript_overlay_config.active_mask & 0x2U) != 0U) {
        EgRender_RenderAmbientSlotPool();
    }
    sceGsSyncPath(0, 0);

    if ((g_egscript_overlay_config.active_mask & 0x1U) != 0U) {
        EgBoot_RenderNodeShadowPass(&g_egfield_spawn_pos, 1);
        EgBoot_RenderNodeShadowPass(&g_egboot_root_scene_node, 1);
    }

    if ((g_egscript_overlay_config.active_mask & 0x8U) != 0U) {
        for (i = 0; i < EGBOOT_W8_STATIC_NODE_COUNT; i++) {
            EgBootW8SceneNode220 *node = &g_egboot_static_nodes_220[i];

            if (node->base.model != NULL
                && node->base.culled_flag_142 == 0U
                && node->base.inactive_flag == 0U
                && node->base.dirty_state_145 != 0U
                && node->shadow_pass_enabled_1a0 != 0U) {
                EgBoot_RenderNodeShadowPass(node, 1);
            }
        }
    }

    if ((g_egscript_overlay_config.active_mask & 0x10U) != 0U) {
        for (i = 0; i < EGBOOT_W8_STATIC_NODE_COUNT; i++) {
            EgBootW8SceneNode1B0 *node = &g_egboot_static_nodes_1b0[i];

            if (node->base.model != NULL
                && node->base.culled_flag_142 == 0U
                && node->base.inactive_flag == 0U
                && ((s32)node->base.model->id_02 / 1000) != 9) {
                EgBoot_RenderNodeShadowPass(node, 1);
            }
        }
    }

    sceGsSyncPath(0, 0);
    EgBoot_ProcessOtSceneNodes();

    if ((g_egscript_overlay_config.active_mask & 0x1U) != 0U) {
        EgActor_RenderTrailEffect();
    }
    if ((g_egscript_overlay_config.active_mask & 0x2U) != 0U) {
        EgRender_FlushAndEnqueueEnvLayers();
    }

    EgAnim_PresentBufferedScreen();
    sceGsSyncPath(0, 0);

    if (g_egcore_overlay_locked == 0 && (g_egscript_overlay_config.active_mask & 0x40000000U) != 0U) {
        EgCore_DrawHudOverlayAndRadar(0);
    }
    if (g_egcore_overlay_locked == 0 && (g_egscript_overlay_config.active_mask & 0x40000000U) != 0U) {
        EgField_DrawWarpRingAndDialogWindow();
    }
    if (((s32)g_egscript_overlay_config.active_mask < 0) && allow_stream_overlay != 0) {
        EgAnim_RenderStreamOverlay();
    }

    EgBoot_DispatchOverlayCmd();

    if (g_egcore_overlay_locked == 0) {
        EgBoot_DrawPauseFadeOverlay();
    }
}
