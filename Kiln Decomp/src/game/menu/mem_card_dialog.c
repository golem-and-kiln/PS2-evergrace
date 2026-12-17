#include "menu/mem_card_dialog.h"

static void egmenu_w10_reset_story_state_for_final(void) {
    Memory_ZeroWords(g_egworld_save_chunk_b, 0x140U);
    egmenu_w10_clear_save_chunk_a_entries();
    g_egequip_reward_table = 0x24;
}

static void egmenu_w10_update_memcard_save_prompt(EgMenuW10LoadMenuState *menu) {
    const u8 *prompt_str;

    EgMenu_StepAndDrawTextBox(&menu->primary_box);
    if (menu->primary_box.state != 2U) {
        return;
    }

    if (g_egcombat_prev_menu_state == 0x24) {
        prompt_str = g_egmenu_w10_str_save_data_q;
    } else if ((g_egcore_party_status.flags_00 & 1U) != 0U) {
        prompt_str = g_egmenu_w10_str_save_sharline_q;
    } else {
        prompt_str = g_egmenu_w10_str_save_darius_q;
    }
    EgCore_DrawFormattedText(prompt_str, 0xDC, 0xB6, 0x7F, 0x0001D4C0, 0x80, 0);

    if (menu->choice_flag != 0U) {
        EgCore_DrawFormattedText(g_egmenu_w10_str_dim_yes, 0xFD, 0xF2, 0x7F, 0x0001D4C0, 0x80, 0);
        EgCore_DrawFormattedText(g_egmenu_w10_str_lit_no, 0x14D, 0xF2, 0x7F, 0x0001D4C0, 0x80, 1);
    } else {
        EgCore_DrawFormattedText(g_egmenu_w10_str_lit_yes, 0xFD, 0xF2, 0x7F, 0x0001D4C0, 0x80, 1);
        EgCore_DrawFormattedText(g_egmenu_w10_str_dim_no, 0x14D, 0xF2, 0x7F, 0x0001D4C0, 0x80, 0);
    }

    if (g_egcombat_color_slots.btn_confirm == 1U) {
        menu->confirm_latch = 3U;
    }

    if ((menu->confirm_latch == 3U) && (g_egcombat_color_slots.btn_confirm == 0U)) {
        menu->confirm_latch = 0U;
        if (menu->choice_flag == 1U) {
            if (g_egcombat_prev_menu_state == 0x24) {
                egmenu_w10_reset_story_state_for_final();
                menu->sub_mode = 2U;
                menu->menu_state = 5U;
                EgScript_InitOverlayState(1);
                EgWorld_PlaySoundEffect((s32)g_egscript_gs_packet_table[2], 0xE, -1, 0, 0x3F, -1);
                menu->choice_flag = 0U;
            } else {
                menu->menu_state = 3U;
                EgMenu_InitEmptyTextBox(&menu->secondary_box);
                menu->choice_flag = 0U;
                menu->primary_box.state = 3U;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
            }
        } else {
            menu->confirm_flag = 1U;
            menu->menu_state = 2U;
            g_eganim_subsys_request.state = 0U;
            menu->choice_flag = 0U;
            menu->primary_box.state = 3U;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
        }
    } else if ((egmenu_w10_dir_repeat(g_egcombat_color_slots.dir[2]) != 0) ||
               (egmenu_w10_dir_repeat(g_egcombat_color_slots.dir[3]) != 0)) {
        menu->choice_flag = (menu->choice_flag == 0U) ? 1U : 0U;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
    }
}

static void egmenu_w10_update_memcard_busy(EgMenuW10LoadMenuState *menu) {
    if (menu->primary_box.state != 0U) {
        EgMenu_StepAndDrawTextBox(&menu->primary_box);
    }
    EgCombat_UpdateAndDrawTextBox(&menu->status_box, 1);

    if (g_egcombat_prev_menu_state == 0x24) {
        egmenu_w10_reset_story_state_for_final();
    }

    if (menu->status_box.state == 2U) {
        EgBoot_SetGsTest(0x47, 1, 4, 0x80, 3, 0, 0, 1, 3);
        EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
        EgCore_EmitDmaAaLine(0x64, 0x18A, 0x1B8, 0x20, 0x40, (s32)g_eganim_window_tint_word, 4);
        EgCore_FlushGifPacket(0x14);
    }

    if (EgWorld_UpdateMemCardMenu(&g_eganim_subsys_request, &menu->status_box, menu->confirm_flag) != 0) {
        if (g_eganim_subsys_request.result_flag == 0U) {
            EgMenu_InitEmptyTextBox(&menu->primary_box);
            menu->menu_state = 1U;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
        } else if (g_egcombat_prev_menu_state == 0x24) {
            menu->sub_mode = 2U;
            menu->menu_state = 5U;
            EgScript_InitOverlayState(1);
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0xE, -1, 0, 0x3F, -1);
            menu->choice_flag = 0U;
        } else {
            menu->menu_state = 3U;
            EgMenu_InitEmptyTextBox(&menu->secondary_box);
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
        }
    }
}

