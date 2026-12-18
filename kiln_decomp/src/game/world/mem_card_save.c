#include "world/mem_card_save.h"

static s32 eg_w10_queue_ico_write(
    EgWorldW10McTask *task,
    u8 slot_index,
    u32 size_bytes,
    u8 next_state) {
    void *data_ptr = ((g_egcore_party_status.flags & 1U) != 0U)
        ? g_egai_w7_stage_table_b_ptr
        : g_egai_w7_stage_table_a_ptr;

    if (EgUtil_McQueueCmd7((s32)slot_index, 0, g_egworld_w10_mc_save_path, data_ptr, size_bytes) != 0) {
        task->retry_count++;
        if (task->retry_count == 5U) {
            return 100;
        }
    }
    task->step_state = next_state;
    return 0;
}

static s32 eg_w10_wait_mc_op_and_advance(EgWorldW10McTask *task, u8 next_state) {
    s32 busy_res = EgUtil_StepMemoryCard();
    s32 card_err;

    if (busy_res > 0) {
        return 0;
    }
    card_err = EgUtil_GetCardErrorCode();
    if (busy_res < 0) {
        return card_err;
    }
    task->step_state = next_state;
    return 0;
}

static void eg_w10_build_icon_sys(const EgWorldW10McTask *task, u8 port_index) {
    s32 raw_slot;
    s32 slot_num;
    s32 party_char;
    s32 reward_id;
    s32 selected_id;
    s32 flag_a;
    s32 flag_b;

    sprintf(
        g_egworld_w10_mc_save_path,
        g_egworld_w10_fmt_icon_sys,
        g_egworld_mc_product,
        g_egworld_w10_mc_slot_str);

    Memory_ZeroWords(eg_w10_icon_sys_words(&g_egworld_w10_icon_sys), 0xF1U);
    memcpy(g_egworld_w10_icon_sys.title, g_egworld_w10_icon_default_title, 0x35U);

    if (port_index < task->item_count) {
        raw_slot = (s32)(g_egworld_mc_port_info[port_index].slot_info >> 4);
    } else {
        raw_slot = (s32)task->next_slot_letter;
    }

    slot_num = raw_slot + 1;
    if (slot_num >= 10) {
        g_egworld_w10_icon_sys.title[0x13] = (u8)(g_egworld_w10_icon_sys.title[0x13] + 1U);
    }
    g_egworld_w10_icon_sys.title[0x15] = (u8)(g_egworld_w10_icon_sys.title[0x15] + (u8)(slot_num % 10));

    party_char = (s32)(g_egcore_party_status.flags & 1U);
    reward_id = g_egequip_reward_table;
    selected_id = reward_id;

    if (g_egcore_hud_overlay.slot_a == 0x24 || g_egcore_hud_overlay.slot_b == 0x24) {
        selected_id = (party_char == 0) ? 1 : 0x26;
    } else {
        flag_a = FlagTable_GetBit(0x24, 1);
        flag_b = FlagTable_GetBit(0x1D, 0);
        if (eg_w10_read_hud_slot_pair(&g_egcore_hud_overlay) == 0x001D0010 && flag_a != 0 && flag_b != 0) {
            selected_id = 0xF;
            party_char = 0;
        } else if (reward_id == 0x10 && flag_a != 0) {
            party_char = 1;
            selected_id = (s32)g_egcore_hud_overlay.slot_b;
        } else if (reward_id == 0x1D && flag_b != 0) {
            party_char = 0;
            selected_id = (s32)g_egcore_hud_overlay.slot_a;
        }
    }

    if (party_char != 0) {
        memcpy(&g_egworld_w10_icon_sys.title[0x18], g_egworld_w10_icon_sharline_title, 0x11U);
    }
    if ((u32)selected_id >= 0x28U) {
        memcpy(&g_egworld_w10_icon_sys.title[0x18], g_egworld_w10_icon_invalid_title, 0x1DU);
    }

    if ((u32)reward_id < 0x28U) {
        u32 total_mins = g_egutil_counter / 3600U;
        s32 clamped_mins = (total_mins < 6000U) ? (s32)total_mins : 5999;
        s32 hours = clamped_mins / 60;
        s32 mins = clamped_mins % 60;

        memcpy(&g_egworld_w10_icon_sys.title[0x28], g_egworld_w10_icon_time_template, 0x0DU);
        if (hours >= 100) {
            hours = 99;
        }
        if (hours >= 10) {
            g_egworld_w10_icon_sys.title[0x2B] = (u8)(g_egworld_w10_icon_sys.title[0x2B] + (u8)(hours / 10));
        }
        g_egworld_w10_icon_sys.title[0x2D] = (u8)(g_egworld_w10_icon_sys.title[0x2D] + (u8)(hours % 10));
        if (mins >= 10) {
            g_egworld_w10_icon_sys.title[0x31] = (u8)(g_egworld_w10_icon_sys.title[0x31] + (u8)(mins / 10));
        }
        g_egworld_w10_icon_sys.title[0x33] = (u8)(g_egworld_w10_icon_sys.title[0x33] + (u8)(mins % 10));
        g_egworld_w10_icon_sys.title[0x34] = 0;
    }

    memcpy(g_egworld_w10_icon_sys.icon_list, g_egworld_w10_ever_ico_str, 9U);
    memcpy(g_egworld_w10_icon_sys.icon_copy, g_egworld_w10_ever_ico_str, 9U);
    memcpy(g_egworld_w10_icon_sys.icon_del, g_egworld_w10_ever_ico_str, 9U);
    memcpy(g_egworld_w10_icon_sys.magic, g_egworld_w10_magic_ps2d, 5U);
    g_egworld_w10_icon_sys.ofs_title = 0x18;
    g_egworld_w10_icon_sys.bg_trans = 0x60;
    memcpy(g_egworld_w10_icon_sys.bg_colors, g_egworld_w10_icon_bg_colors, sizeof(g_egworld_w10_icon_bg_colors));
    memcpy(g_egworld_w10_icon_sys.light_dirs, g_egworld_w10_icon_light_dirs, sizeof(g_egworld_w10_icon_light_dirs));
    memcpy(g_egworld_w10_icon_sys.light_colors, g_egworld_w10_icon_light_colors, sizeof(g_egworld_w10_icon_light_colors));
    memcpy(g_egworld_w10_icon_sys.ambient, g_egworld_w10_icon_ambient, sizeof(g_egworld_w10_icon_ambient));
}

