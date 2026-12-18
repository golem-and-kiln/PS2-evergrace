#include "anim/status_preview_fade.h"

void EgAnim_InitStatusPreviewScene(void) {
    EgAnimW8Vec4 light_dir_0 = {0.0f, 0.0f, 0.0f, 0.0f};
    EgAnimW8Vec4 light_dir_1 = {0.0f, 0.0f, 0.0f, 0.0f};
    EgAnimW8Vec4 light_dir_2 = {0.0f, 0.0f, 0.0f, 0.0f};
    EgAnimW8InputLatch *latch;
    u32 *fill_cursor;
    u32 env_idx;

    static const u8 s_env_offsets[28] = {
        0x1E, 0x1B, 0x03, 0x06, 0x0C, 0x0E, 0x0F, 0x10, 0x14, 0x16,
        0x17, 0x18, 0x1A, 0x1D, 0x1F, 0x05, 0x07, 0x08, 0x09, 0x0A,
        0x0B, 0x0D, 0x11, 0x12, 0x13, 0x15, 0x19, 0x1C
    };
    static const u8 s_env_values[28] = {
        0x64, 0x64, 0x7F, 0x46, 0x1E, 0xC8, 0x6E, 0x28, 0xF0, 0x50,
        0xB4, 0x96, 0x78, 0x32, 0x3C, 0x3C, 0x32, 0x28, 0x1E, 0x28,
        0x3C, 0x32, 0xF0, 0xB4, 0x50, 0xB4, 0x78, 0x3C
    };

    g_egfield_w8_cam_pos.x = 0.0f;
    g_egmenu_fx_zero_vec.z = 0.0f;
    g_egmenu_fx_zero_vec.y = 0.0f;
    g_egmenu_fx_zero_vec.x = 0.0f;
    g_egfield_w8_cam_pos.z = 0.0f;
    g_egfield_w8_cam_pos.y = 0.0f;

    eganim_w8_normalize_vec3(&light_dir_0);
    eganim_w8_normalize_vec3(&light_dir_1);
    eganim_w8_normalize_vec3(&light_dir_2);

    g_egboot_vif_init_block_b.cols[0].x = eganim_w8_f32_from_bits(0x4E800000U);
    g_egboot_vif_init_block_b.cols[3].x = 1.0f;
    g_egboot_vif_init_block_a.cols[0].x = 0.0f;
    g_egboot_vif_init_block_a.cols[0].w = 0.0f;
    g_egboot_vif_init_block_a.cols[0].y = light_dir_1.x;
    g_egboot_vif_init_block_a.cols[1].y = light_dir_1.y;
    g_egboot_vif_init_block_a.cols[2].y = light_dir_1.z;
    g_egboot_vif_init_block_a.cols[0].z = light_dir_2.x;
    g_egboot_vif_init_block_a.cols[1].z = light_dir_2.y;
    g_egboot_vif_init_block_a.cols[2].z = light_dir_2.z;
    g_egboot_vif_init_block_b.cols[0].z = 0.0f;
    g_egboot_vif_init_block_b.cols[0].y = 0.0f;
    g_egboot_vif_init_block_b.cols[1].z = 0.0f;
    g_egboot_vif_init_block_b.cols[1].y = 0.0f;
    g_egboot_vif_init_block_b.cols[1].x = 0.0f;
    g_egboot_vif_init_block_b.cols[2].z = 0.0f;
    g_egboot_vif_init_block_b.cols[2].y = 0.0f;
    g_egboot_vif_init_block_b.cols[2].x = 0.0f;
    g_egboot_vif_init_block_b.cols[3].z = 1.0f;
    g_egboot_vif_init_block_b.cols[3].y = 1.0f;
    g_egboot_vif_init_block_a.cols[1].x = 0.0f;
    g_egboot_vif_init_block_a.cols[2].x = 0.0f;
    g_egboot_vif_init_block_a.cols[3].w = 0.0f;
    g_egboot_vif_init_block_a.cols[2].w = 0.0f;
    g_egboot_vif_init_block_a.cols[1].w = 0.0f;

    latch = eganim_w8_alloc_input_latch();
    g_eganim_input_latch = latch;
    g_eganim_menu_overlay = eganim_w8_alloc_menu_overlay();

    fill_cursor = g_egcore_draw_pool_cursor;
    latch->fill_buf_1c04 = fill_cursor;
    g_egcore_draw_pool_cursor = fill_cursor + (0x4000U / 4U);
    EgUtil_FillWords(fill_cursor, 0xFFFFFFFFU, 0x1000U);

    g_egcore_draw_pool_cursor = eganim_w8_align_u32_ptr16(g_egcore_draw_pool_cursor);
    g_egcore_draw_slice_cursor = eganim_w8_align_u32_ptr16(g_egcore_draw_slice_cursor);

    EgCore_InitEntitySlot(&latch->slot_0, &g_egscript_render_ctx_a, 7, NULL, NULL, NULL);
    EgCore_InitEntitySlot(&latch->slot_1, &g_egscript_render_ctx_b, 7, NULL, NULL, NULL);
    EgCore_InitEntitySlot(&latch->slot_2, &g_egscript_render_ctx_c, 7, NULL, NULL, NULL);

    latch = g_eganim_input_latch;
    latch->slot_2.cb_12c = EgBoot_LightVertsFloat;
    latch->slot_2.cb_130 = EgBoot_SubmitEntityGifTexturedLit;
    latch->slot_0.f0c = 1.0f;
    latch->slot_1.f0c = 1.0f;
    latch->slot_2.f0c = 1.0f;
    latch->slot_1.cb_124 = EgBoot_TransformProjectClipVerts;
    latch->slot_2.cb_124 = EgBoot_TransformProjectVerts;
    latch->slot_1.cb_12c = EgBoot_LightClampVerts;
    latch->slot_1.cb_130 = EgBoot_SubmitMeshGifTextured;
    latch->slot_2.slot_flags_128 = 0U;
    latch->slot_1.slot_flags_128 = 0U;

    EgAnim_AllocAndDownloadGsTexture(&latch->tex_ptrs_1bf0[0], 0x2740, 0, 0, 0x80, 0x80);
    GifDma_SendDefaultChain();
    EgAnim_AllocAndDownloadGsTexture(&g_eganim_input_latch->tex_ptrs_1bf0[1], 0x3540, 0, 0, 0x80, 0x200);
    GifDma_SendDefaultChain();
    EgAnim_AllocAndDownloadGsTexture(&g_eganim_input_latch->tex_ptrs_1bf0[2], 0x3640, 0, 0, 0x80, 0x200);
    GifDma_SendDefaultChain();
    EgAnim_AllocAndDownloadGsTexture(&g_eganim_input_latch->tex_ptrs_1bf0[3], 0x3740, 0, 0, 0x80, 0x200);
    GifDma_SendDefaultChain();
    EgAnim_AllocAndDownloadGsTexture(&g_eganim_input_latch->tex_ptrs_1bf0[4], 0x3840, 0, 0, 0x80, 0x200);
    GifDma_SendDefaultChain();

    latch = g_eganim_input_latch;
    latch->slot_1.f20 = 0.0f;
    latch->slot_0.f20 = 0.0f;
    latch->slot_1.f00 = 0.0f;
    latch->slot_0.f00 = -24.0f;
    latch->slot_0.f04 = 100.0f;
    latch->slot_0.f08 = g_eganim_w8_latch_f08;
    latch->slot_0.f24 = g_eganim_w8_latch_f24;
    latch->slot_1.f04 = 30.0f;
    latch->slot_1.f08 = g_eganim_w8_latch_f158;
    latch->slot_1.f24 = -0.25f;
    EgField_UpdateSkyMatrices();

    for (env_idx = 0U; env_idx < 28U; env_idx++) {
        g_egequip_env_state.bytes[0x100U + (u32)s_env_offsets[env_idx]] = s_env_values[env_idx];
    }

    g_eganim_w8_state_flag_a = 0U;
    g_eganim_w8_state_flag_b = 0U;
}

