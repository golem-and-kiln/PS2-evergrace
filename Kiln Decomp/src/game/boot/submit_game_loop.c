#include "boot/submit_game_loop.h"

static void egboot_w10_free_sound_handles(s32 start_idx, s32 end_idx) {
    s32 i;

    for (i = start_idx; i <= end_idx; i++) {
        EgWorld_StopAndReleaseSoundHandle(&g_egscript_gs_packet_table.handles[i]);
    }
}

static void egboot_w10_free_slot_tags(s32 start_idx, s32 end_idx) {
    s32 i;

    for (i = start_idx; i <= end_idx; i++) {
        EgScript_FreeSlotTag(g_egfield_w7_equip_slot_id_remaps[i]);
    }
}

static void egboot_w10_wait_gif_dma_and_tick(void) {
    sceGsSyncPath(0, 0);
    FlushCache(0);
    while (egboot_w10_is_dmac_gif_busy() != 0) {
    }
    g_egequip_default_state_id += 1U;
    EgUtil_NextCounter();
}

static void egboot_w10_update_and_render_frame(void) {
    EgBoot_UpdateSceneNodeVisibility();
    EgRender_UpdateAmbientParticles();
    EgBoot_UpdateFogMipAndOverlayState();
    EgScript_UpdateCombatEffectSlots();
    EgMenu_ProcessDrawPackets();
    EgEquip_SyncAttachedEffectActors();
    EgEquip_UpdateTargetsAndEffects();
    EgField_UpdatePlayerAndSceneFrame();
    EgField_UpdateCameraAndSky(0);
    EgMenu_UpdateAllTasks();
    EgBoot_UpdateFrameScene();
    EgEquip_UpdateAllActors();
    EgAi_UpdateAllDynamicEntities();
    EgRender_UpdateParticlePhysics();
    EgRender_UpdateEffectSlots();
    EgCore_UpdateHudOverlay(0);
    EgAnim_StepStreamMonitor();
    EgRender_TickAmbientSlotPool();
    EgBoot_RenderSceneFrame(1);
    EgAnim_ProcessDrawQueue();
    EgWorld_StepStageAudioSync();
    EgWorld_UpdateSoundChannels();
}

static s32 egboot_w10_run_active_scene_loop(u32 start_ticks) {
    u32 prev_ticks = start_ticks;
    s32 first_sync = 1;

    for (;;) {
        if (!first_sync || g_egrender_command_pending == 0) {
            if (g_egrender_command_pending == 0) {
                EgBoot_SyncAndSwapDisplayBuffers((s32)(Timer_GetTicks() - prev_ticks));
            }
        }
        first_sync = 0;

        prev_ticks = Timer_GetTicks();
        EgWorld_PollPadInputsAndSyncSlots();

        if (g_egboot_w10_frame_repeat_count > 0) {
            EgBoot_StepAndRenderFrame(1);
            g_egboot_w10_frame_repeat_count -= 1;
            egboot_w10_wait_gif_dma_and_tick();
            continue;
        }

        EgBoot_UpdateViewScreenMatrices(1);
        EgCore_ClearTransientTaskSlots();
        EgRender_ProcessScriptSlots();

        if (g_egcombat_prev_menu_state != g_egequip_reward_table || g_eganim_scene_slot != -1) {
            break;
        }

        if (g_egfield_w10_action_idle_flag == 0 && g_egcore_overlay_locked == 0 && g_egequip_default_state_id >= 2U) {
            s32 exit_scene = 0;
            s32 pause_res = EgStage_RunPauseMenuLoop();

            switch (pause_res) {
            case 1:
                g_egcombat_prev_menu_state = 0x66;
                exit_scene = 1;
                break;
            case 2:
                g_eganim_scene_slot = (s32)(g_egcore_party_status.flags_00 & 1U);
                exit_scene = 1;
                break;
            case 3:
                exit_scene = 1;
                break;
            default:
                break;
            }

            if (exit_scene != 0) {
                break;
            }
        }

        if (g_egfield_w10_action_idle_flag == 0 && g_egcore_overlay_locked == 0 && g_egequip_default_state_id >= 2U) {
            EgCombat_RunTitleOverlayLoop();
        }

        if (*g_egworld_mapped_table_a.status_ptr_20 == 1U) {
            EgCore_TriggerOverlaySlotCheck();
        }

        if (g_eganim_w6_area_flag_value != -1) {
            EgCombat_RunPromptModalLoop(g_eganim_w6_area_flag_value);
            g_eganim_w6_area_flag_value = -1;
        }

        egboot_w10_update_and_render_frame();
        egboot_w10_wait_gif_dma_and_tick();
    }

    return 0;
}