s32 EgWorld_StepMemCardSave(EgWorldW10McTask *task, u8 slot_index, u8 port_index) {
    s32 busy_res;
    s32 card_err;

    switch (task->step_state) {
        case 0:
            if (EgUtil_StepMemoryCard() > 0) {
                return 0;
            }
            task->step_state = 1;
            task->retry_count = 0;
            g_egworld_w10_save_existing_flag = (port_index < task->item_count) ? 0 : 1;
            task->saved_flag = 0;
            return 0;

        case 1:
            if (AsyncRequest_Submit((u32)slot_index, 0U) != 0) {
                task->retry_count++;
                if (task->retry_count == 5U) {
                    return 100;
                }
            }
            task->step_state = 2;
            return 0;

        case 2:
            busy_res = EgUtil_StepMemoryCard();
            if (busy_res > 0) {
                return 0;
            }
            card_err = EgUtil_GetCardErrorCode();
            if (busy_res < 0 || card_err != 0) {
                return card_err;
            }
            g_egworld_w10_mc_slot_str[1] = '\0';
            if (port_index < task->item_count) {
                g_egworld_w10_mc_slot_str[0] = (char)((g_egworld_mc_port_info[port_index].slot_info >> 4) + 'A');
                task->step_state = 6;
            } else {
                g_egworld_w10_mc_slot_str[0] = (char)(task->next_slot_letter + 'A');
                task->step_state = 3;
            }
            return 0;

        case 3:
            sprintf(
                g_egworld_w10_mc_save_path,
                g_egworld_w10_fmt_ss,
                g_egworld_mc_product,
                g_egworld_w10_mc_slot_str);
            task->retry_count = 0;
            task->step_state = 4;
            return 0;

        case 4:
            if (EgUtil_QueueCardOpB((s32)slot_index, 0, (u32)(uintptr_t)g_egworld_w10_mc_save_path) != 0) {
                task->retry_count++;
                if (task->retry_count == 5U) {
                    return 100;
                }
            }
            task->step_state = 5;
            return 0;

        case 5:
            return eg_w10_wait_mc_op_and_advance(task, 6U);

        case 6:
            sprintf(
                g_egworld_w10_mc_save_path,
                g_egworld_mc_format,
                g_egworld_mc_product,
                g_egworld_w10_mc_slot_str,
                g_egworld_mc_product,
                g_egworld_w10_mc_slot_str);
            task->retry_count = 0;
            task->step_state = 7;
            EgWorld_SnapshotSaveState(g_egworld_save_buffer);
            if ((eg_w10_read_save_buf_flags(g_egworld_save_buffer) & 1U) != (g_egcore_party_status.flags & 1U)) {
                return 100;
            }
            return 0;

        case 7:
            if (EgUtil_McQueueCmd5(
                    (s32)slot_index,
                    0,
                    g_egworld_w10_mc_save_path,
                    g_egworld_save_buffer,
                    0x2448U) != 0) {
                task->retry_count++;
                if (task->retry_count == 5U) {
                    return 100;
                }
            }
            task->step_state = 8;
            return 0;

        case 8:
            busy_res = EgUtil_StepMemoryCard();
            if (busy_res > 0) {
                return 0;
            }
            card_err = EgUtil_GetCardErrorCode();
            if (busy_res < 0) {
                return card_err;
            }
            if ((g_egcore_party_status.flags & 1U) != (eg_w10_read_save_buf_flags(g_egworld_save_buffer) & 1U)) {
                return 100;
            }
            task->step_state = 9;
            return 0;

        case 9:
            sprintf(
                g_egworld_w10_mc_save_path,
                g_egworld_w10_fmt_sss,
                g_egworld_mc_product,
                g_egworld_w10_mc_slot_str,
                g_egworld_w10_ever_ico_str);
            task->retry_count = 0;
            task->step_state = 10;
            return 0;

        case 10:
            return eg_w10_queue_ico_write(task, slot_index, 0x8940U, 11U);

        case 11:
            return eg_w10_wait_mc_op_and_advance(task, 12U);

        case 12:
            eg_w10_build_icon_sys(task, port_index);
            task->retry_count = 0;
            task->step_state = 13;
            return 0;

        case 13:
            if (EgUtil_McQueueCmd7(
                    (s32)slot_index,
                    0,
                    g_egworld_w10_mc_save_path,
                    &g_egworld_w10_icon_sys,
                    0x3C4U) != 0) {
                task->retry_count++;
                if (task->retry_count == 5U) {
                    return 100;
                }
            }
            task->step_state = 14;
            return 0;

        case 14:
            return eg_w10_wait_mc_op_and_advance(task, 15U);

        case 15:
            sprintf(
                g_egworld_w10_mc_save_path,
                g_egworld_w10_fmt_ever2_ico,
                g_egworld_mc_product,
                g_egworld_w10_mc_slot_str);
            task->retry_count = 0;
            task->step_state = 16;
            return 0;

        case 16:
            return eg_w10_queue_ico_write(task, slot_index, 0x8940U, 17U);

        case 17:
            return eg_w10_wait_mc_op_and_advance(task, 18U);

        case 18:
            sprintf(
                g_egworld_w10_mc_save_path,
                g_egworld_w10_fmt_ever3_ico,
                g_egworld_mc_product,
                g_egworld_w10_mc_slot_str);
            task->retry_count = 0;
            task->step_state = 19;
            return 0;

        case 19:
            return eg_w10_queue_ico_write(task, slot_index, 0x3600U, 20U);

        case 20:
            busy_res = EgUtil_StepMemoryCard();
            if (busy_res > 0) {
                return 0;
            }
            card_err = EgUtil_GetCardErrorCode();
            if (busy_res < 0) {
                return card_err;
            }
            task->saved_flag = 1;
            return 0x3E;

        default:
            return 0;
    }
}

