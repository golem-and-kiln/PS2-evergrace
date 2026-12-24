#include "common.h"
#include "combat/slot_rank_prompt.h"

void EgCombat_UpdateEquipSlotMenu(EgCombatEquipSlotMenu *menu) {
    u32 party;
    u8 sub_id;
    u8 item_id;
    u8 cur_category;
    u8 cur_sub_id;
    u8 btn_val;
    s32 next_slot;
    EgCombatInventoryEntry *inv_entry;

    if (menu->close_flag != 0U) {
        return;
    }
    if (menu->mode != 2U) {
        return;
    }
    if ((menu->state_10 & 1U) != 0U) {
        return;
    }
    if ((menu->state_20 & 1U) != 0U) {
        return;
    }

    if (menu->state_10 != 0U || menu->state_20 != 0U) {
        if (g_egcombat_color_slots.btn_confirm == 1U) {
            menu->hold_flag = 5U;
        }
        if (g_egcombat_color_slots.btn_cancel == 1U) {
            menu->hold_flag = 5U;
        }
        if (g_egcombat_color_slots.btn_cross == 1U) {
            menu->hold_flag = 5U;
        }
        if (menu->hold_flag != 5U) {
            return;
        }
        if (egcombat_w6_pad_confirm_group_nonzero(&g_egcombat_color_slots) != 0U) {
            return;
        }
        menu->hold_flag = 0U;
        if (menu->state_20 != 0U) {
            menu->state_20 = 3U;
        } else {
            menu->state_10 = 3U;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
        return;
    }

    if (g_egcombat_color_slots.btn_confirm == 1U) {
        menu->hold_flag = 1U;
    }
    if (menu->hold_flag == 1U && g_egcombat_color_slots.btn_confirm == 0U) {
        menu->hold_flag = 0U;
        if (menu->selected_slot != 0U) {
            sub_id = menu->slot_sub_ids[menu->selected_slot - 1U];
        } else {
            sub_id = 0x63U;
        }
        party = g_egcore_party_status.parity & 1U;
        inv_entry = g_egscript_inventory_blocks[(u32)sub_id + 0x2BCU].entries[party];
        EgCombat_InitTextBox(&menu->state_10, 0, 0, 0x40, inv_entry->label_text);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
    }

    if (g_egcombat_color_slots.btn_cancel == 1U || g_egcombat_color_slots.btn_r1 == 1U) {
        menu->hold_flag = 0U;
        menu->mode = 3U;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
        return;
    }

    if (g_egcombat_color_slots.btn_cross == 1U) {
        menu->hold_flag = 3U;
    }

    if (g_egcombat_color_slots.btn_cross != 0U || menu->hold_flag == 3U) {
        if (menu->slot_count == 0U) {
            menu->hold_flag = 0U;
            party = g_egcore_party_status.parity & 1U;
            if (g_egcore_party_status.slots[party].equipped_sub_id == 0x63U) {
                return;
            }
            g_egcore_party_status.slots[party].equipped_sub_id = 0x63U;
            EgMenu_ResetPlayerRigEffects();
            FadeSlot_Allocate(7U, 0x63U, party);
            menu->close_flag = 1U;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
            return;
        }

        party = g_egcore_party_status.parity & 1U;
        item_id = menu->slot_items[menu->selected_slot - 1U];
        if (EgScript_GetOrSetSlotBrokenFlag((s32)item_id, (s32)g_egcore_party_status.slots[party].category_slots[item_id], 2) != 0) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, -1, 0, 0x3F, -1);
            return;
        }

        cur_category = g_egcore_hud_overlay.active_categories[party];
        cur_sub_id = g_egcore_party_status.slots[party].equipped_sub_id;
        sub_id = menu->slot_sub_ids[menu->selected_slot - 1U];

        if (cur_category != item_id) {
            if (cur_sub_id == sub_id) {
                g_egcore_hud_overlay.active_categories[party] = item_id;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
                return;
            }
        } else if (cur_sub_id == sub_id) {
            return;
        }

        g_egcore_party_status.slots[party].equipped_sub_id = sub_id;
        g_egcore_hud_overlay.active_categories[party] = item_id;
        EgMenu_ResetPlayerRigEffects();
        FadeSlot_Allocate(7U, (u32)sub_id, party);
        menu->close_flag = 1U;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
        return;
    }

    if (menu->slot_count < 2U) {
        return;
    }

    btn_val = g_egcombat_color_slots.dir[0];
    if (egcombat_w6_pad_repeat_1f(btn_val) != 0) {
        next_slot = ((s32)menu->selected_slot + (s32)menu->slot_count - 1) % (s32)menu->slot_count;
        menu->selected_slot = (u8)next_slot;
        if (next_slot == (s32)menu->slot_count - 1) {
            menu->scroll_index = (u8)next_slot;
        } else if (menu->scroll_index != 0U) {
            menu->scroll_index -= 1U;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
        return;
    }

    btn_val = g_egcombat_color_slots.dir[1];
    if (egcombat_w6_pad_repeat_1f(btn_val) != 0) {
        next_slot = ((s32)menu->selected_slot + 1) % (s32)menu->slot_count;
        menu->selected_slot = (u8)next_slot;
        if (next_slot == 0) {
            menu->scroll_index = 0U;
        } else if (menu->scroll_index != 9U) {
            menu->scroll_index += 1U;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
    }
}

void EgCombat_InitEquipRankPrompt(EgCombatRankPromptState *prompt) {
    u32 slot_ids[EGCOMBAT_W6_PROMPT_SLOT_COUNT];
    u32 counts[5];
    u32 dup_vals[4];
    s32 sum_flags;
    s32 sum_vals;
    s32 bonus_sum;
    s32 i;
    s32 j;
    u32 party;
    u32 party_off;
    u8 cat_0;
    u8 cat_1;
    u8 cat_2;
    u8 cat_3;
    u8 cat_4;
    EgCombatInventoryEntry *entry_0;
    EgCombatInventoryEntry *entry_1;
    EgCombatInventoryEntry *entry_2;
    EgCombatInventoryEntry *entry_3;
    EgCombatInventoryEntry *entry_4;
    EgCombatInventoryEntry *loop_entry;
    s32 sub_id;
    s32 max_count;
    s32 max_dup;
    s32 dup_run;
    s32 rand_val;
    s32 rand_score;
    s32 rank;
    s32 prev_voice;
    s32 chosen_slot;

    prev_voice = prompt->voice_id;
    memcpy(slot_ids, g_egcombat_w6_prompt_slot_table, sizeof(slot_ids));

    if (prev_voice != -1 && ActiveVoice_IsPresent(prev_voice) == 1) {
        return;
    }
    prompt->voice_id = -1;

    party = g_egcore_party_status.parity & 1U;
    cat_0 = g_egcore_party_status.slots[party].category_slots[0];
    cat_1 = g_egcore_party_status.slots[party].category_slots[1];
    cat_2 = g_egcore_party_status.slots[party].category_slots[2];
    cat_3 = g_egcore_party_status.slots[party].category_slots[3];
    cat_4 = g_egcore_party_status.slots[party].category_slots[4];

    entry_0 = g_egscript_inventory_blocks[(u32)cat_0].entries[party];
    entry_1 = g_egscript_inventory_blocks[(u32)cat_1 + 0x64U].entries[party];
    entry_2 = g_egscript_inventory_blocks[(u32)cat_2 + 0xC8U].entries[party];
    entry_3 = g_egscript_inventory_blocks[(u32)cat_3 + 0x12CU].entries[party];
    entry_4 = g_egscript_inventory_blocks[(u32)cat_4 + 0x190U].entries[party];

    sum_flags = (s32)entry_0->flag_byte + (s32)entry_4->flag_byte +
                (s32)entry_2->flag_byte + (s32)entry_1->flag_byte + (s32)entry_3->flag_byte;
    sum_vals = (s32)entry_0->val_04 + (s32)entry_4->val_04 +
               (s32)entry_2->val_04 + (s32)entry_1->val_04 + (s32)entry_3->val_04;

    for (i = 0; i < 5; i += 1) {
        counts[i] = 0U;
    }

    bonus_sum = 0;
    for (i = 1; i < 4; i += 1) {
        party_off = g_egcore_party_status.parity & 1U;
        sub_id = EgScript_GetOrSetSlotByte04(i, (s32)g_egcore_party_status.slots[party_off].category_slots[i], 5);
        counts[sub_id] += 1U;
        party_off = g_egcore_party_status.parity & 1U;
        if (EgScript_GetOrSetSlotBrokenFlag(i, (s32)g_egcore_party_status.slots[party_off].category_slots[i], 2) == 0) {
            party_off = g_egcore_party_status.parity & 1U;
            loop_entry = g_egscript_inventory_blocks[(u32)i * 0x64U + (u32)g_egcore_party_status.slots[party_off].category_slots[i]].entries[party_off];
            bonus_sum += (s32)egcombat_w6_cbytes_add(loop_entry->reserved_06, sub_id)[0];
        }
    }

    max_count = 0;
    for (i = 0; i < 5; i += 1) {
        if (max_count < (s32)counts[i]) {
            max_count = (s32)counts[i];
        }
    }

    party_off = g_egcore_party_status.parity & 1U;
    for (i = 1; i < 4; i += 1) {
        dup_vals[i] = (u32)g_egcore_party_status.slots[party_off].category_slots[i];
    }

    max_dup = 0;
    for (i = 1; i < 4; i += 1) {
        if ((s32)dup_vals[i] != -1) {
            dup_run = 1;
            for (j = i + 1; j < 4; j += 1) {
                if (dup_vals[i] == dup_vals[j]) {
                    dup_vals[j] = 0xFFFFFFFFU;
                    dup_run += 1;
                }
            }
            if (max_dup < dup_run) {
                max_dup = dup_run;
            }
            dup_vals[i] = 0xFFFFFFFFU;
        }
    }

    rand_val = rand() % 100;
    rand_score = (rand_val + ((s32)g_egcore_party_status.stat_a * 50) / 999 +
                  (((s32)g_egcore_party_status.stat_a - (s32)g_egcore_party_status.stat_b) - 50)) / 50;
    if (rand_score >= 2) {
        rand_score = 1;
    }
    if (rand_score <= -2) {
        rand_score = -1;
    }

    if (FlagTable_GetBit(0x23, 7) != 0) {
        FlagTable_SetBit(0x23, 7, 0);
        rand_score += 2;
    }

    rank = (bonus_sum / 80) + rand_score + (sum_vals / 2400) + ((max_count + max_dup) / 2) + (sum_flags / 3);
    if (rank < 2) {
        rank = 2;
    }
    if (rank >= 21) {
        rank = 20;
    }

    if (rank == 20) {
        chosen_slot = ((g_egcore_party_status.parity & 1U) != 0U) ? 0x7D : 0x7C;
    } else {
        chosen_slot = (s32)slot_ids[rank - 1] + 0x7C;
    }

    prompt->voice_id = chosen_slot;
    atof(chosen_slot);

    if (rank == 20 && FlagTable_GetBit(0x23, (s32)((g_egcore_party_status.parity & 1U) | 8U)) == 0) {
        prompt->callback = EgCombat_UpdatePromptChannel88;
    } else {
        prompt->callback = EgMenu_CloseTargetPreviewArrows;
    }
}

void EgCombat_InitEquipDetailPanel(EgCombatEquipMenuState *menu) {
    EgCombatStatusPanel *status_panel;
    EgCombatDetailPanel *detail_panel;
    EgCombatStatusPanel *aux_panel;
    EgCombatDetailLayout *layout;
    EgCombatInventoryEntry *inv_entry;
    EgCombatInventoryEntry *bonus_entry;
    SlotRankPromptEgCombatVec4f vec_a;
    SlotRankPromptEgCombatVec4f vec_b;
    f32 box_bounds[8];
    s32 rect[4];
    s32 item_group;
    s32 prefix_len;
    s32 i;
    s32 status_mode;
    s32 sound_id;

    memset(&vec_a, 0, sizeof(vec_a));
    status_panel = menu->status_panel;
    detail_panel = menu->detail_panel;
    aux_panel = menu->aux_panel;
    vec_b = g_egcombat_w6_default_rect_vec;
    vec_a.w = 1.0f;

    if (detail_panel->layout->closed_flag == 1) {
        return;
    }
    if (aux_panel != NULL && aux_panel->layout->closed_flag == 1) {
        return;
    }
    if (EgStage_StepEquipPreviewLoad(0) != 1) {
        return;
    }

    memset(box_bounds, 0, sizeof(box_bounds));
    box_bounds[0] = g_egcombat_w6_menu_camera_ptr->bounds->x_min;
    box_bounds[4] = g_egcombat_w6_menu_camera_ptr->bounds->y_min;
    box_bounds[1] = g_egcombat_w6_menu_camera_ptr->bounds->z_min;
    box_bounds[5] = g_egcombat_w6_menu_camera_ptr->bounds->x_max;
    box_bounds[2] = g_egcombat_w6_menu_camera_ptr->bounds->y_max;
    box_bounds[6] = g_egcombat_w6_menu_camera_ptr->bounds->z_max;

    layout = detail_panel->layout;
    rect[0] = layout->base_x + (layout->width >> 1) - 0x40;
    rect[1] = layout->base_y + 8;
    rect[2] = 0x80;
    rect[3] = 0x80;

    detail_panel->bg_node = EgMenu_CreateBodyVecNode(4, rect, box_bounds, &vec_a, &vec_b);

    item_group = detail_panel->item_id / 100;
    inv_entry = g_egscript_inventory_blocks[detail_panel->item_id].entries[g_egcore_party_status.parity & 1U];
    if ((u32)(item_group - 1) < 3U) {
        EgScript_SelectRenderSlot(menu->render_slot);
    }

    if (item_group == 8 || item_group == 4) {
        detail_panel->border_node = EgMenu_CreateTextNode(
            layout->base_x + 8,
            layout->base_y + 0x88,
            inv_entry->label_text,
            0x7F,
            layout->priority + 1,
            0x40);
        detail_panel->extra_nodes[2] = NULL;
        detail_panel->extra_nodes[1] = NULL;
        detail_panel->extra_nodes[0] = NULL;
        detail_panel->sub_node = NULL;
        detail_panel->desc_node = NULL;
        detail_panel->title_node = NULL;
    } else {
        detail_panel->border_node = NULL;
        detail_panel->title_node = EgMenu_CreateTextNode(
            layout->base_x + 8,
            layout->base_y + 0x80,
            egcombat_w6_u8_to_str(g_egcombat_w6_str_item_prefix),
            0x7F,
            layout->priority + 1,
            0x80);
        prefix_len = (s32)strlen(egcombat_w6_u8_to_str(g_egcombat_w6_str_item_prefix)) + 1;
        detail_panel->desc_node = EgMenu_CreateTextNode(
            layout->base_x + prefix_len * 9,
            layout->base_y + 0x80,
            egcombat_w6_u8_to_str(g_egcombat_w6_str_category_names[inv_entry->flag_byte]),
            0x7F,
            layout->priority + 1,
            0x80);
        detail_panel->sub_node = EgMenu_CreateTextNode(
            layout->base_x + 8,
            layout->base_y + 0x94,
            egcombat_w6_u8_to_str(g_egcombat_w6_str_equip_hint),
            0x7F,
            layout->priority + 1,
            0x80);
        detail_panel->extra_nodes[2] = NULL;
        detail_panel->extra_nodes[1] = NULL;
        detail_panel->extra_nodes[0] = NULL;

        for (i = 0; i < 3; i += 1) {
            if (i < (s32)inv_entry->flag_byte && inv_entry->bonus_ids[i] != 0xFFU) {
                bonus_entry = g_egscript_inventory_blocks[(u32)inv_entry->bonus_ids[i] + 0x2BCU]
                                  .entries[g_egcore_party_status.parity & 1U];
                detail_panel->extra_nodes[i] = EgMenu_CreateTextNode(
                    layout->base_x + 0x38,
                    layout->base_y + 0xA8 + i * 0x14,
                    bonus_entry->desc_text,
                    0x7F,
                    layout->priority + 1,
                    0x40);
            }
        }
    }

    status_mode = status_panel->slot_mode;
    if (status_mode == 4) {
        detail_panel->header_node_a = EgMenu_CreateSlideTask(
            &g_egcombat_dialog_title[0],
            g_egcombat_dialog_title[0].uv_data,
            rect[0] + rect[2] + 4,
            0,
            rect[1] + (rect[3] / 2) - 8,
            0,
            detail_panel->rect_params,
            0x7F,
            0x00808080U,
            0x00F42C00U);
        detail_panel->header_node_b = EgMenu_CreateSlideTask(
            &g_egcombat_dialog_title[1],
            g_egcombat_dialog_title[1].uv_data,
            rect[0] - 0x14,
            1,
            rect[1] + (rect[3] / 2) - 8,
            0,
            detail_panel->rect_params,
            0x7F,
            0x00808080U,
            0x00F42C00U);
        status_mode = status_panel->slot_mode;
    }

    if ((u32)status_mode < 3U) {
        sound_id = 0x73;
    } else if (status_mode == 4) {
        EgScript_SelectRenderSlot(menu->render_slot);
        menu->callback = EgCombat_HandleMenuInput;
        return;
    } else {
        sound_id = 0x74;
    }

    menu->voice_id = sound_id;
    atof(sound_id);
    menu->callback = EgMenu_ConfirmEquipAction;
}

void EgCombat_UpdateRenderTargetList(EgCombatTargetListCtrl *ctrl) {
    EgCombatListPanelHeader *header;
    s32 i;
    s32 row_off;
    s32 scroll_base;
    s32 scroll_end;
    s32 alpha;
    u32 color;
    s32 blink;
    s32 pulse;
    s32 prev_idx;
    s32 cur_idx;

    header = ctrl->header;

    if (ctrl->close_requested != 0) {
        ctrl->confirm_node->coord_x_or_trigger_2c = 1;
        if (ctrl->up_arrow_node != NULL) {
            ctrl->up_arrow_node->close_flag = 1U;
        }
        if (ctrl->down_arrow_node != NULL) {
            ctrl->down_arrow_node->close_flag = 1U;
        }
        for (i = 0; i < EGCOMBAT_W6_TARGET_LIST_ROWS; i += 1) {
            if (ctrl->name_nodes[i] != NULL) {
                ctrl->name_nodes[i]->close_flag = 1U;
            }
            if (ctrl->value_nodes[i] != NULL) {
                ctrl->value_nodes[i]->close_flag = 1U;
            }
        }
        EgCombat_InitFadeTask(egcombat_w6_panel_as_fade_task(header));
        ctrl->callback = EgMenu_CancelTargetListPanel;
        return;
    }

    if (ctrl->refresh_needed != 0) {
        for (i = 0; i < EGCOMBAT_W6_TARGET_LIST_ROWS; i += 1) {
            if (ctrl->name_nodes[i] != NULL) {
                ctrl->name_nodes[i]->close_flag = 1U;
            }
            if (ctrl->value_nodes[i] != NULL) {
                ctrl->value_nodes[i]->close_flag = 1U;
            }
        }

        scroll_base = ctrl->scroll_idx;
        scroll_end = scroll_base + 9;
        row_off = 0;
        for (i = 0; i < EGCOMBAT_W6_TARGET_LIST_ROWS; i += 1) {
            if (scroll_base + i < g_egcombat_render_targets.count) {
                if (g_egcombat_render_targets.entries[scroll_base + i].flags != 0U) {
                    color = 0x00303030U;
                    alpha = 0x30;
                } else {
                    color = 0x00808080U;
                    alpha = 0x7F;
                }
                ctrl->name_nodes[i] = EgMenu_CreateTextNode(
                    header->text_x + 0x20,
                    egcombat_w6_cbytes_add_s32(header->label_buf, row_off + 8),
                    g_egcombat_render_targets.entries[scroll_base + i].name_ptr,
                    alpha,
                    header->priority + 1,
                    0x40);
                ctrl->value_nodes[i] = EgMenu_CreateNumberNode(
                    header->text_x + 0xE0,
                    egcombat_w6_cbytes_add_s32(header->label_buf, row_off + 0x0E),
                    g_egcombat_render_targets.entries[scroll_base + i].sort_depth,
                    4,
                    0,
                    0x7F,
                    color,
                    header->priority + 1);
            } else {
                ctrl->name_nodes[i] = NULL;
                ctrl->value_nodes[i] = NULL;
            }
            row_off += 0x16;
        }

        if (ctrl->up_arrow_node != NULL) {
            ctrl->up_arrow_node->tint_alpha = (scroll_base > 0) ? 1U : 0U;
        }
        if (ctrl->down_arrow_node != NULL) {
            ctrl->down_arrow_node->tint_alpha = (scroll_end < g_egcombat_render_targets.count - 1) ? 1U : 0U;
        }
        ctrl->refresh_needed = 0;
    }

    prev_idx = ctrl->prev_cursor_idx;
    cur_idx = ctrl->cursor_idx;
    if (prev_idx != cur_idx || ctrl->prev_scroll_idx != ctrl->scroll_idx) {
        if (g_egcombat_render_targets.entries[ctrl->prev_scroll_idx + prev_idx].flags == 0U) {
            if (ctrl->name_nodes[prev_idx] != NULL) {
                ctrl->name_nodes[prev_idx]->alpha_20 = 0x7F;
            }
            if (ctrl->value_nodes[ctrl->prev_cursor_idx] != NULL) {
                ctrl->value_nodes[ctrl->prev_cursor_idx]->alpha_24 = 0x7F;
            }
        }
        ctrl->blink_timer = 0;
    }

    cur_idx = ctrl->cursor_idx;
    if (g_egcombat_render_targets.entries[ctrl->scroll_idx + cur_idx].flags == 0U) {
        blink = ctrl->blink_timer;
        pulse = (blink < 0x1E) ? (0x7F - (blink << 1)) : (0x7F - ((0x3C - blink) << 1));
        if (ctrl->name_nodes[cur_idx] != NULL) {
            ctrl->name_nodes[cur_idx]->alpha_20 = pulse;
        }
        if (ctrl->value_nodes[cur_idx] != NULL) {
            ctrl->value_nodes[cur_idx]->alpha_24 = pulse;
        }
    }

    ctrl->prev_scroll_idx = ctrl->scroll_idx;
    ctrl->prev_cursor_idx = ctrl->cursor_idx;
    ctrl->blink_timer = (ctrl->blink_timer + 1) % 60;
}

void EgCombat_HandleItemGridInput(EgCombatEquipMenuState *menu) {
    EgCombatItemGridPanel *grid;
    EgCombatPreviewSummary *preview;
    EgCombatDetailPanel *detail;
    s32 cur_row;
    s32 cur_col;
    s32 prev_slot;
    s32 next_slot;
    EgCombatGridSlotEntry *slot_entry;
    EgCombatInventoryEntry *inv_entry;
    u8 btn_val;

    grid = menu->item_grid;
    cur_row = grid->row_idx;
    cur_col = grid->col_idx;
    preview = menu->preview_summary;
    detail = menu->detail_panel;
    prev_slot = cur_row * 8 + cur_col;

    if (g_egcombat_color_slots.btn_cross == 1U) {
        slot_entry = grid->slots[prev_slot];
        if (slot_entry->item_id == -1 || slot_entry->param_48 != 0) {
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, 0x7F);
            return;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, 0x3C, 0, 0x40, 0x7F);
        if (detail->item_id == 3) {
            inv_entry = g_egscript_inventory_blocks[slot_entry->item_id].entries[g_egcore_party_status.parity & 1U];
            if (inv_entry->lock_flag != 0U) {
                menu->voice_id = 0x78;
                atof(0x78);
            }
        }
        menu->callback = EgMenu_ConfirmEquipDetailSelect;
        return;
    }

    if (g_egcombat_color_slots.btn_cancel == 1U) {
        preview->dirty = 1;
        grid->dirty_flag = 1;
        menu->callback = EgMenu_WaitItemGridCloseForDialog;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, 0x3C, 0, 0x40, 0x7F);
        return;
    }

    if (egcombat_w6_pad_repeat_18(g_egcombat_color_slots.dir[0]) != 0) {
        cur_row -= 1;
        if (cur_row >= 0) {
            grid->row_idx = cur_row;
        } else {
            grid->row_idx = grid->max_rows - 1;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, 0x7F);
    } else if (egcombat_w6_pad_repeat_18(g_egcombat_color_slots.dir[1]) != 0) {
        cur_row += 1;
        if (cur_row <= grid->max_rows - 1) {
            grid->row_idx = cur_row;
        } else {
            grid->row_idx = 0;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, 0x7F);
    } else if (egcombat_w6_pad_repeat_18(g_egcombat_color_slots.dir[2]) != 0) {
        cur_col -= 1;
        if (cur_col >= 0) {
            grid->col_idx = cur_col;
        } else {
            grid->col_idx = 7;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, 0x7F);
    } else {
        btn_val = g_egcombat_color_slots.dir[3];
        if (egcombat_w6_pad_repeat_18(btn_val) != 0) {
            cur_col += 1;
            if (cur_col < 8) {
                grid->col_idx = cur_col;
            } else {
                grid->col_idx = 0;
            }
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, 0x7F);
        }
    }

    next_slot = grid->row_idx * 8 + grid->col_idx;
    if (next_slot == prev_slot) {
        return;
    }

    grid->slots[prev_slot]->selected = 0;
    grid->slots[next_slot]->selected = 1;
    slot_entry = grid->slots[next_slot];
    if (slot_entry->item_id == -1) {
        preview->stat_val = -1;
        preview->item_id = -1;
        preview->item_param = -1;
    } else {
        preview->item_id = slot_entry->item_id;
        preview->item_param = slot_entry->item_param;
        preview->stat_val = EgAi_UpdateSlotEntryCount((slot_entry->item_id * 10) | (s32)(g_egcore_party_status.parity & 1U), 0, 2);
    }
    preview->active = 1;
}