static void egboot_w10_init_and_run_stage(void) {
    u32 start_ticks;

    g_egequip_default_state_id = 0U;
    g_egboot_w10_frame_repeat_count = 0;
    g_eganim_scene_slot = -1;
    g_egscript_gs_upload_pending = 0;

    EgBoot_InitGraphicsState();
    EgEquip_ResetActorPools();
    EgStage_LoadStageSceneData(g_egequip_reward_table);
    EgMenu_ResetAllState();
    EgRender_InitRenderState();
    EgMenu_ClearTitleOverlay();
    EgCore_RefreshHudAndTriggerEffect();
    EgAnim_InitDefaultStreamLayout();
    EgCore_BuildHudStripQuads();
    EgField_InitPlayerSpawnAndScene();
    EgField_UpdateRootSceneVisibility();
    EgRender_AssignObjectSlots(&g_egfield_spawn_pos);
    EgRender_AssignObjectSlots(&g_egboot_root_scene_node);
    EgField_ResetStageVisualState();
    EgScript_ResetCombatEffectSlots();
    EgCore_ClearAllTaskSlots();
    EgEquip_InitTargetActorsFrameState();
    EgRender_ResetSlotPool();
    EgMenu_ClearDrawPackets();
    EgRender_InitParticlePool();
    EgRender_ResetEffectSlots();
    EgAnim_ResetDrawQueueCount();
    g_egrender_active_command_id = 0U;
    EgRender_ResetCommandSlots();
    atof(0);

    g_egboot_prev_layer_mask = 0xFFFFFFFFU;
    g_egboot_scene_dirty_flag = 1;
    g_eganim_w6_area_flag_value = -1;
    g_egcombat_prev_menu_state = g_egequip_reward_table;
    g_egboot_visibility_mode = 1;
    g_egboot_active_layer_mask = 0U;
    g_egfield_w10_action_idle_flag = 0;
    g_egcore_overlay_locked = 0;

    EgBoot_ResetSlotTables();
    EgBoot_InitVif1MainChain(1);

    if (g_egequip_reward_table == 0x23) {
        EgScript_InitRenderBuffers(1);
    } else {
        EgScript_InitRenderBuffers(0);
    }

    EgCombat_UpdateScreenMetrics();
    EgWorld_ResetAllSoundState();
    EgWorld_SetSoundModeFlag(0);
    while (EgWorld_StepStageAudioSync() == 1) {
        sceGsSyncV(0);
    }

    EgWorld_ResetPadAndPendingState();
    FlushCache(0);
    start_ticks = Timer_GetTicks();
    g_egboot_field_skip_count = 0;
    sceGsSyncV(0);

    egboot_w10_run_active_scene_loop(start_ticks);
}

