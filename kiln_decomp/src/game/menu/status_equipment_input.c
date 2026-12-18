#include "menu/status_equipment_input.h"

static void egmenu_w7_play_sfx(s32 slot) {
    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, slot, -1, 0, 0x3F, -1);
}

static s32 egmenu_w7_step_equip_fade_wait(EgMenuW7EquipState *equip) {
    u8 wait;
    u32 reduced;
    s16 bar_h;

    if (equip->step == 1U) {
        wait = equip->fade_wait;
        if (wait < EGMENU_W7_EQUIP_LIST_MAX_WAIT) {
            equip->fade_wait = (u8)(wait + 6U);
        }
    } else {
        wait = equip->fade_wait;
        if (wait != 0U) {
            equip->fade_wait = (u8)(wait - 6U);
        }
    }

    reduced = (u32)equip->fade_wait / 6U;
    wait = (u8)(reduced * 6U);
    equip->fade_wait = wait;
    if ((wait & 0xFEU) == EGMENU_W7_EQUIP_LIST_MAX_WAIT) {
        return 0;
    }

    bar_h = ((0x60 - (s32)wait) < 0x36) ? (s16)((s32)wait - 0x6C) : (s16)0x2A;
    g_egcombat_w6_hud_glyph_table[58].dy = bar_h;
    if (bar_h <= 0) {
        return 0;
    }

    g_egcombat_w6_hud_glyph_table[58].v1 = (f32)bar_h * 0.015625f;
    return 1;
}

static void egmenu_w7_draw_equip_slot_entry(
    const EgMenuW7SubMenu *menu,
    EgMenuW7EquipState *equip,
    s32 slot_idx,
    s32 z_val) {
    s32 target_x;
    s32 target_y;
    u8 timer;
    s32 alpha;

    if (menu->menu_state == 1U) {
        u8 step = equip->step;
        if (step == 0U) {
            target_x = 0x20E;
            target_y = 0x20;
        } else {
            target_x = slot_idx * (s32)step + 0x1B2;
            target_y = (slot_idx & 1) * 0x18 + 0x14;
        }
    } else {
        target_x = 0x20E;
        target_y = 0x20;
    }

    Math_StepTowardS16(target_x, &equip->slot_pos[slot_idx].x, 0xA);
    Math_StepTowardS16(target_y, &equip->slot_pos[slot_idx].y, 7);

    timer = equip->slot_anim_timers[slot_idx];
    if (timer != 0U) {
        alpha = ((s32)timer * (s32)equip->alpha) >> 7;
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[9 + slot_idx],
            (s32)equip->slot_pos[slot_idx].x + 5,
            (s32)equip->slot_pos[slot_idx].y + 5,
            alpha,
            0x80U,
            z_val);
    }

    alpha = ((s32)equip->slot_anim_timers[slot_idx] * (s32)equip->alpha) >> 7;
    EgCore_EmitDmaTexSprite(
        &g_egmenu_w7_hud_tex0_base,
        &g_egcombat_w6_hud_glyph_table[14],
        (s32)equip->slot_pos[slot_idx].x,
        (s32)equip->slot_pos[slot_idx].y,
        alpha,
        0x80U,
        z_val);
}

static void egmenu_w7_compute_equip_stat_comparison(
    const EgMenuW7EquipState *equip,
    s32 stat_cmp[5],
    s32 elem_cmp[7],
    s32 def_cmp[7]) {
    u32 side = g_egcore_party_status.flags_00 & 1U;
    u8 cat = equip->slot_category;
    u8 eq_item_id = g_egcore_party_status.equip_slots_7c[side][cat];
    s32 eq_rank;
    s32 new_rank;
    s32 accessory_rank;
    s32 eq_div;
    s32 new_div;
    s32 i;
    EgMenuW7InventoryItem *eq_item;
    EgMenuW7InventoryItem *new_item;

    eq_rank = EgScript_GetOrSetSlotBrokenFlag((s32)cat, (s32)eq_item_id, 2);
    new_rank = EgScript_GetOrSetSlotBrokenFlag((s32)cat, (s32)equip->item_index, 2);
    accessory_rank = EgScript_GetOrSetSlotBrokenFlag(4, (s32)g_egcore_party_status.equip_slots_7c[side][4], 2);

    eq_div = eq_rank * 3 + 1;
    new_div = new_rank * 3 + 1;

    eq_item = g_egscript_inventory_blocks[cat][eq_item_id][side];
    new_item = g_egscript_inventory_blocks[cat][equip->item_index][side];

    for (i = 0; i < 5; i++) {
        stat_cmp[i] += ((s32)new_item->stat_0e[i] / new_div) - ((s32)eq_item->stat_0e[i] / eq_div);
        if (stat_cmp[i] >= 0x3E8) {
            stat_cmp[i] = EGMENU_W7_MAX_STAT_VALUE;
        }
    }

    if (cat == 0U) {
        s32 d_str = stat_cmp[0] / 5 + stat_cmp[1] / 8;
        s32 d_int = stat_cmp[2] / 2;
        for (i = 0; i < 3; i++) {
            elem_cmp[i] = d_str;
        }
        for (i = 3; i < 7; i++) {
            elem_cmp[i] = d_int;
        }
    } else {
        s32 atk_new = stat_cmp[0] / 5 + stat_cmp[1] / 8;
        s32 atk_old = (s32)g_egcore_party_status.stat_18[0] / 5 + (s32)g_egcore_party_status.stat_18[1] / 8;
        s32 mag_new = stat_cmp[2] / 2;
        s32 mag_old = (s32)g_egcore_party_status.stat_18[2] / 2;
        for (i = 0; i < 3; i++) {
            elem_cmp[i] = (s32)g_egcore_party_status.elem_36[i] + atk_new - atk_old;
        }
        for (i = 3; i < 7; i++) {
            elem_cmp[i] = (s32)g_egcore_party_status.elem_36[i] + mag_new - mag_old;
        }
    }

    g_egcore_hud_overlay.stat_sum_18 = (s16)(stat_cmp[1] * 6 + stat_cmp[0] * 2 + stat_cmp[3] * 2);

    {
        s32 p_new = stat_cmp[0] / 4 + stat_cmp[1] / 8;
        s32 p_old = (s32)g_egcore_party_status.stat_18[0] / 4 + (s32)g_egcore_party_status.stat_18[1] / 8;
        s32 m_new = stat_cmp[3] / 4 + stat_cmp[2] / 8;
        s32 m_old = (s32)g_egcore_party_status.stat_18[3] / 4 + (s32)g_egcore_party_status.stat_18[2] / 8;

        for (i = 0; i < 3; i++) {
            def_cmp[i] = (s32)g_egcore_party_status.def_48[i] + p_new - p_old;
        }
        for (i = 3; i < 7; i++) {
            def_cmp[i] = (s32)g_egcore_party_status.def_48[i] + m_new - m_old;
        }
    }

    g_egcore_hud_overlay.category_15 = cat;
    g_egcore_hud_overlay.rank_16 = (s16)EgScript_GetOrResetSlotDurability((s32)cat, (s32)equip->item_index, 0);

    if (cat == 0U) {
        s32 acc_div = accessory_rank * 3 + 1;
        u8 acc_id = g_egcore_party_status.equip_slots_7c[side][4];
        EgMenuW7InventoryItem *acc_item = g_egscript_inventory_blocks[4][acc_id][side];
        s32 atk_base = (s32)new_item->bonus_40 / new_div;
        s32 def_base = (s32)new_item->bonus_42 / new_div;

        for (i = 0; i < 3; i++) {
            if ((new_item->elem_flags_44 & (u16)(0x4000U >> i)) != 0U) {
                elem_cmp[i] += atk_base + ((s32)acc_item->bonus_40 / acc_div);
            }
        }
        for (i = 0; i < 4; i++) {
            if ((new_item->elem_flags_44 & (u16)(0x0800U >> i)) != 0U) {
                def_cmp[i] += def_base + ((s32)acc_item->bonus_42 / acc_div);
            }
        }
    } else {
        for (i = 0; i < 7; i++) {
            s32 new_val = (i == 0) ? (s32)new_item->elem_flags_44 : (s32)new_item->def_46[i - 1];
            s32 eq_val = (i == 0) ? (s32)eq_item->elem_flags_44 : (s32)eq_item->def_46[i - 1];
            def_cmp[i] += (new_val / new_div) - (eq_val / eq_div);
        }

        if (cat == 4U) {
            u8 wpn_id = g_egcore_party_status.equip_slots_7c[side][0];
            EgMenuW7InventoryItem *wpn_item = g_egscript_inventory_blocks[0][wpn_id][side];
            u8 eq_acc_id = g_egcore_party_status.equip_slots_7c[side][4];
            EgMenuW7InventoryItem *eq_acc = g_egscript_inventory_blocks[4][eq_acc_id][side];

            for (i = 0; i < 3; i++) {
                if ((wpn_item->elem_flags_44 & (u16)(0x4000U >> i)) != 0U) {
                    elem_cmp[i] += ((s32)new_item->bonus_40 / eq_div) - ((s32)eq_acc->bonus_40 / new_div);
                }
            }
            for (i = 0; i < 4; i++) {
                if ((wpn_item->elem_flags_44 & (u16)(0x0800U >> i)) != 0U) {
                    def_cmp[i] += ((s32)new_item->bonus_42 / eq_div) - ((s32)eq_acc->bonus_42 / new_div);
                }
            }
        }
    }

    for (i = 0; i < 7; i++) {
        if (elem_cmp[i] >= 0x3E8) {
            elem_cmp[i] = EGMENU_W7_MAX_STAT_VALUE;
        }
        if (def_cmp[i] >= 0x3E8) {
            def_cmp[i] = EGMENU_W7_MAX_STAT_VALUE;
        }
    }
}