static void egcombat_w6_step_hud_slot(s32 target_slot, u8 *alpha_byte, u8 *slot_byte) {
    u8 alpha;

    if (target_slot != -1) {
        alpha = *alpha_byte;
        if (alpha == 0x7CU) {
            *alpha_byte = 0x7FU;
        } else if (alpha < 0x7CU) {
            *alpha_byte = (u8)(alpha + 4U);
        }
        *slot_byte = (u8)target_slot;
    } else {
        alpha = *alpha_byte;
        if (alpha == 3U) {
            *alpha_byte = 0U;
        } else if (alpha >= 4U) {
            *alpha_byte = (u8)(alpha - 4U);
        }
    }
}

void EgCombat_DrawEquipHudSlots(s32 slot_a, s32 slot_b, s32 slot_c, s32 slot_d, u8 *slot_states) {
    egcombat_w6_step_hud_slot(slot_a, &slot_states[0], &slot_states[1]);
    egcombat_w6_step_hud_slot(slot_b, &slot_states[2], &slot_states[3]);
    egcombat_w6_step_hud_slot(slot_c, &slot_states[4], &slot_states[5]);
    egcombat_w6_step_hud_slot(slot_d, &slot_states[6], &slot_states[7]);

    if (slot_states[0] != 0U) {
        EgCore_EmitDmaTexSprite(
            &g_egcombat_w6_hud_slot_tex_pair[1],
            &g_egcombat_w6_hud_glyph_table[EGCOMBAT_W6_HUD_GLYPH_BASE_IDX],
            0x4A,
            0x18E,
            slot_states[0],
            0x80U,
            6);
        EgCore_EmitDmaTexSprite(
            &g_egcombat_w6_hud_slot_tex_pair[0],
            &g_egcombat_w6_hud_glyph_table[slot_states[1]],
            0x66,
            0x192,
            slot_states[0],
            0x80U,
            6);
    }

    if (slot_states[2] != 0U) {
        EgCore_EmitDmaTexSprite(
            &g_egcombat_w6_hud_slot_tex_pair[1],
            &g_egcombat_w6_hud_glyph_table[EGCOMBAT_W6_HUD_GLYPH_BASE_IDX + 1],
            0xC2,
            0x18E,
            slot_states[2],
            0x80U,
            6);
        EgCore_EmitDmaTexSprite(
            &g_egcombat_w6_hud_slot_tex_pair[0],
            &g_egcombat_w6_hud_glyph_table[slot_states[3]],
            0xDE,
            0x192,
            slot_states[2],
            0x80U,
            6);
    }

    if (slot_states[4] != 0U) {
        EgCore_EmitDmaTexSprite(
            &g_egcombat_w6_hud_slot_tex_pair[1],
            &g_egcombat_w6_hud_glyph_table[EGCOMBAT_W6_HUD_GLYPH_BASE_IDX + 2],
            0x13A,
            0x18E,
            slot_states[4],
            0x80U,
            6);
        EgCore_EmitDmaTexSprite(
            &g_egcombat_w6_hud_slot_tex_pair[0],
            &g_egcombat_w6_hud_glyph_table[slot_states[5]],
            0x156,
            0x192,
            slot_states[4],
            0x80U,
            6);
    }

    if (slot_states[6] != 0U) {
        EgCore_EmitDmaTexSprite(
            &g_egcombat_w6_hud_slot_tex_pair[1],
            &g_egcombat_w6_hud_glyph_table[EGCOMBAT_W6_HUD_GLYPH_BASE_IDX + 3],
            0x1B2,
            0x18E,
            slot_states[6],
            0x80U,
            6);
        EgCore_EmitDmaTexSprite(
            &g_egcombat_w6_hud_slot_tex_pair[0],
            &g_egcombat_w6_hud_glyph_table[slot_states[7]],
            0x1CE,
            0x192,
            slot_states[6],
            0x80U,
            6);
    }
}

