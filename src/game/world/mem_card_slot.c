#include "world/mem_card_slot.h"

static s32 eg_w12_advance_mc_retry(EgWorldW12McTask *task) {
    u8 next_retry = (u8)(task->retry_count + 1U);
    task->retry_count = next_retry;
    return (next_retry == 5U) ? -1 : 0;
}

static s32 eg_w12_play_sound_effect_impl(
    s32 bank_idx,
    s32 sub_idx,
    s32 note,
    s32 base_pitch,
    s32 pan,
    s32 volume,
    s32 long_timer) {
    s32 ch;
    EgWorldW12SoundBank *bank;
    EgWorldW12ChannelSlot *slot;
    EgWorldW12SoundSubEntry *sub;
    s32 rem;
    const EgWorldW12SoundSubItem *item;
    s32 resolved_note;
    s32 resolved_vol;

    if (bank_idx == 100) {
        return -1;
    }

    ch = EgWorld_AllocChannelSlot();
    if (ch == -1) {
        return -1;
    }

    bank = &g_egworld_sound_banks[bank_idx];
    slot = &g_egworld_channel_slots[ch];
    resolved_vol = (volume == -1) ? 100 : volume;
    resolved_note = (note == -1) ? 60 : note;

    sub = &bank->sub_entries[sub_idx];
    slot->mode = 1;
    slot->program = (s8)sub_idx;
    slot->note = (s8)resolved_note;
    slot->volume = (s8)resolved_vol;
    slot->prev_dist = 0;
    slot->max_dist = 0;
    slot->pos.w = -1.0f;
    slot->base_pitch = (u16)base_pitch;
    slot->pos_ptr = NULL;
    slot->bank_ptr = bank;
    slot->phase = 0.0f;

    rem = sub->count - 1;
    item = sub->entries;
    if (rem != -1) {
        if (resolved_note < (s32)item->min_note || (s32)item->max_note < resolved_note) {
            rem--;
            while (rem != -1) {
                item++;
                if (resolved_note < (s32)item->min_note) {
                    rem--;
                } else if ((s32)item->max_note < resolved_note) {
                    /* Original binary omits rem-- on this comparison branch. */
                } else {
                    slot->flags = (u32)(s32)item->flags;
                    break;
                }
            }
        } else {
            slot->flags = (u32)(s32)item->flags;
        }
    }

    if ((slot->flags & 2U) != 0U && resolved_vol <= 0) {
        resolved_vol = 1;
    }

    if (long_timer != 0) {
        slot->flags |= 0x20U;
        slot->timer = 0x168;
    } else {
        slot->timer = 0xB4;
    }

    SCE__internal_sub_001BECB8(slot, slot + 1);
    EgUtil_InitSoundVoice(
        (u32)ch,
        (u32)(s32)slot->bank_ptr->bank_id_a,
        (s8)((u8)slot->program & 0xFU),
        slot->program,
        slot->note,
        (s8)resolved_vol,
        (s16)slot->base_pitch,
        (s8)pan);

    return ch;
}

static void eg_w12_spawn_grid_arrows(
    const EgWorldW12ArrowPreset presets[2],
    EgWorldW12TaskHeader **out_arrow_pair,
    EgWorldW12TaskHeader **out_up_arrow,
    EgWorldW12TaskHeader **out_down_arrow) {
    EgWorldW12TaskHeader *up_arrow;
    EgWorldW12TaskHeader *down_arrow;

    *out_arrow_pair = EgWorld_CreateMenuArrowPairTask(1, 1);

    up_arrow = EgWorld_CreateBobbingArrowTask(
        &presets[0].tex0,
        presets[0].uv,
        300,
        55,
        0,
        NULL,
        3,
        0x7F,
        0x00808080U,
        0x00F42C00U);
    *out_up_arrow = up_arrow;
    up_arrow->visible_flag = 0U;

    down_arrow = EgWorld_CreateBobbingArrowTask(
        &presets[1].tex0,
        presets[1].uv,
        300,
        395,
        0,
        NULL,
        4,
        0x7F,
        0x00808080U,
        0x00F42C00U);
    *out_down_arrow = down_arrow;
    down_arrow->visible_flag = 0U;
}

