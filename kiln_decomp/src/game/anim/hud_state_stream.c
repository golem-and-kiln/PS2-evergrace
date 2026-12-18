#include "anim/hud_state_stream.h"

static s32 eganim_w11_is_pad_repeat(s32 hold_frames) {
    if (hold_frames == 1) {
        return 1;
    }
    if (hold_frames >= 30 && (((hold_frames - 30) % 12) == 1)) {
        return 1;
    }
    return 0;
}

static s32 eganim_w11_step_menu_opening(EgAnimW11HudMenuLayout *layout) {
    s32 input_ready = 0;
    s32 i;

    if (EgWorld_StepFloatTowards(&layout->pos_x_40018, 0.0f, 8.0f) == -1) {
        if (Math_StepTowardS32(0x80, &layout->cursor_alpha_40020, 0x20) == -1) {
            input_ready = 1;
        }
    }
    if (layout->cursor_alpha_40020 == 0x80) {
        for (i = 0; i < 12; i++) {
            f32 offset = (i == (s32)layout->selected_slot_40003) ? 2.0f : 24.0f;
            f32 target = layout->x_coords_40044[i].coords[1] + offset;
            EgWorld_StepFloatTowards(&layout->x_coords_40044[i].coords[0], target, 2.0f);
        }
    }
    return input_ready;
}

static void eganim_w11_step_menu_closing_to_sub(EgAnimW11HudMenuLayout *layout) {
    s32 all_done = (EgWorld_StepFloatTowards(&layout->pos_x_40018, -256.0f, 32.0f) == -1) ? 1 : 0;
    s32 row;
    s32 col;

    for (row = 0; row < 12; row++) {
        f32 target = ((row & 1) != 0) ? 640.0f : -256.0f;
        for (col = 0; col < 2; col++) {
            if (EgWorld_StepFloatTowards(&layout->x_coords_40044[row].coords[col], target, 32.0f) != -1) {
                all_done = 0;
            }
        }
    }

    if (EgAnim_PollBgTexStream() != 0U) {
        EgAnimW11BgTexArena *arena = g_eganim_bg_tex_arena;
        u8 page_count = (u8)((arena->layer_pages[1].page_loaded_00 != 0U ? 1U : 0U) +
                             (arena->layer_pages[2].page_loaded_00 != 0U ? 1U : 0U) +
                             (arena->layer_pages[3].page_loaded_00 != 0U ? 1U : 0U));
        layout->max_confirm_idx_40006 = (s8)page_count;
    } else {
        all_done = 0;
    }

    if (all_done != 0) {
        layout->state_40001 = 3U;
        layout->confirm_cursor_40004 = 1;
        layout->confirm_alpha_a_40034 = 0;
        layout->confirm_alpha_b_40038 = 0;
        layout->confirm_target_40005 = 1;
    }
}

static s32 eganim_w11_step_sub_menu_open(EgAnimW11HudMenuLayout *layout) {
    s32 input_ready = 0;

    if (Math_StepTowardS32(0x80, &layout->confirm_alpha_a_40034, 8) == -1) {
        if (layout->confirm_cursor_40004 != layout->confirm_target_40005) {
            if (Math_StepTowardS32(0, &layout->confirm_alpha_b_40038, 8) == -1) {
                layout->confirm_cursor_40004 = layout->confirm_target_40005;
            }
        } else if (Math_StepTowardS32(0x80, &layout->confirm_alpha_b_40038, 8) == -1) {
            input_ready = 1;
        }
    }
    return input_ready;
}

