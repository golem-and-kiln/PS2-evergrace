#include "world/poll_pad_inputs.h"

static f32 eg_world_w9_normalize_axis(f32 raw_axis, f32 deadzone, f32 inv_span) {
    f32 sign;
    f32 trimmed;

    if (raw_axis > 0.0f) {
        if (raw_axis <= deadzone) {
            return 0.0f;
        }
        trimmed = raw_axis - deadzone;
    } else {
        if (-raw_axis <= deadzone) {
            return 0.0f;
        }
        trimmed = -raw_axis - deadzone;
    }

    sign = (raw_axis >= 0.0f) ? 1.0f : -1.0f;
    return (sign * trimmed) / inv_span;
}

static f32 eg_world_w9_clamp_axis(f32 *axis_ptr, f32 clamp_max) {
    f32 val = *axis_ptr;
    f32 abs_val = (val > 0.0f) ? val : -val;

    if (abs_val > clamp_max) {
        val = (val >= 0.0f) ? 1.0f : -1.0f;
        *axis_ptr = val;
    }
    return val;
}

static void eg_world_w9_process_stick_pair(
    u8 raw_x_byte,
    u8 raw_y_byte,
    f32 deadzone,
    f32 inv_span,
    f32 clamp_max,
    f32 *out_x,
    f32 *out_y,
    f32 *out_mag,
    f32 *out_angle) {
    const f32 byte_scale = 0.0078125f;
    f32 axis_x;
    f32 axis_y;
    f32 clamped_y;
    f32 mag;

    axis_x = (f32)((s32)raw_x_byte - 0x80) * byte_scale;
    axis_y = (f32)((s32)raw_y_byte - 0x80) * byte_scale;

    axis_x = eg_world_w9_normalize_axis(axis_x, deadzone, inv_span);
    axis_y = eg_world_w9_normalize_axis(axis_y, deadzone, inv_span);
    *out_x = axis_x;
    *out_y = axis_y;

    eg_world_w9_clamp_axis(out_x, clamp_max);
    clamped_y = eg_world_w9_clamp_axis(out_y, clamp_max);

    *out_angle = atan2f(*out_x, -clamped_y);
    mag = sqrtf((*out_x * *out_x) + (*out_y * *out_y));
    if (mag > 1.0f) {
        mag = 1.0f;
    }
    *out_mag = mag;
}

static void eg_world_w9_sync_slot_globals(void) {
    s32 slot_val_00;
    s32 slot_val_01;
    s32 slot_val_02;
    s32 slot_val_03;

    if (g_egfield_pad_mode == 0xFFU) {
        EgWorld_ResetSlotGlobals();
        return;
    }

    slot_val_00 = (s32)eg_w9_read_mapped_byte(0);
    slot_val_01 = (s32)eg_w9_read_mapped_byte(1);
    slot_val_02 = (s32)eg_w9_read_mapped_byte(2);
    slot_val_03 = (s32)eg_w9_read_mapped_byte(3);

    g_egworld_slot_value_00 = slot_val_00;
    g_egworld_slot_value_01 = slot_val_01;
    g_egworld_slot_value_02 = slot_val_02;
    g_egworld_slot_value_03 = slot_val_03;
    g_egworld_slot_value_04 = 0;
    g_egworld_slot_value_05 = 0;
    g_egworld_slot_value_06 = 0;
    g_egworld_slot_value_07 = 0;
    g_egworld_slot_value_08 = (s32)eg_w9_read_mapped_byte(7);
    g_egworld_slot_value_09 = (s32)eg_w9_read_mapped_byte(5);
    g_egworld_slot_value_10 = (s32)eg_w9_read_mapped_byte(6);
    g_egworld_slot_value_11 = (s32)eg_w9_read_mapped_byte(4);
    g_egworld_slot_value_12 = (s32)eg_w9_read_mapped_byte(10);
    g_egworld_slot_value_13 = (s32)eg_w9_read_mapped_byte(11);

    if ((slot_val_02 != 0) && (slot_val_03 != 0)) {
        g_egworld_slot_value_03 = 0;
        g_egworld_slot_value_02 = 0;
    }

    slot_val_00 = g_egworld_slot_value_00;
    if (slot_val_00 != 0) {
        if (g_egworld_slot_value_01 != 0) {
            g_egworld_slot_value_01 = 0;
            slot_val_00 = 0;
            g_egworld_slot_value_00 = 0;
        }
    }

    if (g_egworld_slot_value_12 >= 4) {
        if (g_egworld_slot_value_04 == 0) {
            g_egworld_slot_value_04 = g_egworld_slot_value_01;
            g_egworld_slot_value_01 = 0;
        }
        if (g_egworld_slot_value_05 == 0) {
            g_egworld_slot_value_05 = slot_val_00;
            g_egworld_slot_value_00 = 0;
        }
        if (g_egworld_slot_value_02 != 0) {
            g_egworld_slot_value_06 = g_egworld_slot_value_02;
            g_egworld_slot_value_02 = 0;
        }
        if (g_egworld_slot_value_03 != 0) {
            g_egworld_slot_value_07 = g_egworld_slot_value_03;
            g_egworld_slot_value_03 = 0;
        }
    }

    if (g_egworld_slot_value_09 != 0) {
        g_egworld_slot_value_08 = 0;
    }
}