static void egmenu_w10_update_memcard_exit_prompt(EgMenuW10LoadMenuState *menu, s32 allow_final, s32 final_ready) {
    const u8 *top_str;

    if (menu->primary_box.state != 0U) {
        EgMenu_StepAndDrawTextBox(&menu->primary_box);
    }
    EgMenu_StepAndDrawTextBox(&menu->secondary_box);
    if (menu->secondary_box.state != 2U) {
        return;
    }

    if (menu->choice_flag != 0U) {
        if ((allow_final != 0) && (final_ready != 0)) {
            top_str = g_egmenu_w10_str_dim_start_final;
        } else if ((g_egcore_party_status.flags_00 & 1U) != 0U) {
            top_str = g_egmenu_w10_str_dim_start_darius;
        } else {
            top_str = g_egmenu_w10_str_dim_start_sharline;
        }
        EgCore_DrawFormattedText(top_str, 0xDC, 0xC0, 0x7F, 0x0001D4C0, 0x80, 0);
        EgCore_DrawFormattedText(g_egmenu_w10_str_lit_back_to_title, 0xDC, 0xE8, 0x7F, 0x0001D4C0, 0x80, 1);
    } else {
        if ((allow_final != 0) && (final_ready != 0)) {
            top_str = g_egmenu_w10_str_lit_start_final;
        } else if ((g_egcore_party_status.flags_00 & 1U) != 0U) {
            top_str = g_egmenu_w10_str_lit_start_darius;
        } else {
            top_str = g_egmenu_w10_str_lit_start_sharline;
        }
        EgCore_DrawFormattedText(top_str, 0xDC, 0xC0, 0x7F, 0x0001D4C0, 0x80, 1);
        EgCore_DrawFormattedText(g_egmenu_w10_str_dim_back_to_title, 0xDC, 0xE8, 0x7F, 0x0001D4C0, 0x80, 0);
    }

    if (g_egcombat_color_slots.btn_confirm == 1U) {
        menu->confirm_latch = 1U;
    }

    if ((menu->confirm_latch == 1U) && (g_egcombat_color_slots.btn_confirm == 0U)) {
        menu->confirm_latch = 0U;
        if (menu->choice_flag == 0U) {
            menu->sub_mode = 2U;
            if ((allow_final != 0) && (final_ready != 0)) {
                g_egcore_party_status.flags_00 &= ~1U;
                g_egcombat_prev_menu_state = 0xF;
                g_egcore_party_status.slots[1].equipped_sub_id = 0x63U;
                g_egcore_party_status.slots[1].category_slots[5] = 0xFFU;
                g_egcore_party_status.slots[1].category_slots[0] = 0U;
                g_egcore_party_status.slots[1].category_slots[1] = 0U;
                g_egcore_party_status.slots[1].category_slots[2] = 0U;
                g_egcore_party_status.slots[1].category_slots[3] = 0U;
                g_egcore_party_status.slots[1].category_slots[4] = 0U;
            } else if ((g_egcore_party_status.flags_00 & 1U) != 0U) {
                g_egcore_party_status.flags_00 &= ~1U;
                g_egcombat_prev_menu_state = (s32)g_egcore_hud_overlay.mode_a[0];
                g_egequip_locked_target_id = (s32)g_egcore_hud_overlay.mode_b[0];
                g_eganim_scene_slot = 0;
            } else {
                g_egcore_party_status.flags_00 |= 1U;
                g_egcombat_prev_menu_state = (s32)g_egcore_hud_overlay.mode_a[1];
                g_egequip_locked_target_id = (s32)g_egcore_hud_overlay.mode_b[1];
                g_eganim_scene_slot = 1;
            }
        } else {
            g_egcombat_prev_menu_state = 0x66;
            menu->sub_mode = 1U;
        }
        menu->menu_state = 5U;
        EgScript_InitOverlayState(1);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0xE, -1, 0, 0x3F, -1);
        menu->choice_flag = 0U;
    } else if ((egmenu_w10_dir_repeat(g_egcombat_color_slots.dir[0]) != 0) ||
               (egmenu_w10_dir_repeat(g_egcombat_color_slots.dir[1]) != 0)) {
        menu->choice_flag = (menu->choice_flag == 0U) ? 1U : 0U;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
    }
}