static void eg_w10_draw_slot_header(u8 cursor) {
    const u8 *slot_str = (cursor == 0U) ? g_egworld_w10_str_slot1 : g_egworld_w10_str_slot2;
    EgCore_DrawFormattedText(slot_str, 0xEB, 0x64, 0x7F, 0x1D4C0, 0x80, 0);
}

static void eg_w10_draw_yes_no_prompt(u8 choice, s32 y_yes, s32 y_no) {
    if (choice == 0U) {
        EgCore_DrawFormattedText(g_egworld_w10_str_yes_y, 0x12E, y_yes, 0x7F, 0x1D4C0, 0x80, 0);
        EgCore_DrawFormattedText(g_egworld_w10_str_no_d, 0x133, y_no, 0x7F, 0x1D4C0, 0x80, 0);
    } else {
        EgCore_DrawFormattedText(g_egworld_w10_str_yes_d, 0x12E, y_yes, 0x7F, 0x1D4C0, 0x80, 0);
        EgCore_DrawFormattedText(g_egworld_w10_str_no_y, 0x133, y_no, 0x7F, 0x1D4C0, 0x80, 0);
    }
}

static void eg_w10_check_card_removed(EgWorldW10McTask *task) {
    u8 card_flag = task->card_flag;

    if (card_flag == 2U && task->cursor == 1U) {
        task->state = 0x17;
    } else if (card_flag == 1U && task->cursor == 0U) {
        task->state = 0x17;
    } else if (card_flag == 0U) {
        task->state = 0x17;
    }
}