void EgWorld_PollPadInputsAndSyncSlots(void) {
    static const u16 button_masks[16] = {
        0x0010U, 0x0040U, 0x0080U, 0x0020U,
        0x1000U, 0x4000U, 0x8000U, 0x2000U,
        0x0400U, 0x0100U, 0x0002U, 0x0800U,
        0x0200U, 0x0004U, 0x0008U, 0x0001U
    };
    f32 deadzone;
    f32 inv_span;
    f32 clamp_max;
    s32 slot_idx;

    EgUtil_PollPadSlots();

    deadzone = g_egworld_w9_stick_deadzone;
    inv_span = g_egworld_w9_stick_inv_span;
    clamp_max = g_egworld_w9_stick_clamp_max;

    for (slot_idx = 0; slot_idx <= 0; slot_idx++) {
        EgWorldW9PadSlot *pad_slot = &g_egcombat_color_slots[slot_idx];
        EgWorldW9ChannelSubBlock *sub_blk;
        u32 chan_state;
        u8 mode_byte;
        u32 buttons;
        s32 btn_idx;

        if (slot_idx == 0) {
            EgWorld_UpdatePadActuator(pad_slot);
        }

        chan_state = EgUtil_GetChannelState(slot_idx, 0);
        pad_slot->mode = (u8)chan_state;
        if ((chan_state & 0xFFU) == 0U) {
            EgUtil_TriggerChannelStart(slot_idx, 0, 3U);
        } else if ((chan_state & 0xFFU) == 1U) {
            EgUtil_TriggerChannelStop(slot_idx, 0);
        }

        mode_byte = pad_slot->mode;
        if (mode_byte == 0xFFU) {
            sub_blk = EgUtil_GetChannelSubBlock(slot_idx, 0);
            sub_blk->buttons = 0U;
        }

        sub_blk = EgUtil_GetChannelSubBlock(slot_idx, 0);
        mode_byte = pad_slot->mode;
        buttons = (u32)sub_blk->buttons;

        if ((u32)(mode_byte - 1U) < 2U) {
            EgWorldW9ChannelSubBlock *stick_blk_r1 = EgUtil_GetChannelSubBlock(slot_idx, 0);
            EgWorldW9ChannelSubBlock *stick_blk_r2 = EgUtil_GetChannelSubBlock(slot_idx, 0);
            EgWorldW9ChannelSubBlock *stick_blk_l1;
            EgWorldW9ChannelSubBlock *stick_blk_l2;
            EgWorldW9ChannelSubBlock *pressure_blk;

            eg_world_w9_process_stick_pair(
                stick_blk_r1->right_x,
                stick_blk_r2->right_y,
                deadzone,
                inv_span,
                clamp_max,
                &pad_slot->right_x,
                &pad_slot->right_y,
                &pad_slot->right_mag,
                &pad_slot->right_angle);

            if (pad_slot->right_mag != 0.0f) {
                f32 right_angle = pad_slot->right_angle;
                if ((right_angle > g_egworld_w9_angle_up_min) && (right_angle < g_egworld_w9_angle_up_max)) {
                    buttons |= 0x10U;
                } else if ((right_angle < g_egworld_w9_angle_down_min) || (right_angle > g_egworld_w9_angle_down_max)) {
                    buttons |= 0x40U;
                } else if (right_angle < 0.0f) {
                    buttons |= 0x80U;
                } else {
                    buttons |= 0x20U;
                }
            }

            stick_blk_l1 = EgUtil_GetChannelSubBlock(slot_idx, 0);
            stick_blk_l2 = EgUtil_GetChannelSubBlock(slot_idx, 0);
            eg_world_w9_process_stick_pair(
                stick_blk_l1->left_x,
                stick_blk_l2->left_y,
                deadzone,
                inv_span,
                clamp_max,
                &pad_slot->left_x,
                &pad_slot->left_y,
                &pad_slot->left_mag,
                &pad_slot->left_angle);

            pressure_blk = EgUtil_GetChannelSubBlock(slot_idx, 0);
            Memory_CopyBytes(pad_slot->pressure_bytes, pressure_blk->pressure_bytes, 0x10U);
        } else {
            pad_slot->right_x = 0.0f;
            pad_slot->right_y = 0.0f;
            pad_slot->right_mag = 0.0f;
            pad_slot->right_angle = 0.0f;
            pad_slot->left_x = 0.0f;
            pad_slot->left_y = 0.0f;
            pad_slot->left_mag = 0.0f;
            pad_slot->left_angle = 0.0f;
        }

        for (btn_idx = 0; btn_idx < 16; btn_idx++) {
            if ((buttons & (u32)button_masks[btn_idx]) != 0U) {
                u8 timer = pad_slot->hold_timers[btn_idx];
                if (timer < 0xFFU) {
                    timer += 1U;
                }
                pad_slot->hold_timers[btn_idx] = timer;
            } else {
                pad_slot->hold_timers[btn_idx] = 0U;
            }
        }
    }

    eg_world_w9_sync_slot_globals();
}