s32 EgAnim_RunStatusPreviewMenu(void) {
    u32 packed_tint;
    s32 fade_steps;

    EgAnim_InitStatusPreviewScene();

    if (g_eganim_w8_confirm_pending != 0U) {
        while (EgAnim_RunMenuConfirmLoop() != 0) {
        }
    }
    g_eganim_w8_confirm_pending = 0U;

    EgWorld_PlayEnvVoice(5, 0x19);
    EgScript_InitRenderBuffers(g_egcore_draw_pool_cursor);
    EgCore_BuildHudStripQuads();
    EgCore_InitDrawSliceDisplayEnv();
    EgCore_InitDrawSliceTexEnv();
    EgStage_LoadAnimTextureBank(0);

    g_eganim_input_latch->tex_bank_pending_1c09 = 1U;
    g_egequip_default_state_id = 0U;
    g_egutil_counter = 0U;

    packed_tint = ((u32)g_egcore_party_status.color_8c << 16) |
                  ((u32)g_egcore_party_status.color_8d << 8) |
                  (u32)g_egcore_party_status.color_8e;
    if ((packed_tint - 1U) < 0xFFU) {
        packed_tint |= 0x100U;
    }
    g_egcore_hud_overlay.tint_04 = packed_tint;

    while (1) {
        EgBoot_SyncAndSwapDisplayBuffers(0);
        EgWorld_PollPadInputsAndSyncSlots();
        if (g_eganim_input_latch->state_1c0c == 2U) {
            break;
        }

        EgAnim_UpdateStatusPreviewMenu();
        EgAnim_ProcessDrawQueue();
        EgAnim_RenderMenuAndHudOverlay();

        g_eganim_menu_overlay->anim_phase_393 = (u8)((g_egequip_default_state_id >> 1) % 12U);
        if (g_eganim_menu_overlay->anim_phase_393 == 7U) {
            g_eganim_menu_overlay->anim_phase_393 = 4U;
        } else if (g_eganim_menu_overlay->anim_phase_393 == 8U) {
            g_eganim_menu_overlay->anim_phase_393 = 2U;
        } else if (g_eganim_menu_overlay->anim_phase_393 >= 9U) {
            g_eganim_menu_overlay->anim_phase_393 = 0U;
        }

        EgBoot_SetGsTest(0x47, 1, 4, 0x80, 3, 0, 0, 1, 3);
        EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
        EgBoot_SetGsTex1(0x14, 0, 0, 1, 1, 0, 0, 0);

        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
        if ((g_eganim_input_latch->mode_1c0d == 15U) && (g_eganim_menu_overlay->state_391 == 4U)) {
            EgCore_EmitDmaAaLine(0x3C, 0x18A, 0x208, 0x20, 0x40, g_egcore_hud_overlay.tint_04, 4);
            EgCore_FlushGifPacket(0x14);
            EgMenu_RenderConfigMenu(g_eganim_menu_overlay);
        }

        if (g_eganim_menu_overlay->state_391 == 5U) {
            EgCore_EmitDmaAaLine(0x64, 0x18A, 0x1B8, 0x20, 0x40, g_egcore_hud_overlay.tint_04, 4);
            EgCore_FlushGifPacket(0x14);
            EgAnim_ResetDrawQueueCount();
            EgCombat_UpdateLoadMenuOverlay(g_eganim_menu_overlay);
        }

        EgCombat_UpdateAndDrawTextBox(&g_eganim_menu_overlay->text_box_398, 2);
        EgCombat_UpdateAndDrawTextBox(&g_eganim_menu_overlay->text_box_3a8, 1);

        FlushCache(0);
        eganim_w8_wait_dmac_d2();
        EgWorld_UpdateSoundChannels();
        sceGsSyncPath(0, 0);
        g_egequip_default_state_id++;
    }

    EgAnim_ResetDrawQueueCount();
    fade_steps = 1;
    do {
        EgBoot_SetGsTest(0x47, 1, 4, 0x80, 0, 0, 0, 1, 3);
        fade_steps--;
        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
        EgCore_EmitDmaAaLine(0, 0, 0x280, 0x1C0, 0x80, 0U, 1);
        EgCore_FlushGifPacket(0x14);
        FlushCache(0);
        eganim_w8_wait_dmac_d2();
        EgWorld_UpdateSoundChannels();
        sceGsSyncPath(0, 0);
        EgBoot_SyncAndSwapDisplayBuffers(0);
    } while (fade_steps != -1);

    g_egcore_draw_pool_cursor = g_egboot_main_heap_ptr;
    g_egcore_draw_slice_cursor = g_egboot_sub_heap_ptr;
    FlushCache(0);
    EgWorld_FlushFadeOutChannels();
    EgWorld_RestoreBanksAndStopSoundHandle(&g_egscript_gs_packet_table);
    EgWorld_StopPendingVoice();
    EgWorld_StopAndReleaseSoundHandle(&g_egfield_warp_sound_handle);

    packed_tint = ((u32)g_egcore_party_status.color_8c << 16) |
                  ((u32)g_egcore_party_status.color_8d << 8) |
                  (u32)g_egcore_party_status.color_8e;
    if ((packed_tint - 1U) < 0xFFU) {
        packed_tint |= 0x100U;
    }
    g_egcore_hud_overlay.tint_04 = packed_tint;

    return (s32)g_eganim_input_latch->result_1c0a;
}