static void eganim_w11_handle_main_menu_input(EgAnimW11HudMenuLayout *layout) {
    s32 dir;

    for (dir = 0; dir < 4; dir++) {
        layout->pad_hold_frames_40024[dir] =
            (g_egcombat_color_slots[dir] != 0U) ? (layout->pad_hold_frames_40024[dir] + 1) : 0;
    }

    if (eganim_w11_is_pad_repeat(layout->pad_hold_frames_40024[0]) != 0) {
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
        layout->selected_slot_40003 = (s8)(((s32)layout->selected_slot_40003 + 10) % 12);
    }

    if (eganim_w11_is_pad_repeat(layout->pad_hold_frames_40024[1]) != 0) {
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
        layout->selected_slot_40003 = (s8)(((s32)layout->selected_slot_40003 + 14) % 12);
    }

    if ((eganim_w11_is_pad_repeat(layout->pad_hold_frames_40024[2]) != 0) ||
        (eganim_w11_is_pad_repeat(layout->pad_hold_frames_40024[3]) != 0)) {
        u32 slot = (u32)(u8)layout->selected_slot_40003;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
        layout->selected_slot_40003 = (s8)(((slot & 1U) != 0U) ? (slot - 1U) : (slot + 1U));
    }

    if (g_egcombat_color_slots[5] == 1U) {
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
        layout->state_40001 = 2U;
        EgAnim_StartBgTexStreamLoad(g_eganim_w11_slot_mode_table[layout->selected_slot_40003]);
    }

    if (g_egcombat_color_slots[7] == 1U) {
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, -1, 0, 0x3F, -1);
        layout->state_40001 = 5U;
    }
}

static void eganim_w11_handle_sub_menu_input(EgAnimW11HudMenuLayout *layout) {
    s32 close_sub = 0;

    if (g_egcombat_color_slots[5] == 1U) {
        close_sub = 1;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
        layout->confirm_target_40005 = (s8)((u8)layout->confirm_target_40005 + 1U);
        if (layout->max_confirm_idx_40006 >= layout->confirm_target_40005) {
            close_sub = 0;
        }
    }

    if (g_egcombat_color_slots[7] == 1U) {
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, -1, 0, 0x3F, -1);
        layout->confirm_target_40005 = (s8)((u8)layout->confirm_target_40005 - 1U);
        if (layout->confirm_target_40005 <= 0) {
            close_sub = 1;
        }
    }

    if (close_sub != 0) {
        layout->state_40001 = 4U;
    }
}

s32 EgAnim_UpdateHudMenuState(void) {
    EgAnimW11HudMenuLayout *layout = g_eganim_hud_menu_layout;
    s32 input_ready = 0;

    layout->prev_state_40002 = layout->state_40001;
    layout->frame_counter_40014 += 1;

    switch (layout->state_40001) {
    case 1U:
        input_ready = eganim_w11_step_menu_opening(layout);
        break;
    case 2U:
        eganim_w11_step_menu_closing_to_sub(layout);
        break;
    case 3U:
        input_ready = eganim_w11_step_sub_menu_open(layout);
        break;
    case 4U:
        if (Math_StepTowardS32(0, &layout->confirm_alpha_b_40038, 8) == -1) {
            if (Math_StepTowardS32(0, &layout->confirm_alpha_a_40034, 8) == -1) {
                layout->state_40001 = 1U;
                EgAnim_LayoutHudMenuGrid();
            }
        }
        break;
    case 5U:
        layout->state_40001 = 6U;
        break;
    default:
        break;
    }

    layout = g_eganim_hud_menu_layout;
    layout->input_ready_40007 = (u8)input_ready;
    if (input_ready != 0) {
        switch (layout->state_40001) {
        case 1U:
            eganim_w11_handle_main_menu_input(layout);
            break;
        case 3U:
            eganim_w11_handle_sub_menu_input(layout);
            break;
        case 2U:
        case 4U:
        case 5U:
        case 6U:
        default:
            break;
        }
    }

    return (s32)g_eganim_hud_menu_layout->state_40001;
}

