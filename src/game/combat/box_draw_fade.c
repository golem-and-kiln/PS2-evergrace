#include "common.h"
#include "combat/box_draw_fade.h"

void EgCombat_InitTextBox(EgCombatW7TextBoxState *box, s32 pos_x, s32 pos_y, s32 text_alpha, const char *text) {
    const char *cursor;
    s32 line_width;
    s32 max_width;
    u8 ch;
    s8 sch;
    u8 cur_h;
    s32 extra;
    s32 num;
    u8 c;
    s8 sc;

    box->state = (u8)(box->state + 1U);
    box->text_alpha = (u8)text_alpha;
    box->pos_x = (s16)pos_x;
    box->pos_y = (s16)pos_y;
    box->target_height = 0x28U;
    box->text = text;
    box->target_width = 0;

    line_width = 0x1C;
    max_width = 0;
    cursor = text;

    while (*cursor != '\0') {
        ch = (u8)*cursor;
        sch = (s8)ch;
        if (sch == 0x2F) {
            cur_h = box->target_height;
            if (cur_h < 0xEEU) {
                box->target_height = (u8)(cur_h + 0x12U);
            } else {
                box->target_height = (u8)(cur_h + 0xFFU);
            }
            if ((s16)max_width < line_width) {
                box->target_width = (s16)line_width;
                max_width = (s16)line_width;
            }
            line_width = 0x1C;
            cursor += 1;
        } else if (sch == 0x28) {
            extra = 0;
            num = 0;
            cursor += 1;
            while ((s8)*cursor != 0x29) {
                c = (u8)*cursor;
                sc = (s8)c;
                if ((u32)(s32)(c - 0x73U) < 2U && (s32)c >= 0x73) {
                    extra += 0x12;
                } else if (sc == 0x63 || sc == 0x66) {
                    extra += 0x12;
                } else if ((u32)(s32)(c - 0x30U) < 10U && (s32)c >= 0x30) {
                    num = num * 10 + (s32)sc - 0x30;
                }
                cursor += 1;
            }
            line_width += num + extra;
            cursor += 1;
        } else {
            line_width += 9;
            if (sch < 0) {
                if ((u32)ch < 0xA1U) {
                    cursor += 2;
                } else if ((u32)ch < 0xE0U) {
                    cursor += 1;
                } else {
                    cursor += 2;
                }
            } else if ((u32)ch < 0xE0U) {
                cursor += 1;
            } else {
                cursor += 2;
            }
        }
    }

    if ((s16)max_width < line_width) {
        box->target_width = (s16)line_width;
    }
}

void EgCombat_DrawFormattedNumber(s32 value, s32 width, s32 show_plus, s32 x, s32 y, s32 alpha, s32 color, s32 z_val) {
    char buf[16];
    EgCombatW7SpriteGlyph glyph;
    u64 tex0_data;
    const char *cursor;
    s32 cur_x;
    s32 digit;
    s32 row;
    s32 col;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    f32 inv_128;

    tex0_data = 0x8007FCA5DD40BB00ULL;
    EgMenu_FormatSignedInt(buf, value, width, show_plus);
    cursor = buf;
    cur_x = x;

    while (*cursor != '\0') {
        if ((s8)*cursor == 0x2D) {
            glyph.dx = 0xB0;
            glyph.dy = 0xC0;
            glyph.u0 = egcombat_w7_bits_to_f32(0x3EE80000U);
            glyph.v0 = egcombat_w7_bits_to_f32(0x3F1A0000U);
            glyph.u1 = egcombat_w7_bits_to_f32(0x3F080000U);
            glyph.v1 = egcombat_w7_bits_to_f32(0x3F300000U);
            EgCombat_EmitSpriteQuadPair(&tex0_data, &glyph, cur_x << 4, y << 4, alpha, color, z_val);
        } else if ((s8)*cursor == 0x2B) {
            glyph.dx = 0xB0;
            glyph.dy = 0xC0;
            glyph.u0 = egcombat_w7_bits_to_f32(0x3EE80000U);
            glyph.v0 = egcombat_w7_bits_to_f32(0x3F300000U);
            glyph.u1 = egcombat_w7_bits_to_f32(0x3F080000U);
            glyph.v1 = egcombat_w7_bits_to_f32(0x3F460000U);
            EgCombat_EmitSpriteQuadPair(&tex0_data, &glyph, cur_x << 4, y << 4, alpha, color, z_val);
        } else if ((s8)*cursor != 0x20) {
            digit = (s32)(s8)*cursor - 0x30;
            row = digit / 5;
            col = digit % 5;
            inv_128 = egcombat_w7_bits_to_f32(0x3C000000U);
            u0 = (f32)(col * 10) + egcombat_w7_bits_to_f32(0x41880000U);
            v0 = (f32)(row * 13) + egcombat_w7_bits_to_f32(0x42400000U);
            u1 = u0 + egcombat_w7_bits_to_f32(0x41100000U);
            v1 = v0 + egcombat_w7_bits_to_f32(0x41400000U);
            glyph.dx = 0x90;
            glyph.dy = 0xC0;
            glyph.u0 = u0 * inv_128;
            glyph.v0 = v0 * inv_128;
            glyph.u1 = u1 * inv_128;
            glyph.v1 = v1 * inv_128;
            EgCombat_EmitSpriteQuadPair(&tex0_data, &glyph, cur_x << 4, y << 4, alpha, color, z_val);
        }
        cursor += 1;
        cur_x += 0x0A;
    }
}