static void egmenu_w7_draw_equip_stat_value(s32 val, s32 base, s32 x, s32 y, u8 alpha) {
    s32 diff = base - val;
    s32 flag;

    if (diff < 0) {
        flag = 0x21;
    } else if (diff < 1) {
        flag = 1;
    } else {
        flag = 0x11;
    }
    EgCore_DrawDigitString(val, flag, x, y, (s32)alpha, 4);
}

static void egmenu_w7_draw_equip_item_grid(const EgMenuW7EquipState *equip) {
    s32 first_active = PackedLookup_FindFirstActive(
        (s32)(g_egcore_party_status.flags_00 & 1U),
        (s32)equip->slot_category);
    s32 cur_item;
    s32 skip_steps;
    s16 bar_h;
    s32 i;

    if (first_active == -1) {
        return;
    }

    if (equip->fade_wait == EGMENU_W7_EQUIP_LIST_MAX_WAIT) {
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[19],
            (s32)(equip->cursor_row % 3U) * 0x2E + 0x1E6,
            (s32)equip->scroll_dir * 0x2E + 0x8A,
            (s32)equip->alpha,
            0x80U,
            3);
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[20],
            (s32)(equip->cursor_row % 3U) * 0x2E + 0x1E6,
            (s32)equip->scroll_dir * 0x2E + 0xA6,
            (s32)equip->alpha,
            0x80U,
            3);
    }

    cur_item = first_active;
    skip_steps = ((s32)equip->scroll_offset - (s32)equip->scroll_dir) * 3;
    for (i = skip_steps - 1; i != -1; i--) {
        cur_item = EgScript_StepActiveSlotItemId(
            (s32)(g_egcore_party_status.flags_00 & 1U),
            (s32)equip->slot_category,
            cur_item,
            1);
    }

    bar_h = (equip->fade_wait < 0x30U) ? (s16)((s32)equip->fade_wait - 6) : (s16)0x2A;
    g_egcombat_w6_hud_glyph_table[58].dy = bar_h;
    if (bar_h <= 0) {
        return;
    }

    g_egcombat_w6_hud_glyph_table[58].v1 = (f32)bar_h * 0.015625f;

    for (i = 0; i < 6; i++) {
        u32 cur_side = g_egcore_party_status.flags_00 & 1U;
        u8 tex_idx;
        s32 next_item;

        if (i == 3) {
            s16 row2_h = (equip->fade_wait < EGMENU_W7_EQUIP_LIST_MAX_WAIT)
                             ? (s16)((s32)equip->fade_wait - 0x30)
                             : (s16)0x2A;
            if (equip->fade_wait == EGMENU_W7_EQUIP_LIST_MAX_WAIT) {
                row2_h = 0x2A;
            }
            g_egcombat_w6_hud_glyph_table[58].dy = row2_h;
            if (row2_h <= 0) {
                break;
            }
            g_egcombat_w6_hud_glyph_table[58].v1 = (f32)row2_h * 0.015625f;
        }

        tex_idx = g_egscript_inventory_blocks[equip->slot_category][cur_item][cur_side]->tex_idx_1b;
        g_egmenu_w7_hud_tex0_item = egmenu_w7_build_item_tex0(tex_idx);
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_item,
            &g_egcombat_w6_hud_glyph_table[58],
            (i % 3) * 0x2E + 0x1E6,
            (i / 3) * 0x2E - ((s32)equip->fade_wait - 0xE1),
            (s32)equip->alpha,
            0x80U,
            3);

        if (i + 1 < 6) {
            next_item = EgScript_StepActiveSlotItemId(
                (s32)(g_egcore_party_status.flags_00 & 1U),
                (s32)equip->slot_category,
                cur_item,
                1);
            if (next_item <= cur_item) {
                break;
            }
            cur_item = next_item;
        }
    }
}