void EgCombat_UpdateCursorHighlight(EgCombatCursorHighlight *ctrl) {
    SlotRankPromptEgCombatRenderNode *main_node;
    u32 cur_mask;
    u32 prev_mask;
    u32 kept_mask;
    u32 set_mask;
    u32 cleared_mask;
    s32 phase;
    s32 half_off;
    s32 step;
    u32 tint_comp;
    u32 rgb;
    s16 size_q;

    main_node = ctrl->main_node;

    if (ctrl->active_state != 1) {
        if (ctrl->border_a != NULL) {
            ctrl->border_a->close_flag = 1U;
        }
        if (ctrl->border_b != NULL) {
            ctrl->border_b->close_flag = 1U;
        }
        if (ctrl->main_node != NULL) {
            ctrl->main_node->close_flag = 1U;
        }
        if (ctrl->aux_node_18 != NULL) {
            ctrl->aux_node_18->close_flag = 1U;
        }
        if (ctrl->aux_node_14 != NULL) {
            ctrl->aux_node_14->close_flag = 1U;
        }
        if (ctrl != NULL) {
            ctrl->close_flag = 1U;
        }
        return;
    }

    prev_mask = ctrl->prev_mask;
    cur_mask = ctrl->cur_mask;
    kept_mask = cur_mask & prev_mask;
    set_mask = cur_mask & ~prev_mask;
    cleared_mask = (~cur_mask) & prev_mask;

    if (cleared_mask != 0U) {
        if (ctrl->border_a != NULL) {
            ctrl->border_a->close_flag = 1U;
        }
        if (ctrl->border_b != NULL) {
            ctrl->border_b->close_flag = 1U;
        }
        ctrl->border_a = NULL;
        ctrl->border_b = NULL;
        if (ctrl->hidden_flag == 0 && main_node != NULL) {
            main_node->coord_x_or_trigger_2c = ctrl->pos_x << 4;
            main_node->coord_y_30 = ctrl->pos_y << 4;
            egcombat_w6_set_render_node_tint(main_node, 0x00808080U);
            main_node->pos_y = 0x2A0;
            main_node->pos_x = 0x2A0;
        }
    }

    if (set_mask != 0U) {
        ctrl->border_a = EgMenu_CreateSpriteNode(
            &g_egcombat_w6_badge_style_pair.primary,
            g_egcombat_w6_badge_style_pair.primary.uv_data,
            (ctrl->pos_x - 4) << 4,
            (ctrl->pos_y - 4) << 4,
            ctrl->anim_phase + 1,
            0x00808080U,
            0x7F);
        ctrl->border_b = EgMenu_CreateSpriteNode(
            &g_egcombat_w6_badge_style_pair.secondary,
            g_egcombat_w6_badge_style_pair.secondary.uv_data,
            (ctrl->pos_x + 0x1E) << 4,
            (ctrl->pos_y + 0x1E) << 4,
            ctrl->anim_phase + 1,
            0x00808080U,
            0x7F);
        ctrl->blink_tick = 0;
    }

    if (kept_mask != 0U) {
        if (ctrl->hidden_flag == 0) {
            phase = ctrl->blink_tick % 60;
            if (main_node != NULL) {
                if (phase < 30) {
                    step = 30 - phase;
                    half_off = step << 1;
                    tint_comp = (u32)(-0x20 - (phase << 2)) & 0xFFU;
                    size_q = (s16)(((step >> 2) + 0x2A) << 4);
                } else {
                    step = phase - 30;
                    half_off = step << 1;
                    tint_comp = (u32)(-0x20 - ((60 - phase) << 2)) & 0xFFU;
                    size_q = (s16)(((step >> 2) + 0x2A) << 4);
                }
                rgb = tint_comp | (tint_comp << 8) | (tint_comp << 16);
                main_node->coord_x_or_trigger_2c = (ctrl->pos_x << 4) - half_off;
                main_node->coord_y_30 = (ctrl->pos_y << 4) - half_off;
                egcombat_w6_set_render_node_tint(main_node, rgb);
                main_node->pos_y = size_q;
                main_node->pos_x = size_q;
            }
        }
        ctrl->blink_tick = (ctrl->blink_tick + 1) & 0xFFFF;
    }

    if (ctrl->border_a != NULL) {
        ctrl->border_a->tint_alpha = ctrl->tint_alpha;
    }
    if (ctrl->border_b != NULL) {
        ctrl->border_b->tint_alpha = ctrl->tint_alpha;
    }
    if (ctrl->main_node != NULL) {
        ctrl->main_node->tint_alpha = ctrl->tint_alpha;
    }
    if (ctrl->aux_node_18 != NULL) {
        ctrl->aux_node_18->tint_alpha = ctrl->tint_alpha;
    }
    if (ctrl->aux_node_14 != NULL && (((u32)ctrl->hidden_flag) & 0xDU) != 0U) {
        ctrl->aux_node_14->tint_alpha = ctrl->tint_alpha;
    }
    ctrl->prev_mask = ctrl->cur_mask;
}