void EgCombat_EmitSpriteQuadPair(const u64 *tex0_data, const EgCombatW7SpriteGlyph *glyph, s32 x, s32 y, s32 alpha, s32 color, s32 z_val) {
    u32 *pkt;
    u32 *vert;
    u64 tex0_val;
    u32 alpha_reg;
    s32 cur_x;
    s32 cur_y;
    s32 r_comp;
    s32 g_comp;
    s32 b_comp;
    s32 i;
    s16 dx;
    s16 dy;
    u32 one_bits;

    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

    tex0_val = *tex0_data;
    pkt = egcombat_w7_gif_u32_ptr(g_egcore_gif_buffers[g_egcore_gif_buffer_index]);
    pkt[0] = 1U;
    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index] + 4U;
    pkt[1] = 0x10000000U;
    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index] + 8U;
    pkt[2] = 0x0EU;
    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index] + 0x0CU;
    pkt[3] = 0U;
    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index] + 0x10U;

    alpha_reg = ((alpha ^ 0x80) != 0) ? 0x302B4000U : 0x300B4000U;
    egcombat_w7_gif_u64_ptr(g_egcore_gif_cursor)[0] = tex0_val;
    g_egcore_gif_cursor += 8U;
    egcombat_w7_gif_u64_ptr(g_egcore_gif_cursor)[0] = 6ULL;
    g_egcore_gif_cursor += 8U;
    pkt[8] = 2U;
    pkt[9] = alpha_reg;
    g_egcore_gif_cursor += 8U;

    r_comp = color >> 16;
    g_comp = (color >> 8) & 0xFF;
    b_comp = color & 0xFF;
    one_bits = 0x3F800000U;
    cur_x = x + 0x6C00;
    cur_y = y + 0xF200;

    pkt = egcombat_w7_gif_u32_ptr(g_egcore_gif_cursor);
    pkt[0] = 0x512U;
    g_egcore_gif_cursor += 4U;
    pkt[1] = 0U;
    g_egcore_gif_cursor += 4U;

    dx = glyph->dx;
    dy = glyph->dy;

    for (i = 0; i < 2; i += 1) {
        vert = egcombat_w7_gif_u32_ptr(g_egcore_gif_cursor);
        if (i == 0) {
            vert[0] = egcombat_w7_f32_to_bits(glyph->u0);
            vert[1] = egcombat_w7_f32_to_bits(glyph->v0);
        } else {
            vert[0] = egcombat_w7_f32_to_bits(glyph->u1);
            vert[1] = egcombat_w7_f32_to_bits(glyph->v1);
        }
        vert[2] = one_bits;
        vert[3] = 0U;
        vert[4] = (u32)r_comp;
        vert[5] = (u32)g_comp;
        vert[6] = (u32)b_comp;
        vert[7] = (u32)alpha;
        vert[8] = (u32)cur_x;
        vert[9] = (u32)(cur_y >> 1);
        vert[10] = (u32)z_val;
        vert[11] = 0U;
        cur_y += (s32)dy;
        cur_x += (s32)dx;
        g_egcore_gif_cursor += 0x30U;
    }

    EgCore_FlushGifPacket(0x1C);
}