static void eganim_w11_update_choice_selection(EgAnimW11StreamMonitor *mon) {
    u32 count = (u32)mon->choice_count_24;
    s16 slot;

    if (count == 0U) {
        return;
    }

    if (g_egcombat_color_slots[0] == 1U) {
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
        count = (u32)mon->choice_count_24;
        mon->choice_index_25 = (u8)(((u32)mon->choice_index_25 + (count - 1U)) % count);
    }

    if (g_egcombat_color_slots[1] == 1U) {
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
        count = (u32)mon->choice_count_24;
        mon->choice_index_25 = (u8)(((u32)mon->choice_index_25 + 1U) % count);
    }

    slot = mon->choice_slots_28[mon->choice_index_25];
    if (slot == -1) {
        return;
    }

    mon->pending_slot_22 = slot;
    if (mon->active_slot_20 != slot && mon->cur_w_46 != 0) {
        if (mon->cur_w_46 < 5) {
            mon->active_slot_20 = slot;
            mon->cur_w_46 = 0;
        } else {
            Math_StepTowardS16(4, &mon->cur_w_46, 4);
        }
    }
}

static s32 eganim_w11_step_window_open(EgAnimW11StreamMonitor *mon) {
    if ((mon->hdr_00.flags & 3U) == 1U) {
        if (mon->active_slot_20 != mon->pending_slot_22) {
            if (mon->cur_w_46 != 0 || mon->cur_h_3a != 0) {
                return 0;
            }
            mon->active_slot_20 = mon->pending_slot_22;
        }
        mon->hdr_00.flags = (mon->hdr_00.flags & ~3U) | 2U;
    }

    if ((mon->hdr_00.flags & 3U) == 2U) {
        if (mon->active_slot_20 == mon->pending_slot_22) {
            if (mon->target_w_42 < 4) {
                mon->target_w_42 = 4;
            } else {
                Math_StepTowardS16((s32)mon->target_w_42, &mon->cur_w_46, 4);
            }
        }
        if (mon->target_h_36 < 4) {
            mon->target_h_36 = 4;
        } else {
            Math_StepTowardS16((s32)mon->target_h_36, &mon->cur_h_3a, 4);
        }
        if (mon->target_h_36 != mon->cur_h_3a) {
            return 0;
        }
    }

    return 1;
}

static void eganim_w11_pad_line_break(EgAnimW11StreamMonitor *mon) {
    s32 cols = g_eganim_stream_pos_x;

    if (((s32)mon->hdr_00.bytes.cursor_idx % cols) != 0) {
        do {
            mon->glyph_buf_c8[mon->hdr_00.bytes.cursor_idx] = mon->blank_glyph_0a;
            mon->hdr_00.bytes.cursor_idx = (u8)(mon->hdr_00.bytes.cursor_idx + 1U);
        } while (((s32)mon->hdr_00.bytes.cursor_idx % cols) != 0);
    }
    mon->text_ptr_10 += 1;
    mon->total_chars_07 = (u8)(mon->total_chars_07 + 1U);
}

static void eganim_w11_push_choice_marker(EgAnimW11StreamMonitor *mon) {
    u8 cur_idx = mon->hdr_00.bytes.cursor_idx;

    mon->glyph_buf_c8[cur_idx] = mon->blank_glyph_0a;
    mon->hdr_00.bytes.cursor_idx = (u8)(cur_idx + 1U);
    mon->text_ptr_10 += 1;

    if (mon->choice_count_24 == 0U) {
        mon->choice_slots_28[0] = -1;
        mon->saved_chars_26 = mon->total_chars_07;
        mon->choice_slots_28[2] = -1;
        mon->choice_slots_28[1] = -1;
    }

    mon->choice_count_24 = (u8)(mon->choice_count_24 + 1U);
    mon->action_code_0c = 2U;
    mon->page_step_05 = 1;
}

