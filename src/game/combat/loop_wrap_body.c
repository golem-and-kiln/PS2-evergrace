#include "common.h"
#include "combat/loop_wrap_body.h"

void EgCombat_StepAndWrapBodyVec(EgCombatMotionBody *body) {
    body->pos.x += body->vel.x;
    body->pos.y += body->vel.y;
    body->pos.z += body->vel.z;

    while (body->pos.x < g_egcombat_wrap_min_x) {
        body->pos.x += g_egcombat_wrap_pos_step_x;
    }
    while (body->pos.x > g_egcombat_wrap_max_x) {
        body->pos.x -= g_egcombat_wrap_neg_step_x;
    }

    while (body->pos.y < g_egcombat_wrap_min_y) {
        body->pos.y += g_egcombat_wrap_pos_step_y;
    }
    while (body->pos.y > g_egcombat_wrap_max_y) {
        body->pos.y -= g_egcombat_wrap_neg_step_y;
    }

    while (body->pos.z < g_egcombat_wrap_min_z) {
        body->pos.z += g_egcombat_wrap_pos_step_z;
    }
    while (body->pos.z > g_egcombat_wrap_max_z) {
        body->pos.z -= g_egcombat_wrap_neg_step_z;
    }
}

s32 EgCombat_RunTitleOverlayLoop(void) {
    if (g_egcombat_title_overlay.running == 0U) {
        u8 enable_state = *g_egcombat_overlay_enable_ptr;

        if (enable_state == 1U) {
            g_egcombat_title_overlay.active = enable_state;
            g_egcombat_title_overlay.pos_x = EGCOMBAT_OVERLAY_POS_X;
            g_egcombat_title_overlay.pos_y = EGCOMBAT_OVERLAY_POS_Y;
            g_egcombat_title_overlay.label = g_egcombat_overlay_label;
            g_egcombat_title_overlay.width = EGCOMBAT_OVERLAY_WIDTH;
            g_egcombat_title_overlay.alpha = EGCOMBAT_OVERLAY_ALPHA;
            g_egcombat_title_overlay.init_flag = 0U;
            g_egcombat_title_overlay.running = enable_state;
            g_egcombat_title_overlay.sub_state = 0U;
            g_egcombat_title_overlay.tail_flag = 0U;
            EgCombat_InitOverlayPayload(&g_egcombat_title_overlay.payload);
        }
    }

    if (g_egcombat_title_overlay.running == 0U) {
        return 0;
    }

    EgCombat_BeginScenePass();
    EgCombat_ResetEffects();

    g_egcombat_title_overlay.saved_frame_counter = g_egcombat_frame_counter;
    g_egcombat_title_overlay.saved_mode = g_egcombat_display_mode;
    g_egcombat_frame_counter = 0U;

    while (1) {
        EgCombat_PollInput(0);
        EgCombat_StepAudio();
        if (g_egcombat_title_overlay.active == 0U) {
            break;
        }
        EgCombat_StepTitleOverlay(&g_egcombat_title_overlay);
        EgCombat_BeginDisplayList();
        EgCombat_ClearViewport(1);
        EgCombat_SubmitOverlaySprites();
        EgCombat_FlushOverlayBuffer(&g_egcombat_title_overlay.buf_a, 1);
        EgCombat_FlushOverlayBuffer(&g_egcombat_title_overlay.buf_b, 1);
        EgCombat_RenderOverlayParticles();
        FlushCache(0);
        while ((g_egcombat_dmac_d2_chcr & EGCOMBAT_DMAC_CHCR_STR) != 0U) {
        }
        EgCombat_KickDmaTransfer();
        sceGsSyncPath(0, 0);
        g_egcombat_frame_counter += 1U;
    }

    EgCombat_BeginScenePass();
    g_egcombat_title_overlay.running = 0U;
    sceGsSyncPath(0, 0);
    EgCombat_CleanupSceneBuffer(&g_egcombat_scene_state);
    EgCombat_ReleaseSceneTextures(&g_egcombat_scene_state);
    g_egcombat_frame_counter = g_egcombat_title_overlay.saved_frame_counter;

    return 0;
}