void EgMenu_RenderEquipmentMenu(EgMenuW7SubMenu *menu) {
    EgMenuW7EquipState *equip = &menu->equip;
    s32 stat_cmp[5];
    s32 elem_cmp[7];
    s32 def_cmp[7];
    s32 line_color;
    s32 i;
    u32 side;

    g_egcore_hud_overlay.category_15 = 0xFFU;
    g_egcore_hud_overlay.stat_sum_18 = (s16)g_egcore_party_status.hp_24;

    if (menu->menu_state == 1U) {
        u8 a = equip->alpha;
        equip->alpha = (a < 0x7CU) ? (u8)(a + 4U) : 0x7FU;
    } else {
        equip->slot_category = 0U;
        if (menu->menu_state != 1U) {
            u8 a = equip->alpha;
            equip->alpha = (a < 4U) ? 0U : (u8)(a - 4U);
        }
    }

    if (equip->alpha == 0U) {
        return;
    }

    EgMenu_StepEquipmentMenu(menu);

    if ((menu->menu_state == 1U) && ((g_egcore_hud_overlay.flags_2c & 2U) == 0U)) {
        const char *msg = StringTable_GetEntry(0, 7);
        EgCombat_InitTextBox(egmenu_w7_textbox_ptr(menu->text_box_3a8), 0, 0, 0x40, msg);
        egmenu_w7_play_sfx(4);
        g_egcore_hud_overlay.flags_2c |= 2U;
    }

    EgBoot_SetGsTest(0x47, 1, 0, 0, 3, 0, 0, 1, 3);
    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

    egmenu_w7_reset_gif_cursor();
    line_color = (s32)g_egcore_hud_overlay.window_tint_04;
    EgCore_EmitDmaAaLine(0x18, 0x50, 0xC6, 0x64, (s32)(equip->alpha >> 1), line_color, 2);
    EgCore_EmitDmaAaLine(0x18, 0xB8, 0xC6, 0x96, (s32)(equip->alpha >> 1), line_color, 2);
    EgCore_EmitDmaAaLine(0x1E0, 0x64, 0x94, 0x18, (s32)(equip->alpha >> 1), line_color, 2);
    EgCore_EmitDmaAaLine(0x1E0, 0x83, 0x94, 0x60, (s32)(equip->alpha >> 1), line_color, 2);
    EgCore_FlushGifPacket(0x14);

    egmenu_w7_reset_gif_cursor();
    for (i = 4; i >= 0; i--) {
        if ((u32)i != (u32)equip->slot_category) {
            egmenu_w7_draw_equip_slot_entry(menu, equip, i, 3);
        }
    }
    egmenu_w7_draw_equip_slot_entry(menu, equip, (s32)equip->slot_category, 7);

    if ((menu->menu_state == 1U) && (equip->step == 0U)) {
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[15],
            0x25C - (s32)menu->anim_x_393,
            0x52,
            (s32)equip->alpha,
            0x80U,
            3);
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[16],
            (s32)menu->anim_x_393 + 0x1B8,
            0x52,
            (s32)equip->alpha,
            0x80U,
            3);
    }

    if (equip->step != 1U) {
        u32 col = ((equip->step == 2U) && (equip->side_sel == 0U)) ? (u32)egmenu_w7_glow_alpha() : 0x80U;
        EgCore_EmitDmaTexSprite(
            &g_egcombat_w6_hud_slot_tex_pair[0],
            &g_egcombat_w6_hud_glyph_table[4],
            0x1FA,
            0xC5,
            (s32)equip->alpha,
            col,
            3);
    }

    if ((equip->step != 1U) && (equip->slot_category == 0U)) {
        u32 col = ((equip->step == 2U) && (equip->side_sel == 1U)) ? (u32)egmenu_w7_glow_alpha() : 0x80U;
        EgCore_EmitDmaTexSprite(
            &g_egcombat_w6_hud_slot_tex_pair[0],
            &g_egcombat_w6_hud_glyph_table[5],
            0x22C,
            0xC5,
            (s32)equip->alpha,
            col,
            3);
    }

    if (equip->step == 2U) {
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[15],
            (s32)equip->side_sel * 0x32 - ((s32)menu->anim_x_393 - 0x1E7),
            0xC4,
            (s32)equip->alpha,
            0x80U,
            3);
    }

    if ((menu->menu_state == 0U) && (menu->active_tab_kind_3fb != 1U)) {
        EgCombat_DrawEquipHudSlots(-1, -1, -1, -1, egmenu_w7_equip_as_u8(equip));
    } else if ((equip->step == 2U) || ((equip->step == 1U) && (equip->slot_category == 0U))) {
        EgCombat_DrawEquipHudSlots(0x40, -1, 2, 3, egmenu_w7_equip_as_u8(equip));
    } else {
        EgCombat_DrawEquipHudSlots(0x40, -1, 0x3B, 3, egmenu_w7_equip_as_u8(equip));
    }

    EgCore_FlushGifPacket(0x1C);
    EgMenu_UploadVramTextures(0x20U);

    egmenu_w7_reset_gif_cursor();
    if (egmenu_w7_step_equip_fade_wait(equip) != 0) {
        u32 cur_side = g_egcore_party_status.flags_00 & 1U;
        u8 item_id = g_egcore_party_status.equip_slots_7c[cur_side][equip->slot_category];
        if (item_id != 0xFFU) {
            u8 tex_idx = g_egscript_inventory_blocks[equip->slot_category][item_id][cur_side]->tex_idx_1b;
            g_egmenu_w7_hud_tex0_item = egmenu_w7_build_item_tex0(tex_idx);
            EgCore_EmitDmaTexSprite(
                &g_egmenu_w7_hud_tex0_item,
                &g_egcombat_w6_hud_glyph_table[58],
                0x1F4,
                0x92,
                (s32)equip->alpha,
                0x80U,
                3);
        }
        if (equip->slot_category == 0U) {
            u32 sec_side = g_egcore_party_status.flags_00 & 1U;
            u8 sec_item = g_egcore_party_status.equip_slots_7c[sec_side][5];
            if (sec_item != 0xFFU) {
                u8 tex_idx = g_egscript_inventory_blocks[0][sec_item][sec_side]->tex_idx_1b;
                g_egmenu_w7_hud_tex0_item = egmenu_w7_build_item_tex0(tex_idx);
                EgCore_EmitDmaTexSprite(
                    &g_egmenu_w7_hud_tex0_item,
                    &g_egcombat_w6_hud_glyph_table[58],
                    0x232,
                    0x92,
                    (s32)equip->alpha,
                    0x80U,
                    3);
            }
        }
    }

    if (equip->fade_wait != 0U) {
        egmenu_w7_draw_equip_item_grid(equip);
    }

    EgCore_FlushGifPacket(0x1C);

    for (i = 0; i < 5; i++) {
        stat_cmp[i] = (s32)g_egcore_party_status.stat_18[i];
    }
    for (i = 0; i < 7; i++) {
        elem_cmp[i] = (s32)g_egcore_party_status.elem_36[i];
        def_cmp[i] = (s32)g_egcore_party_status.def_48[i];
    }

    if (equip->step != 0U) {
        egmenu_w7_compute_equip_stat_comparison(equip, stat_cmp, elem_cmp, def_cmp);
    }

    egmenu_w7_reset_gif_cursor();
    for (i = 4; i >= 0; i--) {
        s32 base = (s32)g_egcore_party_status.stat_18[i];
        s16 w_base = (s16)((base * 0x4D) / EGMENU_W7_MAX_STAT_VALUE);
        s16 w_diff = (s16)(((base - stat_cmp[i]) * 0x4D) / EGMENU_W7_MAX_STAT_VALUE);
        s32 y = 0x5A + i * 0x12;

        if ((w_base < 2) && (base != 0)) {
            w_base = 2;
        }
        g_egcombat_w6_hud_glyph_table[49].dx = w_base;
        g_egcombat_w6_hud_glyph_table[60].dx = w_diff;

        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_bars,
            &g_egcombat_w6_hud_glyph_table[49],
            0x56,
            y,
            (s32)equip->alpha,
            0x80U,
            3);
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_bars,
            &g_egcombat_w6_hud_glyph_table[60],
            (s32)w_base - ((s32)w_diff - 0x56),
            y,
            (s32)equip->alpha,
            0x80U,
            3);
    }

    for (i = 6; i >= 0; i--) {
        s32 elem = (s32)g_egcore_party_status.elem_36[i];
        s16 w_elem = (s16)((elem * 0x46) / EGMENU_W7_MAX_STAT_VALUE);
        s16 w_ediff = (s16)(((elem - elem_cmp[i]) * 0x46) / EGMENU_W7_MAX_STAT_VALUE);
        s32 def = (s32)g_egcore_party_status.def_48[i];
        s16 w_def = (s16)((def * 0x46) / EGMENU_W7_MAX_STAT_VALUE);
        s16 w_ddiff = (s16)(((def - def_cmp[i]) * 0x46) / EGMENU_W7_MAX_STAT_VALUE);
        s32 y = 0xD1 + i * 0x12;

        if ((w_elem < 2) && (elem != 0)) {
            w_elem = 2;
        }
        g_egcombat_w6_hud_glyph_table[50].dx = w_elem;
        g_egcombat_w6_hud_glyph_table[61].dx = w_ediff;

        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_bars,
            &g_egcombat_w6_hud_glyph_table[50],
            0x6A - (s32)w_elem,
            y,
            (s32)equip->alpha,
            0x80U,
            3);
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_bars,
            &g_egcombat_w6_hud_glyph_table[61],
            0x6A - (s32)w_elem,
            y,
            (s32)equip->alpha,
            0x80U,
            3);

        if ((w_def < 2) && (def != 0)) {
            w_def = 2;
        }
        g_egcombat_w6_hud_glyph_table[50].dx = w_def;
        g_egcombat_w6_hud_glyph_table[61].dx = w_ddiff;

        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_bars,
            &g_egcombat_w6_hud_glyph_table[50],
            0x8C,
            y,
            (s32)equip->alpha,
            0x80U,
            3);
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_bars,
            &g_egcombat_w6_hud_glyph_table[61],
            (s32)w_def - ((s32)w_ddiff - 0x8C),
            y,
            (s32)equip->alpha,
            0x80U,
            3);
    }

    EgCore_FlushGifPacket(0x1C);

    egmenu_w7_reset_gif_cursor();
    EgCore_BeginGifTexPacket(&g_egmenu_w7_hud_tex0_digits);
    for (i = 4; i >= 0; i--) {
        EgCore_EmitDmaBoxOutline(
            egmenu_w7_glyph_as_box(&g_egcombat_w6_hud_glyph_table[34 + i]),
            0x26,
            0x54 + i * 0x12,
            (s32)equip->alpha,
            0x6C,
            3);
    }
    EgCore_EmitDmaBoxOutline(
        egmenu_w7_glyph_as_box(&g_egcombat_w6_hud_glyph_table[40]),
        0x20,
        0xBB,
        (s32)equip->alpha,
        0x6C,
        3);
    EgCore_EmitDmaBoxOutline(
        egmenu_w7_glyph_as_box(&g_egcombat_w6_hud_glyph_table[41]),
        0xB4,
        0xBB,
        (s32)equip->alpha,
        0x6C,
        3);
    EgCore_FlushGifPacket(0x1C);

    egmenu_w7_reset_gif_cursor();
    for (i = 6; i >= 0; i--) {
        s32 alpha = (s32)equip->alpha;

        if ((equip->step != 0U) && (equip->slot_category < 4U)) {
            u32 cur_side = g_egcore_party_status.flags_00 & 1U;
            EgMenuW7InventoryItem *item = g_egscript_inventory_blocks[equip->slot_category][equip->item_index][cur_side];
            u16 bits = (equip->slot_category == 0U) ? item->elem_flags_44 : item->bonus_42;
            if (((s32)bits >> (0xE - i)) & 1) {
                alpha += egmenu_w7_glow_alpha();
            }
        }

        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[42 + i],
            0x72,
            i * 0x12 + 0xCC,
            alpha,
            0x80U,
            3);
    }
    EgCore_FlushGifPacket(0x1C);

    egmenu_w7_reset_gif_cursor();
    EgCore_BeginGifTexPacket(&g_egmenu_w7_hud_tex0_digits);
    for (i = 0; i < 5; i++) {
        egmenu_w7_draw_equip_stat_value(
            stat_cmp[i],
            (s32)g_egcore_party_status.stat_18[i],
            0x9A,
            0x56 + i * 0x12,
            equip->alpha);
    }
    for (i = 0; i < 7; i++) {
        egmenu_w7_draw_equip_stat_value(
            elem_cmp[i],
            (s32)g_egcore_party_status.elem_36[i],
            0x04,
            0xCF + i * 0x12,
            equip->alpha);
    }
    for (i = 0; i < 7; i++) {
        egmenu_w7_draw_equip_stat_value(
            def_cmp[i],
            (s32)g_egcore_party_status.def_48[i],
            0x9A,
            0xCF + i * 0x12,
            equip->alpha);
    }
    EgCore_FlushGifPacket(0x10);

    side = g_egcore_party_status.flags_00 & 1U;
    if (equip->step != 0U) {
        const char *name = g_egscript_inventory_blocks[equip->slot_category][equip->item_index][side]->name_58;
        EgCore_DrawFormattedText(name, 0x1DC, 0x66, (s32)equip->alpha, 4, 0x40, 1);
    } else {
        u8 eq_id = g_egcore_party_status.equip_slots_7c[side][equip->slot_category];
        const char *name = g_egscript_inventory_blocks[equip->slot_category][eq_id][side]->name_58;
        EgCore_DrawFormattedText(name, 0x1DC, 0x66, (s32)equip->alpha, 4, 0x40, 0);
    }
}