void EgBoot_MainGameLoop(void) {
    EgBootW10Vec4 clear_vec;

    memset(&clear_vec, 0, sizeof(clear_vec));
    EgUtil_StartSystemTimer();
    EgStage_ClearSaveChunkB();
    g_egutil_counter = 0U;
    EgStage_ResetMenuAndHudState();
    EgAnim_ApplyDefaultOverlayStyle();
    EgWorld_InitPadPortsAndSync();
    EgAi_LoadAndInitStageTables();
    SCE__internal_sub_001DA840(Timer_GetTicks());

    g_egmenu_w6_transition_scroll = (s32)(((u32)(rand() & 0xFFFF) * 0x280U) >> 16);
    g_egboot_w10_rand_shift13 = (u32)(rand() & 0xFFFF) >> 13;

    for (;;) {
        s32 restart_outer = 0;

        g_egcore_draw_pool_cursor = egboot_w10_u8_to_u32_ptr(g_egboot_main_heap_ptr);
        g_egcore_draw_slice_cursor = g_egboot_sub_heap_ptr;
        g_egequip_locked_target_id = -1;
        g_eganim_default_area = 0;
        g_egcombat_prev_menu_state = 0;

        EgAnim_InitEquipmentPreviewStats();
        EgScript_UploadSceneVramResources();
        EgAnim_RunStatusPreviewMenu();
        EgAnim_ResetDrawQueueCount();

        g_egfield_draw_dist_index = 1;
        g_egcore_draw_pool_cursor = egboot_w10_u8_to_u32_ptr(g_egboot_main_heap_ptr);
        g_egcore_draw_slice_cursor = g_egboot_sub_heap_ptr;
        g_egai_w6_render_pipeline_ready = 0;

        EgWorld_ApplyRemappedTables(1);
        EgCore_InitDrawSliceDisplayEnv();
        EgCore_InitDrawSliceTexEnv();
        EgBoot_FlushRenderPasses(0, 0, 0);
        EgScript_UploadVramTextures();
        EgAi_LoadPartyStageResources();

        g_egboot_w10_saved_draw_pool_cursor = g_egcore_draw_pool_cursor;
        g_egboot_w10_saved_draw_slice_cursor = g_egcore_draw_slice_cursor;

        while (restart_outer == 0) {
            s32 restart_middle = 0;

            g_egcore_draw_pool_cursor = g_egboot_w10_saved_draw_pool_cursor;
            g_egcore_draw_slice_cursor = g_egboot_w10_saved_draw_slice_cursor;

            EgWorld_EnsurePartyArchiveLoaded();
            EgBoot_FlushRenderPasses(0, 0, 0);
            EgStage_LoadHudTextures(-1);
            EgAi_InitPartyRenderPipeline(0);

            g_egboot_boot_status_arg = g_egcore_draw_pool_cursor;
            g_egboot_w10_saved_boot_slice_cursor = g_egcore_draw_slice_cursor;
            EgStage_LoadHudTextures(0);

            while (restart_outer == 0 && restart_middle == 0) {
                s32 scene_slot;

                g_egcore_draw_pool_cursor = g_egboot_boot_status_arg;
                g_egcore_draw_slice_cursor = g_egboot_w10_saved_boot_slice_cursor;

                egboot_w10_init_and_run_stage();

                EgWorld_ResetChannelZero();
                EgBoot_FlushRenderPasses(0, 0, 0);
                FlushCache(0);

                g_egmenu_w6_transition_scroll = (s32)(((u32)(rand() & 0xFFFF) * 0x280U) >> 16);
                g_egboot_w10_rand_shift13 = (u32)(rand() & 0xFFFF) >> 13;

                EgWorld_ClearActiveBgmState();
                EgWorld_RestoreBanksAndStopSoundHandle(&g_egscript_gs_packet_table);
                EgWorld_FlushFadeOutChannels();
                egboot_w10_free_sound_handles(7, 15);
                EgWorld_ResetAllSoundState();
                EgWorld_StopPendingVoice();
                EgScript_FreeSlotTag(1);
                egboot_w10_free_slot_tags(11, 20);

                if (EgCombat_RunCameraPreviewLoop() != 0) {
                    EgBoot_RunMemoryCardBootCheck();
                }

                if (g_egcombat_prev_menu_state == 0x66) {
                    EgScript_FreeSlotTag(0);
                    restart_outer = 1;
                    break;
                }

                if (g_egcombat_prev_menu_state == 0x67) {
                    EgScript_FreeSlotTag(0);
                    EgWorld_LoadCdArchive(0, g_egboot_main_heap_ptr + 0x1000, 0x010FF000);
                    restart_outer = 1;
                    break;
                }

                if (g_egcombat_prev_menu_state == 0x65) {
                    s32 menu_res;

                    egboot_w10_free_sound_handles(3, 6);
                    egboot_w10_free_slot_tags(0, 9);
                    menu_res = EgBoot_RunLoadOrExitMenu();

                    if (menu_res == 0) {
                        EgWorld_StopAndReleaseSoundHandle(&g_egscript_gs_packet_table.handles[2]);
                        g_egcore_draw_pool_cursor = g_egboot_w10_saved_draw_pool_cursor;
                        EgStage_LoadHudTextures(-1);
                        restart_middle = 1;
                        break;
                    }

                    if (menu_res == 1) {
                        EgWorld_StopAndReleaseSoundHandle(&g_egscript_gs_packet_table.handles[2]);
                        EgScript_FreeSlotTag(0);
                        restart_outer = 1;
                        break;
                    }
                }

                g_eganim_default_area = g_egequip_reward_table;
                g_egequip_reward_table = g_egcombat_prev_menu_state % 100;
                scene_slot = g_eganim_scene_slot;

                if (scene_slot != -1) {
                    u32 side_bit = (u32)scene_slot & 1U;

                    g_egcore_party_status.flags_00 = (g_egcore_party_status.flags_00 & ~1U) | side_bit;
                    egboot_w10_free_sound_handles(2, 6);
                    egboot_w10_free_slot_tags(0, 9);
                    g_egcore_draw_pool_cursor = g_egboot_w10_saved_draw_pool_cursor;
                    EgStage_LoadHudTextures(-1);
                    g_eganim_default_area = (s32)g_egcore_hud_overlay.area_ids[g_egcore_party_status.flags_00 & 1U];
                    restart_middle = 1;
                } else {
                    g_egcore_draw_pool_cursor = g_egboot_boot_status_arg;
                    EgStage_LoadHudTextures(-1);
                    if (g_egequip_reward_table != 0x23 && g_eganim_default_area != 0x23) {
                        g_egequip_locked_target_id = -1;
                    }
                }
            }
        }
    }
}