s32 EgCombat_RunCameraPreviewLoop(void) {
    s32 menu_state = g_egcombat_menu_state;
    s32 prev_state;
    s32 flag_a;
    s32 flag_b;

    if (menu_state == 0x11 || menu_state == 0x12) {
        s32 pair_index = ((g_egcombat_story_flags & 1U) == 0U) ? 1 : 0;

        g_egcombat_selected_stage_code = g_egcombat_stage_config.pair_values[pair_index];
    }

    if (menu_state == 0x24) {
        EgCombat_FadeScreenTransition(3, g_egcombat_screen_base_y + EGCOMBAT_TRANSITION_VRAM_OFFSET, EGCOMBAT_TRANSITION_VRAM_STRIDE);
        g_egcombat_prev_menu_state = 0x66;
        return 1;
    }

    if (menu_state != 0x10 && menu_state != 0x1D && menu_state != 0x11 && menu_state != 0x12) {
        return 0;
    }

    prev_state = g_egcombat_prev_menu_state;
    if (prev_state != 1 && prev_state != 0xF && prev_state != 0x24) {
        return 0;
    }
    if ((menu_state == 0x11 || menu_state == 0x12) && prev_state == 0xF) {
        return 0;
    }

    flag_a = EgCombat_CheckFlag(0x10, 1);
    flag_b = EgCombat_CheckFlag(0x1D, 0);

    if (g_egcombat_menu_state == 0x10 && flag_a == 0) {
        return 0;
    }
    if (g_egcombat_menu_state == 0x1D && flag_b == 0) {
        return 0;
    }

    g_egcombat_camera_cfg.scale_a = 128.0f;
    g_egcombat_camera_cfg.scale_b = 2.0f;
    g_egcombat_camera_cfg.mode = 0x44;
    g_egcombat_camera_cfg.enabled = 1U;
    g_egcombat_camera_cfg.vec_a[0] = 0U;
    g_egcombat_camera_cfg.vec_a[1] = 0U;
    g_egcombat_camera_cfg.vec_a[2] = 0U;
    g_egcombat_camera_cfg.vec_a[3] = 0U;
    g_egcombat_camera_cfg.vec_c[0] = 0U;
    g_egcombat_camera_cfg.vec_c[1] = 0U;
    g_egcombat_camera_cfg.vec_c[2] = 0U;
    g_egcombat_camera_cfg.vec_b[0] = 0U;
    g_egcombat_camera_cfg.vec_b[1] = 0U;
    g_egcombat_camera_cfg.vec_b[2] = 0U;

    sceGsSyncPath(0, 0);
    EgCombat_BeginScenePass();
    g_egcombat_submenu.phase = 0U;
    g_egcombat_submenu.lock_flag = 0U;
    EgCombat_SetMenuMode(0xE);

    while (1) {
        EgCombat_PollInput(0);
        EgCombat_StepAudio();
        if (g_egcombat_submenu.phase == 0xFU) {
            break;
        }
        EgCombat_BeginDisplayList();
        EgCombat_UpdateCameraPreview(&g_egcombat_submenu, flag_a, flag_b);
        if (g_egcombat_camera_cfg.enabled != 0U) {
            EgCombat_RenderPreviewPass();
        }
        EgCombat_KickDmaTransfer();
        FlushCache(0);
        while ((g_egcombat_dmac_d2_chcr & EGCOMBAT_DMAC_CHCR_STR) != 0U) {
        }
        sceGsSyncPath(0, 0);
        g_egcombat_frame_counter += 1U;
    }

    g_egcombat_submenu.flag_3b3 = 0U;
    g_egcombat_camera_cfg.enabled = 0U;
    g_egcombat_submenu.flag_398 = 0U;
    g_egcombat_submenu.field_3a0 = 0;
    g_egcombat_submenu.flag_3a3 = 0U;
    g_egcombat_submenu.flag_3a8 = 0U;
    g_egcombat_submenu.field_3b0 = 0;

    return 0;
}