void EgMenu_UpdateMemCardDialog(EgMenuW10LoadMenuState *menu, s32 allow_final, s32 final_ready) {
    EgBoot_SubmitGifTriplet(0x14U, 8U, 0U);
    EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 0, 0, 0, 1, 3);
    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];

    EgCore_EmitDmaTexSprite(&g_egstage_w8_hud_tex0_dim_tbl[0], &g_egstage_w8_hud_glyph_a[0], 0, 0, 0x80, 0x80U, 1);
    EgCore_EmitDmaTexSprite(&g_egstage_w8_hud_tex0_dim_tbl[1], &g_egstage_w8_hud_glyph_a[0], 0x100, 0, 0x80, 0x80U, 1);
    EgCore_EmitDmaTexSprite(&g_egstage_w8_hud_tex0_dim_tbl[2], &g_egstage_w8_hud_glyph_a[1], 0x200, 0, 0x80, 0x80U, 1);
    EgCore_EmitDmaTexSprite(&g_egstage_w8_hud_tex0_dim_tbl[2], &g_egstage_w8_hud_glyph_a[2], 0x200, 0x100, 0x80, 0x80U, 1);
    EgCore_FlushGifPacket(0x1C);

    EgBoot_SubmitGifTriplet(0x14U, 8U, 1U);
    GifDma_SendDefaultChain();

    switch (menu->menu_state) {
        case 0U:
            if (g_egscript_overlay_config.active != 0U) {
                g_egscript_overlay_config.mode_flag = 1U;
                if (EgWorld_StepFloatTowards(&g_egscript_overlay_config.fade_cur[3],
                                             g_egscript_overlay_config.fade_target[3],
                                             g_egscript_overlay_config.fade_step[3]) != -1) {
                    g_egscript_overlay_config.mode_flag = 0U;
                }
                if (g_egscript_overlay_config.mode_flag == 1U) {
                    g_egscript_overlay_config.active = 0U;
                    menu->choice_flag = 0U;
                    menu->menu_state = 1U;
                    EgMenu_InitEmptyTextBox(&menu->primary_box);
                    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
                }
            }
            break;
        case 1U:
            egmenu_w10_update_memcard_save_prompt(menu);
            break;
        case 2U:
            egmenu_w10_update_memcard_busy(menu);
            break;
        case 3U:
            egmenu_w10_update_memcard_exit_prompt(menu, allow_final, final_ready);
            break;
        case 5U:
            if (g_egscript_overlay_config.active != 0U) {
                g_egscript_overlay_config.mode_flag = 1U;
                if (EgWorld_StepFloatTowards(&g_egscript_overlay_config.fade_cur[3],
                                             g_egscript_overlay_config.fade_target[3],
                                             g_egscript_overlay_config.fade_step[3]) != -1) {
                    g_egscript_overlay_config.mode_flag = 0U;
                }
                if (g_egscript_overlay_config.mode_flag == 1U) {
                    menu->menu_state = 0xFU;
                    if (g_egcombat_prev_menu_state == 0x24) {
                        g_eganim_scene_slot = 0;
                        g_egcore_party_status.flags_00 &= ~1U;
                    }
                }
            }
            break;
        default:
            break;
    }
}

static const u8 *egmenu_w10_category_prefix(u8 cat) {
    switch (cat) {
        case 0U:
            return g_egmenu_w10_str_cat_weapon;
        case 1U:
            return g_egmenu_w10_str_cat_helm;
        case 2U:
            return g_egmenu_w10_str_cat_armor;
        case 3U:
            return g_egmenu_w10_str_cat_boots;
        case 4U:
            return g_egmenu_w10_str_cat_acc;
        default:
            return NULL;
    }
}