s32 EgWorld_StepMemCardSaveSub(EgWorldW12McTask *task) {
    switch (task->step_state) {
    case 0U:
        if (EgUtil_StepMemoryCard() > 0) {
            return 0;
        }
        task->mc_result = 0U;
        task->step_state = 1U;
        task->retry_count = 0U;
        g_egworld_w12_mc_retry = 0;
        return 0;

    case 1U:
        if (AsyncRequest_Submit(0U, 0U) != 0) {
            return eg_w12_advance_mc_retry(task);
        }
        task->step_state = 2U;
        return 0;

    case 2U: {
        s32 card_res;
        s32 valid;

        if (EgUtil_StepMemoryCard() > 0) {
            return 0;
        }
        g_egworld_w12_mc_retry += 1;
        card_res = EgUtil_GetCardErrorCode();
        if (card_res == 0 || card_res == 2) {
            valid = EgUtil_ValidateCardIndex(0, 0, 100U);
            if (valid < 0) {
                if (g_egworld_w12_mc_retry != 5) {
                    task->retry_count = 0U;
                    task->step_state = 1U;
                    return 0;
                }
                task->step_state = 3U;
                return 0;
            }
            if (g_egworld_w12_mc_retry != 5) {
                task->retry_count = 0U;
                task->step_state = 1U;
                return 0;
            }
            return 1;
        }
        if (card_res == 3 || card_res == 4) {
            if (g_egworld_w12_mc_retry != 5) {
                task->retry_count = 0U;
                task->step_state = 1U;
                return 0;
            }
            return 1;
        }
        task->step_state = 5U;
        task->mc_result = 3U;
        g_egworld_w12_mc_retry = 0;
        return 0;
    }

    case 3U:
        if (EgUtil_McQueueGetDir(0, 0, g_egworld_w11_mc_dir_pattern, 0U, 1, &g_egworld_w12_mc_dir_entry_b) != 0) {
            return eg_w12_advance_mc_retry(task);
        }
        task->step_state = 4U;
        return 0;

    case 4U: {
        u8 count;

        if (EgUtil_StepMemoryCard() > 0) {
            return 0;
        }
        count = (u8)EgUtil_GetCardDirEntryCount();
        task->item_count = count;
        if (count != 0U) {
            return 1;
        }
        task->mc_result = 2U;
        task->step_state = 5U;
        task->retry_count = 0U;
        g_egworld_w12_mc_retry = 0;
        return 0;
    }

    case 5U:
        if (AsyncRequest_Submit(1U, 0U) != 0) {
            return eg_w12_advance_mc_retry(task);
        }
        task->step_state = 6U;
        return 0;

    case 6U: {
        s32 card_res;
        s32 valid;

        if (EgUtil_StepMemoryCard() > 0) {
            return 0;
        }
        g_egworld_w12_mc_retry += 1;
        card_res = EgUtil_GetCardErrorCode();
        if (card_res == 0 || card_res == 2) {
            valid = EgUtil_ValidateCardIndex(1, 0, 100U);
            if (valid < 0) {
                if (g_egworld_w12_mc_retry != 5) {
                    task->retry_count = 0U;
                    task->step_state = 5U;
                    return 0;
                }
                task->step_state = 7U;
                return 0;
            }
            if (g_egworld_w12_mc_retry != 5) {
                task->retry_count = 0U;
                task->step_state = 5U;
                return 0;
            }
            return 1;
        }
        if (card_res == 3 || card_res == 4) {
            if (g_egworld_w12_mc_retry != 5) {
                task->retry_count = 0U;
                task->step_state = 5U;
                return 0;
            }
            return 1;
        }
        return (task->mc_result == 2U) ? 2 : 3;
    }

    case 7U:
        if (EgUtil_McQueueGetDir(1, 0, g_egworld_w11_mc_dir_pattern, 0U, 1, &g_egworld_w12_mc_dir_entry_b) == 0) {
            task->step_state = 8U;
            return 0;
        }
        return eg_w12_advance_mc_retry(task);

    case 8U: {
        u8 count;

        if (EgUtil_StepMemoryCard() > 0) {
            return 0;
        }
        count = (u8)EgUtil_GetCardDirEntryCount();
        task->item_count = count;
        return (count != 0U) ? 1 : 2;
    }

    default:
        return -1;
    }
}