void EgCombat_RunPromptModalLoop(s32 panel_type) {
    EgCombatPromptTask *task;

    g_egcombat_slot_pool = EgCombat_AllocAlignedBuffer(g_egcombat_screen_span, 0x10);
    g_egcombat_camera_cfg.flags &= ~EGCOMBAT_CAMERA_FLAG_LOCKED;
    EgCombat_ClearSlotPoolFlags();
    task = EgCombat_CreatePromptTask(panel_type);

    while (task->sub_state == 0) {
        s32 fb_base;

        EgCombat_PollInput(0);
        EgCombat_StepAudio();
        EgCombat_DecayColorSlotPeaks();
        EgCombat_ResetAudioStreams();
        EgCombat_SyncSceneState();

        if (task->extra_state == 0) {
            EgCombat_PrepareMenuResources(&g_egcombat_scene_state, 0x24, 1);
        }

        EgCombat_InitMenuGraphics();
        EgCombat_LoadMenuSprites();
        EgCombat_ResetSpriteQueue();
        EgCombat_KickDmaTransfer();
        EgCombat_BeginDisplayList();
        EgCombat_ClearParticleBuffers();
        EgCombat_InitMenuCamera();
        EgCombat_UpdateMenuTextures();
        EgCombat_PrepareRenderPass();
        EgCombat_ResetRenderQueue();
        EgCombat_ClearViewport(0);
        EgCombat_SubmitHudGeometry();
        sceGsSyncPath(0, 0);
        EgCombat_DispatchDrawList(0x47, 1, 5, 0x80, 1, 0, 0, 1, 3);

        if (g_egcombat_buffer_index != 0) {
            fb_base = (s32)(g_egcombat_gs_dispenv.dispfb1 & 0x1FFU);
        } else {
            fb_base = (s32)(g_egcombat_gs_dispenv.dispfb2 & 0x1FFU);
        }
        EgCombat_SetupFrameBuffer(0x4E, fb_base, 0x31, 0);

        EgCombat_CopyVramRect(g_egcombat_vram_slots.slot_a, 0x1E40, 0, 0, 0x700, 0x20, 0);
        EgCombat_CopyVramRect(g_egcombat_vram_slots.slot_b, 0x21C0, 0, 0, 0x100, 0x20, 0);
        EgCombat_CopyVramRect(g_egcombat_vram_slots.slot_c, 0x1A40, 0, 0, 0x800, 0x20, 0);
        EgCombat_FlushModalDraws();
        EgCombat_CommitSceneFrame();
        g_egcombat_frame_counter += 1U;
        sceGsSyncPath(0, 0);
    }

    if (task != NULL) {
        task->header_bytes[1] = 1U;
    }
    g_egcombat_camera_cfg.flags |= EGCOMBAT_CAMERA_FLAG_LOCKED;
}

s32 EgCombat_UpdateAllRenderSlots(s32 param) {
    s32 all_done = 1;
    s32 i;

    for (i = 0; i < EGCOMBAT_RENDER_SLOT_COUNT; i++) {
        EgCombatRenderSlot *slot = &g_egcombat_render_slots[i];
        u32 saved_span = g_egcombat_screen_span;
        u32 saved_offset_y = g_egcombat_screen_offset_y;

        g_egcombat_screen_span = slot->start_x;
        g_egcombat_screen_offset_y = slot->start_y;
        if (slot->free_flag == 0) {
            if (EgCombat_UpdateRenderSlot(slot, param) != 0) {
                slot->free_flag = 1;
            } else {
                all_done = 0;
            }
        }
        slot->start_x = g_egcombat_screen_span;
        slot->start_y = g_egcombat_screen_offset_y;
        g_egcombat_screen_span = saved_span;
        g_egcombat_screen_offset_y = saved_offset_y;

        if (all_done == 0) {
            break;
        }
    }

    return all_done;
}

void EgCombat_AdvanceUnitScript(EgCombatUnit *unit, s32 slot_index, s32 step_count, EgCombatScriptStream *stream) {
    s32 step_limit = (step_count != 0) ? step_count : 1;
    s32 remaining = step_count - 1;
    s32 step;

    EgCombat_PrepareUnitAction(unit);
    while (remaining > 0) {
        EgCombat_StepUnitAction(unit, 1);
        remaining -= 1;
    }

    if (stream == NULL || stream->cursor == NULL) {
        return;
    }
    if (unit->status->state_code == EGCOMBAT_UNIT_STATE_IMMUNE) {
        return;
    }

    {
        s16 entry_offset = stream->base.offsets[slot_index];
        EgCombatScriptPtr entry;

        if (entry_offset == 0) {
            return;
        }

        entry.words = stream->base.words + entry_offset;
        if (*entry.words == EGCOMBAT_SCRIPT_SENTINEL) {
            return;
        }
        stream->cursor = entry.packet;
    }

    if (stream->cursor->frame_id == 0U) {
        EgCombatScriptPtr next;

        next.packet = stream->cursor;
        next.words += 2 + ((u32)next.packet->count_a * 2U) + ((u32)next.packet->count_b * 2U) + (u32)next.packet->count_c;
        stream->cursor = next.packet;
    }

    for (step = 1; step < step_limit; step++) {
        EgCombatScriptPacket *packet = stream->cursor;

        if (step == (s32)packet->frame_id) {
            EgCombatScriptPtr next;

            next.packet = packet;
            next.words += 2 + ((u32)packet->count_a * 2U) + ((u32)packet->count_b * 2U) + (u32)packet->count_c;
            stream->cursor = next.packet;
        }
    }
}