void EgMenu_UpdateTitleEquipOverlay(void) {
    EgMenuW10TitleOverlay *overlay;
    s32 box_x;
    s32 box_y;
    s32 match_idx;
    s32 scroll_base;
    u32 phase;
    s32 row_idx;
    s32 slot_idx;
    u8 text_buf[128];

    overlay = &g_egcombat_title_overlay;
    if (overlay->active_flag == 0U) {
        return;
    }

    if (overlay->dirty_flag != 0U) {
        if (EgCombat_UpdateAllRenderSlots(0) != 0) {
            EgMenu_RebuildPlayer0FullEquipSlots();
            EgAnim_RecalcPartyEquipStats();
        }
        overlay->dirty_flag = 0U;
    }

    EgBoot_SubmitGifTriplet(0x14U, 8U, 1U);
    EgCombat_UpdateAndDrawTextBox(&overlay->main_box, 0);

    box_x = ((overlay->main_box.pos_x * 2 + overlay->main_box.target_width) / 2) -
            ((s32)(s16)overlay->main_box.cur_width / 2);
    box_y = ((overlay->main_box.pos_y * 2 + (s32)overlay->main_box.target_height) / 2) -
            ((s32)overlay->main_box.cur_height / 2);
    EgCore_DrawWindowBorderBox(box_x, box_y, (s32)(s16)overlay->main_box.cur_width, (s32)overlay->main_box.cur_height, 0x0001B57E);
    GifDma_SendDefaultChain();

    if (overlay->main_box.state != 2U) {
        return;
    }

    if ((g_egcore_hud_overlay.flags_2c & 0x80000000U) == 0U) {
        EgCombat_InitTextBox(&overlay->desc_box, 0, 0, 0x80, g_egmenu_w10_str_choose_category);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
        g_egcore_hud_overlay.flags_2c |= 0x80000000U;
    }

    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];

    match_idx = 0;
    if (g_egcore_party_status.slots[g_egcore_party_status.flags_00 & 1U].equipped_sub_id != 0x63U) {
        if (overlay->slot_count != 0U) {
            while (match_idx < (s32)overlay->slot_count) {
                u32 parity = g_egcore_party_status.flags_00 & 1U;
                if ((overlay->slot_categories[match_idx] == g_egcore_hud_overlay.active_categories[parity]) &&
                    (overlay->slot_sub_ids[match_idx] == g_egcore_party_status.slots[parity].equipped_sub_id)) {
                    break;
                }
                match_idx++;
            }
        }
        match_idx++;
    }

    scroll_base = (s32)overlay->selected_slot - (s32)overlay->scroll_index;
    if (match_idx >= scroll_base) {
        s32 rel_row = match_idx - scroll_base;
        s32 y0 = rel_row * 0x18 + 0x69;
        s32 y1 = rel_row * 0x18 + 0x79;
        EgCore_EmitDmaShadedAlphaQuad(0x71, y0, 0x67, y1, 0xDF, y0, 0xE9, y1, 0, 0x60, 0, 0x60, 0x0030A030U, 0x0001D4C0);
    }

    phase = (g_egequip_default_state_id >> 1U) % 12U;
    if (phase == 7U) {
        phase = 4U;
    }
    overlay->cursor_anim = (u8)phase;
    if (overlay->cursor_anim == 8U) {
        overlay->cursor_anim = 2U;
    }
    if (overlay->cursor_anim >= 9U) {
        overlay->cursor_anim = 0U;
    }

    EgCore_EmitDmaTexSprite(&g_egmenu_w10_hud_tex0_cursor,
                  &g_egmenu_w10_cat_cursor_glyph,
                  (s32)overlay->cursor_anim + 0x14,
                  (s32)overlay->scroll_index * 0x18 + 0x64,
                  0x7F,
                  0x80U,
                  0x0001D4C0);
    EgCore_FlushGifPacket(0x1C);

    row_idx = 0;
    slot_idx = (s32)overlay->selected_slot - (s32)overlay->scroll_index;
    while ((row_idx < EGMENU_W10_VISIBLE_CATEGORY_ROWS) && (slot_idx < (s32)overlay->slot_count)) {
        u32 parity = g_egcore_party_status.flags_00 & 1U;
        if (slot_idx == 0) {
            const EgMenuW10InventoryEntry *none_entry = g_egscript_inventory_blocks[799].entries[parity];
            EgCore_DrawFormattedText(none_entry->label_text,
                                     0x5E,
                                     0x61,
                                     0x7F,
                                     0x0001D4C0,
                                     0x40,
                                     (overlay->selected_slot == 0U) ? 1 : 0);
            row_idx++;
        } else {
            s32 item_idx = slot_idx - 1;
            u8 cat = overlay->slot_categories[item_idx];
            const u8 *cat_str;
            const EgMenuW10InventoryEntry *sub_entry;
            s32 y_pos = row_idx * 0x18 + 0x61;
            s32 is_selected = (slot_idx == (s32)overlay->selected_slot) ? 1 : 0;

            text_buf[0] = g_egmenu_w10_str_empty_prefix[0];
            if (EgScript_GetOrSetSlotBrokenFlag((s32)cat, (s32)g_egcore_party_status.slots[parity].category_slots[cat], 2) != 0) {
                egmenu_w10_strcat_u8(text_buf, g_egmenu_w10_str_lit_prefix);
            }
            cat_str = egmenu_w10_category_prefix(cat);
            if (cat_str != NULL) {
                egmenu_w10_strcat_u8(text_buf, cat_str);
            }
            EgCore_DrawFormattedText(text_buf, 0x2E, y_pos, 0x7F, 0x0001D4C0, 0x80, is_selected);

            text_buf[0] = g_egmenu_w10_str_empty_prefix[0];
            if (EgScript_GetOrSetSlotBrokenFlag((s32)cat, (s32)g_egcore_party_status.slots[parity].category_slots[cat], 2) != 0) {
                egmenu_w10_strcat_u8(text_buf, g_egmenu_w10_str_lit_prefix);
            }
            sub_entry = g_egscript_inventory_blocks[(s32)overlay->slot_sub_ids[item_idx] + 0x2BC].entries[parity];
            egmenu_w10_strcat_u8(text_buf, sub_entry->label_text);
            EgCore_DrawFormattedText(text_buf, 0x62, y_pos, 0x7F, 0x0001D4C0, 0x40, is_selected);

            row_idx++;
        }
        slot_idx++;
    }
}