void EgCombat_StepWeaponActionTimeline(SlotRankPromptEgCombatActionActor *actor, s32 anim_id, s32 target_frame, SlotRankPromptEgCombatAnimTimeline *timeline) {
    EgCombatAnimScriptStream *script;
    s16 anim_word_off;
    s32 hit_table_word_off;
    u8 *cursor;
    const EgCombatAnimFrameHeader *hdr;
    const SlotRankPromptEgCombatAnimFxCmd *fx_cmd;
    const SlotRankPromptEgCombatAnimHitCmd *hit_cmd;
    const SlotRankPromptEgCombatAnimSndCmd *snd_cmd;
    SlotRankPromptEgCombatRenderNode *fx_node;
    SlotRankPromptEgCombatVec4f vec_pos;
    SlotRankPromptEgCombatVec4f vec_rot;
    s32 count;
    s32 mode_idx;
    u32 bank_val;
    s32 in_range;
    s32 voice_handle;

    script = timeline->script;
    anim_word_off = script->header.anim_offsets[anim_id];
    if (anim_word_off == 0) {
        return;
    }

    hit_table_word_off = script->header.hit_table_word_offset;
    if (target_frame == 1) {
        timeline->cursor = egcombat_w6_timeline_offset(timeline, anim_word_off);
    }

    cursor = timeline->cursor;
    hdr = egcombat_w6_frame_header(cursor);
    if (hdr->tag.end_sentinel == -1) {
        return;
    }

    if (hdr->tag.frame_num == 0U) {
        cursor += 8 + ((u32)hdr->fx_count << 3) + ((u32)hdr->hit_count << 3) + ((u32)hdr->snd_count << 2);
        timeline->cursor = cursor;
        hdr = egcombat_w6_frame_header(cursor);
    }

    if ((s32)hdr->tag.frame_num != target_frame) {
        return;
    }

    cursor += 8;

    for (count = (s32)hdr->fx_count - 1; count != -1; count -= 1) {
        fx_cmd = egcombat_w6_fx_cmd(cursor);
        EgCore_EvalEntityPartTransformA(actor, actor->mesh_ctx, fx_cmd->bone_id, &vec_pos, &vec_rot);
        fx_node = EgActor_AllocDrawPacket(
            actor,
            (s32)fx_cmd->fx_type,
            (s32)fx_cmd->param_a,
            (s32)fx_cmd->param_b,
            &vec_pos,
            &vec_rot,
            EgEquip_HandleAttackHitReaction,
            (f32)fx_cmd->scale_tenths * g_egcore_model_specs[actor->model_id].fx_scale * 10.0f);
        if (fx_node != NULL) {
            mode_idx = (s32)actor->sub_data->mode_byte - 0x0C;
            if ((u32)mode_idx < 4U) {
                fx_node->fx_mode_35 = actor->mesh_ctx->equip_data[mode_idx * 0x18 + 0x83];
            } else {
                fx_node->fx_mode_35 = 0U;
            }
        }
        cursor += 8;
    }

    for (count = (s32)hdr->hit_count - 1; count != -1; count -= 1) {
        hit_cmd = egcombat_w6_hit_cmd(cursor);
        EgRender_DispatchEffectSlot(
            (s32)hit_cmd->arg_a,
            (s32)hit_cmd->arg_b,
            (s32)hit_cmd->arg_c,
            egcombat_w6_timeline_words_at(timeline, hit_table_word_off + hit_cmd->table_idx),
            actor);
        cursor += 8;
    }

    for (count = (s32)hdr->snd_count - 1; count != -1; count -= 1) {
        snd_cmd = egcombat_w6_snd_cmd(cursor);
        if (snd_cmd->bank_raw == 0U) {
            bank_val = egcombat_w6_actor_sound_bank(actor, 0);
        } else {
            bank_val = g_egscript_gs_packet_table[snd_cmd->bank_raw & 0x0FU];
        }
        in_range = RangeRule_CheckValue(bank_val, (s32)snd_cmd->sfx_id, (s32)snd_cmd->param);
        voice_handle = -1;
        if ((actor->voice_active == 0 || in_range == 0) && g_egrender_command_pending == 0) {
            voice_handle = EgWorld_PlaySoundEffectAtTarget(
                actor,
                bank_val,
                (s32)snd_cmd->sfx_id,
                (s32)snd_cmd->param,
                ((s32)snd_cmd->pitch_byte) << 6,
                0x3F,
                -1,
                -1,
                0);
        }
        if (in_range != 0 && voice_handle >= 0) {
            actor->active_voice_id = voice_handle;
            actor->voice_active = 1;
        }
        cursor += 4;
    }

    timeline->cursor = cursor;
}