static void eganim_w11_decode_and_append_glyph(EgAnimW11StreamMonitor *mon) {
    s32 use_font_decoder = 0;
    s32 cols;
    s32 cap;
    u8 next_cursor;

    if (mon->next_text_ptr_14 == NULL) {
        use_font_decoder = ((mon->hdr_00.flags & 0x80U) != 0U) ? 1 : 0;
    }

    if (use_font_decoder == 0) {
        mon->text_ptr_10 = EgAnim_DecodeNextGlyph(
            mon->text_ptr_10,
            &mon->glyph_buf_c8[mon->hdr_00.bytes.cursor_idx]);
    } else {
        mon->text_ptr_10 = Font_DecodeNextGlyph(
            mon->text_ptr_10,
            &mon->glyph_buf_c8[mon->hdr_00.bytes.cursor_idx]);
    }

    mon->attr_buf_488[mon->hdr_00.bytes.cursor_idx] = mon->current_attr_09;
    cols = g_eganim_stream_pos_x;
    cap = cols * g_eganim_stream_pos_y;
    next_cursor = (u8)(mon->hdr_00.bytes.cursor_idx + 1U);
    mon->hdr_00.bytes.cursor_idx = next_cursor;

    if ((s32)next_cursor > cap) {
        u8 col_byte = (u8)cols;
        mon->hdr_00.bytes.cursor_idx = (u8)((s32)next_cursor - (s32)col_byte);
        Memory_CopyBytes(
            eganim_w11_u16_as_u8(mon->glyph_buf_c8),
            eganim_w11_const_u16_as_u8(mon->glyph_buf_c8 + cols),
            (u32)(cols * 6));
    }
}

static void eganim_w11_advance_page_close(EgAnimW11StreamMonitor *mon) {
    s32 page_step = (s32)mon->page_step_05;

    if (page_step != -1) {
        if ((s32)mon->hdr_00.bytes.line_count >= (page_step - 1)) {
            mon->hdr_00.flags |= 4U;
        }
        if ((s32)mon->hdr_00.bytes.line_count < page_step) {
            mon->hdr_00.bytes.line_count = (u8)(mon->hdr_00.bytes.line_count + 1U);
        } else {
            mon->hdr_00.bytes.line_count = (u8)(mon->hdr_00.bytes.line_count + 1U);
            mon->hdr_00.flags &= ~3U;
            g_egfield_w10_action_idle_flag = 1;
        }
    }
}

static void eganim_w11_stream_text_step(EgAnimW11StreamMonitor *mon, s32 fast_mode, s32 skip_hold, s32 chars_per_step) {
    s32 char_step = 0;

    while ((mon->wait_frames_06 == 0U) ? (char_step <= chars_per_step) : (char_step <= 0)) {
        s32 need_more = 0;
        s32 step_done = 0;

        while (step_done == 0) {
            const u8 *text = mon->text_ptr_10;
            u8 ch;

            if (*text == 0U) {
                if (mon->next_text_ptr_14 == NULL) {
                    mon->hdr_00.flags |= 0x20U;
                    return;
                }
                mon->text_ptr_10 = mon->next_text_ptr_14;
                mon->next_text_ptr_14 = NULL;
                text = mon->text_ptr_10;
            }

            ch = *text;
            if (ch == (u8)'/') {
                eganim_w11_pad_line_break(mon);
                continue;
            }

            if (ch == (u8)'(') {
                u8 d1 = text[1];
                u8 d2 = text[2];
                u8 val1 = (u8)(d1 - (u8)'0');
                u8 val2 = (u8)(d2 - (u8)'0');
                if (val1 < 10U || val2 < 10U) {
                    if (val2 < 10U) {
                        mon->text_ptr_10 = text + 4;
                        mon->wait_frames_06 = (u8)((s32)val1 * 10 + (s32)d2 + 0xD0);
                    } else {
                        mon->text_ptr_10 = text + 3;
                        mon->wait_frames_06 = val1;
                    }
                    if (fast_mode != 0) {
                        mon->wait_frames_06 = 0U;
                    }
                    if (skip_hold == 0) {
                        char_step += 1;
                        step_done = 1;
                    } else {
                        mon->wait_frames_06 = 0U;
                    }
                    continue;
                }
            }

            if (ch == (u8)'*') {
                mon->text_ptr_10 = text + 1;
                mon->page_step_05 = 1;
                chars_per_step = 0;
                mon->action_code_0c = 1U;
                char_step += 1;
                step_done = 1;
                continue;
            }

            if (ch == (u8)'#') {
                eganim_w11_push_choice_marker(mon);
                need_more = 1;
                chars_per_step = 0;
                continue;
            }

            eganim_w11_decode_and_append_glyph(mon);
            if (skip_hold == 0 && need_more == 0) {
                char_step += 1;
                step_done = 1;
            }
        }
    }
}