static void eg_world_w9_send_scissor_dma(const EgWorldW9ViewportRect *rect) {
    volatile EgWorldW9ScissorPacket *pkt = EGWORLD_W9_PKT_SCISSOR_UNCACHED;
    const u64 *env_regs;
    s32 offset_x;
    s32 offset_y;
    u64 xy_reg;
    u64 scax0;
    u64 scax1;
    u64 scay0;
    u64 scay1;
    u64 scissor_reg;

    pkt->gif_lo = 0x8002U;
    pkt->gif_hi = 0x10000000U;
    pkt->reg_lo = 0xEU;
    pkt->reg_hi = 0U;

    offset_x = (0x800 - (rect->x + (rect->w >> 1))) << 4;
    offset_y = (0x800 - ((rect->y + (rect->h >> 1)) >> 1)) << 4;
    if (g_eganim_active_buffer != 0) {
        offset_y += 8;
    }
    xy_reg = ((u64)(u32)offset_y << 32) | (u64)(u32)offset_x;

    env_regs = (g_egcore_display_env_flag != 0) ? &g_egcore_display_env.regs_a[0] : &g_egcore_display_env.regs_b[0];

    scax0 = (u64)(s64)rect->x;
    scax1 = ((u64)(s64)(rect->x + rect->w)) << 16;
    scay0 = ((u64)(u32)(rect->y >> 1)) << 32;
    scay1 = ((u64)(u32)((rect->y + rect->h) >> 1)) << 48;
    scissor_reg = scax0 | scax1 | scay0 | scay1;

    pkt->xyoffset = xy_reg;
    pkt->xyoffset_addr = env_regs[1];
    pkt->scissor = scissor_reg;
    pkt->scissor_addr = env_regs[3];

    eg_w9_wait_dmac_d2();
    eg_w9_kick_dmac_d2(EGWORLD_W9_PKT_SCISSOR_PHYS, 3U);
    eg_w9_wait_dmac_d2();
}