void EgCombat_DrawFramedBox(const EgCombatW7Rect *rect, s32 color_a, s32 color_b, s32 color_line, s32 z_val) {
    s32 half_w;
    s32 half_h;

    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    EgCore_EmitDmaAaLine(rect->x, rect->y, rect->w, rect->h, 0x60, color_line, z_val - 1);

    half_w = rect->w >> 1;
    EgCore_EmitDmaShadedColorRect(rect->x, rect->y, half_w, 2, 0x80, color_b, color_b, color_a, color_a, z_val);

    half_w = rect->w >> 1;
    EgCore_EmitDmaShadedColorRect(rect->x + half_w, rect->y, half_w, 2, 0x80, color_a, color_a, color_b, color_b, z_val);

    half_h = rect->h >> 1;
    EgCore_EmitDmaShadedColorRect(rect->x + rect->w - 2, rect->y, 2, half_h, 0x80, color_b, color_a, color_b, color_a, z_val);

    half_h = rect->h >> 1;
    EgCore_EmitDmaShadedColorRect(rect->x + rect->w - 2, rect->y + half_h, 2, half_h + 2, 0x80, color_a, color_b, color_a, color_b, z_val);

    half_w = rect->w >> 1;
    EgCore_EmitDmaShadedColorRect(rect->x, rect->y + rect->h - 2, half_w, 2, 0x80, color_b, color_b, color_a, color_a, z_val);

    half_w = rect->w >> 1;
    EgCore_EmitDmaShadedColorRect(rect->x + half_w, rect->y + rect->h - 2, half_w + 2, 2, 0x80, color_a, color_a, color_b, color_b, z_val);

    half_h = rect->h >> 1;
    EgCore_EmitDmaShadedColorRect(rect->x, rect->y, 2, half_h, 0x80, color_b, color_a, color_b, color_a, z_val);

    half_h = rect->h >> 1;
    EgCore_EmitDmaShadedColorRect(rect->x, rect->y + half_h, 2, half_h, 0x80, color_a, color_b, color_a, color_b, z_val);

    EgCore_FlushGifPacket(0x24);
}

void EgCombat_UpdateFadeGridTask(EgCombatW7FadeGridCtrl *ctrl) {
    s32 i;
    s32 tick;
    s32 cur_sel;
    u8 alpha_val;

    if (ctrl->close_flag != 0) {
        for (i = 0; i < ctrl->slot_count; i += 1) {
            if (ctrl->slot_nodes[i] != NULL) {
                ctrl->slot_nodes[i]->close_flag = 1U;
            }
        }
        ctrl->sub_task->active_flag = 1;
        EgCombat_InitFadeTask(ctrl->header_node);
        ctrl->callback = EgCombat_CancelEffectTaskA;
        return;
    }

    if (ctrl->mode == 1) {
        for (i = 0; i < ctrl->slot_count; i += 1) {
            ctrl->slot_nodes[i]->alpha_20 = (i == ctrl->selected_idx) ? 0x7F : 0x40;
        }
        ctrl->pulse_tick = 0;
    } else {
        for (i = 0; i < ctrl->slot_count; i += 1) {
            if (i == ctrl->selected_idx) {
                tick = ctrl->pulse_tick;
                if (tick < 0x1E) {
                    ctrl->slot_nodes[i]->alpha_20 = 0x7F - (tick << 1);
                } else {
                    ctrl->slot_nodes[i]->alpha_20 = 0x7F - ((0x3C - tick) << 1);
                }
            } else {
                ctrl->slot_nodes[i]->alpha_20 = 0x7F;
            }
        }
        cur_sel = ctrl->selected_idx;
        if (cur_sel != ctrl->prev_selected_idx) {
            ctrl->pulse_tick = 0;
        }
        ctrl->prev_selected_idx = cur_sel;
        ctrl->pulse_tick = (ctrl->pulse_tick + 1) % 0x3C;
    }

    alpha_val = ctrl->tint_alpha;
    ctrl->header_node->tint_alpha = alpha_val;
    ctrl->sub_task->node->tint_alpha = alpha_val;
    for (i = 0; i < ctrl->slot_count; i += 1) {
        ctrl->slot_nodes[i]->tint_alpha = ctrl->tint_alpha;
    }
}