static s32 egmenu_w10_collect_case0_buy(s32 slot_category, s32 linear_id, const EgMenuW10InventoryEntry *inv, EgMenuW10OverlayQueueEntry *out_entry) {
    u32 parity = g_egcore_party_status.flags_00 & 1U;
    s32 area_idx = g_eganim_default_area - 1;
    s32 word_idx = (area_idx >= 0) ? (area_idx >> 5) : ((area_idx + 31) >> 5);
    u32 area_bit = (inv->area_mask[word_idx] >> (u32)(area_idx & 0x1F)) & 1U;

    if (area_bit == 0U) {
        return 0;
    }

    out_entry->target_id = (u16)linear_id;
    out_entry->cost_or_val = (s32)inv->val_04;
    if (FlagTable_GetBit(0x23, 6) != 0) {
        out_entry->cost_or_val /= 2;
    }
    out_entry->flags = 0U;
    out_entry->kind = 1;

    if (slot_category == 8) {
        if (EgAi_UpdateSlotEntryCount((linear_id * 10) | (s32)parity, 0, 2) >= 9) {
            out_entry->flags |= 1U;
        }
    } else if (slot_category == 4) {
        if (EgAi_UpdateSlotEntryCount((linear_id * 10) | (s32)parity, 0, 2) > 0) {
            out_entry->flags |= 1U;
        }
    } else {
        s32 base_encoded = (linear_id + 1 - (s32)inv->tier_byte) * 10;
        s32 tier_idx;
        for (tier_idx = 2; tier_idx >= 0; tier_idx--) {
            s32 count = EgAi_UpdateSlotEntryCount(base_encoded + (s32)(g_egcore_party_status.flags_00 & 1U), 0, 2);
            if (count > 0) {
                out_entry->flags |= 1U;
            }
            base_encoded += 10;
        }
    }

    parity = g_egcore_party_status.flags_00 & 1U;
    if (g_egcore_party_status.scores[parity] < out_entry->cost_or_val) {
        out_entry->flags |= 0x10U;
    }
    return 1;
}

static s32 egmenu_w10_collect_case1_sell(s32 slot_category, u8 item_byte, s32 linear_id, const EgMenuW10InventoryEntry *inv, EgMenuW10OverlayQueueEntry *out_entry) {
    u32 parity = g_egcore_party_status.flags_00 & 1U;
    s32 count = EgAi_UpdateSlotEntryCount((linear_id * 10) | (s32)parity, 0, 2);

    if (count <= 0) {
        return 0;
    }

    out_entry->target_id = (u16)linear_id;
    out_entry->flags = 0U;
    out_entry->cost_or_val = ((s32)inv->val_04 * 2) / 3;
    if (inv->sell_restricted_25 != 0U) {
        out_entry->flags = 2U;
    }

    if (slot_category != 8) {
        parity = g_egcore_party_status.flags_00 & 1U;
        if (item_byte == g_egcore_party_status.slots[parity].category_slots[slot_category]) {
            out_entry->flags |= 4U;
        }
        if ((slot_category == 0) && (item_byte == g_egcore_party_status.slots[parity].category_slots[5])) {
            out_entry->flags |= 4U;
        }
        if (EgScript_GetOrSetSlotBrokenFlag(slot_category, linear_id % 100, 2) != 0) {
            out_entry->flags |= 8U;
        }
    }

    parity = g_egcore_party_status.flags_00 & 1U;
    out_entry->kind = (s16)EgAi_UpdateSlotEntryCount((linear_id * 10) | (s32)parity, 0, 2);
    return 1;
}