static void egmenu_w7_update_status_popup_input(EgMenuW7SubMenu *menu, EgMenuW7StatusState *status) {
    const EgMenuW7PadInput *pad = &g_egcombat_color_slots[0];

    if (pad->btn_confirm == 1U) {
        menu->repeat_state = 1U;
    }
    if ((menu->repeat_state == 1U) && (pad->btn_confirm == 0U)) {
        s32 str_idx;
        menu->repeat_state = 0U;
        if (status->selected_slot == 0x21U) {
            return;
        }
        str_idx = (status->selected_slot == 5U) ? 0x28 : 0x20;
        EgCombat_InitTextBox(
            egmenu_w7_textbox_ptr(menu->text_box_398),
            0,
            0,
            0x40,
            StringTable_GetEntry(0, str_idx));
        egmenu_w7_play_sfx(4);
        return;
    }

    if (pad->btn_cancel == 1U) {
        menu->repeat_state = 4U;
    }
    if ((menu->repeat_state == 4U) && (pad->btn_cancel == 0U)) {
        menu->repeat_state = 0U;
        status->text_box.state = 3U;
        egmenu_w7_play_sfx(4);
        return;
    }

    if (pad->btn_cross == 1U) {
        menu->repeat_state = 3U;
    }
    if ((menu->repeat_state == 3U) && (pad->btn_cross == 0U)) {
        menu->repeat_state = 0U;
        if (status->selected_slot == 5U) {
            EgScript_UpdateEquipDurability((s32)status->tab_1a, 5, 0);
            status->text_box.state = 3U;
            if (EgScript_ConsumeSlotActionCharge((s32)(g_egcore_party_status.flags_00 & 1U), 8, 5) == 0) {
                status->count_1b = (u8)(status->count_1b - 1U);
                if (status->count_1b != 0U) {
                    s32 next = EgScript_StepActiveSlotItemId(
                        (s32)(g_egcore_party_status.flags_00 & 1U),
                        8,
                        (s32)status->selected_slot,
                        0);
                    if ((next < (s32)status->selected_slot) && (status->scroll_1c != 0U)) {
                        status->scroll_1c = (u8)(status->scroll_1c - 1U);
                    }
                    status->selected_slot = (u8)next;
                }
            }
            egmenu_w7_play_sfx(4);
            return;
        }

        if (status->selected_slot == 0x21U) {
            if (status->tab_1a == 0U) {
                EgScript_ConsumeSlotActionCharge((s32)(g_egcore_party_status.flags_00 & 1U), 8, 0x21);
                menu->equip_394 = 3U;
                menu->menu_state = 0xEU;
                Memory_ZeroWords(egmenu_w7_textbox_words(&status->text_box), 4U);
                g_egcore_hud_overlay.lock_id_2a = g_egequip_locked_target_id;
                g_egcore_hud_overlay.lock_byte_29 = g_egequip_reward_table;
                g_egcombat_prev_menu_state = 0x1E;
                EgScript_InitOverlayState(1);
            }
            status->text_box.state = 3U;
            egmenu_w7_play_sfx(4);
            return;
        }

        if ((status->stats_1e[status->tab_1a] == 0xC8) || (status->diff_1d == 0U)) {
            if (status->diff_1d != 0U) {
                egmenu_w7_play_sfx(3);
                return;
            }
            {
                u32 side = g_egcore_party_status.flags_00 & 1U;
                s32 i;
                for (i = 0; i < 5; i++) {
                    g_egcore_party_status.base_stats[i][side] = (u16)status->stats_1e[i];
                }
                EgAnim_RecalcPartyEquipStats();
                if (EgScript_ConsumeSlotActionCharge((s32)(g_egcore_party_status.flags_00 & 1U), 8, (s32)status->selected_slot) == 0) {
                    status->count_1b = (u8)(status->count_1b - 1U);
                    if (status->count_1b != 0U) {
                        s32 next = EgScript_StepActiveSlotItemId(
                            (s32)(g_egcore_party_status.flags_00 & 1U),
                            8,
                            (s32)status->selected_slot,
                            0);
                        if ((next < (s32)status->selected_slot) && (status->scroll_1c != 0U)) {
                            status->scroll_1c = (u8)(status->scroll_1c - 1U);
                        }
                        status->selected_slot = (u8)next;
                    }
                }
                status->text_box.state = 3U;
                egmenu_w7_play_sfx(4);
                return;
            }
        }

        status->stats_1e[status->tab_1a] = (s16)(status->stats_1e[status->tab_1a] + 1);
        status->diff_1d = (u8)(status->diff_1d - 1U);
        egmenu_w7_play_sfx(0);
        return;
    }

    if (status->selected_slot == 0x21U) {
        if (egmenu_w7_pad_repeat_pressed(pad->dir_left) || egmenu_w7_pad_repeat_pressed(pad->dir_right)) {
            status->tab_1a = (status->tab_1a < 1U) ? 1U : 0U;
            egmenu_w7_play_sfx(0);
        }
        return;
    }

    if (egmenu_w7_pad_repeat_pressed(pad->dir_up)) {
        if ((status->selected_slot == 5U) && (status->diff_1d == 1U)) {
            egmenu_w7_play_sfx(3);
            return;
        }
        egmenu_w7_play_sfx(0);
        {
            s32 next_tab = (s32)status->tab_1a + 4;
            do {
                next_tab = next_tab % 5;
                status->tab_1a = (u8)next_tab;
                if (status->selected_slot != 5U) {
                    break;
                }
                if (status->stats_1e[next_tab] != 0) {
                    break;
                }
                next_tab = (s32)status->tab_1a + 4;
            } while (1);
        }
        return;
    }

    if (egmenu_w7_pad_repeat_pressed(pad->dir_down)) {
        if ((status->selected_slot == 5U) && (status->diff_1d == 1U)) {
            egmenu_w7_play_sfx(3);
            return;
        }
        egmenu_w7_play_sfx(0);
        {
            s32 next_tab = (s32)status->tab_1a + 1;
            do {
                next_tab = next_tab % 5;
                status->tab_1a = (u8)next_tab;
                if (status->selected_slot != 5U) {
                    break;
                }
                if (status->stats_1e[next_tab] != 0) {
                    break;
                }
                next_tab = (s32)status->tab_1a + 1;
            } while (1);
        }
        return;
    }

    if (status->selected_slot == 5U) {
        return;
    }

    if (egmenu_w7_pad_repeat_pressed(pad->dir_left)) {
        u32 side = g_egcore_party_status.flags_00 & 1U;
        if ((s32)g_egcore_party_status.base_stats[status->tab_1a][side] < (s32)status->stats_1e[status->tab_1a]) {
            status->stats_1e[status->tab_1a] = (s16)(status->stats_1e[status->tab_1a] - 1);
            status->diff_1d = (u8)(status->diff_1d + 1U);
            egmenu_w7_play_sfx(0);
        } else {
            egmenu_w7_play_sfx(3);
        }
        return;
    }

    if (egmenu_w7_pad_repeat_pressed(pad->dir_right)) {
        if ((status->stats_1e[status->tab_1a] == 0xC8) || (status->diff_1d == 0U)) {
            if (status->diff_1d == 1U) {
                egmenu_w7_play_sfx(3);
            }
            return;
        }
        status->stats_1e[status->tab_1a] = (s16)(status->stats_1e[status->tab_1a] + 1);
        status->diff_1d = (u8)(status->diff_1d - 1U);
        egmenu_w7_play_sfx(0);
    }
}