s32 EgWorld_ScanMemCardPresence(EgWorldW12McTask *task) {
    switch (task->step_state) {
    case 0U:
        if (EgUtil_StepMemoryCard() > 0) {
            return 0;
        }
        task->card_flag = 0U;
        task->step_state = 1U;
        task->retry_count = 0U;
        return 0;

    case 1U:
        if (AsyncRequest_Submit(0U, 0U) != 0) {
            u8 next_retry = (u8)(task->retry_count + 1U);
            task->retry_count = next_retry;
            if (next_retry == 5U) {
                task->step_state = 5U;
                task->retry_count = 0U;
            }
            return 0;
        }
        task->step_state = 2U;
        return 0;

    case 2U: {
        s32 card_res;

        if (EgUtil_StepMemoryCard() > 0) {
            return 0;
        }
        card_res = EgUtil_GetCardErrorCode();
        task->step_state = (card_res != 0) ? 5U : 3U;
        task->retry_count = 0U;
        return 0;
    }

    case 3U:
        if (EgUtil_McQueueGetDir(0, 0, g_egworld_w11_mc_dir_pattern, 0U, 1, &g_egworld_w12_mc_dir_entry_a) == 0) {
            task->step_state = 4U;
            return 0;
        } else {
            u8 next_retry = (u8)(task->retry_count + 1U);
            task->retry_count = next_retry;
            if (next_retry == 5U) {
                task->step_state = 5U;
                task->retry_count = 0U;
            }
            return 0;
        }

    case 4U: {
        u8 count;

        if (EgUtil_StepMemoryCard() > 0) {
            return 0;
        }
        count = (u8)EgUtil_GetCardDirEntryCount();
        task->item_count = count;
        if (count != 0U) {
            task->card_flag = (u8)(task->card_flag + 2U);
        }
        task->step_state = 5U;
        return 0;
    }

    case 5U:
        if (AsyncRequest_Submit(1U, 0U) != 0) {
            u8 next_retry = (u8)(task->retry_count + 1U);
            task->retry_count = next_retry;
            return (next_retry == 5U) ? 1 : 0;
        }
        task->step_state = 6U;
        return 0;

    case 6U:
        if (EgUtil_StepMemoryCard() > 0) {
            return 0;
        }
        if (EgUtil_GetCardErrorCode() != 0) {
            return 1;
        }
        task->step_state = 7U;
        task->retry_count = 0U;
        return 0;

    case 7U:
        if (EgUtil_McQueueGetDir(1, 0, g_egworld_w11_mc_dir_pattern, 0U, 1, &g_egworld_w12_mc_dir_entry_a) == 0) {
            task->step_state = 8U;
            return 0;
        } else {
            u8 next_retry = (u8)(task->retry_count + 1U);
            task->retry_count = next_retry;
            return (next_retry == 5U) ? 1 : 0;
        }

    case 8U: {
        u8 count;

        if (EgUtil_StepMemoryCard() > 0) {
            return 0;
        }
        count = (u8)EgUtil_GetCardDirEntryCount();
        task->item_count = count;
        if (count != 0U) {
            task->card_flag = (u8)(task->card_flag + 1U);
        }
        return 1;
    }

    default:
        return 0;
    }
}

s32 EgWorld_PlaySoundEffectEx(
    s32 bank_idx,
    s32 sub_idx,
    s32 note,
    s32 base_pitch,
    s32 pan,
    s32 volume,
    s32 long_timer) {
    return eg_w12_play_sound_effect_impl(bank_idx, sub_idx, note, base_pitch, pan, volume, long_timer);
}

s32 EgWorld_PlaySoundEffect(
    s32 bank_idx,
    s32 sub_idx,
    s32 note,
    s32 base_pitch,
    s32 pan,
    s32 volume) {
    return eg_w12_play_sound_effect_impl(bank_idx, sub_idx, note, base_pitch, pan, volume, 0);
}