static void eg_world_w9_restore_scissor_dma(void) {
    volatile EgWorldW9ScissorPacket *pkt = EGWORLD_W9_PKT_SCISSOR_UNCACHED;
    const u64 *env_regs;

    pkt->gif_lo = 0x8002U;
    pkt->gif_hi = 0x10000000U;
    pkt->reg_lo = 0xEU;
    pkt->reg_hi = 0U;

    env_regs = (g_egcore_display_env_flag != 0) ? &g_egcore_display_env.regs_a[0] : &g_egcore_display_env.regs_b[0];
    pkt->xyoffset = env_regs[0];
    pkt->xyoffset_addr = env_regs[1];
    pkt->scissor = env_regs[2];
    pkt->scissor_addr = env_regs[3];

    eg_w9_wait_dmac_d2();
    eg_w9_kick_dmac_d2(EGWORLD_W9_PKT_SCISSOR_PHYS, 3U);
    eg_w9_wait_dmac_d2();
}

void EgWorld_RenderModelPreviewViewport(
    s32 mode,
    const EgWorldW9ViewportRect *rect,
    const EgWorldW9Vec4 *rot_vec,
    const EgWorldW9BoundsPair *bounds,
    const EgWorldW9Vec4 *cam_pos) {
    EgWorldW9EnvMatrices saved_env;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    f32 max_span;
    f32 center_x;
    f32 center_y;
    f32 center_z;
    f32 shared_scalar;

    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    EgBoot_SetGsTest(0x47, 1, 0, 0, 2, 0, 0, 1, 1);
    EgCore_EmitDmaAaLine(rect->x, rect->y, rect->w, rect->h, 0x80, 0, 0);
    EgCore_FlushGifPacket(0x14);
    sceGsSyncPath(0, 0);

    EgBoot_SetGsTest(0x47, 1, 5, 0x80, 1, 0, 0, 1, 3);
    saved_env = g_egfield_env_matrices;
    g_egfield_w8_cam_pos = *cam_pos;
    g_egmenu_fx_zero_vec.x = 0.0f;
    g_egmenu_fx_zero_vec.y = 0.0f;
    g_egmenu_fx_zero_vec.z = 0.0f;
    g_egmenu_fx_zero_vec.w = 1.0f;
    EgField_UpdateSkyMatrices();

    shared_scalar = g_eganim_shared_scalar;
    scale_x = (shared_scalar * (bounds->max_vec.x - bounds->min_vec.x)) / (f32)rect->w;
    scale_y = (shared_scalar * (bounds->max_vec.y - bounds->min_vec.y)) / (f32)rect->h;
    scale_z = (shared_scalar * (bounds->max_vec.z - bounds->min_vec.z)) / (f32)rect->w;

    center_x = (bounds->max_vec.x + bounds->min_vec.x) * 0.5f;
    center_y = (bounds->max_vec.y + bounds->min_vec.y) * 0.5f;
    center_z = (bounds->max_vec.z + bounds->min_vec.z) * 0.5f;

    max_span = 0.0f;
    if (scale_x > max_span) {
        max_span = scale_x;
    }
    if (scale_y > max_span) {
        max_span = scale_y;
    }
    if (scale_z > max_span) {
        max_span = scale_z;
    }

    eg_world_w9_send_scissor_dma(rect);
    EgBoot_SetGsClamp(8, 0, 0, 0, 0, 0, 0);

    if (mode == 4) {
        g_egworld_w7_mesh_ctx.pos_offset.x = -center_x;
        g_egworld_w7_mesh_ctx.pos_offset.y = -center_y;
        g_egworld_w7_mesh_ctx.pos_offset.z = (max_span - center_z) + 500.0f;
        g_egworld_w7_mesh_ctx.pos_offset.w = 1.0f;
        g_egworld_w7_mesh_ctx.rot_vec = *rot_vec;
        EgBoot_UploadNodeEquipTexture(&g_egworld_w7_mesh_ctx);
        sceGsSyncPath(0, 0);
        EgBoot_DispatchNodeRender(&g_egworld_w7_mesh_ctx, 0, EgBoot_UpdateNodeTransformModeB);
    } else if (mode == 3) {
        g_egworld_w7_mesh_ctx.pos_offset.x = -center_x;
        g_egworld_w7_mesh_ctx.pos_offset.y = -center_y;
        g_egworld_w7_mesh_ctx.pos_offset.z = (max_span - center_z) + 500.0f;
        g_egworld_w7_mesh_ctx.pos_offset.w = 1.0f;
        g_egworld_w7_mesh_ctx.rot_vec = *rot_vec;
        EgBoot_UploadNodeEquipTexture(&g_egworld_w7_mesh_ctx);
        EgField_CancelActiveEntityAction(&g_egworld_w7_mesh_ctx, 1);
        EgBoot_DispatchNodeRender(&g_egworld_w7_mesh_ctx, 0, EgBoot_UpdateNodeTransformFlip);
        sceGsSyncPath(0, 0);
    }

    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
    EgBoot_SetGsTest(0x47, 1, 5, 0x80, 1, 0, 0, 1, 3);
    EgBoot_SetGsClamp(8, 1, 1, 0, 0, 0, 0);
    eg_world_w9_restore_scissor_dma();

    g_egfield_env_matrices = saved_env;
    EgField_UpdateSkyMatrices();
}