static s32 egboot_w10_matches_group_a(const EgBootW10RigPart *meta) {
    if (meta == g_egfield_spawn_pos.skel_meta) {
        return 1;
    }
    if (meta == g_egfield_equip_slots[0].skel_meta) {
        return 1;
    }
    if (meta == g_egfield_equip_slots[1].skel_meta) {
        return 1;
    }
    if (meta == g_egfield_equip_slots[2].skel_meta) {
        return 1;
    }
    if (meta == g_egfield_equip_slots[3].skel_meta) {
        return 1;
    }
    return 0;
}

static s32 egboot_w10_matches_group_b(const EgBootW10RigPart *meta) {
    if (meta == g_egboot_root_scene_node.skel_meta) {
        return 1;
    }
    if (meta == g_egmenu_alt_sub_entities[0].skel_meta) {
        return 1;
    }
    if (meta == g_egmenu_alt_sub_entities[1].skel_meta) {
        return 1;
    }
    if (meta == g_egmenu_alt_sub_entities[2].skel_meta) {
        return 1;
    }
    if (meta == g_egmenu_alt_sub_entities[3].skel_meta) {
        return 1;
    }
    return 0;
}

static EgBootW10RigPart *egboot_w10_upload_group_a_textures(EgBootW10RigPart *last_meta) {
    if (last_meta == g_egfield_spawn_pos.skel_meta) {
        return last_meta;
    }
    EgBoot_UploadGsTexture(g_egfield_equip_slots[0].skel_meta->tex_ptr_30, 0x1E40, 0, 0, 0x100, 0x20, 0);
    EgBoot_UploadGsTexture(g_egmenu_w6_equip_bg_tex, 0x1EC0, 0, 0, 0x700, 0x20, 0);
    return g_egfield_spawn_pos.skel_meta;
}

static EgBootW10RigPart *egboot_w10_upload_group_b_textures(EgBootW10RigPart *last_meta) {
    if (last_meta == g_egboot_root_scene_node.skel_meta) {
        return last_meta;
    }
    EgBoot_UploadGsTexture(g_egmenu_alt_sub_entities[0].skel_meta->tex_ptr_30, 0x1E40, 0, 0, 0x100, 0x20, 0);
    EgBoot_UploadGsTexture(g_egfield_w7_equip_tex_bank_b0, 0x1EC0, 0, 0, 0x700, 0x20, 0);
    return g_egboot_root_scene_node.skel_meta;
}

static EgBootW10RigPart *egboot_w10_upload_single_node_tex(EgBootW10SceneNode *node, EgBootW10RigPart *last_meta, s32 shift_kind) {
    EgBootW10RigPart *meta = node->skel_meta;

    if (last_meta == meta) {
        return last_meta;
    }
    if (meta->tex_ptr_30 != NULL) {
        s32 width;

        if (shift_kind == 0x131) {
            width = (s32)meta->flags_24->width_shift_131 << 6;
        } else if (shift_kind == 0x18) {
            width = (s32)meta->flags_24->width_shift_18 << 6;
        } else {
            width = (s32)meta->flags_24->width_shift_00 << 6;
        }
        EgBoot_UploadGsTexture(meta->tex_ptr_30, 0x1E40, 0, 0, width, 0x20, 0);
        return node->skel_meta;
    }
    return last_meta;
}