static s32 egmenu_w10_collect_case2_repair(s32 slot_category, s32 linear_id, const EgMenuW10InventoryEntry *inv, EgMenuW10OverlayQueueEntry *out_entry) {
    u32 parity = g_egcore_party_status.flags_00 & 1U;
    s32 count = EgAi_UpdateSlotEntryCount((linear_id * 10) | (s32)parity, 0, 2);
    s32 cat_idx;
    s32 sub_idx;

    if (count <= 0) {
        return 0;
    }

    out_entry->target_id = (u16)linear_id;
    parity = g_egcore_party_status.flags_00 & 1U;
    out_entry->kind = (s16)EgAi_UpdateSlotEntryCount((linear_id * 10) | (s32)parity, 0, 2);
    out_entry->flags = 0U;

    cat_idx = linear_id / 100;
    sub_idx = linear_id % 100;
    if (EgScript_GetOrSetSlotBrokenFlag(cat_idx, sub_idx, 2) != 0) {
        out_entry->cost_or_val = ((s32)inv->val_04 * 12) / 10;
    } else {
        s32 cur_dur = EgScript_GetOrResetSlotDurability(cat_idx, sub_idx, 0);
        out_entry->cost_or_val = (((s32)inv->val_1c - cur_dur) * 12) / 10;
    }

    if (FlagTable_GetBit(0x23, 6) != 0) {
        out_entry->cost_or_val /= 2;
    }

    parity = g_egcore_party_status.flags_00 & 1U;
    if (g_egcore_party_status.scores[parity] < out_entry->cost_or_val) {
        out_entry->flags |= 0x10U;
    }

    if ((s32)inv->val_1c == EgScript_GetOrResetSlotDurability(slot_category, linear_id % 100, 0)) {
        out_entry->flags |= 0x20U;
    }
    return 1;
}

static s32 egmenu_w10_collect_case3_or_4(s32 list_mode, s32 linear_id, const EgMenuW10InventoryEntry *inv, EgMenuW10OverlayQueueEntry *out_entry) {
    u32 parity = g_egcore_party_status.flags_00 & 1U;
    s32 count = EgAi_UpdateSlotEntryCount((linear_id * 10) | (s32)parity, 0, 2);

    if (count <= 0) {
        return 0;
    }

    if (list_mode == 3) {
        const EgMenuW10InventoryEntry *next_inv;
        if (inv->tier_byte >= 3U) {
            return 0;
        }
        out_entry->target_id = (u16)linear_id;
        parity = g_egcore_party_status.flags_00 & 1U;
        next_inv = g_egscript_inventory_blocks[linear_id + 1].entries[parity];
        out_entry->cost_or_val = (s32)next_inv->val_04;
    } else {
        s32 val = (s32)inv->val_04 / 20;
        out_entry->target_id = (u16)linear_id;
        if (val == 0) {
            val = 1;
        }
        out_entry->cost_or_val = val;
    }

    if (FlagTable_GetBit(0x23, 6) != 0) {
        out_entry->cost_or_val /= 2;
    }

    parity = g_egcore_party_status.flags_00 & 1U;
    out_entry->flags = 0U;
    out_entry->kind = (s16)EgAi_UpdateSlotEntryCount((linear_id * 10) | (s32)parity, 0, 2);

    if (g_egcore_party_status.scores[parity] < out_entry->cost_or_val) {
        out_entry->flags = 0x10U;
    }
    return 1;
}

void EgMenu_CollectEquipInventory(s32 slot_category, s32 list_mode) {
    u32 parity;
    const u8 *cursor;
    EgMenuW10OverlayQueueEntry *out_entry;

    g_egcombat_overlay_queue.count = 0;
    parity = g_egcore_party_status.flags_00 & 1U;
    cursor = egmenu_w10_actor_group_bytes(egmenu_w10_actor_group_offset(parity, slot_category));
    out_entry = &g_egcombat_overlay_queue.entries[0];

    while (*cursor != 0xFFU) {
        u8 item_byte = *cursor;
        if ((slot_category == 8) || (item_byte != 0U)) {
            s32 linear_id = slot_category * 100 + (s32)item_byte;
            const EgMenuW10InventoryEntry *inv;
            s32 added = 0;

            parity = g_egcore_party_status.flags_00 & 1U;
            inv = g_egscript_inventory_blocks[linear_id].entries[parity];
            if (inv != NULL) {
                switch (list_mode) {
                    case 0:
                        added = egmenu_w10_collect_case0_buy(slot_category, linear_id, inv, out_entry);
                        break;
                    case 1:
                        added = egmenu_w10_collect_case1_sell(slot_category, item_byte, linear_id, inv, out_entry);
                        break;
                    case 2:
                        added = egmenu_w10_collect_case2_repair(slot_category, linear_id, inv, out_entry);
                        break;
                    case 3:
                    case 4:
                        added = egmenu_w10_collect_case3_or_4(list_mode, linear_id, inv, out_entry);
                        break;
                    default:
                        break;
                }
                if (added != 0) {
                    out_entry++;
                    g_egcombat_overlay_queue.count++;
                }
            }
        }
        cursor++;
    }
}