void EgAnim_RunTexWorkFadeLoop(void) {
    s32 prev_ticks;

    EgAnim_InitHudTexWorkAndClear();
    EgBoot_FlushRenderPasses(0, 0, 0);
    EgAnim_StartTexSlotsStreamLoad();
    prev_ticks = Timer_GetTicks();

    while (1) {
        EgBoot_SyncAndSwapDisplayBuffers(Timer_GetTicks() - prev_ticks);
        prev_ticks = Timer_GetTicks();
        EgWorld_PollPadInputsAndSyncSlots();

        if (g_eganim_tex_work_buf->ready_40000 == 0U) {
            g_eganim_tex_work_buf->ready_40000 = (u8)EgAnim_PollTexSlotsStream();
        } else {
            if (EgAnim_UpdateTexWorkFadeState() == 5U) {
                break;
            }
            EgAnim_RenderTexWorkPass();
        }

        EgWorld_UpdateSoundChannels();
        sceGsSyncPath(0, 0);
        FlushCache(0);
        eganim_w8_wait_dmac_d2();
        g_egequip_default_state_id++;
    }

    EgBoot_UploadGsTexture(g_eganim_tex_work_buf, 0x1A40, 0, 0, 0x100, 0x100, 0);
    sceGsSyncPath(0, 0);
}