static void eg_world_w9_hide_slot(EgWorldW9ListSlot *slot) {
    if (slot->icon_widget != NULL) {
        slot->icon_widget->header.visible_flag = 1;
    }
    if (slot != NULL) {
        slot->header.visible_flag = 1;
    }
}

void EgWorld_UpdateEquipGridScroll(EgWorldW9EquipScrollTask *task) {
    EgWorldW9EquipScrollBody *body = &task->body;
    EgWorldW9PadSlot *pad = &g_egcombat_color_slots[0];
    s32 max_item_id;
    s32 search_idx;
    s32 cur_item_id;
    s32 top_item_id;
    s32 target_top;
    s32 fade_base_y;
    s32 idx;

    if (body->detail_panel != NULL) {
        if (body->detail_panel->ready_flag == 1) {
            body->detail_panel->header.visible_flag = 1;
            body->detail_panel = NULL;
        }
        return;
    }

    if (pad->hold_timers[7] == 1U) {
        EgWorld_StartFadeOut(body->fade_task);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, 0x3C, 0, 0x40, -1);
        eg_w9_set_scroll_callback(task, EgWorld_FinishSequenceFade);

        if (body->min_item_id == -1) {
            body->bg_box->active_sub_flag = 1U;
            if (body->empty_slot != NULL) {
                body->empty_slot->header.visible_flag = 1;
            }
            return;
        }

        body->arrow_a->active_sub_flag = 1U;
        body->up_arrow->active_sub_flag = 1U;
        body->down_arrow->active_sub_flag = 1U;
        for (idx = 0; idx < 10; idx++) {
            EgWorldW9ListSlot *slot = body->slots[idx];
            if (slot != NULL) {
                eg_world_w9_hide_slot(slot);
            }
        }
        return;
    }

    max_item_id = body->max_item_id;
    if (body->min_item_id == -1) {
        return;
    }

    if (pad->hold_timers[5] == 1U) {
        EgWorldW9ListSlot *selected_slot = body->slots[body->cursor_slot];
        u8 icon_index = g_eganim_icon_lookup[selected_slot->item_id];
        body->detail_panel = EgAnim_CreateDetailPanel(1, (s32)icon_index);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, 0x3C, 0, 0x40, -1);
        return;
    }

    search_idx = 0;
    if (eg_w9_is_dir_repeat_7(pad->hold_timers[1])) {
        EgWorldW9ListSlot *slot = body->slots[body->cursor_slot];
        search_idx = slot->item_id;
        if (search_idx == max_item_id) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
            return;
        }

        slot->icon_widget->highlight_flag = 0;
        if (body->cursor_slot < 9) {
            s32 next_cursor = body->cursor_slot + 1;
            if (body->slots[next_cursor] == NULL) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
                return;
            }
            body->cursor_slot = next_cursor;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        } else {
            s32 entry_limit = (s32)g_eganim_list_entry_count;
            s32 found = 0;
            search_idx = body->slots[9]->item_id + 1;
            while (search_idx < entry_limit) {
                if (GlobalFlag_TestBitMask((s32)g_eganim_icon_lookup[search_idx]) != 0U) {
                    body->scroll_top = body->slots[1]->item_id;
                    found = 1;
                    break;
                }
                search_idx += 1;
            }
            if (!found) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
                return;
            }
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        }
    } else if (eg_w9_is_dir_repeat_7(pad->hold_timers[0])) {
        EgWorldW9ListSlot *slot = body->slots[body->cursor_slot];
        search_idx = slot->item_id;
        if (search_idx == max_item_id) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
            return;
        }

        slot->icon_widget->highlight_flag = 0;
        if (body->cursor_slot > 0) {
            body->cursor_slot -= 1;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        } else {
            s32 found = 0;
            search_idx = body->slots[0]->item_id - 1;
            while (search_idx >= 0) {
                if (GlobalFlag_TestBitMask((s32)g_eganim_icon_lookup[search_idx]) != 0U) {
                    body->scroll_top = search_idx;
                    found = 1;
                    break;
                }
                search_idx -= 1;
            }
            if (!found) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, -1);
                return;
            }
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, -1);
        }
    }

    top_item_id = body->slots[0]->item_id;
    target_top = body->scroll_top;
    fade_base_y = body->fade_task->pos_y;

    if (top_item_id < target_top) {
        s32 y_pos = fade_base_y + 1;
        eg_world_w9_hide_slot(body->slots[0]);
        for (idx = 0; idx < 9; idx++) {
            EgWorldW9ListSlot *shifted = body->slots[idx + 1];
            body->slots[idx] = shifted;
            shifted->icon_widget->pos_y = y_pos;
            y_pos += 0x12;
        }
        body->slots[9] = EgAnim_CreateIconWidget(9, search_idx);
    } else if (target_top < top_item_id) {
        s32 y_pos = fade_base_y + 0xA3;
        eg_world_w9_hide_slot(body->slots[9]);
        for (idx = 9; idx > 0; idx--) {
            EgWorldW9ListSlot *shifted = body->slots[idx - 1];
            body->slots[idx] = shifted;
            shifted->icon_widget->pos_y = y_pos;
            y_pos -= 0x12;
        }
        body->slots[0] = EgAnim_CreateIconWidget(0, search_idx);
    }

    cur_item_id = body->slots[0]->item_id;
    if (body->min_item_id < cur_item_id) {
        body->up_arrow->header.visible_flag = 1;
    } else {
        body->up_arrow->header.visible_flag = 0;
    }

    if (body->slots[9] != NULL) {
        if (body->slots[9]->item_id < body->max_item_id) {
            body->down_arrow->header.visible_flag = 1;
        } else {
            body->down_arrow->header.visible_flag = 0;
        }
    } else {
        body->down_arrow->header.visible_flag = 0;
    }

    body->slots[body->cursor_slot]->icon_widget->highlight_flag = 1;
}