static void egmenu_w10_close_detail_panel(EgMenuW10DetailPanel *detail_panel, s32 update_headers) {
    s32 i;

    if (detail_panel->bg_node != NULL) {
        detail_panel->bg_node->close_flag = 1U;
    }
    if (detail_panel->border_node != NULL) {
        detail_panel->border_node->close_flag = 1U;
    }
    if (detail_panel->sub_node != NULL) {
        detail_panel->sub_node->close_flag = 1U;
    }
    if (detail_panel->title_node != NULL) {
        detail_panel->title_node->close_flag = 1U;
    }
    if (detail_panel->desc_node != NULL) {
        detail_panel->desc_node->close_flag = 1U;
    }
    for (i = 0; i < 3; i++) {
        if (detail_panel->extra_nodes[i] != NULL) {
            detail_panel->extra_nodes[i]->close_flag = 1U;
        }
    }
    if (update_headers != 0) {
        detail_panel->header_node_a->header_trigger_2c = 1;
        detail_panel->header_node_b->header_trigger_2c = 1;
    }
    detail_panel->refresh_flag = 1;
}

void EgMenu_ConfirmEquipAction(EgMenuW10EquipMenuState *menu) {
    EgMenuW10DetailPanel *detail_panel = menu->detail_panel;
    EgMenuW10AuxPanel *aux_panel = menu->aux_panel;
    EgMenuW10StatusPanel *status_panel = menu->status_panel;
    EgMenuW10ItemGridPanel *item_grid = menu->item_grid;
    EgMenuW10GridSlotEntry *selected_slot;
    s32 slot_mode;
    s32 item_id;
    u32 parity;

    if (menu->voice_id != -1) {
        if (ActiveVoice_IsPresent(menu->voice_id) == 1) {
            return;
        }
    }
    menu->voice_id = -1;

    selected_slot = item_grid->slots[item_grid->row_idx * 8 + item_grid->col_idx];
    if (g_egcombat_sound_gate_flag != 0U) {
        if (g_egcombat_sound_gate_flag == 1U) {
            if (status_panel->slot_mode == 4) {
                menu->callback = EgCombat_HandleMenuInput;
                return;
            }
            egmenu_w10_close_detail_panel(detail_panel, (status_panel->slot_mode == 4) ? 1 : 0);
            if (aux_panel != NULL) {
                aux_panel->refresh_flag = 1;
            }
            menu->callback = EgMenu_CommitEquipSelection;
        }
        return;
    }

    item_id = detail_panel->item_id;
    slot_mode = status_panel->slot_mode;
    switch (slot_mode) {
        case 0:
            parity = g_egcore_party_status.flags_00 & 1U;
            EgAi_UpdateSlotEntryCount((item_id * 10) | (s32)parity, 1, 1);
            if ((u32)menu->menu_kind < 5U) {
                if (FlagTable_GetBit(0x23, 3) == 0) {
                    menu->voice_id = 0x87;
                    atof(0x87);
                    FlagTable_SetBit(0x23, 3, 1);
                } else {
                    menu->voice_id = 0x6B;
                    atof(0x6B);
                }
            } else {
                menu->voice_id = 0x6B;
                atof(0x6B);
            }
            break;
        case 1:
            parity = g_egcore_party_status.flags_00 & 1U;
            EgAi_UpdateSlotEntryCount((item_id * 10) | (s32)parity, -1, 1);
            if (menu->menu_kind != 5) {
                EgScript_GetOrResetSlotDurability(item_id / 100, item_id % 100, 1);
                EgScript_GetOrSetSlotByte04(item_id / 100, item_id % 100, 0);
            }
            menu->voice_id = 0x6D;
            atof(0x6D);
            break;
        case 2:
            EgScript_GetOrResetSlotDurability(item_id / 100, item_id % 100, 1);
            break;
        case 3: {
            s32 prev_id = item_id - 1;
            s32 old_mode;
            parity = g_egcore_party_status.flags_00 & 1U;
            EgAi_UpdateSlotEntryCount((prev_id * 10) | (s32)parity, -1, 1);
            parity = g_egcore_party_status.flags_00 & 1U;
            EgAi_UpdateSlotEntryCount((item_id * 10) | (s32)parity, 1, 1);
            old_mode = EgScript_GetOrSetSlotByte04(prev_id / 100, prev_id % 100, 5);
            EgScript_GetOrSetSlotByte04(item_id / 100, item_id % 100, old_mode);
            break;
        }
        case 4:
            EgScript_GetOrSetSlotByte04(item_id / 100, item_id % 100, menu->render_slot);
            break;
        default:
            break;
    }

    parity = g_egcore_party_status.flags_00 & 1U;
    if (status_panel->slot_mode == 1) {
        g_egcore_party_status.scores[parity] += selected_slot->item_param;
        if (g_egcore_party_status.scores[parity] >= 10000) {
            g_egcore_party_status.scores[parity] = 9999;
        }
    } else {
        g_egcore_party_status.scores[parity] -= selected_slot->item_param;
    }

    if ((FlagTable_GetBit(0x23, 6) != 0) && (status_panel->slot_mode != 1)) {
        FlagTable_SetBit(0x23, 6, 0);
    }

    if ((u32)(status_panel->slot_mode - 2) < 3U) {
        menu->callback = EgMenu_CommitEquipSelection;
    } else {
        menu->close_stage = 0;
        menu->callback = EgCombat_UpdateEquipPreviewFade;
        EgRender_ClearObjectSlots(egmenu_w10_spawn_actor());
    }
}

