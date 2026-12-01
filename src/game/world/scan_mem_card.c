#include "world/scan_mem_card.h"

static void eg_w11_handle_mc_retry(EgWorldW11McTask *task) {
    task->retry_count++;
    if (task->retry_count == 5U) {
        task->mc_result = 0x64;
        task->state = 0x0B;
    }
}

static void eg_w11_handle_mc_dir_err(EgWorldW11McTask *task, s32 err) {
    if (err != 3) {
        task->mc_result = (u8)err;
        task->state = 0x0B;
        return;
    }
    if (task->mode_flag != 0U) {
        task->yes_no_cursor = 1;
        task->state = 0x0D;
        task->sub_state = 0;
        return;
    }
    task->state = 0x0C;
}

static void eg_w11_assign_mc_slots(EgWorldW11McTask *task) {
    u32 used_mask;
    u32 raw_count;
    s32 i;
    s32 bit_idx;

    task->next_slot_letter = 0;
    raw_count = (u32)EgUtil_GetCardDirEntryCount();
    task->item_count = (u8)raw_count;
    if ((raw_count & 0xFFU) == 0U) {
        task->step_state = 0x0C;
        return;
    }
    if ((raw_count & 0xFFU) >= 0x10U) {
        task->extra_count = 0;
    }

    used_mask = 0U;
    for (i = 0; i < (s32)task->item_count; i++) {
        s8 letter_idx = (s8)((s32)(u8)g_egworld_w11_mc_dir_entries[i].entry_name[12] - 0x41);
        if ((u8)letter_idx < 0x10U) {
            used_mask = (used_mask | (1U << letter_idx)) & 0xFFFFU;
        }
    }

    bit_idx = -1;
    for (i = 0; i < (s32)task->item_count; i++) {
        u32 flags;
        do {
            bit_idx++;
        } while (((((s32)used_mask) >> bit_idx) & 1) == 0);

        flags = eg_w11_mc_port_get_flags(&g_egworld_mc_port_info[i]);
        flags = (flags & ~0xF0U) | (((u32)bit_idx & 0x0FU) << 4);
        eg_w11_mc_port_set_flags(&g_egworld_mc_port_info[i], flags);
    }

    if (task->item_count < 0x10U) {
        s32 free_idx = -1;
        do {
            free_idx++;
        } while (((((s32)used_mask) >> free_idx) & 1) != 0);
        task->next_slot_letter = (u8)free_idx;
    }

    task->step_state = 6;
    task->retry_count = 0;
    g_egworld_w11_mc_scan_idx = 0;
}

static void eg_w11_advance_scan_or_finish(EgWorldW11McTask *task) {
    g_egworld_w11_mc_scan_idx++;
    if (g_egworld_w11_mc_scan_idx < (s32)task->item_count) {
        task->step_state = 6;
    } else {
        task->step_state = 0x0C;
    }
}

static void eg_w11_update_newest_slot(void) {
    if (EgUtil_GetCardDirEntryCount() == 0) {
        return;
    }
    if (g_egworld_w11_newest_slot_idx == -1) {
        g_egworld_w11_newest_slot_idx = g_egworld_w11_autoload_idx;
    } else if (g_egworld_w11_mc_dir_entries[g_egworld_w11_newest_slot_idx].modify_time <
               g_egworld_w11_mc_dir_entries[g_egworld_w11_autoload_idx].modify_time) {
        g_egworld_w11_newest_slot_idx = g_egworld_w11_autoload_idx;
    }
}