void EgCombat_InitEquipStatCompare(EgCombatW7EquipCompareCtrl *ctrl) {
    EgCombatW7SpriteGlyph glyphs[14];
    u64 tex0_a;
    u64 tex0_b;
    EgCombatW7PanelLayout *layout;
    EgCombatW7InventoryEntry *entry_a;
    EgCombatW7InventoryEntry *entry_b;
    EgCombatW7InventoryEntry *aux_entry;
    s32 item_a_id;
    s32 item_b_id;
    s32 item_group;
    u32 parity;
    s32 slot_idx;
    s32 acc_slot_idx;
    s32 denom_slot;
    s32 denom_acc;
    u16 stats_a[5];
    u16 stats_b[5];
    s16 stat_diffs[5];
    u16 elem_a[7];
    u16 elem_b[7];
    u16 atk_vals[7];
    u16 def_vals[7];
    s16 atk_diffs[7];
    s16 def_diffs[7];
    s32 total_stats[5];
    s32 i;
    s32 y_off;
    u16 flags_val;
    s32 add_01;
    s32 sub_01;
    s32 add_2;
    s32 sub_2;
    s32 q_atk;
    s32 bq_atk;
    s32 q_def;
    s32 bq_def;
    s32 diff_40;
    s32 diff_42;
    u8 sub_id;

    memcpy(glyphs, g_egcombat_w7_preview_glyph_table, sizeof(glyphs));
    tex0_a = 0x8007FCA5DD40BB00ULL;
    tex0_b = 0x8007F086213120C0ULL;

    layout = ctrl->layout;
    item_a_id = ctrl->item_a_id;
    item_b_id = ctrl->item_b_id;
    item_group = item_a_id / 100;

    if (layout->closed_flag == 1) {
        return;
    }

    entry_a = NULL;
    entry_b = NULL;
    parity = g_egcore_party_status.parity & 1U;
    if (item_a_id >= 0) {
        entry_a = g_egscript_inventory_blocks[item_a_id].entries[parity];
    }
    if (item_b_id >= 0) {
        entry_b = g_egscript_inventory_blocks[item_b_id].entries[parity];
    }

    slot_idx = EgScript_GetOrSetSlotBrokenFlag(item_group, (s32)g_egcore_party_status.slots[parity].category_slots[item_group], 2);
    acc_slot_idx = EgScript_GetOrSetSlotBrokenFlag(4, (s32)g_egcore_party_status.slots[parity].category_slots[4], 2);

    denom_slot = slot_idx * 3 + 1;
    for (i = 0; i < 5; i += 1) {
        stats_a[i] = entry_a->stats_0e[i];
        stats_b[i] = (u16)((s32)entry_b->stats_0e[i] / denom_slot);
        stat_diffs[i] = (s16)(stats_a[i] - stats_b[i]);
    }

    for (i = 0; i < 7; i += 1) {
        elem_a[i] = 0U;
        elem_b[i] = 0U;
    }

    if (item_group == 0) {
        flags_val = entry_a->elem_44[0];
        if ((flags_val & 0x4000U) != 0U) {
            elem_a[0] = entry_a->val_40;
        }
        if ((flags_val & 0x2000U) != 0U) {
            elem_a[1] = entry_a->val_40;
        }
        if ((flags_val & 0x1000U) != 0U) {
            elem_a[2] = entry_a->val_40;
        }
        if ((flags_val & 0x0800U) != 0U) {
            elem_a[3] = entry_a->val_42;
        }
        if ((flags_val & 0x0400U) != 0U) {
            elem_a[4] = entry_a->val_42;
        }
        if ((flags_val & 0x0200U) != 0U) {
            elem_a[5] = entry_a->val_42;
        }
        if ((flags_val & 0x0100U) != 0U) {
            elem_a[6] = entry_a->val_42;
        }
    } else if ((u32)(item_group - 1) < 3U) {
        for (i = 0; i < 7; i += 1) {
            elem_b[i] = entry_b->elem_44[i];
        }
    } else if (item_group == 4) {
        elem_a[0] = entry_a->val_40;
        elem_a[1] = entry_a->val_40;
        elem_a[2] = entry_a->val_40;
        elem_a[3] = entry_a->val_42;
        elem_a[4] = entry_a->val_42;
        elem_a[5] = entry_a->val_42;
        elem_a[6] = entry_a->val_42;
        for (i = 0; i < 7; i += 1) {
            elem_b[i] = entry_b->elem_44[i];
        }
    }

    for (i = 0; i < 3; i += 1) {
        if (elem_a[i] != 0U) {
            elem_a[i] = (u16)(elem_a[i] + ((u32)stats_a[0] / 5U) + ((u32)stats_a[1] >> 3));
        }
        elem_b[i] = (u16)(elem_b[i] + ((u32)stats_a[0] >> 2) + ((u32)stats_a[1] >> 3));
    }

    for (i = 3; i < 7; i += 1) {
        if (elem_a[i] != 0U) {
            elem_a[i] = (u16)(elem_a[i] + ((u32)stats_a[2] >> 1));
        }
        elem_b[i] = (u16)(elem_b[i] + ((u32)stats_a[3] >> 2) + ((u32)stats_a[2] >> 3));
    }

    for (i = 0; i < 5; i += 1) {
        total_stats[i] = (s32)g_egcore_party_status.base_stats[i] + (s32)stats_a[i] - (s32)stats_b[i];
        if (total_stats[i] >= 0x3E8) {
            total_stats[i] = 0x3E7;
        }
    }

    if (item_group == 0) {
        add_01 = (total_stats[0] / 5) + (total_stats[1] / 8);
        add_2 = total_stats[2] / 2;
        atk_vals[0] = (u16)add_01;
        atk_vals[1] = (u16)add_01;
        atk_vals[2] = (u16)add_01;
        atk_vals[3] = (u16)add_2;
        atk_vals[4] = (u16)add_2;
        atk_vals[5] = (u16)add_2;
        atk_vals[6] = (u16)add_2;
    } else {
        add_01 = (total_stats[0] / 5) + (total_stats[1] / 8);
        sub_01 = ((s32)g_egcore_party_status.base_stats[0] / 5) + ((s32)g_egcore_party_status.base_stats[1] / 8);
        add_2 = total_stats[2] / 2;
        sub_2 = (s32)(s16)g_egcore_party_status.base_stats[2] / 2;
        atk_vals[0] = (u16)((s32)g_egcore_party_status.atk_vals[0] + add_01 - sub_01);
        atk_vals[1] = (u16)((s32)g_egcore_party_status.atk_vals[1] + add_01 - sub_01);
        atk_vals[2] = (u16)((s32)g_egcore_party_status.atk_vals[2] + add_01 - sub_01);
        atk_vals[3] = (u16)((s32)g_egcore_party_status.atk_vals[3] + add_2 - sub_2);
        atk_vals[4] = (u16)((s32)g_egcore_party_status.atk_vals[4] + add_2 - sub_2);
        atk_vals[5] = (u16)((s32)g_egcore_party_status.atk_vals[5] + add_2 - sub_2);
        atk_vals[6] = (u16)((s32)g_egcore_party_status.atk_vals[6] + add_2 - sub_2);
    }

    q_atk = (total_stats[0] / 4) + (total_stats[1] / 8);
    bq_atk = ((s32)g_egcore_party_status.base_stats[0] / 4) + ((s32)g_egcore_party_status.base_stats[1] / 8);
    q_def = (total_stats[3] / 4) + (total_stats[2] / 8);
    bq_def = ((s32)g_egcore_party_status.base_stats[3] / 4) + ((s32)g_egcore_party_status.base_stats[2] / 8);

    def_vals[0] = (u16)((s32)g_egcore_party_status.def_vals[0] + q_atk - bq_atk);
    def_vals[1] = (u16)((s32)g_egcore_party_status.def_vals[1] + q_atk - bq_atk);
    def_vals[2] = (u16)((s32)g_egcore_party_status.def_vals[2] + q_atk - bq_atk);
    def_vals[3] = (u16)((s32)g_egcore_party_status.def_vals[3] + q_def - bq_def);
    def_vals[4] = (u16)((s32)g_egcore_party_status.def_vals[4] + q_def - bq_def);
    def_vals[5] = (u16)((s32)g_egcore_party_status.def_vals[5] + q_def - bq_def);
    def_vals[6] = (u16)((s32)g_egcore_party_status.def_vals[6] + q_def - bq_def);

    if (item_group == 0) {
        parity = g_egcore_party_status.parity & 1U;
        sub_id = g_egcore_party_status.slots[parity].category_slots[4];
        aux_entry = g_egscript_inventory_blocks[(u32)sub_id + 0x190U].entries[parity];
        denom_acc = acc_slot_idx * 3 + 1;
        diff_40 = (s32)aux_entry->val_40 / denom_acc;
        diff_42 = (s32)aux_entry->val_42 / denom_acc;
        flags_val = entry_a->elem_44[0];
        if ((flags_val & 0x4000U) != 0U) {
            atk_vals[0] = (u16)((s32)atk_vals[0] + (s32)entry_a->val_40 + diff_40);
        }
        if ((flags_val & 0x2000U) != 0U) {
            atk_vals[1] = (u16)((s32)atk_vals[1] + (s32)entry_a->val_40 + diff_40);
        }
        if ((flags_val & 0x1000U) != 0U) {
            atk_vals[2] = (u16)((s32)atk_vals[2] + (s32)entry_a->val_40 + diff_40);
        }
        if ((flags_val & 0x0800U) != 0U) {
            atk_vals[3] = (u16)((s32)atk_vals[3] + (s32)entry_a->val_42 + diff_42);
        }
        if ((flags_val & 0x0400U) != 0U) {
            atk_vals[4] = (u16)((s32)atk_vals[4] + (s32)entry_a->val_42 + diff_42);
        }
        if ((flags_val & 0x0200U) != 0U) {
            atk_vals[5] = (u16)((s32)atk_vals[5] + (s32)entry_a->val_42 + diff_42);
        }
        if ((flags_val & 0x0100U) != 0U) {
            atk_vals[6] = (u16)((s32)atk_vals[6] + (s32)entry_a->val_42 + diff_42);
        }
    } else {
        if (item_group == 4) {
            parity = g_egcore_party_status.parity & 1U;
            sub_id = g_egcore_party_status.slots[parity].category_slots[0];
            aux_entry = g_egscript_inventory_blocks[sub_id].entries[parity];
            flags_val = aux_entry->elem_44[0];
            denom_acc = acc_slot_idx * 3 + 1;
            diff_40 = (s32)entry_a->val_40 - ((s32)entry_b->val_40 / denom_acc);
            diff_42 = (s32)entry_a->val_42 - ((s32)entry_b->val_42 / denom_acc);
            if ((flags_val & 0x4000U) != 0U) {
                atk_vals[0] = (u16)((s32)atk_vals[0] + diff_40);
            }
            if ((flags_val & 0x2000U) != 0U) {
                atk_vals[1] = (u16)((s32)atk_vals[1] + diff_40);
            }
            if ((flags_val & 0x1000U) != 0U) {
                atk_vals[2] = (u16)((s32)atk_vals[2] + diff_40);
            }
            if ((flags_val & 0x0800U) != 0U) {
                atk_vals[3] = (u16)((s32)atk_vals[3] + diff_42);
            }
            if ((flags_val & 0x0400U) != 0U) {
                atk_vals[4] = (u16)((s32)atk_vals[4] + diff_42);
            }
            if ((flags_val & 0x0200U) != 0U) {
                atk_vals[5] = (u16)((s32)atk_vals[5] + diff_42);
            }
            if ((flags_val & 0x0100U) != 0U) {
                atk_vals[6] = (u16)((s32)atk_vals[6] + diff_42);
            }
        }
        denom_slot = slot_idx * 3 + 1;
        for (i = 0; i < 7; i += 1) {
            def_vals[i] = (u16)((s32)def_vals[i] + (s32)entry_a->elem_44[i] - ((s32)entry_b->elem_44[i] / denom_slot));
        }
    }

    for (i = 0; i < 6; i += 1) {
        if (atk_vals[i] >= 0x3E8U) {
            atk_vals[i] = 0x3E7U;
        }
        if (def_vals[i] >= 0x3E8U) {
            def_vals[i] = 0x3E7U;
        }
    }

    for (i = 0; i < 7; i += 1) {
        atk_diffs[i] = (s16)(atk_vals[i] - g_egcore_party_status.atk_vals[i]);
        def_diffs[i] = (s16)(def_vals[i] - g_egcore_party_status.def_vals[i]);
    }

    y_off = 10;
    for (i = 0; i < 5; i += 1) {
        ctrl->slot_nodes_14[i] = EgMenu_CreateSpriteNode(
            &tex0_a,
            &glyphs[i],
            (layout->base_x + 0x10) << 4,
            (layout->base_y + y_off) << 4,
            layout->priority + 1,
            0x00808080U,
            0x7F);
        ctrl->slot_nodes_4c[i] = EgMenu_CreateStatBarNode(
            layout->base_x + 0x3C,
            layout->base_y + y_off + 6,
            0xA0,
            (s32)stats_a[i],
            0x96,
            (s32)stat_diffs[i],
            1,
            1,
            layout->priority + 1);
        y_off += 0x10;
    }

    ctrl->node_28 = EgMenu_CreateSpriteNode(
        &tex0_a,
        &glyphs[5],
        (layout->base_x + 8) << 4,
        (layout->base_y + 0x64) << 4,
        layout->priority + 1,
        0x00808080U,
        0x7F);
    ctrl->node_2c = EgMenu_CreateSpriteNode(
        &tex0_a,
        &glyphs[6],
        (layout->base_x + 0xD4) << 4,
        (layout->base_y + 0x64) << 4,
        layout->priority + 1,
        0x00808080U,
        0x7F);

    y_off = 0x72;
    for (i = 0; i < 7; i += 1) {
        ctrl->slot_nodes_30[i] = EgMenu_CreateSpriteNode(
            &tex0_b,
            &glyphs[7 + i],
            (layout->base_x + 0x78) << 4,
            (layout->base_y + y_off) << 4,
            layout->priority + 1,
            0x00808080U,
            0x7F);
        ctrl->slot_nodes_60[i] = EgMenu_CreateStatBarNode(
            layout->base_x + 8,
            layout->base_y + y_off + 6,
            100,
            (s32)elem_a[i],
            0x96,
            (s32)atk_diffs[i],
            0,
            2,
            layout->priority + 1);
        ctrl->slot_nodes_7c[i] = EgMenu_CreateStatBarNode(
            layout->base_x + 0x96,
            layout->base_y + y_off + 6,
            100,
            (s32)elem_b[i],
            0x96,
            (s32)def_diffs[i],
            1,
            2,
            layout->priority + 1);
        y_off += 0x10;
    }

    ctrl->callback = EgMenu_CloseAuxPanel;
}