void EgMenu_UpdateStatusMenuInput(EgMenuW7SubMenu *menu) {
    EgMenuW7StatusState *status = &menu->status;
    const EgMenuW7PadInput *pad = &g_egcombat_color_slots[0];

    if (menu->menu_state != 2U) {
        return;
    }
    if ((egmenu_w7_textbox_ptr(menu->text_box_398)->state & 1U) != 0U) {
        return;
    }
    if ((egmenu_w7_textbox_ptr(menu->text_box_3a8)->state & 1U) != 0U) {
        return;
    }
    if ((status->text_box.state & 1U) != 0U) {
        return;
    }

    if ((egmenu_w7_textbox_ptr(menu->text_box_398)->state != 0U) ||
        (egmenu_w7_textbox_ptr(menu->text_box_3a8)->state != 0U)) {
        if ((pad->btn_confirm == 1U) || (pad->btn_cross == 1U) || (pad->btn_cancel == 1U)) {
            menu->repeat_state = 5U;
        }
        if ((menu->repeat_state != 5U) || (egmenu_w7_pad_confirm_cross_cancel_mask(pad) != 0U)) {
            return;
        }
        menu->repeat_state = 0U;
        if (egmenu_w7_textbox_ptr(menu->text_box_3a8)->state != 0U) {
            egmenu_w7_textbox_ptr(menu->text_box_3a8)->state = 3U;
        } else {
            egmenu_w7_textbox_ptr(menu->text_box_398)->state = 3U;
        }
        egmenu_w7_play_sfx(4);
        return;
    }

    if (status->text_box.state != 0U) {
        egmenu_w7_update_status_popup_input(menu, status);
        return;
    }

    if (egmenu_w7_pad_repeat_pressed(pad->btn_cancel)) {
        menu->menu_state = 0U;
        menu->repeat_state = 0U;
        status->selected_slot = (u8)PackedLookup_FindFirstActive(
            (s32)(g_egcore_party_status.flags_00 & 1U),
            8);
        status->scroll_1c = 0U;
        egmenu_w7_play_sfx(2);
        return;
    }

    if (status->count_1b == 0U) {
        return;
    }

    if (egmenu_w7_pad_repeat_pressed(pad->btn_square)) {
        if (status->selected_slot >= 5U) {
            egmenu_w7_play_sfx(3);
            return;
        }
        {
            u32 side = g_egcore_party_status.flags_00 & 1U;
            if (g_egcore_hud_overlay.active_slot_11[side] == status->selected_slot) {
                g_egcore_hud_overlay.active_slot_11[side] = 0xFFU;
            } else {
                g_egcore_hud_overlay.active_slot_11[side] = status->selected_slot;
                EgMenu_UploadVramTextures(0x20U);
                EgScript_DrawSlotItemIcons((u32)status->selected_slot);
            }
            egmenu_w7_play_sfx(1);
        }
        return;
    }

    if (egmenu_w7_pad_repeat_pressed(pad->btn_cross)) {
        u8 slot = status->selected_slot;
        if ((u32)(slot - 0xAU) < 2U) {
            EgCombat_InitTextBox(
                egmenu_w7_textbox_ptr(menu->text_box_398),
                0,
                0,
                0x40,
                StringTable_GetEntry(0, 0x2A));
            egmenu_w7_play_sfx(4);
            return;
        }
        if ((slot == 0x21U) && (menu->panel_lit_flag_390 == 0U)) {
            EgCombat_InitTextBox(
                egmenu_w7_textbox_ptr(menu->text_box_398),
                0,
                0,
                0x40,
                StringTable_GetEntry(0, 0x2A));
            egmenu_w7_play_sfx(4);
            return;
        }
        if ((slot == 5U) || (slot == 8U) || (slot == 9U) || (slot == 0x21U)) {
            status->text_box.pos_x = 0;
            status->text_box.state = 1U;
            status->text_box.pos_y = 0;
            status->text_box.text_alpha = 0U;
            status->text_box.text = StringTable_GetEntry(0, -1);
            status->text_box.target_width = (slot == 0x21U) ? 0x190 : 0x136;
            status->text_box.target_height = 0xB0U;

            if (slot == 0x21U) {
                status->tab_1a = 1U;
                egmenu_w7_play_sfx(4);
                return;
            }
            if (slot == 5U) {
                s32 i;
                status->tab_1a = 5U;
                status->diff_1d = 0U;
                for (i = 4; i >= 0; i--) {
                    s32 val = EgScript_UpdateEquipDurability(i, 0, 0);
                    status->stats_1e[i] = (s16)val;
                    if ((s16)val != 0) {
                        u32 side = g_egcore_party_status.flags_00 & 1U;
                        u8 eq_id = g_egcore_party_status.equip_slots_7c[side][i];
                        EgMenuW7InventoryItem *eq_item = g_egscript_inventory_blocks[i][eq_id][side];
                        if ((s32)(s16)val != (s32)eq_item->rank_1c) {
                            status->tab_1a = (u8)i;
                            status->diff_1d = (u8)(status->diff_1d + 1U);
                        } else {
                            status->stats_1e[i] = 0;
                        }
                    }
                }
                if (status->tab_1a == 5U) {
                    status->text_box.state = 0U;
                    egmenu_w7_play_sfx(3);
                } else {
                    egmenu_w7_play_sfx(4);
                }
                return;
            }

            {
                u32 side = g_egcore_party_status.flags_00 & 1U;
                s32 i;
                status->tab_1a = 0U;
                status->diff_1d = (u8)((10 - (s32)slot) * 5);
                for (i = 0; i < 5; i++) {
                    status->stats_1e[i] = (s16)g_egcore_party_status.base_stats[i][side];
                }
                egmenu_w7_play_sfx(4);
                return;
            }
        }

        if (g_egscript_inventory_blocks[8][slot][0]->lock_flag_25 == 0U) {
            if (EgScript_ConsumeSlotActionCharge((s32)(g_egcore_party_status.flags_00 & 1U), 8, (s32)slot) != 0) {
                return;
            }
            status->count_1b = (u8)(status->count_1b - 1U);
            if (status->count_1b == 0U) {
                return;
            }
            {
                s32 next = EgScript_StepActiveSlotItemId(
                    (s32)(g_egcore_party_status.flags_00 & 1U),
                    8,
                    (s32)status->selected_slot,
                    0);
                if (next < (s32)status->selected_slot) {
                    if (status->scroll_1c != 0U) {
                        status->scroll_1c = (u8)(status->scroll_1c - 1U);
                    }
                } else {
                    next = EgScript_StepActiveSlotItemId(
                        (s32)(g_egcore_party_status.flags_00 & 1U),
                        8,
                        (s32)status->selected_slot,
                        1);
                }
                status->selected_slot = (u8)next;
            }
            return;
        }
        egmenu_w7_play_sfx(3);
    }

    if (egmenu_w7_pad_repeat_pressed(pad->btn_confirm)) {
        u8 slot = status->selected_slot;
        EgMenuW7InventoryItem *item = g_egscript_inventory_blocks[8][slot][0];
        EgCombat_InitTextBox(egmenu_w7_textbox_ptr(menu->text_box_398), 0, 0, 0x40, item->desc_5c);
        egmenu_w7_play_sfx(4);
        return;
    }

    if (egmenu_w7_pad_repeat_pressed(pad->dir_up)) {
        s32 next = EgScript_StepActiveSlotItemId(
            (s32)(g_egcore_party_status.flags_00 & 1U),
            8,
            (s32)status->selected_slot,
            0);
        if (next < (s32)status->selected_slot) {
            if (status->scroll_1c != 0U) {
                status->scroll_1c = (u8)(status->scroll_1c - 1U);
            }
        } else {
            status->scroll_1c = (status->count_1b < 7U) ? (u8)(status->count_1b - 1U) : 6U;
        }
        status->selected_slot = (u8)next;
        egmenu_w7_play_sfx(0);
        return;
    }

    if (egmenu_w7_pad_repeat_pressed(pad->dir_down)) {
        s32 next = EgScript_StepActiveSlotItemId(
            (s32)(g_egcore_party_status.flags_00 & 1U),
            8,
            (s32)status->selected_slot,
            1);
        if ((s32)status->selected_slot < next) {
            if (status->scroll_1c < 6U) {
                status->scroll_1c = (u8)(status->scroll_1c + 1U);
            }
        } else {
            status->scroll_1c = 0U;
        }
        status->selected_slot = (u8)next;
        egmenu_w7_play_sfx(0);
    }
}