s32 EgWorld_LoadSoundBankSequence(const u8 *seq_data, s32 bgm_id) {
    s32 size_a;
    s32 size_b;
    s32 flag_val;
    const u8 *hdr_base;
    const u8 *addr_a;
    const u8 *addr_b = NULL;
    s32 slot_idx;
    s32 slot_limit;
    EgWorldW9SoundBank *bank_ptr;
    const u8 *sec_a;
    const u8 *sec_b;
    const u8 *sec_c;
    const u8 *sec_d;
    s32 entry_count;
    EgWorldW9SoundSubEntry *sub_entries;
    s32 entry_idx;
    s32 bank_hw_id;
    s32 load_res;
    s32 skip_voice_start = 0;

    g_egworld_w9_active_voice_slot = -1;

    size_a = eg_w9_read_s32_at(seq_data, 0x00U);
    size_b = eg_w9_read_s32_at(seq_data, 0x04U);
    flag_val = eg_w9_read_s32_at(seq_data, 0x08U);
    hdr_base = seq_data + 0x40U;
    addr_a = hdr_base + size_a;

    if (flag_val == 0) {
        slot_idx = 2;
        slot_limit = 0x10;
    } else {
        slot_idx = 0;
        slot_limit = 2;
        addr_b = addr_a + size_b;
    }

    bank_ptr = &g_egworld_sound_banks[slot_idx];
    while ((slot_idx < slot_limit) && (bank_ptr->slot_occupied_0f != 0U)) {
        bank_ptr += 1;
        slot_idx += 1;
    }

    sec_a = hdr_base + eg_w9_read_u32_at(hdr_base, 0x24U);
    sec_d = hdr_base + eg_w9_read_u32_at(hdr_base, 0x30U);
    sec_b = hdr_base + eg_w9_read_u32_at(hdr_base, 0x28U);
    sec_c = hdr_base + eg_w9_read_u32_at(hdr_base, 0x2CU);

    entry_count = eg_w9_read_s32_at(sec_a, 0x0CU) + 1;
    bank_ptr->entry_count = entry_count;
    sub_entries = (EgWorldW9SoundSubEntry *)puts((u32)(entry_count << 3));
    bank_ptr->sub_entries = sub_entries;

    for (entry_idx = 0; entry_idx < bank_ptr->entry_count; entry_idx++) {
        u32 sub_off = eg_w9_read_u32_at(sec_a, 0x10U + ((u32)entry_idx * 4U));
        const u8 *sub_a;
        u8 sub_count;
        const u8 *item_ptr;
        EgWorldW9SoundSubItem *sub_items;
        s32 rem_idx;

        if (sub_off == 0xFFFFFFFFU) {
            sub_entries[entry_idx].count = 0;
            sub_entries[entry_idx].entries = NULL;
            continue;
        }

        sub_a = sec_a + sub_off;
        sub_count = sub_a[4];
        if (sub_count == 0U) {
            sub_entries[entry_idx].count = 0;
            sub_entries[entry_idx].entries = NULL;
            continue;
        }

        item_ptr = sub_a + eg_w9_read_u32_at(sub_a, 0x00U);
        sub_entries[entry_idx].count = (s32)sub_count;
        sub_items = (EgWorldW9SoundSubItem *)puts((u32)sub_count << 2);
        sub_entries[entry_idx].entries = sub_items;

        for (rem_idx = (s32)sub_count - 1; rem_idx >= 0; rem_idx--) {
            u16 idx_b = eg_w9_read_u16_at(item_ptr, 0x00U);
            u32 max_b = eg_w9_read_u32_at(sec_b, 0x0CU);

            sub_items->bank_sub_id_00 = item_ptr[2];
            sub_items->bank_sub_kind_01 = item_ptr[4];
            sub_items->flags_02 = 0U;

            if ((u32)idx_b <= max_b) {
                const u8 *rec_b = sec_b + eg_w9_read_u32_at(sec_b, 0x10U + ((u32)idx_b * 4U));
                u8 cnt_b = rec_b[3];
                s32 k;

                for (k = 0; k < (s32)cnt_b; k++) {
                    u16 idx_c = eg_w9_read_u16_at(rec_b, 0x04U + ((u32)k * 2U));
                    u32 max_c = eg_w9_read_u32_at(sec_c, 0x0CU);

                    if ((u32)idx_c <= max_c) {
                        const u8 *rec_c = sec_c + eg_w9_read_u32_at(sec_c, 0x10U + ((u32)idx_c * 4U));
                        u16 idx_d = eg_w9_read_u16_at(rec_c, 0x00U);
                        u32 max_d = eg_w9_read_u32_at(sec_d, 0x0CU);

                        if ((u32)idx_d <= max_d) {
                            const u8 *rec_d = sec_d + eg_w9_read_u32_at(sec_d, 0x10U + ((u32)idx_d * 4U));
                            if (eg_w9_read_u32_at(rec_d, 0x00U) != 0U) {
                                if ((rec_d[6] & 1U) != 0U) {
                                    sub_items->flags_02 |= 2U;
                                } else {
                                    sub_items->flags_02 |= 1U;
                                }
                                cnt_b = rec_b[3];
                            }
                        }
                    }
                }
            }

            item_ptr += 0x14U;
            sub_items += 1;
        }
    }

    bank_hw_id = EgUtil_FindFreeSoundSlot();
    bank_ptr->bank_id_a = (s16)bank_hw_id;
    if (bgm_id != -1) {
        EgUtil_SetSlotValue((u32)(s32)bank_ptr->bank_id_a, bgm_id);
    }

    load_res = EgUtil_LoadSoundBank(
        slot_idx,
        (u32)(uintptr_t)hdr_base,
        (u32)size_a,
        (u32)(uintptr_t)addr_a,
        size_b,
        0);
    if (load_res < 0) {
        s32 fallback_id;
        if (bgm_id != -1) {
            EgUtil_SetSlotValue((u32)(s32)bank_ptr->bank_id_a, bgm_id);
        }
        fallback_id = EgUtil_LoadSoundBankDirect(slot_idx, hdr_base, (u32)size_a, addr_a, size_b, 0);
        bank_ptr->bank_id_a = (s16)fallback_id;
        skip_voice_start = (((u32)fallback_id & 0x8000U) == 0U) ? 1 : 0;
    }

    if (flag_val != 0) {
        bank_ptr->bank_id_b = (s16)EgUtil_LoadSoundBankMem(slot_idx, (s32)bank_ptr->bank_id_a, addr_b, flag_val);
        bank_ptr->fade_state_0c = 0;
    } else {
        s32 scaled_vol = (s16)(((g_egworld_w9_bgm_master_vol << 7) - g_egworld_w9_bgm_master_vol) / 100);
        EgUtil_SendSoundSlotCmd1040((s32)bank_ptr->bank_id_a, 0x64);
        EgUtil_SetSoundSlotVolume((s32)bank_ptr->bank_id_a, scaled_vol);
    }

    if (skip_voice_start == 0) {
        if (bgm_id == -1) {
            EgUtil_TransferSoundBankToSpu((s32)bank_ptr->bank_id_a, 0);
        } else {
            EgUtil_CommitSoundBankToSpu((s32)bank_ptr->bank_id_a, 0, bgm_id);
        }
        g_egworld_w9_active_voice_slot = (s32)bank_ptr->bank_id_a;
    }

    bank_ptr->bank_volume_0e = 0x7FU;
    bank_ptr->slot_occupied_0f = 1U;
    FlushCache(0);

    return slot_idx;
}