static void eganim_w11_run_stream_monitor_body(EgAnimW11StreamMonitor *mon) {
    u8 pad_5 = g_egcombat_color_slots[5];
    s32 fast_mode = 0;
    s32 confirm_pressed = (pad_5 == 1U) ? 1 : 0;
    s32 skip_hold = 0;
    s32 skip_trigger = 0;
    s32 chars_per_step;
    u8 cur_line;

    if (pad_5 >= 3U) {
        fast_mode = (mon->auto_advance_0d != 0U) ? 1 : 0;
    }
    if (g_egcombat_color_slots[7] == 1U) {
        skip_hold = (mon->auto_advance_0d != 0U) ? 1 : 0;
        skip_trigger = skip_hold;
    }
    if (g_egrender_command_pending != 0) {
        fast_mode = (s32)mon->auto_advance_0d;
        confirm_pressed = 1;
        skip_hold = fast_mode;
        skip_trigger = fast_mode;
    }

    if ((mon->hdr_00.flags & 3U) == 0U) {
        return;
    }
    if ((mon->hdr_00.flags & 8U) == 0U) {
        fast_mode = 0;
        skip_hold = 0;
    }
    if (skip_hold != 0) {
        mon->wait_frames_06 = 0U;
    }
    if (mon->delay_04 != 0U) {
        mon->delay_04 = (u8)(mon->delay_04 - 1U);
        if (mon->delay_04 != 0U) {
            return;
        }
    }

    eganim_w11_update_choice_selection(mon);
    if (eganim_w11_step_window_open(mon) == 0) {
        return;
    }

    if (mon->wait_frames_06 != 0U) {
        mon->wait_frames_06 = (u8)(mon->wait_frames_06 - 1U);
        if (mon->wait_frames_06 != 0U) {
            return;
        }
    }

    if (mon->action_code_0c == 1U) {
        if (confirm_pressed == 0 && skip_trigger == 0) {
            return;
        }
        mon->action_code_0c = 0U;
        if (g_egworld_w6_bgm_active_flag != 0) {
            EgWorld_StopBgmStream();
        }
    } else if (mon->action_code_0c == 2U) {
        if (confirm_pressed == 0) {
            return;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
        mon->action_code_0c = 0U;
    }

    chars_per_step = (fast_mode != 0) ? 6 : 1;
    if ((mon->hdr_00.flags & 0x20U) != 0U) {
        eganim_w11_advance_page_close(mon);
        return;
    }

    cur_line = mon->hdr_00.bytes.line_count;
    mon->hdr_00.bytes.line_count = (u8)(cur_line + 1U);
    if ((u32)cur_line < (u32)mon->hdr_00.bytes.line_limit) {
        if (fast_mode == 0 && skip_hold == 0) {
            return;
        }
    }
    mon->hdr_00.bytes.line_count = 0U;

    eganim_w11_stream_text_step(mon, fast_mode, skip_hold, chars_per_step);
}

void EgAnim_UpdateStreamMonitor(void) {
    EgAnimW11StreamMonitor *mon = &g_eganim_stream_monitor;

    eganim_w11_run_stream_monitor_body(mon);

    if ((mon->hdr_00.flags & 3U) != 2U) {
        if (mon->cur_w_46 < 5) {
            mon->cur_w_46 = 0;
        } else {
            Math_StepTowardS16(4, &mon->cur_w_46, 4);
        }

        if (mon->cur_h_3a < 5) {
            mon->cur_h_3a = 0;
        } else {
            Math_StepTowardS16(4, &mon->cur_h_3a, 4);
        }
    }
}