s32 EgWorld_ScanMemCardSaves(EgWorldW11McTask *task, u8 slot_index) {
    char drive_prefix[4];
    s32 busy;
    s32 err;
    s32 i;

    drive_prefix[0] = g_egworld_w11_mc_drive_template[0];
    drive_prefix[1] = g_egworld_w11_mc_drive_template[1];
    memset(&drive_prefix[2], 0, 2U);

    switch (task->step_state) {
        case 0:
            if (EgUtil_StepMemoryCard() > 0) {
                return 0;
            }
            for (i = 0; i < 16; i++) {
                u32 flags;
                g_egworld_mc_port_info[i].title[0] = '\0';
                flags = eg_w11_mc_port_get_flags(&g_egworld_mc_port_info[i]);
                eg_w11_mc_port_set_flags(&g_egworld_mc_port_info[i], flags & ~0xFEU);
            }
            task->retry_count = 0;
            task->step_state = 1;
            break;

        case 1:
            if (AsyncRequest_Submit((u32)slot_index, 0U) != 0) {
                eg_w11_handle_mc_retry(task);
            } else {
                task->step_state = 2;
            }
            break;

        case 2:
            if (EgUtil_StepMemoryCard() > 0) {
                return 0;
            }
            err = EgUtil_GetCardErrorCode();
            if (err == 0) {
                task->step_state = 3;
            } else {
                eg_w11_handle_mc_dir_err(task, err);
            }
            break;

        case 3:
            if (EgUtil_McQueueGetDir(
                    (s32)slot_index,
                    0,
                    g_egworld_w11_mc_dir_pattern,
                    0U,
                    0x10,
                    g_egworld_w11_mc_dir_entries) != 0) {
                eg_w11_handle_mc_retry(task);
            } else {
                task->step_state = 4;
            }
            break;

        case 4:
            if (EgUtil_StepMemoryCard() > 0) {
                return 0;
            }
            err = EgUtil_GetCardErrorCode();
            if (err != 0) {
                eg_w11_handle_mc_dir_err(task, err);
            } else {
                task->step_state = 5;
                eg_w11_assign_mc_slots(task);
            }
            break;

        case 5:
            eg_w11_assign_mc_slots(task);
            break;

        case 6:
            drive_prefix[0] = (char)((g_egworld_mc_port_info[g_egworld_w11_mc_scan_idx].slot_info >> 4) + 'A');
            sprintf(
                g_egworld_w11_mc_icon_path,
                g_egworld_mc_format,
                g_egworld_mc_product,
                drive_prefix,
                g_egworld_mc_product,
                drive_prefix);
            task->retry_count = 0;
            task->step_state = 7;
            break;

        case 7:
            if (EgUtil_QueueCardOpD((s32)slot_index, 0, (u32)(uintptr_t)g_egworld_w11_mc_icon_path) != 0) {
                eg_w11_handle_mc_retry(task);
            } else {
                task->step_state = 8;
            }
            break;

        case 8:
            busy = EgUtil_StepMemoryCard();
            if (busy > 0) {
                return 0;
            }
            if (busy < 0) {
                err = EgUtil_GetCardErrorCode();
                if (err == 0x2D) {
                    s32 idx = g_egworld_w11_mc_scan_idx;
                    u32 flags = eg_w11_mc_port_get_flags(&g_egworld_mc_port_info[idx]);
                    eg_w11_mc_port_set_flags(&g_egworld_mc_port_info[idx], flags | 4U);
                    eg_w11_advance_scan_or_finish(task);
                } else if (err != 0x2E) {
                    task->mc_result = (u8)err;
                    task->state = 0x0B;
                }
            } else {
                drive_prefix[0] = (char)((g_egworld_mc_port_info[g_egworld_w11_mc_scan_idx].slot_info >> 4) + 'A');
                sprintf(
                    g_egworld_w11_mc_icon_path,
                    g_egworld_w10_fmt_icon_sys,
                    g_egworld_mc_product,
                    drive_prefix);
                Memory_ZeroWords(eg_w11_icon_sys_words(&g_egworld_w10_icon_sys), 0xF1U);
                task->retry_count = 0;
                task->step_state = 9;
            }
            break;

        case 9:
            if (EgUtil_McQueueCmd12(
                    (s32)slot_index,
                    0,
                    g_egworld_w11_mc_icon_path,
                    (u32)(uintptr_t)(&g_egworld_w10_icon_sys),
                    0x3C4U) != 0) {
                eg_w11_handle_mc_retry(task);
            } else {
                task->step_state = 0x0A;
            }
            break;

        case 10:
            busy = EgUtil_StepMemoryCard();
            if (busy > 0) {
                return 0;
            }
            if (busy < 0) {
                err = EgUtil_GetCardErrorCode();
                if (err != 0x47) {
                    task->mc_result = (u8)err;
                    task->state = 0x0B;
                    break;
                }
                {
                    s32 idx = g_egworld_w11_mc_scan_idx;
                    u32 flags = eg_w11_mc_port_get_flags(&g_egworld_mc_port_info[idx]);
                    eg_w11_mc_port_set_flags(&g_egworld_mc_port_info[idx], flags | 8U);
                    task->retry_count = 0;
                }
            } else if (g_egworld_w10_icon_sys.title[0x10] != 0) {
                strcpy(
                    g_egworld_mc_port_info[g_egworld_w11_mc_scan_idx].title,
                    eg_w11_u8_as_cstr(&g_egworld_w10_icon_sys.title[0x12]));
                task->retry_count = 0;
            } else {
                s32 idx = g_egworld_w11_mc_scan_idx;
                u32 flags = eg_w11_mc_port_get_flags(&g_egworld_mc_port_info[idx]);
                eg_w11_mc_port_set_flags(&g_egworld_mc_port_info[idx], flags | 8U);
                task->retry_count = 0;
            }
            eg_w11_advance_scan_or_finish(task);
            break;

        case 11:
            break;

        case 12:
            g_egworld_w11_mc_scan_idx = 0;
            for (i = 0; i < (s32)task->item_count; i++) {
                u32 flags = eg_w11_mc_port_get_flags(&g_egworld_mc_port_info[i]);
                if (((flags >> 2) & 1U) == 1U) {
                    memcpy(
                        g_egworld_mc_port_info[i].title,
                        g_egworld_w11_mc_broken_title,
                        sizeof(g_egworld_w11_mc_broken_title));
                    flags = eg_w11_mc_port_get_flags(&g_egworld_mc_port_info[i]);
                }
                if (((flags >> 3) & 1U) == 1U) {
                    memcpy(
                        g_egworld_mc_port_info[i].title,
                        g_egworld_w11_mc_broken_title,
                        sizeof(g_egworld_w11_mc_broken_title));
                }
                g_egworld_w11_mc_scan_idx = i + 1;
            }
            task->step_state = 0x0D;
            break;

        case 13:
            task->reset_byte_0d = 0;
            task->state = 0x11;
            task->sub_state = 0;
            task->mc_result = 0;
            task->scroll_top = 0;
            break;

        default:
            break;
    }

    return 0;
}