void EgWorld_StepMemCardPresenceCheck(EgWorldW12McTask *task) {
    switch (task->state) {
    case 1U:
        if (EgUtil_StepMemoryCard() > 0) {
            return;
        }
        task->retry_count = 0U;
        task->state = 2U;
        return;

    case 2U:
        if (AsyncRequest_Submit(0U, 0U) != 0) {
            u8 next_retry = (u8)(task->retry_count + 1U);
            task->retry_count = next_retry;
            if (next_retry == 5U) {
                task->state = 0x18U;
            }
            return;
        }
        task->state = 3U;
        return;

    case 3U: {
        s32 card_res;

        if (EgUtil_StepMemoryCard() > 0) {
            return;
        }
        card_res = EgUtil_GetCardErrorCode();
        if (card_res == 0 || (card_res >= 2 && card_res <= 4)) {
            task->card_flag = 2U;
        } else {
            task->card_flag = 0U;
        }
        task->retry_count = 0U;
        task->state = 4U;
        return;
    }

    case 4U:
        if (AsyncRequest_Submit(1U, 0U) != 0) {
            u8 next_retry = (u8)(task->retry_count + 1U);
            task->retry_count = next_retry;
            if (next_retry == 5U) {
                task->state = 0x18U;
            }
            return;
        }
        task->retry_count = 0U;
        task->state = 5U;
        return;

    case 5U: {
        s32 card_res;

        if (EgUtil_StepMemoryCard() > 0) {
            return;
        }
        card_res = EgUtil_GetCardErrorCode();
        if (card_res == 0 || (card_res >= 2 && card_res <= 4)) {
            task->card_flag = (u8)(task->card_flag + 1U);
        }
        task->state = 6U;
        return;
    }

    default:
        return;
    }
}

void EgWorld_RefreshMemCardSlotFlags(EgWorldW12McTask *task) {
    switch (task->sub_state) {
    case 0U:
        if (EgUtil_StepMemoryCard() > 0) {
            return;
        }
        task->retry_count = 0U;
        task->sub_state = 1U;
        return;

    case 1U:
        if (AsyncRequest_Submit(0U, 0U) != 0) {
            u8 next_retry = (u8)(task->retry_count + 1U);
            task->retry_count = next_retry;
            if (next_retry == 5U) {
                task->state = 0x18U;
            }
            return;
        }
        task->sub_state = 2U;
        return;

    case 2U: {
        s32 card_res;

        if (EgUtil_StepMemoryCard() > 0) {
            return;
        }
        card_res = EgUtil_GetCardErrorCode();
        if (card_res == 0 || (card_res >= 2 && card_res <= 4)) {
            task->card_flag |= 2U;
        } else {
            task->card_flag &= 0xFDU;
        }
        task->retry_count = 0U;
        task->sub_state = 3U;
        return;
    }

    case 3U:
        if (AsyncRequest_Submit(1U, 0U) != 0) {
            u8 next_retry = (u8)(task->retry_count + 1U);
            task->retry_count = next_retry;
            if (next_retry == 5U) {
                task->state = 0x18U;
            }
            return;
        }
        task->sub_state = 4U;
        return;

    case 4U: {
        s32 card_res;

        if (EgUtil_StepMemoryCard() > 0) {
            return;
        }
        card_res = EgUtil_GetCardErrorCode();
        if (card_res == 0 || (card_res >= 2 && card_res <= 4)) {
            task->card_flag |= 1U;
        } else {
            task->card_flag &= 0xFEU;
        }
        task->sub_state = 0U;
        return;
    }

    default:
        return;
    }
}