void EgCombat_UpdateLoadMenuOverlay(EgCombatLoadMenuState *menu_state) {
    u8 *hud_slots;
    SlotRankPromptEgCombatTextBoxState *text_box;
    u32 party;
    const EgCombatPartyBgmHeader *bgm_hdr;
    s32 match_res;
    u8 flag_val;

    hud_slots = menu_state->hud_slots;
    if (menu_state->menu_state == 5U) {
        if (menu_state->slot_alpha < 0x7CU) {
            menu_state->slot_alpha = (u8)(menu_state->slot_alpha + 4U);
        } else {
            menu_state->slot_alpha = 0x7FU;
        }
    } else {
        if (menu_state->slot_alpha < 4U) {
            menu_state->slot_alpha = 0U;
        } else {
            menu_state->slot_alpha = (u8)(menu_state->slot_alpha - 4U);
        }
        if (menu_state->slot_alpha == 0U) {
            return;
        }
    }

    if (menu_state->exit_mode == 3U) {
        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
        EgCombat_DrawEquipHudSlots(-1, -1, -1, -1, hud_slots);
        EgCore_FlushGifPacket(0x1C);
        if (menu_state->slot_alpha == 0x7FU) {
            EgWorld_RunSelectMenuLoop(1);
            menu_state->menu_state = 0U;
            menu_state->next_menu_state = 2U;
        }
        return;
    }

    if (menu_state->confirm_flag == 0U) {
        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
        if (menu_state->menu_state != 0U && menu_state->alt_state != 5U) {
            EgCombat_DrawEquipHudSlots(-1, -1, -1, -1, hud_slots);
        } else if (menu_state->menu_state != 5U) {
            EgCombat_DrawEquipHudSlots(0, -1, -1, -1, hud_slots);
        } else {
            EgCombat_DrawEquipHudSlots(0, -1, 2, 3, hud_slots);
        }
        EgCore_FlushGifPacket(0x1C);
    }

    if (menu_state->menu_state != 5U) {
        return;
    }

    EgBoot_SetGsTex1(0x14, 0, 0, 1, 1, 0, 0, 0);
    text_box = &menu_state->text_box;
    EgCombat_UpdateAndDrawTextBox(text_box, 1);
    match_res = EgWorld_UpdateMemCardMenu(&g_eganim_subsys_request, text_box, (u32)menu_state->confirm_flag);
    if (match_res != 0) {
        flag_val = menu_state->confirm_flag;
        if (flag_val == 0U && g_eganim_subsys_request.ready_flag == 1U) {
            menu_state->menu_state = 0x0EU;
            menu_state->sub_mode = 2U;
            party = g_egcore_party_status.parity & 1U;
            g_eganim_scene_slot = (s32)party;
            g_egequip_locked_target_id = (s32)g_egcore_hud_overlay.mode_b[party];
            g_egcombat_prev_menu_state = (s32)g_egcore_hud_overlay.mode_a[party];
            EgScript_InitOverlayState(1);
            bgm_hdr = egcombat_w6_party_bgm(&g_egcore_party_status);
            EgWorld_StartStageBgm(((s32)g_egcombat_w6_bgm_base_volume * (s32)bgm_hdr->bgm_vol) / 0xFF);
            EgWorld_SetBgmMasterVolume((s32)(bgm_hdr->se_vol >> 1));
        } else if (flag_val == 0U) {
            menu_state->menu_state = 0U;
        } else {
            if (g_eganim_subsys_request.ready_flag == 1U) {
                menu_state->next_menu_state = 2U;
            }
            menu_state->menu_state = 0U;
        }
    }

    if (menu_state->confirm_flag == 0U && g_eganim_subsys_request.ready_flag == 1U) {
        menu_state->confirm_clear = 0U;
    }
}