static void eg_w10_draw_mc_error_text(u8 mc_result) {
    switch ((u32)mc_result - 1U) {
        case 0:
            EgCore_DrawFormattedText(g_egworld_w10_str_card_removed, 0xCB, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            break;

        case 1:
        case 3:
            EgCore_DrawFormattedText(g_egworld_w10_str_card_switched, 0xC7, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            break;

        case 19:
        case 20:
        case 21:
        case 22:
            EgCore_DrawFormattedText(g_egworld_w10_str_no_card, 0xB9, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            break;

        case 60:
            EgCore_DrawFormattedText(g_egworld_w10_str_save_failed, 0x106, 0xCA, 0x7F, 0x1D4C0, 0x80, 0);
            EgCore_DrawFormattedText(
                g_egworld_w10_str_validity_not_guaranteed,
                0xAC,
                0xE4,
                0x7F,
                0x1D4C0,
                0x80,
                0);
            break;

        case 70:
            EgCore_DrawFormattedText(g_egworld_w10_str_load_failed, 0x106, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            break;

        default:
            EgCore_DrawFormattedText(g_egworld_w10_str_check_failed, 0xB5, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            break;
    }
}

static void eg_w10_update_mc_slot_select(EgWorldW10McTask *task) {
    if (task->card_flag == 0U) {
        EgCore_DrawFormattedText(g_egworld_w10_str_no_card, 0xB9, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
        EgWorld_SpawnSavePromptSprites(0, 1);
    } else {
        if ((task->card_flag & 2U) != 0U) {
            const u8 *slot1_str = (task->cursor == 0U) ? g_egworld_w10_str_slot1_y : g_egworld_w10_str_slot1_d;
            EgCore_DrawFormattedText(slot1_str, 0xEB, 0xCA, 0x7F, 0x1D4C0, 0x80, 0);
        }
        if ((task->card_flag & 1U) != 0U) {
            const u8 *slot2_str = (task->cursor == 1U) ? g_egworld_w10_str_slot2_y : g_egworld_w10_str_slot2_d;
            EgCore_DrawFormattedText(slot2_str, 0xEB, 0xE4, 0x7F, 0x1D4C0, 0x80, 0);
        }
        EgWorld_SpawnSavePromptSprites(1, 1);
    }
    EgCore_FlushGifPacket(0x1C);
    EgWorld_RefreshMemCardSlotFlags(task);
    if ((u32)task->card_flag == (u32)task->cursor + 1U) {
        task->cursor = (task->cursor < 1U) ? 1U : 0U;
    }
}

static void eg_w10_update_mc_list_view(EgWorldW10McTask *task) {
    s32 visible_count;
    s32 rel_cursor;
    s32 idx;
    s32 row;

    if (task->item_count == 0U) {
        if (task->mode_flag != 0U) {
            if (task->extra_count != 0U) {
                if (EgUtil_ValidateCardIndex((s32)task->cursor, 0, 100U) < 0) {
                    task->extra_count = 0;
                }
            }
            if (task->extra_count == 0U) {
                EgCore_DrawFormattedText(g_egworld_w10_str_no_space, 0x95, 0xBD, 0x7F, 0x1D4C0, 0x80, 0);
                EgCore_DrawFormattedText(g_egworld_w10_str_to_save, 0xD0, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
                EgCore_DrawFormattedText(g_egworld_w10_str_min_100kb, 0xE2, 0xF1, 0x7F, 0x1D4C0, 0x80, 0);
                EgWorld_SpawnSavePromptSprites(0, 1);
                EgCore_FlushGifPacket(0x1C);
            }
        } else {
            EgCore_DrawFormattedText(g_egworld_w10_str_no_evergrace_data, 0xC7, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            EgWorld_SpawnSavePromptSprites(0, 1);
            EgCore_FlushGifPacket(0x1C);
        }
        if (task->item_count == 0U && task->extra_count == 0U) {
            return;
        }
    }

    visible_count = (s32)task->item_count - (s32)task->scroll_top;
    if (visible_count >= 9) {
        visible_count = 8;
    }
    rel_cursor = (s32)task->mc_result - (s32)task->scroll_top;

    eg_w10_draw_slot_header(task->cursor);

    idx = (s32)task->scroll_top;
    row = 0;
    while (idx < (s32)task->scroll_top + visible_count) {
        char line_buf[80];
        const char *fmt = (rel_cursor == row) ? g_egworld_w10_fmt_sel : g_egworld_w10_fmt_unsel;

        sprintf(line_buf, fmt, g_egworld_mc_port_info[idx].title);
        EgCore_DrawFormattedText(
            eg_w10_cstr_as_u8(line_buf),
            g_egworld_w10_list_x + 0x98,
            g_egworld_w10_list_y + (row * 0x17) + 0x30,
            0x7F,
            0x1D4C0,
            0x40,
            0);
        idx++;
        row++;
    }

    if (task->item_count < 0x10U && task->mode_flag != 0U && visible_count < 8) {
        const u8 *new_file_str = (rel_cursor == row)
            ? g_egworld_w10_str_new_file_y
            : g_egworld_w10_str_new_file_d;
        EgCore_DrawFormattedText(
            new_file_str,
            g_egworld_w10_list_x + 0x98,
            g_egworld_w10_list_y + (row * 0x17) + 0x30,
            0x7F,
            0x1D4C0,
            0x40,
            0);
    }

    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    if (task->scroll_top != 0U) {
        EgCore_EmitDmaTexSprite(
            &g_egworld_w10_arrow_tex0,
            &g_egworld_w10_up_arrow_box,
            g_egworld_w10_list_x + 0x98,
            (g_egworld_w10_list_y - (s32)task->anim_phase) + 0x21,
            0x7F,
            0x7F,
            3);
    }
    if ((s32)task->item_count - (s32)task->scroll_top + (s32)task->extra_count >= 9) {
        EgCore_EmitDmaTexSprite(
            &g_egworld_w10_arrow_tex0,
            &g_egworld_w10_down_arrow_box,
            g_egworld_w10_list_x + 0x98,
            g_egworld_w10_list_y + (s32)task->anim_phase + 0xE4,
            0x7F,
            0x7F,
            3);
    }

    EgWorld_SpawnSavePromptSprites(0, 1);
    EgCore_FlushGifPacket(0x1C);
    EgWorld_RefreshMemCardSlotFlags(task);
    eg_w10_check_card_removed(task);
}

static void eg_w10_update_mc_confirm_view(EgWorldW10McTask *task) {
    s32 show_left = 1;

    if (task->mode_flag != 0U) {
        if (task->validate_flag != 0U && task->extra_count != 0U && task->item_count == task->mc_result) {
            EgCore_DrawFormattedText(g_egworld_w10_str_no_space, 0x95, 0xBD, 0x7F, 0x1D4C0, 0x80, 0);
            if (task->item_count == 0U) {
                EgCore_DrawFormattedText(g_egworld_w10_str_to_save, 0xD0, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            } else {
                EgCore_DrawFormattedText(g_egworld_w10_str_to_create_new, 0xE2, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            }
            EgCore_DrawFormattedText(g_egworld_w10_str_min_100kb, 0xE2, 0xF1, 0x7F, 0x1D4C0, 0x80, 0);
            task->yes_no_cursor = 1;
            show_left = 0;
        } else {
            if (task->validate_flag == 0U && task->extra_count != 0U && task->item_count == task->mc_result) {
                EgCore_DrawFormattedText(g_egworld_w10_str_save_q, 0x10F, 0xBD, 0x7F, 0x1D4C0, 0x80, 0);
            } else {
                EgCore_DrawFormattedText(g_egworld_w10_str_overwrite_q, 0xE2, 0xBD, 0x7F, 0x1D4C0, 0x80, 0);
            }
            eg_w10_draw_yes_no_prompt(task->yes_no_cursor, 0xD7, 0xF1);
            eg_w10_draw_slot_header(task->cursor);
        }
    } else {
        EgCore_DrawFormattedText(g_egworld_w10_str_load_q, 0xF8, 0xBD, 0x7F, 0x1D4C0, 0x80, 0);
        eg_w10_draw_yes_no_prompt(task->yes_no_cursor, 0xD7, 0xF1);
        eg_w10_draw_slot_header(task->cursor);
    }

    EgWorld_SpawnSavePromptSprites(show_left, 1);
    EgCore_FlushGifPacket(0x1C);
    EgWorld_RefreshMemCardSlotFlags(task);
    eg_w10_check_card_removed(task);
}

static void eg_w10_update_mc_exec_view(EgWorldW10McTask *task) {
    s32 op_res;

    eg_w10_draw_slot_header(task->cursor);

    if (task->mode_flag != 0U) {
        EgCore_DrawFormattedText(g_egworld_w10_str_saving, 0xFD, 0xCA, 0x7F, 0x1D4C0, 0x80, 0);
        EgCore_DrawFormattedText(g_egworld_w10_str_dont_remove, 0x95, 0xE4, 0x7F, 0x1D4C0, 0x80, 0);
        op_res = EgWorld_StepMemCardSave(task, task->cursor, task->extra_slot);
        if (op_res == 0) {
            return;
        }
        if (op_res == 0x3E) {
            task->state = 0x16;
            return;
        }
        task->mc_result = 0x3D;
        task->state = 0xB;
    } else {
        EgCore_DrawFormattedText(g_egworld_w10_str_loading, 0xF8, 0xCA, 0x7F, 0x1D4C0, 0x80, 0);
        EgCore_DrawFormattedText(g_egworld_w10_str_dont_remove, 0x95, 0xE4, 0x7F, 0x1D4C0, 0x80, 0);
        op_res = EgWorld_StepMemCardLoad(task, task->cursor, task->extra_slot);
        if (op_res == 0) {
            return;
        }
        if (op_res == 0x48) {
            task->state = 0x16;
            return;
        }
        task->mc_result = 0x47;
        task->state = 0xB;
    }
}

s32 EgWorld_UpdateMemCardMenu(EgWorldW10McTask *task, EgWorldW10OverlayCtrl *overlay, u8 mode) {
    u32 phase = (g_egequip_default_state_id >> 1) % 12U;
    u8 prev_card_flag;

    task->anim_phase = (u8)phase;
    if (phase == 7U) {
        task->anim_phase = 4;
    } else if (phase == 8U) {
        task->anim_phase = 2;
    } else if (phase >= 9U) {
        task->anim_phase = 0;
    }

    switch (task->state) {
        case 0:
            if (overlay->state == 0U) {
                overlay->fade_byte = 0xFE;
                overlay->state = 1;
                overlay->target_ptr = g_egworld_w10_overlay_data;
                overlay->timer_06 = 0x190;
                overlay->sub_01 = 0;
                overlay->cursor_index_02 = 0;
                overlay->scroll_offset_04 = 0;
            }
            if (overlay->state == 2U) {
                task->delete_flag = 0;
                task->state = 1;
            }
            break;

        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            EgWorld_StepMemCardPresenceCheck(task);
            EgCore_DrawFormattedText(g_egworld_w10_str_checking, 0xCB, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            if (task->state == 6U) {
                task->mode_flag = mode;
                task->cursor = (task->card_flag == 1U) ? 1U : 0U;
                task->sub_state = 0;
                task->confirm_choice = 0;
            }
            break;

        case 6:
            eg_w10_update_mc_slot_select(task);
            break;

        case 7:
        case 8:
        case 9:
            EgWorld_StepMcPollState(task);
            EgCore_DrawFormattedText(g_egworld_w10_str_checking, 0xCB, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            break;

        case 10:
            EgCore_DrawFormattedText(g_egworld_w10_str_checking, 0xCB, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            EgWorld_ScanMemCardSaves(task, task->cursor);
            break;

        case 11:
            eg_w10_draw_mc_error_text(task->mc_result);
            EgWorld_SpawnSavePromptSprites(0, 1);
            EgCore_FlushGifPacket(0x1C);
            break;

        case 12:
            EgCore_DrawFormattedText(g_egworld_w10_str_no_evergrace_data, 0xC7, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            EgWorld_SpawnSavePromptSprites(0, 1);
            EgCore_FlushGifPacket(0x1C);
            break;

        case 13:
            prev_card_flag = task->card_flag;
            EgCore_DrawFormattedText(g_egworld_w10_str_unformatted, 0xB9, 0xB0, 0x7F, 0x1D4C0, 0x80, 0);
            EgCore_DrawFormattedText(g_egworld_w10_str_format_q, 0x11C, 0xCA, 0x7F, 0x1D4C0, 0x80, 0);
            eg_w10_draw_yes_no_prompt(task->yes_no_cursor, 0xE4, 0xFE);
            EgWorld_SpawnSavePromptSprites(1, 1);
            EgCore_FlushGifPacket(0x1C);
            EgWorld_RefreshMemCardSlotFlags(task);
            if ((task->cursor == 0U && (prev_card_flag & 2U) != 0U && (task->card_flag & 2U) == 0U) ||
                (task->cursor == 1U && (prev_card_flag & 1U) != 0U && (task->card_flag & 1U) == 0U)) {
                task->state = 0x17;
            }
            break;

        case 14:
            EgCore_DrawFormattedText(g_egworld_w10_str_formatting, 0x101, 0xCA, 0x7F, 0x1D4C0, 0x80, 0);
            EgCore_DrawFormattedText(g_egworld_w10_str_dont_remove, 0x95, 0xE4, 0x7F, 0x1D4C0, 0x80, 0);
            EgWorld_StepMcSlotDelete(task, task->cursor);
            break;

        case 15:
            EgCore_DrawFormattedText(g_egworld_w10_str_format_complete, 0xE2, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            task->format_timer++;
            if (task->format_timer == 0x1EU) {
                task->state = 7;
            }
            break;

        case 16:
            EgCore_DrawFormattedText(g_egworld_w10_str_format_failed, 0xEB, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            EgWorld_SpawnSavePromptSprites(0, 1);
            EgCore_FlushGifPacket(0x1C);
            break;

        case 17:
            eg_w10_update_mc_list_view(task);
            break;

        case 18:
            eg_w10_update_mc_confirm_view(task);
            break;

        case 19:
        case 20:
            eg_w10_draw_slot_header(task->cursor);
            task->format_timer = 0;
            task->state++;
            task->extra_slot = task->mc_result;
            task->step_state = 0;
            break;

        case 21:
            eg_w10_update_mc_exec_view(task);
            break;

        case 22:
            prev_card_flag = task->card_flag;
            EgCore_DrawFormattedText(g_egworld_w10_str_card_removed, 0xCB, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            EgWorld_RefreshMemCardSlotFlags(task);
            if (task->card_flag != prev_card_flag) {
                task->state = 6;
            }
            EgWorld_SpawnSavePromptSprites(0, 1);
            EgCore_FlushGifPacket(0x1C);
            break;

        case 23:
            EgCore_DrawFormattedText(g_egworld_w10_str_check_failed, 0xB5, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            EgWorld_SpawnSavePromptSprites(0, 1);
            EgCore_FlushGifPacket(0x1C);
            break;

        case 24:
            eg_w10_draw_slot_header(task->cursor);
            if (task->mode_flag != 0U) {
                EgCore_DrawFormattedText(g_egworld_w10_str_save_complete, 0xE6, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            } else {
                EgCore_DrawFormattedText(g_egworld_w10_str_load_complete, 0xFD, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            }
            EgWorld_SpawnSavePromptSprites(1, 0);
            EgCore_FlushGifPacket(0x1C);
            break;

        case 25:
            if (overlay->state == 2U) {
                overlay->state = 3;
            }
            if (overlay->state == 0U) {
                return 1;
            }
            break;

        default:
            EgCore_DrawFormattedText(g_egworld_w10_str_bad_state, 0x12E, 0xD7, 0x7F, 0x1D4C0, 0x80, 0);
            break;
    }

    EgWorld_UpdateShopMenuState(task);
    return 0;
}