s32 EgWorld_AutoLoadNewestSave(EgWorldW11McTask *task) {
    s32 busy;
    s32 rc;
    u32 count;

    switch (task->step_state) {
        case 0:
            if (EgUtil_StepMemoryCard() > 0) {
                return 0;
            }
            task->retry_count = 0;
            task->step_state = 1;
            g_egworld_w11_slot0_mtime = 0ULL;
            g_egworld_w11_slot1_mtime = 0ULL;
            break;

        case 1:
            if (AsyncRequest_Submit(0U, 0U) != 0) {
                task->retry_count++;
                if (task->retry_count == 5U) {
                    task->retry_count = 0;
                    task->step_state = 0x0A;
                }
            } else {
                task->step_state = 2;
            }
            break;

        case 2:
            busy = EgUtil_StepMemoryCard();
            if (busy > 0) {
                return 0;
            }
            if (busy < 0 || EgUtil_GetCardErrorCode() != 0) {
                task->retry_count = 0;
                task->step_state = 0x0A;
            } else {
                task->retry_count = 0;
                task->step_state = 3;
            }
            break;

        case 3:
            if (EgUtil_McQueueGetDir(
                    0,
                    0,
                    g_egworld_w11_mc_dir_pattern,
                    0U,
                    0x10,
                    g_egworld_w11_mc_dir_entries) != 0) {
                task->retry_count++;
                if (task->retry_count == 5U) {
                    task->retry_count = 0;
                    task->step_state = 0x0A;
                }
            } else {
                task->step_state = 4;
            }
            break;

        case 4:
            if (EgUtil_StepMemoryCard() > 0) {
                return 0;
            }
            count = (u32)EgUtil_GetCardDirEntryCount();
            task->item_count = (u8)count;
            if ((count & 0xFFU) == 0U) {
                task->retry_count = 0;
                task->step_state = 0x0A;
            } else {
                task->step_state = 5;
                g_egworld_w11_newest_slot_idx = -1;
                g_egworld_w11_autoload_idx = 0;
            }
            break;

        case 5:
            sprintf(
                g_egworld_w11_mc_slot1_path,
                g_egworld_w11_fmt_dir_entry,
                g_egworld_w11_mc_dir_entries[g_egworld_w11_autoload_idx].entry_name,
                g_egworld_w11_mc_dir_entries[g_egworld_w11_autoload_idx].entry_name);
            task->retry_count = 0;
            task->step_state = 6;
            break;

        case 6:
            if (EgUtil_McQueueGetDir(
                    0,
                    0,
                    g_egworld_w11_mc_slot1_path,
                    0U,
                    1,
                    &g_egworld_w11_mc_dir_entries[g_egworld_w11_autoload_idx]) != 0) {
                task->retry_count++;
                if (task->retry_count == 5U) {
                    task->retry_count = 0;
                    task->step_state = 0x0A;
                }
            } else {
                task->step_state = 7;
            }
            break;

        case 7:
            if (EgUtil_StepMemoryCard() > 0) {
                return 0;
            }
            eg_w11_update_newest_slot();
            g_egworld_w11_autoload_idx++;
            if (g_egworld_w11_autoload_idx < (s32)task->item_count) {
                task->step_state = 5;
            } else {
                task->step_state = 8;
            }
            break;

        case 8:
            if (g_egworld_w11_newest_slot_idx == -1) {
                task->retry_count = 0;
                task->step_state = 0x0A;
            } else {
                sprintf(
                    g_egworld_w11_mc_slot0_path,
                    g_egworld_w11_fmt_dir_entry,
                    g_egworld_w11_mc_dir_entries[g_egworld_w11_newest_slot_idx].entry_name,
                    g_egworld_w11_mc_dir_entries[g_egworld_w11_newest_slot_idx].entry_name);
                g_egworld_w11_slot0_mtime =
                    g_egworld_w11_mc_dir_entries[g_egworld_w11_newest_slot_idx].modify_time;
                task->step_state = 0x0A;
            }
            break;

        case 9:
            break;

        case 10:
            g_egworld_w11_newest_slot_idx = -1;
            task->step_state = 0x0B;
            task->retry_count = 0;
            break;

        case 11:
            if (AsyncRequest_Submit(1U, 0U) != 0) {
                task->retry_count++;
                if (task->retry_count == 5U) {
                    task->step_state = 0x14;
                }
            } else {
                task->step_state = 0x0C;
            }
            break;

        case 12:
            busy = EgUtil_StepMemoryCard();
            if (busy > 0) {
                return 0;
            }
            if (busy < 0 || EgUtil_GetCardErrorCode() != 0) {
                task->step_state = 0x14;
            } else {
                task->step_state = 0x0D;
            }
            break;

        case 13:
            if (EgUtil_McQueueGetDir(
                    1,
                    0,
                    g_egworld_w11_mc_dir_pattern,
                    0U,
                    0x10,
                    g_egworld_w11_mc_dir_entries) != 0) {
                task->retry_count++;
                if (task->retry_count == 5U) {
                    task->step_state = 0x14;
                }
            } else {
                task->step_state = 0x0E;
            }
            break;

        case 14:
            if (EgUtil_StepMemoryCard() > 0) {
                return 0;
            }
            count = (u32)EgUtil_GetCardDirEntryCount();
            task->item_count = (u8)count;
            if ((count & 0xFFU) == 0U) {
                task->step_state = 0x14;
            } else {
                task->step_state = 0x0F;
                g_egworld_w11_autoload_idx = 0;
            }
            break;

        case 15:
            sprintf(
                g_egworld_w11_mc_slot1_path,
                g_egworld_w11_fmt_dir_entry,
                g_egworld_w11_mc_dir_entries[g_egworld_w11_autoload_idx].entry_name,
                g_egworld_w11_mc_dir_entries[g_egworld_w11_autoload_idx].entry_name);
            task->retry_count = 0;
            task->step_state = 0x10;
            break;

        case 16:
            if (EgUtil_McQueueGetDir(
                    1,
                    0,
                    g_egworld_w11_mc_slot1_path,
                    0U,
                    1,
                    &g_egworld_w11_mc_dir_entries[g_egworld_w11_autoload_idx]) != 0) {
                task->retry_count++;
                if (task->retry_count == 5U) {
                    task->step_state = 0x14;
                }
            } else {
                task->step_state = 0x11;
            }
            break;

        case 17:
            if (EgUtil_StepMemoryCard() > 0) {
                return 0;
            }
            eg_w11_update_newest_slot();
            g_egworld_w11_autoload_idx++;
            if (g_egworld_w11_autoload_idx < (s32)task->item_count) {
                task->step_state = 0x0F;
            } else {
                task->step_state = 0x12;
            }
            break;

        case 18:
            if (g_egworld_w11_newest_slot_idx == -1) {
                task->step_state = 0x14;
            } else {
                sprintf(
                    g_egworld_w11_mc_slot1_path,
                    g_egworld_w11_fmt_dir_entry,
                    g_egworld_w11_mc_dir_entries[g_egworld_w11_newest_slot_idx].entry_name,
                    g_egworld_w11_mc_dir_entries[g_egworld_w11_newest_slot_idx].entry_name);
                g_egworld_w11_slot1_mtime =
                    g_egworld_w11_mc_dir_entries[g_egworld_w11_newest_slot_idx].modify_time;
                task->step_state = 0x14;
            }
            break;

        case 19:
            break;

        case 20:
            if (g_egworld_w11_slot0_mtime == 0ULL && g_egworld_w11_slot1_mtime == 0ULL) {
                return -1;
            }
            if (g_egworld_w11_slot1_mtime < g_egworld_w11_slot0_mtime) {
                rc = EgUtil_McQueueCmd6(
                    0,
                    0,
                    g_egworld_w11_mc_slot0_path,
                    (u32)(uintptr_t)g_egworld_save_buffer,
                    0x2448U);
            } else {
                rc = EgUtil_McQueueCmd6(
                    1,
                    0,
                    g_egworld_w11_mc_slot1_path,
                    (u32)(uintptr_t)g_egworld_save_buffer,
                    0x2448U);
            }
            if (rc != 0) {
                task->retry_count++;
                if (task->retry_count == 5U) {
                    return -1;
                }
                return 0;
            }
            task->retry_count = 0;
            task->step_state = 0x15;
            break;

        case 21:
            busy = EgUtil_StepMemoryCard();
            if (busy > 0) {
                return 0;
            }
            if (busy < 0) {
                return -1;
            }
            EgWorld_ApplyAutoLoadChunks(g_egworld_save_buffer);
            task->delete_flag = 1;
            return 1;

        default:
            break;
    }

    return 0;
}