void EgCombat_UpdateEquipPreviewFade(EgCombatW7PreviewFadeCtrl *ctrl) {
    s32 selected;
    s32 adj_selected;
    s32 group;
    s32 sub_id;
    s32 adj_sub_id;
    u32 parity;
    s32 matched;

    if (ctrl->fade_step < 0x20) {
        g_egfield_spawn_pos.active_flag = 1U;
        g_egfield_spawn_pos.fade_val = (f32)(0x80 - (ctrl->fade_step << 2));
        ctrl->fade_step += 1;
        return;
    }

    selected = ctrl->preview_summary->selected_item;
    ctrl->fade_step = 0;
    adj_selected = (ctrl->status_panel->slot_mode == 3) ? (selected - 1) : selected;
    group = selected / 100;
    adj_sub_id = adj_selected % 100;
    parity = g_egcore_party_status.parity & 1U;

    matched = 0;
    if ((s32)g_egcore_party_status.slots[parity].category_slots[group] == adj_sub_id) {
        matched = 1;
    } else if (group == 0 && (s32)g_egcore_party_status.slots[parity].category_slots[5] == adj_sub_id) {
        group = 5;
        matched = 1;
    }

    if (matched != 0) {
        sub_id = selected % 100;
        g_egscript_overlay_config &= 0xFFFFFFFEU;
        FadeSlot_Allocate((u32)group, (u32)sub_id, g_egcore_party_status.parity & 1U);
        parity = g_egcore_party_status.parity & 1U;
        g_egcore_party_status.slots[parity].category_slots[group] = (u8)sub_id;
        ctrl->callback = EgMenu_StartEquipCloseFade;
        ctrl->active_flag = 1;
    } else {
        ctrl->callback = EgMenu_StepEquipCloseFade;
    }
}