static EgBootW10RigPart *egboot_w10_render_party_rig_parts(EgBootW10SceneNode *node, EgBootW10RigPart *last_meta, s32 swap_anim) {
    EgBootW10RigPart *saved_meta;
    void *saved_anim = NULL;
    s32 i;

    last_meta = egboot_w10_upload_group_a_textures(last_meta);
    if (swap_anim != 0) {
        saved_anim = node->anim_118;
        node->anim_118 = g_egfield_spawn_pos.anim_118;
    }
    saved_meta = node->skel_meta;
    for (i = 0; i < 4; i++) {
        node->skel_meta = &g_egfield_player_rigs[i];
        EgBoot_DispatchNodeRender(node, 0, NULL);
    }
    node->skel_meta = saved_meta;
    if (swap_anim != 0) {
        node->anim_118 = saved_anim;
    }
    return last_meta;
}

void EgBoot_SubmitOtRenderBuckets(void) {
    EgBootW10RigPart *last_uploaded_meta = (EgBootW10RigPart *)(uintptr_t)0xFFFFFFFFU;
    s32 bucket_idx;

    for (bucket_idx = 0; bucket_idx < EGBOOT_W10_OT_BUCKET_COUNT; bucket_idx++) {
        EgBootW10SceneNode *node = g_egboot_slot_id_table_a[bucket_idx];

        while (node != EGBOOT_W10_OT_SENTINEL) {
            u8 vis_stage = node->vis_stage;
            s32 check_child_shadow = 1;

            switch (vis_stage) {
            case 0:
            case 6:
                if (egboot_w10_matches_group_a(node->skel_meta) != 0 && egboot_w10_matches_group_a(last_uploaded_meta) == 0) {
                    last_uploaded_meta = egboot_w10_upload_group_a_textures(last_uploaded_meta);
                }
                if (egboot_w10_matches_group_b(node->skel_meta) != 0 && egboot_w10_matches_group_b(last_uploaded_meta) == 0) {
                    last_uploaded_meta = egboot_w10_upload_group_b_textures(last_uploaded_meta);
                }
                EgBoot_DispatchNodeRender(node, 0, NULL);
                break;

            case 1:
            case 2:
                EgBoot_DispatchNodeRender(node, (s32)node->ot_split_mode_13e, NULL);
                break;

            case 3: {
                u8 sub_mode = egboot_w10_node_sub_mode(node);

                if (sub_mode == 0U) {
                    last_uploaded_meta = egboot_w10_upload_single_node_tex(node, last_uploaded_meta, 0x131);
                    EgBoot_DispatchNodeRender(node, (s32)node->ot_split_mode_13e, NULL);
                } else if (sub_mode == 1U) {
                    last_uploaded_meta = egboot_w10_render_party_rig_parts(node, last_uploaded_meta, 1);
                } else if (sub_mode == 2U) {
                    last_uploaded_meta = egboot_w10_render_party_rig_parts(node, last_uploaded_meta, 0);
                } else {
                    check_child_shadow = 0;
                }
                break;
            }

            case 4:
                last_uploaded_meta = egboot_w10_upload_single_node_tex(node, last_uploaded_meta, 0x18);
                EgBoot_DispatchNodeRender(node, 0, NULL);
                break;

            case 5:
                last_uploaded_meta = egboot_w10_upload_single_node_tex(node, last_uploaded_meta, 0x00);
                EgBoot_DispatchNodeRender(node, 0, NULL);
                break;

            case 9:
                last_uploaded_meta = egboot_w10_upload_single_node_tex(node, last_uploaded_meta, 0x131);
                EgBoot_DispatchNodeRender(node, 0, NULL);
                break;

            case 7:
            case 8:
            default:
                EgBoot_DispatchNodeRender(node, 0, NULL);
                break;
            }

            if (check_child_shadow != 0 && node->vis_stage == 1U && node->user_data != NULL) {
                if (node->user_data->shadow_active_ptr_10 != NULL && node->user_data->shadow_active_ptr_10[0] != 0U) {
                    EgBoot_RenderNodeShadowPass(node, 0);
                }
            }

            node = node->ot_next;
        }
    }
}