void EgMenu_RenderStatusMenu(EgMenuW7SubMenu *menu) {
    EgMenuW7StatusState *status = &menu->status;
    s32 i;
    s32 row;
    u32 side;

    EgMenu_UpdateStatusMenuInput(menu);

    if (menu->menu_state == 2U) {
        u8 a = status->alpha;
        status->alpha = (a < 0x7CU) ? (u8)(a + 4U) : 0x7FU;
    } else {
        u8 a = status->alpha;
        status->alpha = (a < 4U) ? 0U : (u8)(a - 4U);
    }

    if (status->alpha == 0U) {
        return;
    }

    if ((menu->menu_state == 2U) && ((g_egcore_hud_overlay.flags_2c & 4U) == 0U)) {
        const char *msg = StringTable_GetEntry(0, 8);
        EgCombat_InitTextBox(egmenu_w7_textbox_ptr(menu->text_box_3a8), 0, 0, 0x40, msg);
        egmenu_w7_play_sfx(4);
        g_egcore_hud_overlay.flags_2c |= 4U;
    }

    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

    egmenu_w7_reset_gif_cursor();
    EgCore_EmitDmaAaLine(0x18, 0x50, 0xD4, 0xFE, (s32)(status->alpha >> 1), (s32)g_egcore_hud_overlay.window_tint_04, 2);
    EgCore_FlushGifPacket(0x14);

    egmenu_w7_reset_gif_cursor();
    g_egcombat_w6_hud_glyph_table[58].dy = 0x2A;
    g_egcombat_w6_hud_glyph_table[58].v1 = 0.65625f;

    if (status->count_1b != 0U) {
        EgMenu_UploadVramTextures(0x20U);

        {
            u8 tex_idx = g_egscript_inventory_blocks[8][status->selected_slot][0]->tex_idx_1b;
            g_egmenu_w7_hud_tex0_item = egmenu_w7_build_item_tex0(tex_idx);
        }

        if (status->text_box.state != 0U) {
            EgCore_EmitDmaTexSprite(
                &g_egmenu_w7_hud_tex0_base,
                &g_egcombat_w6_hud_glyph_table[19],
                0x66,
                0x5D,
                (s32)status->alpha,
                0x7FU,
                3);
            EgCore_EmitDmaTexSprite(
                &g_egmenu_w7_hud_tex0_base,
                &g_egcombat_w6_hud_glyph_table[20],
                0x66,
                0x79,
                (s32)status->alpha,
                0x7FU,
                3);
        } else {
            EgCore_EmitDmaTexSprite(
                &g_egmenu_w7_hud_tex0_base,
                &g_egcombat_w6_hud_glyph_table[19],
                0x66,
                0x5D - (s32)menu->anim_x_393,
                (s32)status->alpha,
                0x7FU,
                3);
            EgCore_EmitDmaTexSprite(
                &g_egmenu_w7_hud_tex0_base,
                &g_egcombat_w6_hud_glyph_table[20],
                0x66,
                (s32)menu->anim_x_393 + 0x79,
                (s32)status->alpha,
                0x7FU,
                3);
        }

        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_item,
            &g_egcombat_w6_hud_glyph_table[58],
            0x66,
            0x56,
            (s32)status->alpha,
            0x7FU,
            4);
    }

    if ((menu->menu_state == 0U) && (menu->active_tab_kind_3fb != 2U)) {
        EgCombat_DrawEquipHudSlots(-1, -1, -1, -1, egmenu_w7_status_as_u8(status));
    } else if ((menu->menu_state == 2U) && (status->count_1b != 0U)) {
        if (status->text_box.state == 0U) {
            EgCore_EmitDmaTexSprite(
                &g_egmenu_w7_hud_tex0_base,
                &g_egcombat_w6_hud_glyph_table[15],
                0x18 - (s32)menu->anim_x_393,
                (s32)status->scroll_1c * 0x18 + 0x94,
                (s32)status->alpha,
                0x7FU,
                3);
        }

        if (g_egscript_inventory_blocks[8][status->selected_slot][0]->lock_flag_25 != 0U) {
            EgCombat_DrawEquipHudSlots(0, -1, 2, 3, egmenu_w7_status_as_u8(status));
        } else if (status->selected_slot >= 5U) {
            EgCombat_DrawEquipHudSlots(0, -1, 2, 3, egmenu_w7_status_as_u8(status));
        } else {
            u32 cur_side = g_egcore_party_status.flags_00 & 1U;
            s32 hud_b = (g_egcore_hud_overlay.active_slot_11[cur_side] == status->selected_slot) ? 0x41 : 1;
            EgCombat_DrawEquipHudSlots(0, hud_b, 2, 3, egmenu_w7_status_as_u8(status));
        }
    } else {
        s32 hud_a = (status->text_box.state == 0U) ? -1 : ((status->selected_slot == 0x21U) ? -1 : 0);
        if (hud_a == -1) {
            EgCombat_DrawEquipHudSlots(-1, -1, -1, 3, egmenu_w7_status_as_u8(status));
        } else {
            EgCombat_DrawEquipHudSlots(0, -1, 2, 3, egmenu_w7_status_as_u8(status));
        }
    }

    EgCore_FlushGifPacket(0x1C);

    if (status->count_1b == 0U) {
        if (status->text_box.state != 0U) {
            EgCombat_UpdateAndDrawTextBox(&status->text_box, 2);
        }
        return;
    }

    EgCore_BeginGifTexPacket(&g_egmenu_w7_hud_tex0_digits);

    {
        s32 cur_item = (s32)status->selected_slot;
        s32 sel_row = (s32)status->scroll_1c;

        if ((status->count_1b >= 2U) && (sel_row != 0)) {
            for (row = sel_row - 1; row >= 0; row--) {
                u32 cur_side = g_egcore_party_status.flags_00 & 1U;
                s32 qty;
                EgMenuW7InventoryItem *item;
                s32 z_val;

                cur_item = EgScript_StepActiveSlotItemId((s32)cur_side, 8, cur_item, 0);
                qty = EgAi_UpdateSlotEntryCount((cur_item * 10) + (s32)cur_side + 0x1F40, 0, 2);
                item = g_egscript_inventory_blocks[8][cur_item][cur_side];
                z_val = (item->lock_flag_25 != 0U) ? ((s32)status->alpha / 3U) : (s32)status->alpha;
                EgCore_DrawDigitString(qty, 0, 0xA8, row * 0x18 + 0x92, z_val, 3);
            }
        }

        if (status->count_1b == 1U) {
            status->scroll_1c = 0U;
        }

        side = g_egcore_party_status.flags_00 & 1U;
        {
            s32 qty = EgAi_UpdateSlotEntryCount(((s32)status->selected_slot * 10) + (s32)side + 0x1F40, 0, 2);
            EgCore_DrawDigitString(
                qty,
                0,
                0xA8,
                (s32)status->scroll_1c * 0x18 + 0x92,
                (s32)status->alpha,
                3);
        }

        if ((status->count_1b >= 2U) && (status->scroll_1c < 6U)) {
            s32 fwd_item = (s32)status->selected_slot;
            for (row = (s32)status->scroll_1c + 1; row < 7; row++) {
                u32 cur_side = g_egcore_party_status.flags_00 & 1U;
                s32 next_item = EgScript_StepActiveSlotItemId((s32)cur_side, 8, fwd_item, 1);
                s32 qty;
                EgMenuW7InventoryItem *item;
                s32 z_val;

                if (next_item <= (s32)status->selected_slot) {
                    break;
                }
                fwd_item = next_item;
                qty = EgAi_UpdateSlotEntryCount((fwd_item * 10) + (s32)cur_side + 0x1F40, 0, 2);
                item = g_egscript_inventory_blocks[8][fwd_item][cur_side];
                z_val = (item->lock_flag_25 != 0U) ? ((s32)status->alpha / 3U) : (s32)status->alpha;
                EgCore_DrawDigitString(qty, 0, 0xA8, row * 0x18 + 0x92, z_val, 3);
            }
        }
    }

    EgCore_FlushGifPacket(0x10);

    {
        s32 cur_item = (s32)status->selected_slot;
        s32 sel_row = (s32)status->scroll_1c;

        if ((status->count_1b >= 2U) && (sel_row != 0)) {
            for (row = sel_row - 1; row >= 0; row--) {
                u32 cur_side = g_egcore_party_status.flags_00 & 1U;
                EgMenuW7InventoryItem *item;
                s32 z_val;

                cur_item = EgScript_StepActiveSlotItemId((s32)cur_side, 8, cur_item, 0);
                item = g_egscript_inventory_blocks[8][cur_item][cur_side];
                z_val = (item->lock_flag_25 != 0U) ? ((s32)status->alpha / 3U) : (s32)status->alpha;
                EgCore_DrawFormattedText(item->name_58, 0x32, row * 0x18 + 0x90, z_val, 3, 0x40, 0);
            }
        }

        if (status->count_1b == 1U) {
            status->scroll_1c = 0U;
        }

        {
            EgMenuW7InventoryItem *sel_item = g_egscript_inventory_blocks[8][status->selected_slot][0];
            s32 glow = (menu->menu_state == 2U) ? 1 : 0;
            EgCore_DrawFormattedText(
                sel_item->name_58,
                0x32,
                (s32)status->scroll_1c * 0x18 + 0x90,
                (s32)status->alpha,
                3,
                0x40,
                glow);
        }

        if ((status->count_1b >= 2U) && (status->scroll_1c < 6U)) {
            s32 fwd_item = (s32)status->selected_slot;
            for (row = (s32)status->scroll_1c + 1; row < 7; row++) {
                EgMenuW7InventoryItem *item;
                s32 z_val;
                s32 next_item = EgScript_StepActiveSlotItemId(
                    (s32)(g_egcore_party_status.flags_00 & 1U),
                    8,
                    fwd_item,
                    1);
                if (next_item <= (s32)status->selected_slot) {
                    break;
                }
                fwd_item = next_item;
                item = g_egscript_inventory_blocks[8][fwd_item][0];
                z_val = (item->lock_flag_25 != 0U) ? ((s32)status->alpha / 3U) : (s32)status->alpha;
                EgCore_DrawFormattedText(item->name_58, 0x32, row * 0x18 + 0x90, z_val, 3, 0x40, 0);
            }
        }
    }

    if (status->text_box.state != 0U) {
        EgCombat_UpdateAndDrawTextBox(&status->text_box, 2);
    }

    if (status->text_box.state != 2U) {
        return;
    }

    egmenu_w7_reset_gif_cursor();
    if (status->selected_slot == 5U) {
        char fmt_buf[64];
        s32 y_pos = 0xFC;

        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[15],
            0xA5 - (s32)menu->anim_x_393,
            (s32)status->tab_1a * 0x1B + 0x93,
            0x7F,
            (u32)status->alpha,
            0x1D4C0);
        EgCore_FlushGifPacket(0x1C);

        for (i = 4; i >= 0; i--) {
            if (status->stats_1e[i] == 0) {
                u32 cur_side = g_egcore_party_status.flags_00 & 1U;
                u8 eq_id = g_egcore_party_status.equip_slots_7c[cur_side][i];
                const char *name = g_egscript_inventory_blocks[i][eq_id][cur_side]->name_58;
                s32 glow = ((u32)i == (u32)status->tab_1a) ? 1 : 0;
                EgCore_DrawFormattedText(name, 0xB9, y_pos, 0x7F, 0x1D4C0, 0x40, glow);
            } else {
                u32 cur_side = g_egcore_party_status.flags_00 & 1U;
                u8 eq_id = g_egcore_party_status.equip_slots_7c[cur_side][i];
                if (EgScript_GetOrSetSlotBrokenFlag(i, (s32)eq_id, 2) != 0 || EgScript_UpdateEquipDurability(i, 0, 0) != 0) {
                    u32 side_now = g_egcore_party_status.flags_00 & 1U;
                    u8 eq_now = g_egcore_party_status.equip_slots_7c[side_now][i];
                    const char *name = g_egscript_inventory_blocks[i][eq_now][side_now]->name_58;
                    sprintf(fmt_buf, g_egmenu_w7_str_fmt_equip_val, name);
                    EgCore_DrawFormattedText(fmt_buf, 0xB9, y_pos, 0x7F, 0x1D4C0, 0x40, 0);
                }
            }
            y_pos -= 0x1B;
        }
        return;
    }

    if (status->selected_slot == 0x21U) {
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[15],
            (s32)status->tab_1a * 0x7E - ((s32)menu->anim_x_393 - 0xD2),
            0x113,
            0x7F,
            (u32)status->alpha,
            0x1D4C0);
        EgCore_FlushGifPacket(0x1C);

        EgCore_DrawFormattedText(g_egmenu_w7_str_status_title, 0x87, 0x90, 0x7F, 0x1D4C0, 0x80, 0);
        if (status->tab_1a != 0U) {
            EgCore_DrawFormattedText(g_egmenu_w7_str_yes_active, 0xE7, 0x10E, 0x7F, 0x1D4C0, 0x80, 0);
            EgCore_DrawFormattedText(g_egmenu_w7_str_no_inactive, 0x165, 0x10E, 0x7F, 0x1D4C0, 0x80, 1);
        } else {
            EgCore_DrawFormattedText(g_egmenu_w7_str_yes_inactive, 0xE7, 0x10E, 0x7F, 0x1D4C0, 0x80, 1);
            EgCore_DrawFormattedText(g_egmenu_w7_str_no_active, 0x165, 0x10E, 0x7F, 0x1D4C0, 0x80, 0);
        }
        return;
    }

    EgCore_EmitDmaTexSprite(
        &g_egmenu_w7_hud_tex0_base,
        &g_egcombat_w6_hud_glyph_table[15],
        0xA5 - (s32)menu->anim_x_393,
        (s32)status->tab_1a * 0x1B + 0x93,
        0x7F,
        (u32)status->alpha,
        0x1D4C0);

    if (status->stats_1e[0] != 0) {
        s32 v = (s32)status->stats_1e[0];
        s32 col = (((v * 0xC5) / 200) << 16) | ((v * 0x3D) / 200);
        EgCore_EmitDmaShadedColorRect(0xE6, 0x9A, 0xC8, 2, 0x60, 0x80, 0x80, col, col, 0x1D4C0);
    }
    if (status->stats_1e[1] != 0) {
        s32 v = (s32)status->stats_1e[1];
        s32 col = (((v * 0xFD) / 200) << 16) | (((v * 0xED) / 200) << 8);
        EgCore_EmitDmaShadedColorRect(0xE6, 0xB5, 0xC8, 2, 0x60, 0x80, 0x80, col, col, 0x1D4C0);
    }
    if (status->stats_1e[2] != 0) {
        s32 v = (s32)status->stats_1e[2];
        s32 col = (((v * 0x93) / 200) << 8) | (v / 5);
        EgCore_EmitDmaShadedColorRect(0xE6, 0xD0, 0xC8, 2, 0x60, 0x80, 0x80, col, col, 0x1D4C0);
    }
    if (status->stats_1e[3] != 0) {
        s32 v = (s32)status->stats_1e[3];
        s32 col = (((v * 0xA2) / 200) << 8) | ((v * 0xCA) / 200);
        EgCore_EmitDmaShadedColorRect(0xE6, 0xEB, 0xC8, 2, 0x60, 0x80, 0x80, col, col, 0x1D4C0);
    }
    if (status->stats_1e[4] != 0) {
        s32 v4 = (s32)status->stats_1e[4];
        s32 v3 = (s32)status->stats_1e[3];
        s32 col = (((v4 * 0x66) / 200) << 16) | (((v3 * 0x49) / 200) << 8) | ((v3 * 0x8A) / 200);
        EgCore_EmitDmaShadedColorRect(0xE6, 0x106, 0xC8, 2, 0x60, 0x80, 0x80, col, col, 0x1D4C0);
    }

    EgCore_FlushGifPacket(0x24);
    EgCore_BeginGifTexPacket(&g_egmenu_w7_hud_tex0_digits);

    side = g_egcore_party_status.flags_00 & 1U;
    for (i = 0; i < 5; i++) {
        s32 val = (s32)status->stats_1e[i];
        s32 base = (s32)(s16)g_egcore_party_status.base_stats[i][side];
        s32 flag = (val != base) ? 0x24 : 4;
        EgCore_DrawDigitString(val, flag, 0x195, 0x93 + i * 0x1B, 0x7F, 0x1D4C0);
    }
    EgCore_DrawDigitString((s32)status->diff_1d, 4, 0x195, 0x11A, 0x7F, 0x1D4C0);
    EgCore_FlushGifPacket(0x10);

    EgCore_DrawFormattedText(g_egmenu_w7_str_stat_0, 0xB9, 0x90, 0x7F, 0x1D4C0, 0x80, (status->tab_1a == 0U) ? 1 : 0);
    EgCore_DrawFormattedText(g_egmenu_w7_str_stat_1, 0xB9, 0xAB, 0x7F, 0x1D4C0, 0x80, (status->tab_1a == 1U) ? 1 : 0);
    EgCore_DrawFormattedText(g_egmenu_w7_str_stat_2, 0xB9, 0xC6, 0x7F, 0x1D4C0, 0x80, (status->tab_1a == 2U) ? 1 : 0);
    EgCore_DrawFormattedText(g_egmenu_w7_str_stat_3, 0xB9, 0xE1, 0x7F, 0x1D4C0, 0x80, (status->tab_1a == 3U) ? 1 : 0);
    EgCore_DrawFormattedText(g_egmenu_w7_str_stat_4, 0xB9, 0xFC, 0x7F, 0x1D4C0, 0x80, (status->tab_1a == 4U) ? 1 : 0);
    EgCore_DrawFormattedText(g_egmenu_w7_str_stat_confirm, 0x177, 0x119, 0x7F, 0x1D4C0, 0x80, 0);
}