void EgCombat_UpdateTargetPreviewInput(EgCombatW7TargetPreviewCtrl *ctrl) {
    EgCombatW7TargetListCtrl *list_ctrl;
    EgCombatW7DetailPanel *detail_panel;
    s32 target_idx;
    s32 i;
    u8 btn_val;

    list_ctrl = ctrl->list_ctrl;
    detail_panel = ctrl->detail_panel;

    if (g_egcombat_color_slots.btn_cross == 1U) {
        target_idx = list_ctrl->scroll_idx + list_ctrl->cursor_idx;
        if (target_idx < g_egcombat_render_targets.count && g_egcombat_render_targets.entries[target_idx].flags != 0U) {
            EgStage_ConfigureRenderBuffer(3, (s32)*g_egcombat_render_targets.entries[target_idx].actor_id_ptr, 0);
            ctrl->preview_node = EgMenu_CreateEffectPreviewPanel();
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, 0x3C, 0, 0x40, 0x7F);
            ctrl->callback = EgCombat_BuildTransformedBoundsNode;
            return;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 3, 0x3C, 0, 0x40, 0x7F);
        return;
    }

    if (g_egcombat_color_slots.btn_cancel == 1U) {
        for (i = 0; i < 4; i += 1) {
            if (ctrl->nodes[i] != NULL) {
                ctrl->nodes[i]->close_flag = 1U;
            }
        }
        list_ctrl->close_requested = 1;
        detail_panel->close_flag = 1;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, 0x3C, 0, 0x40, 0x7F);
        ctrl->callback = EgMenu_WaitTargetPreviewClose;
        return;
    }

    btn_val = g_egcombat_color_slots.dir[0];
    if (btn_val == 1U || (btn_val >= 0x18U && (btn_val & 7U) == 0U)) {
        if (list_ctrl->scroll_idx > 0) {
            list_ctrl->scroll_idx -= 1;
        } else if (list_ctrl->cursor_idx > 0) {
            list_ctrl->refresh_needed = 1;
            list_ctrl->cursor_idx -= 1;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, 0x7F);
        return;
    }

    btn_val = g_egcombat_color_slots.dir[1];
    if (btn_val == 1U || (btn_val >= 0x18U && (btn_val & 7U) == 0U)) {
        if (list_ctrl->scroll_idx < 9) {
            list_ctrl->scroll_idx += 1;
        } else if (list_ctrl->cursor_idx + 10 < g_egcombat_render_targets.count) {
            list_ctrl->refresh_needed = 1;
            list_ctrl->cursor_idx += 1;
        }
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, 0x3C, 0, 0x40, 0x7F);
    }
}