s32 EgWorld_ClampedLerpStepVec3Towards(
    const EgWorldW9Vec4 *target,
    EgWorldW9Vec4 *current,
    f32 ratio,
    f32 min_step,
    f32 max_step) {
    EgWorldW9Vec4 delta = eg_w9_vu0_sub_xyz(*current, *target);
    f32 dist;
    f32 step;
    f32 horiz_dist;
    f32 pitch;
    f32 yaw;
    f32 horiz_step;
    EgWorldW9Vec4 prev;

    if ((delta.x == 0.0f) && (delta.y == 0.0f) && (delta.z == 0.0f)) {
        return -1;
    }

    dist = sqrtf((delta.x * delta.x) + (delta.y * delta.y) + (delta.z * delta.z));
    if (dist <= min_step) {
        *current = *target;
        return 1;
    }

    step = dist * ratio;
    if (step < min_step) {
        step = min_step;
    }
    if (max_step < step) {
        step = max_step;
    }

    horiz_dist = sqrtf((delta.x * delta.x) + (delta.z * delta.z));
    pitch = atan2f(delta.y, horiz_dist);
    yaw = atan2f(delta.x, delta.z);

    prev = *current;
    horiz_step = step * CRT__cosf(pitch);
    current->x -= horiz_step * sinf(yaw);
    current->z -= horiz_step * CRT__cosf(yaw);
    current->y -= step * sinf(pitch);

    if (prev.x < current->x) {
        if (target->x < current->x) {
            current->x = target->x;
        }
    } else if (current->x < prev.x) {
        if (current->x < target->x) {
            current->x = target->x;
        }
    }

    if (prev.y < current->y) {
        if (target->y < current->y) {
            current->y = target->y;
        }
    } else if (current->y < prev.y) {
        if (current->y < target->y) {
            current->y = target->y;
        }
    }

    if (prev.z < current->z) {
        if (target->z < current->z) {
            current->z = target->z;
        }
    } else if (current->z < prev.z) {
        if (current->z < target->z) {
            current->z = target->z;
        }
    }

    return 0;
}