void EgWorld_ReadPadMappedSlots(void) {
    s32 slot_0;
    s32 slot_2;
    s32 slot_3;

    if (g_egfield_pad_mode == 0xFFU) {
        EgWorld_ResetSlotGlobals();
        return;
    }

    slot_0 = eg_w12_read_mapped_byte(0);
    g_egworld_slot_value_00 = slot_0;
    g_egworld_slot_value_01 = eg_w12_read_mapped_byte(1);
    slot_2 = eg_w12_read_mapped_byte(2);
    g_egworld_slot_value_02 = slot_2;
    slot_3 = eg_w12_read_mapped_byte(3);
    g_egworld_slot_value_03 = slot_3;
    g_egworld_slot_value_04 = 0;
    g_egworld_slot_value_05 = 0;
    g_egworld_slot_value_06 = 0;
    g_egworld_slot_value_07 = 0;
    g_egworld_slot_value_08 = eg_w12_read_mapped_byte(7);
    g_egworld_slot_value_09 = eg_w12_read_mapped_byte(5);
    g_egworld_slot_value_10 = eg_w12_read_mapped_byte(6);
    g_egworld_slot_value_11 = eg_w12_read_mapped_byte(4);
    g_egworld_slot_value_12 = eg_w12_read_mapped_byte(10);
    g_egworld_slot_value_13 = eg_w12_read_mapped_byte(11);

    if (slot_2 != 0 && slot_3 != 0) {
        g_egworld_slot_value_03 = 0;
        g_egworld_slot_value_02 = 0;
    }

    slot_0 = g_egworld_slot_value_00;
    if (slot_0 != 0 && g_egworld_slot_value_01 != 0) {
        g_egworld_slot_value_01 = 0;
        slot_0 = 0;
        g_egworld_slot_value_00 = 0;
    }

    if (g_egworld_slot_value_12 >= 4) {
        if (g_egworld_slot_value_04 == 0) {
            g_egworld_slot_value_04 = g_egworld_slot_value_01;
            g_egworld_slot_value_01 = 0;
        }
        if (g_egworld_slot_value_05 == 0) {
            g_egworld_slot_value_05 = slot_0;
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

void EgWorld_UpdateBobbingArrowTask(EgWorldW12BobbingArrowTask *task) {
    s32 dx_dir;
    s32 dy_dir;
    s32 phase;
    s32 offset;
    s32 pos_x;
    s32 pos_y;
    s32 y_base;

    if (task->body.stop_flag != 0) {
        if (task->body.sprite != NULL) {
            task->body.sprite->header.done_flag = 1U;
        }
        if (task != NULL) {
            task->header.done_flag = 1U;
        }
        return;
    }

    dx_dir = 0;
    dy_dir = 0;
    task->body.sprite->header.visible_flag = task->header.visible_flag;

    switch (task->body.dir) {
    case 1:
        dx_dir = -1;
        break;
    case 2:
        dx_dir = 1;
        break;
    case 3:
        dy_dir = -1;
        break;
    case 4:
        dy_dir = 1;
        break;
    default:
        break;
    }

    phase = task->body.phase;
    offset = (phase < 15) ? phase : (30 - phase);
    pos_x = (task->body.base_x << 4) + ((offset * dx_dir) << 3);

    if (task->body.row_cursor_ptr != NULL) {
        y_base = (*task->body.row_cursor_ptr * task->body.step_y) + task->body.base_y;
    } else {
        y_base = task->body.base_y;
    }
    pos_y = ((offset * dy_dir) << 3) + (y_base << 4);

    task->body.sprite->pos_x = pos_x;
    task->body.sprite->pos_y = pos_y;
    task->body.phase = (task->body.phase + 1) % 30;
}

void EgWorld_InitEquipSlotGridArrows(EgWorldW12EquipGridTask *task) {
    s32 i;

    for (i = 0; i < 15; i++) {
        EgWorldW12TaskHeader *slot = task->body.slots[i];
        if (slot != NULL && !eg_w12_cb_eq_header_layout(slot)) {
            return;
        }
    }

    eg_w12_spawn_grid_arrows(
        g_egworld_w12_equip_arrow_presets,
        &task->body.arrow_pair,
        &task->body.up_arrow,
        &task->body.down_arrow);

    task->body.state = 1;
    eg_w12_set_cb_equip_grid(task);
}

void EgWorld_InitItemSlotGridArrows(EgWorldW12ItemGridTask *task) {
    s32 i;

    for (i = 0; i < 15; i++) {
        EgWorldW12TaskHeader *slot = task->body.slots[i];
        if (slot != NULL && !eg_w12_cb_eq_hud_layout(slot)) {
            return;
        }
    }

    eg_w12_spawn_grid_arrows(
        g_egworld_w12_item_arrow_presets,
        &task->body.arrow_pair,
        &task->body.up_arrow,
        &task->body.down_arrow);

    eg_w12_set_cb_item_grid(task);
}

s32 EgWorld_StepWrappedVec3Towards(EgWorldW12Vec3 *target, EgWorldW12Vec3 *current, f32 step) {
    s32 axis;

    for (axis = 0; axis < 3; axis++) {
        f32 t_val = EgUtil_WrapAngle(eg_w12_vec3_get(target, axis));
        f32 c_val = EgUtil_WrapAngle(eg_w12_vec3_get(current, axis));
        f32 diff = t_val - c_val;
        f32 abs_diff = (0.0f < diff) ? diff : -diff;

        if (g_egworld_w12_pi < abs_diff) {
            if (c_val < t_val) {
                t_val -= g_egworld_w12_two_pi;
            } else {
                t_val += g_egworld_w12_two_pi;
            }
        }

        eg_w12_vec3_set(target, axis, t_val);
        eg_w12_vec3_set(current, axis, c_val);
    }

    return EgWorld_StepVec3Towards(target, current, step);
}

void EgWorld_UpdateMenuGroupSubPanel(EgWorldW12MenuGroupTask *task) {
    if (task->body.mode == 1) {
        if (task->body.node_0 == NULL) {
            if (task->body.sub_group->callback != NULL) {
                return;
            }
            task->body.node_0 = EgAnim_CreateListMenuWidget();
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, 0x3C, 0, 0x40, -1);
            return;
        }
        if (!eg_w12_cb_eq_equip_scroll(task->body.node_0)) {
            return;
        }
    } else {
        if (task->body.node_1 == NULL) {
            if (task->body.sub_group->callback != NULL) {
                return;
            }
            task->body.node_1 = EgAnim_CreateItemListGridWidget(0x30, 0x50, 0x00F42C00U);
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, 0x3C, 0, 0x40, -1);
            return;
        }
        if (!eg_w12_cb_eq_item_grid(task->body.node_1)) {
            return;
        }
    }

    eg_w12_set_cb_menu_group_done(task);
}

void EgWorld_UpdateMenuArrowPairTask(EgWorldW12MenuArrowTask *task) {
    if (task->body.stop_flag != 0) {
        if (task->body.left_a != NULL) {
            task->body.left_a->done_flag = 1U;
        }
        if (task->body.left_b != NULL) {
            task->body.left_b->done_flag = 1U;
        }
        if (task->body.right_a != NULL) {
            task->body.right_a->done_flag = 1U;
        }
        if (task->body.right_b != NULL) {
            task->body.right_b->done_flag = 1U;
        }
        if (task != NULL) {
            task->header.done_flag = 1U;
        }
        return;
    }

    if (task->header.visible_flag != 0U) {
        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
        EgCore_EmitDmaAaLine(0x176, 0x18E, 0xE0, 0x1C, 0x60, 0x00101010, 0x00F443FF);
        EgCore_FlushGifPacket(0x24);
    }

    if (task->body.left_a != NULL) {
        task->body.left_a->visible_flag = task->header.visible_flag;
        task->body.left_b->visible_flag = task->header.visible_flag;
    }
    if (task->body.right_a != NULL) {
        task->body.right_a->visible_flag = task->header.visible_flag;
        task->body.right_b->visible_flag = task->header.visible_flag;
    }
}

void EgWorld_ResetPadAndPendingState(void) {
    u32 saved_active[2];
    s32 i;

    for (i = 0; i < 2; i++) {
        EgWorldW12ChannelSubBlock *sub;

        saved_active[i] = (u32)g_egcombat_color_slots[i].active_flag;
        Memory_ZeroWords(eg_w12_pad_slot_words(&g_egcombat_color_slots[i]), 20U);
        g_egcombat_color_slots[i].active_flag = (u8)saved_active[i];

        sub = EgUtil_GetChannelSubBlock(i, 0);
        sub->buttons = 0U;
        sub = EgUtil_GetChannelSubBlock(i, 0);
        sub->right_x = 0U;
        sub = EgUtil_GetChannelSubBlock(i, 0);
        sub->right_y = 0U;
        sub = EgUtil_GetChannelSubBlock(i, 0);
        sub->left_x = 0U;
        sub = EgUtil_GetChannelSubBlock(i, 0);
        sub->left_y = 0U;
    }

    for (i = 31; i >= 0; i--) {
        g_egworld_pending_entries[i].value = 0;
    }

    EgUtil_SetChannelMode(0, 0, 0U);
    EgWorld_ResetSlotGlobals();
}

s32 EgWorld_StartStreamPlayback(u32 stream_addr, u32 param_a, u32 param_b) {
    s32 state_idx = g_egworld_w7_rpc_state + 1;

    switch (state_idx) {
    case 1:
    case 2:
        EgUtil_SendSoundRpcCmd(1, 0x3050, 1);
        /* fall through */
    case 3:
    case 4:
        EgUtil_SendSoundRpcCmd(1, 0x3030, 1);
        /* fall through */
    case 0:
        if (EgUtil_StartSoundStreamEx(1, stream_addr, 0x18000) != 1) {
            EgUtil_SendSoundRpcCmd(1, 0x3030, 1);
            return -1;
        }
        g_egworld_w7_rpc_state = 0;
        break;
    default:
        break;
    }

    EgUtil_SendSoundRpcCmd(1, 0x3070, 1, (s32)(param_a & 0xFFFFU), (s32)(param_b & 0xFFFFU));
    return 0;
}