void EgCombat_StepEquipActionTimeline(EgCombatW7ActionActor *actor, s32 anim_id, s32 target_frame, EgCombatW7AnimTimeline *timeline) {
    EgCombatW7AnimScriptStream *script;
    s16 anim_word_off;
    s32 hit_table_word_off;
    u8 *cursor;
    const EgCombatW7AnimFrameHeader *hdr;
    const EgCombatW7AnimFxCmd *fx_cmd;
    const EgCombatW7AnimHitCmd *hit_cmd;
    const EgCombatW7AnimSndCmd *snd_cmd;
    EgCombatW7Vec4f vec_pos;
    EgCombatW7Vec4f vec_rot;
    s32 count;
    u32 bank_val;
    s32 in_range;
    s32 voice_handle;
    u16 eq_param_a;
    s16 eq_param_b;

    script = timeline->script;
    anim_word_off = script->header.anim_offsets[anim_id];
    if (anim_word_off == 0) {
        return;
    }

    hit_table_word_off = script->header.hit_table_word_offset;
    if (target_frame == 1) {
        timeline->cursor = egcombat_w7_timeline_offset(timeline, anim_word_off);
    }

    cursor = timeline->cursor;
    hdr = egcombat_w7_frame_header(cursor);
    if (hdr->tag.end_sentinel == -1) {
        return;
    }

    if (hdr->tag.frame_num == 0U) {
        cursor += 8 + ((u32)hdr->fx_count << 3) + ((u32)hdr->hit_count << 3) + ((u32)hdr->snd_count << 2);
        timeline->cursor = cursor;
        hdr = egcombat_w7_frame_header(cursor);
    }

    if ((s32)hdr->tag.frame_num != target_frame) {
        return;
    }

    cursor += 8;

    for (count = (s32)hdr->fx_count - 1; count != -1; count -= 1) {
        fx_cmd = egcombat_w7_fx_cmd(cursor);
        EgCore_EvalEntityPartTransformA(actor, actor->mesh_ctx, fx_cmd->bone_id, &vec_pos, &vec_rot);
        eq_param_a = egcombat_w7_read_u16_at(actor->mesh_ctx->equip_data, 0x90);
        eq_param_b = egcombat_w7_read_s16_at(actor->mesh_ctx->equip_data, 0x22);
        EgActor_AllocDrawPacket(
            actor,
            (s32)fx_cmd->fx_type,
            (s32)eq_param_a,
            (s32)eq_param_b,
            &vec_pos,
            &vec_rot,
            NULL,
            (f32)fx_cmd->scale_tenths * 10.0f);
        cursor += 8;
    }

    for (count = (s32)hdr->hit_count - 1; count != -1; count -= 1) {
        hit_cmd = egcombat_w7_hit_cmd(cursor);
        EgRender_DispatchEffectSlot(
            (s32)hit_cmd->arg_a,
            (s32)hit_cmd->arg_b,
            (s32)hit_cmd->arg_c,
            egcombat_w7_timeline_words_at(timeline, hit_table_word_off + hit_cmd->table_idx),
            actor);
        cursor += 8;
    }

    for (count = (s32)hdr->snd_count - 1; count != -1; count -= 1) {
        snd_cmd = egcombat_w7_snd_cmd(cursor);
        if (snd_cmd->bank_raw == 0U) {
            bank_val = actor->mesh_ctx->sound_banks[0];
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