void EgBoot_SubmitFadeBlendOverlay(const EgBootW10OverlayCmd *cmd) {
    u32 copy_buf_idx = (g_eganim_active_buffer != 0) ? 0U : 1U;
    u8 *base_buf = g_eganim_copy_buffers[copy_buf_idx];
    u32 half_pix_y = (g_eganim_active_buffer != 0) ? 0U : 8U;
    u8 *slice_ptrs[EGBOOT_W10_SLICE_COUNT];
    EgBootW10Qword *pkt_base;
    EgBootW10Qword *pkt;
    u64 tex0_base;
    s32 i;

    slice_ptrs[0] = base_buf;
    slice_ptrs[1] = base_buf + 0x3E800U;
    slice_ptrs[2] = base_buf + 0x7D000U;

    pkt_base = egboot_w10_gif_buf(g_egcore_gif_buffer_index);
    pkt = pkt_base;

    pkt->words[0] = 0x8005U;
    pkt->words[1] = 0x10000000U;
    pkt->words[2] = 0x0EU;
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

    pkt->dwords[0] = 0x60ULL;
    pkt->dwords[1] = 0x14ULL;
    pkt++;

    pkt->dwords[0] = 0x5ULL;
    pkt->dwords[1] = 0x8ULL;
    pkt++;

    GifDma_SendScratchpadChain((u32)(uintptr_t)pkt_base, egboot_w10_qwc_diff(pkt, pkt_base));
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index == 0U) ? 1U : 0U;

    for (i = 0; i < EGBOOT_W10_SLICE_COUNT; i++) {
        s32 y_off = g_egboot_w10_slice_y_offsets[i];
        s32 slice_h = g_egboot_w10_slice_heights[i];

        EgBoot_UploadGsTexture(slice_ptrs[i], 0x1A40, 0, 0, EGBOOT_W10_SCREEN_W, slice_h, 0);

        pkt_base = egboot_w10_gif_buf(g_egcore_gif_buffer_index);
        pkt = pkt_base;

        pkt->words[0] = 0x1U;
        pkt->words[1] = 0x10000000U;
        pkt->words[2] = 0x0EU;
        pkt->words[3] = 0x0U;
        pkt++;

        tex0_base = 0x0000000668001A40ULL | (((g_egcore_display_env.tex_reg_60 >> 16) & 0x3FULL) << 14);
        pkt->dwords[0] = tex0_base;
        pkt->dwords[1] = 0x06ULL;
        pkt++;

        pkt->words[0] = 0x8002U;
        pkt->words[1] = 0x30AB4000U;
        pkt->words[2] = 0x513U;
        pkt->words[3] = 0x0U;
        pkt++;

        pkt->words[0] = 0x0U;
        pkt->words[1] = 0x0U;
        pkt->words[2] = 0x0U;
        pkt->words[3] = 0x0U;
        pkt++;

        egboot_w10_vftoi0_qword(pkt, &cmd->rect_vec);
        pkt++;

        pkt->words[0] = EGBOOT_W10_SCREEN_OFF_X << 4;
        pkt->words[1] = ((u32)(y_off + EGBOOT_W10_SCREEN_OFF_Y) << 4) + half_pix_y;
        pkt->words[2] = 0x0U;
        pkt->words[3] = 0x0U;
        pkt++;

        pkt->words[0] = 0x2800U;
        pkt->words[1] = (u32)slice_h << 4;
        pkt->words[2] = 0x0U;
        pkt->words[3] = 0x0U;
        pkt++;

        egboot_w10_vftoi0_qword(pkt, &cmd->rect_vec);
        pkt++;

        pkt->words[0] = 0x9400U;
        pkt->words[1] = ((u32)(slice_h + EGBOOT_W10_SCREEN_OFF_Y + y_off) << 4) + half_pix_y;
        pkt->words[2] = 0x0U;
        pkt->words[3] = 0x0U;
        pkt++;

        GifDma_SendScratchpadChain((u32)(uintptr_t)pkt_base, egboot_w10_qwc_diff(pkt, pkt_base));
        g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index == 0U) ? 1U : 0U;
    }

    pkt_base = egboot_w10_gif_buf(g_egcore_gif_buffer_index);
    pkt = pkt_base;

    pkt->words[0] = 0x8002U;
    pkt->words[1] = 0x10000000U;
    pkt->words[2] = 0x0EU;
    pkt->words[3] = 0x0U;
    pkt++;

    if (g_egcore_display_env_flag != 0) {
        pkt->dwords[0] = g_eganim_zbuf_restore_b;
        pkt->dwords[1] = g_egcore_display_env.display_alt;
    } else {
        pkt->dwords[0] = g_egcore_zbuf_base_page;
        pkt->dwords[1] = g_egcore_display_env.display2;
    }
    pkt++;

    pkt->dwords[0] = 0x0ULL;
    pkt->dwords[1] = 0x8ULL;
    pkt++;

    GifDma_SendScratchpadChain((u32)(uintptr_t)pkt_base, egboot_w10_qwc_diff(pkt, pkt_base));
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index == 0U) ? 1U : 0U;
}