void EgAnim_RunHudMenuArenaLoop(void) {
    s32 prev_ticks;

    EgAnim_InitHudMenuArena();
    EgAnim_StartBgTexStreamLoad(0);
    prev_ticks = Timer_GetTicks();

    while (1) {
        EgBoot_SyncAndSwapDisplayBuffers(Timer_GetTicks() - prev_ticks);
        prev_ticks = Timer_GetTicks();
        EgWorld_PollPadInputsAndSyncSlots();

        if (g_eganim_hud_menu_layout->ready_40000 == 0U) {
            g_eganim_hud_menu_layout->ready_40000 = (u8)EgAnim_PollBgTexStream();
        } else {
            if (EgAnim_UpdateHudMenuState() == 6) {
                break;
            }
            EgAnim_RenderHudMenu();
        }

        EgWorld_UpdateSoundChannels();
        sceGsSyncPath(0, 0);
        FlushCache(0);
        eganim_w8_wait_dmac_d2();
        g_egequip_default_state_id++;
    }

    EgBoot_UploadGsTexture(g_eganim_hud_menu_layout, 0x1A40, 0, 0, 0x100, 0x100, 0);
    sceGsSyncPath(0, 0);
}

void EgAnim_InitDualFadeTask(EgAnimW8DualFadeTask *task) {
    u64 icon_tag = 0x8007F086213120C0ULL;
    EgAnimW8SpriteUvDesc uv_descs[7];
    u16 status_masks[7];
    EgAnimW8Vec4 rot_vec;
    EgAnimW8Vec4 pos_vec;
    EgAnimW8BoxRect quad_rect;
    EgAnimW8BoundsPair bounds;
    EgAnimW8DualFadeBody *body;
    EgAnimW8DualFadeSubObj *sub_obj;
    s32 fade38_state;
    s32 fade3c_state;
    s32 base_x;
    s32 base_y;
    s32 half_w;
    s32 title_y;
    s32 hp_x;
    s32 hp_y;
    s32 row_y_base;
    s32 def_y_base;
    s32 def_x;
    s32 row;
    s32 def_idx;
    const u8 *offense_text;

    memcpy(uv_descs, g_eganim_w8_status_icon_uvs, sizeof(uv_descs));
    memcpy(status_masks, g_eganim_w8_status_icon_masks, sizeof(status_masks));

    body = &task->body;
    sub_obj = &body->sub_70->obj;

    fade38_state = body->fade_38->state_40;
    if (fade38_state != 1) {
        return;
    }

    fade3c_state = body->fade_3c->state_40;
    if (fade3c_state != fade38_state) {
        return;
    }

    if (body->child_30 == NULL) {
        body->child_30 = EgWorld_CreateMenuArrowPairTask(1, 1);
    }

    if (body->paused_84 == 0) {
        EgAnimW8CameraNode *cam_node = body->cam_node_34;
        EgAnimW8PanelState *cam_panel;
        s32 cam_panel_state;
        u32 part_count;
        u32 part_idx;
        f32 extent_x;
        f32 extent_y;
        f32 extent_z;
        f32 max_extent;
        f32 scale;

        rot_vec = g_eganim_w8_default_rot_vec;
        memset(&pos_vec, 0, sizeof(pos_vec));
        pos_vec.w = 1.0f;

        cam_panel_state = cam_node->panel_10->state_40;
        if (cam_panel_state != fade3c_state) {
            return;
        }
        if (EgStage_StepEquipPreviewLoad(0) != cam_panel_state) {
            return;
        }

        g_egworld_w7_mesh_ctx.mat_ptr_120[0] = g_egboot_vif_init_block_a;
        g_egworld_w7_mesh_ctx.mat_ptr_120[1] = g_egboot_vif_init_block_b;
        EgField_UpdateEntityAnimAlt(&g_egworld_w7_mesh_ctx, 0, 1);
        EgBoot_UpdateNodeTransformFlip(&g_egworld_w7_mesh_ctx);

        bounds.min_vec.x = g_eganim_w8_bounds_init_min;
        bounds.min_vec.y = g_eganim_w8_bounds_init_min;
        bounds.min_vec.z = g_eganim_w8_bounds_init_min;
        bounds.min_vec.w = 0.0f;
        bounds.max_vec.x = g_eganim_w8_bounds_init_max;
        bounds.max_vec.y = g_eganim_w8_bounds_init_max;
        bounds.max_vec.z = g_eganim_w8_bounds_init_max;
        bounds.max_vec.w = 0.0f;

        part_count = (u32)g_egworld_w7_mesh_ctx.rig_110->part_header_20->count_01;
        for (part_idx = 0U; part_idx < part_count; part_idx++) {
            const EgAnimW8MeshPart *part = &g_egworld_w7_mesh_ctx.parts_118->parts_00[part_idx];
            u32 anim_slot = (u32)part->anim_slot_ae;
            const EgAnimW8MeshAnimEntry *anim_entry;
            const EgAnimW8Matrix4 *parent_mat;
            u32 vtx_count;
            u32 vtx_idx;

            if (anim_slot == 0xFFU) {
                continue;
            }

            anim_entry = &g_egworld_w7_mesh_ctx.rig_110->anim_table_08->entries[anim_slot];
            vtx_count = (u32)anim_entry->vertex_count_38;
            if (vtx_count == 0U) {
                continue;
            }

            parent_mat = &g_egworld_w7_mesh_ctx.parts_118->parts_00[part->parent_idx_ad].world_mat_00;
            for (vtx_idx = 0U; vtx_idx < vtx_count; vtx_idx++) {
                EgAnimW8Vec4 transformed = eganim_w8_mul_mat_vec4(parent_mat, &anim_entry->vertices_3c[vtx_idx]);
                eganim_w8_expand_bounds(&bounds, &transformed);
            }
            FlushCache(0);
        }

        cam_panel = cam_node->panel_10;
        quad_rect.x = cam_panel->x_20 + 2;
        quad_rect.y = cam_panel->y_24 + 2;
        quad_rect.w = cam_panel->w_28 - 4;
        quad_rect.h = cam_panel->h_2c - 4;

        extent_x = bounds.max_vec.x - bounds.min_vec.x;
        extent_y = bounds.max_vec.y - bounds.min_vec.y;
        extent_z = bounds.max_vec.z - bounds.min_vec.z;

        max_extent = 0.0f;
        if (0.0f < extent_x) {
            max_extent = extent_x;
        }
        if (max_extent < extent_y) {
            max_extent = extent_y;
        }
        if (max_extent < extent_z) {
            max_extent = extent_z;
        }

        body->delta_00 = extent_x / 80.0f;
        body->delta_04 = extent_y / 80.0f;
        body->delta_08 = extent_z / 20.0f;
        body->half_extent_10.x = extent_x * 0.5f;
        body->half_extent_10.y = extent_y * 0.5f;
        body->half_extent_10.z = extent_z * 0.5f;

        scale = (g_eganim_shared_scalar * max_extent) / (f32)quad_rect.w - 1000.0f;
        cam_node->vel_ptr_14 = EgWorld_CreateParticleQuadTask(3, &quad_rect, &bounds, &rot_vec, &pos_vec, scale);
    }

    base_x = body->fade_38->x_20;
    base_y = body->fade_38->y_24;
    half_w = body->fade_38->w_28 >> 1;

    hp_x = (body->paused_84 == 1) ? (base_x + 8) : 0x20;
    hp_y = (body->paused_84 == 1) ? (base_y + 8) : 0x15E;
    body->slots_40[0] = EgWorld_CreateMenuBoxTask(hp_x, hp_y, g_eganim_w8_str_hp, 0x7F, 0x00F43400U, 0x40, 0);

    title_y = (body->paused_84 == 1) ? (base_y + 0x1E) : (base_y + 0x0A);
    body->slots_40[9] = EgWorld_CreateMenuBoxTask(base_x + 8, title_y, g_eganim_w8_str_offense_status, 0x7F, 0x00F43400U, 0x40, 0);
    body->slots_40[10] = EgWorld_CreateMenuBoxTask(base_x + half_w + 0x10, title_y, g_eganim_w8_str_defense_status, 0x7F, 0x00F43400U, 0x40, 0);

    if (body->paused_84 == 0) {
        s32 height_cm = body->info_78->height_14 / 10;
        s32 digits = 1;
        s32 rem = height_cm;

        body->slots_40[2] = EgWorld_CreateMenuBoxTask(0x20, 0x122, g_eganim_w8_str_name, 0x7F, 0x00F43400U, 0x40, 0);
        body->slots_40[3] = EgWorld_CreateMenuBoxTask(0x61, 0x122, body->info_78->name_00, 0x7F, 0x00F43400U, 0x40, 0);
        body->slots_40[4] = EgWorld_CreateMenuBoxTask(0x20, 0x140, g_eganim_w8_str_height, 0x7F, 0x00F43400U, 0x40, 0);

        if ((rem / 10) != 0) {
            do {
                rem /= 10;
                digits++;
            } while ((rem / 10) != 0);
        }

        body->slots_40[5] = EgWorld_CreateDigitLabelTask(0x65, 0x146, height_cm, digits, 0, 0x7F, 0x00808080U, 0x00F43400U, 0);
        body->slots_40[6] = EgWorld_CreateMenuBoxTask(0x61 + digits * 12, 0x140, g_eganim_w8_str_cm, 0x7F, 0x00F43400U, 0x40, 0);
        body->slots_40[7] = EgWorld_CreateMenuBoxTask(0x20, 0x17C, g_eganim_w8_str_resist_table, 0x7F, 0x00F43400U, 0x40, 0);
    }

    if (body->paused_84 == 1) {
        body->slots_40[1] = EgWorld_CreateDigitLabelTask(base_x + 0x46, base_y + 0x0C, (s32)body->stats_7c->hp_02, 4, 0, 0x7F, 0x00808080U, 0x00F43400U, 0);
    } else {
        s32 hp_val = (s32)body->stats_7c->hp_02;
        s32 digits = 1;
        s32 rem = hp_val;

        if ((rem / 10) != 0) {
            do {
                rem /= 10;
                digits++;
            } while ((rem / 10) != 0);
        }

        body->slots_40[1] = EgWorld_CreateDigitLabelTask(0x65, 0x164, hp_val, digits, 0, 0x7F, 0x00808080U, 0x00F43400U, 0);
    }

    body->str_len_2f = 0U;
    if (body->stats_7c->resist_f0[0] != 0U) {
        eganim_w8_copy_chars(body->resist_buf_20, g_eganim_w8_str_resist_table, 2U);
        body->str_len_2f = (u8)(body->str_len_2f + 2U);
    }
    if (body->stats_7c->resist_f0[1] != 0U) {
        eganim_w8_copy_chars(body->resist_buf_20 + body->str_len_2f, g_eganim_w8_str_resist_table + 2, 2U);
        body->str_len_2f = (u8)(body->str_len_2f + 2U);
    }
    if (body->stats_7c->resist_f0[3] != 0U) {
        eganim_w8_copy_chars(body->resist_buf_20 + body->str_len_2f, g_eganim_w8_str_resist_table + 4, 2U);
        body->str_len_2f = (u8)(body->str_len_2f + 2U);
    }
    if (body->stats_7c->resist_f0[2] != 0U) {
        eganim_w8_copy_chars(body->resist_buf_20 + body->str_len_2f, g_eganim_w8_str_resist_table + 6, 2U);
        body->str_len_2f = (u8)(body->str_len_2f + 2U);
    }
    if (body->str_len_2f == 0U) {
        eganim_w8_copy_chars(body->resist_buf_20, g_eganim_w8_str_resist_table + 8, 4U);
        body->str_len_2f = (u8)(body->str_len_2f + 4U);
    }
    body->resist_buf_20[body->str_len_2f] = 0U;

    body->slots_40[8] = EgWorld_CreateMenuBoxTask(
        (body->paused_84 == 1) ? (base_x + half_w + 0x10) : 0x70,
        (body->paused_84 == 1) ? (base_y + 8) : 0x17C,
        body->resist_buf_20,
        0x7F,
        0x00F43400U,
        0x40,
        0
    );

    row_y_base = base_y + ((body->paused_84 == 1) ? 0x1E : 0x32);
    offense_text = body->text_blob_74 + body->info_78->offense_text_off_18;

    for (row = 0; row < 4; row++) {
        s32 row_y = row_y_base + row * 40;
        sub_obj->ptrs_00[row * 2] = EgWorld_CreateMenuBoxTask(base_x + 8, row_y, g_eganim_w8_str_bullet, 0x7F, 0x00F43400U, 0x40, 0);

        if (row < (s32)body->info_78->offense_count_11) {
            const EgAnimW8CharStatsEntry *entry = &body->stats_7c->offense_80[row];
            s32 icon_x = base_x + 0x26;
            s32 icon_idx;
            s32 drawn = 0;

            sub_obj->ptrs_00[row * 2 + 1] = EgWorld_CreateMenuBoxTask(base_x + 0x1A, row_y, offense_text, 0x7F, 0x00F43400U, 0x40, 0);
            if (row < ((s32)body->info_78->offense_count_11 - 1)) {
                while (*offense_text != 0U) {
                    offense_text++;
                }
                offense_text++;
            }

            sub_obj->panels_78[row] = EgWorld_CreateStatBarTask(
                (s32)body->paused_84,
                base_x + 0x3C,
                row_y + 0x1A,
                100,
                (s32)entry->power_0e,
                999,
                0,
                1,
                1,
                0x00F43400U
            );

            for (icon_idx = 0; (icon_idx < 7) && (drawn < 2); icon_idx++) {
                if ((entry->status_mask_16 & status_masks[icon_idx]) != 0U) {
                    sub_obj->ptrs_20[row * 2 + drawn] = EgWorld_CreateMenuSpriteTask(
                        &icon_tag,
                        &uv_descs[icon_idx],
                        icon_x << 4,
                        (row_y + 0x14) << 4,
                        0x7F,
                        0x00808080U,
                        0x00F43400U
                    );
                    icon_x -= 0x14;
                    drawn++;
                }
            }
        } else {
            sub_obj->ptrs_00[row * 2 + 1] = EgWorld_CreateMenuBoxTask(base_x + 0x1A, row_y, g_eganim_w8_str_bullet + 0x20, 0x7F, 0x00F43400U, 0x40, 0);
        }
    }

    def_y_base = base_y + ((body->paused_84 == 1) ? 0x28 : 0x3C);
    def_x = base_x + half_w;
    for (def_idx = 0; def_idx < 7; def_idx++) {
        sub_obj->extra_40[def_idx] = EgWorld_CreateMenuSpriteTask(
            &icon_tag,
            &uv_descs[def_idx],
            (def_x + 0x14) << 4,
            (def_y_base + def_idx * 0x14) << 4,
            0x7F,
            0x00808080U,
            0x00F43400U
        );
        sub_obj->panel_5c[def_idx] = EgWorld_CreateStatBarTask(
            (s32)body->paused_84,
            def_x + 0x2C,
            def_y_base + 5 + def_idx * 0x14,
            100,
            (s32)body->stats_7c->defense_f8[def_idx],
            1000,
            0,
            1,
            2,
            0x00F43400U
        );
    }

    body->slots_40[11] = EgWorld_CreateMenuBoxTask(
        body->fade_3c->x_20 + 2,
        body->fade_3c->y_24 + 2,
        body->text_blob_74 + body->info_78->desc_text_off_1c,
        0x7F,
        0x00F43400U,
        0x40,
        0
    );

    task->callback = EgAnim_UpdateDualFadeTask;
}