static s32 egmenu_w10_part_tag_for_slot(s32 slot_idx) {
    switch (slot_idx) {
        case 1:
            return 0x18;
        case 2:
            return 0x1A;
        case 3:
            return 0x1C;
        default:
            return -1;
    }
}

static void egmenu_w10_clear_actor_bone_flags(EgMenuW10ActorEntity *actor, u8 bone_count) {
    u8 idx;
    for (idx = 0U; idx < bone_count; idx++) {
        actor->anim_118->records[idx].slot_a8.flags_qword &= EGMENU_W10_BONE_FLAG_MASK;
    }
}

void EgMenu_RebuildActorEquipSlots(s32 player_idx, s32 slot_count) {
    EgMenuW10ActorEntity *actor;
    EgMenuW10EquipSlot *slots;
    s32 reset_count;
    s32 i;
    s32 slot_idx;

    if (player_idx == 0) {
        actor = egmenu_w10_spawn_actor();
        slots = g_egfield_equip_slots;
    } else {
        actor = egmenu_w10_root_actor();
        slots = g_egmenu_alt_sub_entities;
    }

    reset_count = (slot_count == 0xB) ? 0x50 : 0x3C;
    for (i = 0; i < reset_count; i++) {
        EgMenuW10PartRecord *records = actor->model_110->part_hdr->records;
        egmenu_w10_copy_part_record(&records[i], &records[i + 0x50]);
    }

    slot_idx = slot_count - 1;
    while (slot_idx != -1) {
        if (slot_idx == 5) {
            slot_idx = 4;
            continue;
        }
        if (slot_idx == 9) {
            slot_idx = 8;
            continue;
        }

        if ((slots[slot_idx].model_110 == NULL) || (slots[slot_idx].model_110->part_hdr == NULL)) {
            slot_idx--;
            continue;
        }

        {
            EgMenuW10ActorModel *slot_model = slots[slot_idx].model_110;
            u8 part_count = slot_model->part_hdr->part_count;
            u8 part_idx;

            for (part_idx = 0U; part_idx < part_count; part_idx++) {
                EgMenuW10PartRecord *src_rec = &slot_model->part_hdr->records[part_idx];
                u8 dst_idx = src_rec->raw[0];
                s32 part_tag;

                egmenu_w10_copy_part_record(&actor->model_110->part_hdr->records[dst_idx], src_rec);
                if (player_idx == 0) {
                    g_egmenu_w10_p0_part_slot_map[dst_idx] = (u8)slot_idx;
                } else {
                    g_egmenu_w10_p1_part_slot_map[dst_idx] = (u8)slot_idx;
                }

                part_tag = egmenu_w10_part_tag_for_slot(slot_idx);
                if ((part_tag != -1) && (ActorModel_HasPartTag(actor, part_tag) != -1)) {
                    u8 bone_count = slot_model->part_hdr->bone_count;
                    u8 bone_idx;
                    for (bone_idx = 0U; bone_idx < bone_count; bone_idx++) {
                        u8 geom_idx = slots[slot_idx].anim_118->records[bone_idx].slot_a8.parts.geom_idx;
                        u64 flags = actor->anim_118->records[bone_idx].slot_a8.flags_qword & EGMENU_W10_BONE_FLAG_MASK;
                        if ((geom_idx == 0xFFU) || (slot_model->geom_table->entries[geom_idx].vert_count == 0U)) {
                            flags |= EGMENU_W10_BONE_FLAG_HIDE;
                        }
                        actor->anim_118->records[bone_idx].slot_a8.flags_qword = flags;
                    }
                    EgCore_UpdateModelMatrixAndQuad(actor);
                }

                egmenu_w10_clear_actor_bone_flags(actor, slot_model->part_hdr->bone_count);
                EgField_TagNodeChains(actor);
            }

            EgCore_UpdateModelMatrixAndQuad(actor);
            EgCombat_AdvanceUnitScript(actor,
                                       (s32)actor->anim_118->slot_idx,
                                       (s32)actor->anim_118->step_count,
                                       actor->script_streams[slot_idx]);
            slot_idx--;
        }
    }
}
