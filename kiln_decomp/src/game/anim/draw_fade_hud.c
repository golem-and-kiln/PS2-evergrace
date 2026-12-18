#include "anim/draw_fade_hud.h"

void EgAnim_RenderStreamOverlay(void) {
    EgAnimW7StreamMonitor *mon;
    EgAnimW7SpriteQword *pkt_base;
    EgAnimW7SpriteQword *pkt_end;
    EgAnimW7Rgba rgba;
    s32 cursor_x;
    s32 cursor_y;
    s32 uv_index;
    f32 bob_offset;
    u8 phase;

    if (((g_egcore_party_status.flags_00 >> 4) & 3U) == 2U) {
        return;
    }

    mon = &g_eganim_stream_monitor;
    if ((mon->window_hidden_04 == 0U) && ((mon->flags_00 & 0x40U) == 0U)) {
        s32 win_y = (s32)mon->y_32 + ((s32)mon->w_36 / 2) - ((s32)mon->h_3a / 2);
        EgAnim_DrawMenuWindowFrame((s32)mon->x_30, win_y, (s32)mon->w_34, (s32)mon->h_3a);
    }

    if ((mon->flags_00 & 3U) == 0U) {
        return;
    }

    EgAnim_DrawTextGrid(
        mon->glyph_buf_c8,
        mon->attr_buf_488,
        g_eganim_stream_box_x,
        g_eganim_stream_box_y,
        g_eganim_stream_pos_x,
        g_eganim_stream_pos_y,
        (mon->flags_00 >> 24) & 0xFFU
    );

    if (mon->bob_period_0c != 0U) {
        phase = (u8)(((u32)mon->bob_phase_0e % (u32)mon->bob_period_0c) + 1U);
        mon->bob_phase_0e = phase;

        if (mon->cursor_layout_mode_24 == 0U) {
            cursor_x = g_eganim_stream_box_x + ((g_eganim_stream_pos_x - 1) * 14) + 8;
            cursor_y = g_eganim_stream_box_y + ((g_eganim_stream_pos_y - 1) << 4) + 2;
            bob_offset = sinf(EgUtil_WrapAngle((f32)phase * g_eganim_w7_stream_bob_phase_a)) * 6.0f;
            if (bob_offset > 0.0f) {
                bob_offset = sinf(EgUtil_WrapAngle((f32)phase * g_eganim_w7_stream_bob_phase_a)) * 6.0f;
            } else {
                bob_offset = -(sinf(EgUtil_WrapAngle((f32)phase * g_eganim_w7_stream_bob_phase_a)) * 6.0f);
            }
            cursor_y += (s32)bob_offset;
            uv_index = 0;
        } else {
            cursor_x = g_eganim_stream_box_x + 4;
            cursor_y = g_eganim_stream_box_y + (((s32)mon->cursor_base_row_25 + (s32)mon->cursor_row_offset_26) << 4) + 2;
            bob_offset = sinf(EgUtil_WrapAngle((f32)phase * g_eganim_w7_stream_bob_phase_b)) * 6.0f;
            if (bob_offset > 0.0f) {
                bob_offset = sinf(EgUtil_WrapAngle((f32)phase * g_eganim_w7_stream_bob_phase_b)) * 6.0f;
            } else {
                bob_offset = -(sinf(EgUtil_WrapAngle((f32)phase * g_eganim_w7_stream_bob_phase_b)) * 6.0f);
            }
            cursor_x += (s32)bob_offset;
            uv_index = 1;
        }

        rgba.r = 0x90U;
        rgba.g = 0x90U;
        rgba.b = 0x90U;
        rgba.a = 0x80U;

        pkt_base = eganim_w7_gif_qword_buf(g_egcore_gif_buffer_index);
        eganim_w7_write_qword_u32(&pkt_base[0], 1U, 0x10000000U, 0x0EU, 0U);
        eganim_w7_write_qword_u64(&pkt_base[1], 0x8007FD05A130BA40ULL, 6ULL);
        eganim_w7_write_qword_u32(&pkt_base[2], 0x8002U, 0x30AB4000U, 0x513U, 0U);

        pkt_end = EgBoot_AppendSpriteGifQuad(
            &pkt_base[3],
            &g_eganim_w7_stream_cursor_uvs[uv_index * 2],
            eganim_w7_rgba_as_qword(&rgba),
            cursor_x,
            cursor_y,
            12,
            8
        );

        if (mon->skip_gif_flush_0f == 0U) {
            eganim_w7_send_scratchpad(pkt_base, pkt_end);
            eganim_w7_toggle_gif_buffer();
        }
    }

    pkt_base = eganim_w7_gif_qword_buf(g_egcore_gif_buffer_index);
    eganim_w7_write_qword_u32(&pkt_base[0], 0x8001U, 0x10000000U, 0x0EU, 0U);
    if (g_egcore_display_env_flag != 0) {
        pkt_base[1] = g_eganim_zbuf_restore_b;
    } else {
        pkt_base[1] = g_egcore_zbuf_base_page;
    }

    eganim_w7_send_scratchpad(pkt_base, &pkt_base[2]);
    eganim_w7_toggle_gif_buffer();
}

void EgAnim_ProcessDrawQueue(void) {
    s32 i;
    s32 count;

    count = g_eganim_draw_queue_count;
    for (i = 0; i < count; i++) {
        EgAnimW7DrawQueueEntry *entry = &g_eganim_w7_draw_queue[i];
        u8 mode = entry->mode_00;

        if (mode == 1U) {
            EgBoot_UploadGsTexture(
                entry->src_10,
                (s32)entry->tbp_04,
                (s32)entry->w_08,
                (s32)entry->h_0a,
                (s32)entry->stride_0c,
                (s32)entry->lines_0e,
                0x13
            );
        } else if (mode == 2U) {
            EgBoot_CopyGsVramImage(
                (s32)entry->tbp_04,
                (s32)entry->val_06,
                (s32)entry->w_08,
                (s32)entry->h_0a,
                (s32)entry->stride_0c,
                (s32)entry->lines_0e,
                (s32)entry->s16_pair.val_10,
                (s32)entry->s16_pair.val_12,
                0x13
            );
        } else if (mode == 3U) {
            s32 period = 1 << (s32)entry->s16_pair.val_12;
            s32 wave_len = (s32)entry->val_06 / period;
            f32 amp = (f32)entry->s16_pair.val_10;
            f32 angle_step = g_eganim_w7_two_pi / (f32)wave_len;
            s32 rows = (s32)entry->lines_0e;
            s32 row_bytes = (s32)entry->stride_0c;
            const u8 *src = eganim_w7_void_as_u8(entry->src_14);
            u8 *dst = eganim_w7_scratchpad_base();
            s32 base_tick = (s32)g_egequip_default_state_id + (s32)entry->h_0a;
            s32 row;

            for (row = 0; row < rows; row++) {
                s32 tick = (base_tick + row) % wave_len;
                s32 shift = (s32)(amp * sinf(angle_step * (f32)tick));
                if (shift < 0) {
                    shift += row_bytes;
                }

                if (shift == 0) {
                    eganim_w7_copy_128(dst, src);
                } else {
                    Memory_CopyBytes(dst + shift, src, (u32)(row_bytes - shift));
                    Memory_CopyBytes(dst, src + (row_bytes - shift), (u32)shift);
                }

                src += row_bytes;
                dst += row_bytes;
            }

            EgBoot_UploadGsTexture(
                eganim_w7_scratchpad_base(),
                (s32)entry->tbp_04,
                (s32)entry->w_08,
                (s32)entry->h_0a,
                (s32)entry->stride_0c,
                (s32)entry->lines_0e,
                0x13
            );
        }

        count = g_eganim_draw_queue_count;
    }

    g_eganim_draw_queue_count = 0;
}

static s16 eganim_w7_clamp_999(s16 val) {
    return (val < 1000) ? val : (s16)999;
}

void EgAnim_RecalcPartyEquipStats(void) {
    s32 slot_counts[5];
    s32 div0;
    s32 div1;
    s32 div2;
    s32 div3;
    s32 div4;
    s32 party_idx;
    s32 i;
    EgAnimW7ItemParam *item0;
    EgAnimW7ItemParam *item1;
    EgAnimW7ItemParam *item2;
    EgAnimW7ItemParam *item3;
    EgAnimW7ItemParam *item4;
    s16 stat_18;
    s16 stat_1a;
    s16 stat_1c;
    s16 stat_1e;
    s16 stat_20;
    s32 stat_1a_ok;
    s32 sum4;
    s32 score;
    s32 base_elem;
    s32 bonus_40;
    s32 bonus_42;
    u16 flags56;
    s32 abs_x;
    s32 abs_y;

    for (i = 4; i >= 0; i--) {
        party_idx = (s32)(g_egcore_party_status.flags_00 & 1U);
        slot_counts[i] = EgScript_GetOrSetSlotBrokenFlag(i, (s32)g_eganim_overlay_bank_slots[party_idx][i], 2);
    }

    div0 = slot_counts[0] * 3 + 1;
    div1 = slot_counts[1] * 3 + 1;
    div2 = slot_counts[2] * 3 + 1;
    div3 = slot_counts[3] * 3 + 1;
    div4 = slot_counts[4] * 3 + 1;

    party_idx = (s32)(g_egcore_party_status.flags_00 & 1U);

    item0 = g_egscript_inventory_blocks[(s32)g_eganim_overlay_bank_slots[party_idx][0]][party_idx];
    item1 = g_egscript_inventory_blocks[100 + (s32)g_eganim_overlay_bank_slots[party_idx][1]][party_idx];
    item2 = g_egscript_inventory_blocks[200 + (s32)g_eganim_overlay_bank_slots[party_idx][2]][party_idx];
    item3 = g_egscript_inventory_blocks[300 + (s32)g_eganim_overlay_bank_slots[party_idx][3]][party_idx];
    item4 = g_egscript_inventory_blocks[400 + (s32)g_eganim_overlay_bank_slots[party_idx][4]][party_idx];

    g_egcore_party_status.stat_18 = (s16)(
        (s32)g_egcore_party_status.base_04[party_idx]
        + ((s32)item2->stat_0e / div2)
        + ((s32)item3->stat_0e / div3)
        + ((s32)item4->stat_0e / div4)
        + ((s32)item0->stat_0e / div0)
        + ((s32)item1->stat_0e / div1)
    );

    g_egcore_party_status.stat_1a = (s16)(
        (s32)g_egcore_party_status.base_08[party_idx]
        + ((s32)item2->stat_10 / div2)
        + ((s32)item3->stat_10 / div3)
        + ((s32)item0->stat_10 / div0)
        + ((s32)item4->stat_10 / div4)
        + ((s32)item1->stat_10 / div1)
    );
    stat_1a = g_egcore_party_status.stat_1a;
    stat_1a_ok = ((s32)stat_1a < 1000);

    g_egcore_party_status.stat_1c = (s16)(
        (s32)g_egcore_party_status.base_0c[party_idx]
        + ((s32)item2->stat_12 / div2)
        + ((s32)item3->stat_12 / div3)
        + ((s32)item0->stat_12 / div0)
        + ((s32)item4->stat_12 / div4)
        + ((s32)item1->stat_12 / div1)
    );

    g_egcore_party_status.stat_1e = (s16)(
        (s32)g_egcore_party_status.base_10[party_idx]
        + ((s32)item2->stat_14 / div2)
        + ((s32)item3->stat_14 / div3)
        + ((s32)item0->stat_14 / div0)
        + ((s32)item4->stat_14 / div4)
        + ((s32)item1->stat_14 / div1)
    );

    g_egcore_party_status.stat_20 = (s16)(
        (s32)g_egcore_party_status.base_14[party_idx]
        + ((s32)item2->stat_16 / div2)
        + ((s32)item3->stat_16 / div3)
        + ((s32)item0->stat_16 / div0)
        + ((s32)item4->stat_16 / div4)
        + ((s32)item1->stat_16 / div1)
    );

    if (stat_1a_ok == 0) {
        stat_1a = (s16)999;
        g_egcore_party_status.stat_1a = (s16)999;
    }

    stat_18 = eganim_w7_clamp_999(g_egcore_party_status.stat_18);
    g_egcore_party_status.stat_18 = stat_18;

    stat_1c = eganim_w7_clamp_999(g_egcore_party_status.stat_1c);
    g_egcore_party_status.stat_1c = stat_1c;

    stat_1e = eganim_w7_clamp_999(g_egcore_party_status.stat_1e);
    g_egcore_party_status.stat_1e = stat_1e;

    stat_20 = eganim_w7_clamp_999(g_egcore_party_status.stat_20);
    g_egcore_party_status.stat_20 = stat_20;

    sum4 = (s32)stat_18 + (s32)stat_1e + (s32)stat_1c + (s32)stat_1a;
    g_egcore_party_status.stat_22 = (s16)(sum4 / 4);

    score = (s32)stat_1a * 6 + (s32)stat_18 * 2 + (s32)stat_1e * 2;
    g_egcore_party_status.stat_24 = (s16)score;
    g_egcore_party_status.stat_26 = (s16)score;

    if (g_egfield_spawn_pos.stat_2a0 == 0 || (s32)g_egcore_party_status.stat_24 < (s32)g_egfield_spawn_pos.stat_2a0) {
        g_egfield_spawn_pos.stat_2a0 = g_egcore_party_status.stat_24;
    }

    base_elem = ((s32)stat_18 / 5) + ((s32)stat_1a / 8);
    g_egcore_party_status.attr_3a = (s16)base_elem;
    g_egcore_party_status.attr_38 = (s16)base_elem;
    g_egcore_party_status.attr_36 = (s16)base_elem;

    flags56 = item0->flags_44;
    g_egcore_party_status.equip_flags_56 = flags56;

    bonus_40 = ((s32)item0->bonus_40 / div0) + ((s32)item4->bonus_40 / div4);
    if ((flags56 & 0x4000U) != 0U) {
        g_egcore_party_status.attr_36 = (s16)(base_elem + bonus_40);
    } else if ((flags56 & 0x2000U) != 0U) {
        g_egcore_party_status.attr_38 = (s16)(base_elem + bonus_40);
    } else if ((flags56 & 0x1000U) != 0U) {
        g_egcore_party_status.attr_3a = (s16)(base_elem + bonus_40);
    }

    g_egcore_party_status.elem_2e = (s16)(((s32)stat_1c / 4) + ((s32)stat_1a / 8) + bonus_40);
    g_egcore_party_status.elem_2c = (s16)(((s32)stat_1c / 5) + ((s32)stat_1a / 8) + bonus_40);
    g_egcore_party_status.elem_30 = (s16)(((s32)stat_1c / 6) + ((s32)stat_1a / 8) + bonus_40);
    g_egcore_party_status.elem_32 = (s16)(((s32)stat_1c / 2) + bonus_40);

    g_egcore_party_status.res_42 = (s16)((s32)stat_1e / 2);
    g_egcore_party_status.res_40 = (s16)((s32)stat_1e / 2);
    g_egcore_party_status.res_3e = (s16)((s32)stat_1e / 2);
    g_egcore_party_status.res_3c = (s16)((s32)stat_1e / 2);
    g_egcore_party_status.elem_dir_x_58 = 0;
    g_egcore_party_status.elem_dir_y_59 = 0;

    bonus_42 = ((s32)item0->bonus_42 / div0) + ((s32)item4->bonus_42 / div4);
    if ((flags56 & 0x0800U) != 0U) {
        g_egcore_party_status.res_3c = (s16)(((s32)stat_1e / 2) + bonus_42);
        g_egcore_party_status.elem_dir_x_58 = 1;
    } else if ((flags56 & 0x0400U) != 0U) {
        g_egcore_party_status.res_3e = (s16)(((s32)stat_1e / 2) + bonus_42);
        g_egcore_party_status.elem_dir_x_58 = -1;
    } else if ((flags56 & 0x0200U) != 0U) {
        g_egcore_party_status.res_40 = (s16)(((s32)stat_1e / 2) + bonus_42);
        g_egcore_party_status.elem_dir_y_59 = 1;
    } else if ((flags56 & 0x0100U) != 0U) {
        g_egcore_party_status.res_42 = (s16)(((s32)stat_1e / 2) + bonus_42);
        g_egcore_party_status.elem_dir_y_59 = -1;
    }

    g_egcore_party_status.elem_34 = (s16)(((s32)stat_1e / 2) + bonus_42);

    {
        s16 base_def = (s16)(((s32)stat_18 / 4) + ((s32)stat_1a / 8));
        g_egcore_party_status.def_44 = base_def;
        g_egcore_party_status.def_48 = base_def;
        g_egcore_party_status.def_4a = base_def;
        g_egcore_party_status.def_4c = base_def;
    }

    for (i = 4; i >= 1; i--) {
        s32 slot_div = slot_counts[i] * 3 + 1;
        EgAnimW7ItemParam *slot_item =
            g_egscript_inventory_blocks[(i * 100) + (s32)g_eganim_overlay_bank_slots[party_idx][i]][party_idx];

        g_egcore_party_status.def_48 = (s16)((s32)g_egcore_party_status.def_48 + ((s32)slot_item->flags_44 / slot_div));
        g_egcore_party_status.def_4a = (s16)((s32)g_egcore_party_status.def_4a + ((s32)slot_item->bonus_46 / slot_div));
        g_egcore_party_status.def_4c = (s16)((s32)g_egcore_party_status.def_4c + ((s32)slot_item->bonus_48 / slot_div));
    }

    {
        s16 base_def2 = (s16)(((s32)stat_1e / 4) + ((s32)stat_1c / 8));
        g_egcore_party_status.def_46 = base_def2;
        g_egcore_party_status.def_4e = base_def2;
        g_egcore_party_status.def_50 = base_def2;
        g_egcore_party_status.def_52 = base_def2;
        g_egcore_party_status.def_54 = base_def2;
    }

    for (i = 4; i >= 1; i--) {
        s32 slot_div = slot_counts[i] * 3 + 1;
        EgAnimW7ItemParam *slot_item =
            g_egscript_inventory_blocks[(i * 100) + (s32)g_eganim_overlay_bank_slots[party_idx][i]][party_idx];
        u16 item_elem_flags = slot_item->bonus_42;

        g_egcore_party_status.def_4e = (s16)((s32)g_egcore_party_status.def_4e + ((s32)slot_item->bonus_4a / slot_div));
        g_egcore_party_status.def_50 = (s16)((s32)g_egcore_party_status.def_50 + ((s32)slot_item->bonus_4c / slot_div));
        g_egcore_party_status.def_52 = (s16)((s32)g_egcore_party_status.def_52 + ((s32)slot_item->bonus_4e / slot_div));
        g_egcore_party_status.def_54 = (s16)((s32)g_egcore_party_status.def_54 + ((s32)slot_item->bonus_50 / slot_div));

        if ((item_elem_flags & 0x0800U) != 0U) {
            g_egcore_party_status.elem_dir_x_58 = (s8)(g_egcore_party_status.elem_dir_x_58 + 1);
        } else if ((item_elem_flags & 0x0400U) != 0U) {
            g_egcore_party_status.elem_dir_x_58 = (s8)(g_egcore_party_status.elem_dir_x_58 - 1);
        } else if ((item_elem_flags & 0x0200U) != 0U) {
            g_egcore_party_status.elem_dir_y_59 = (s8)(g_egcore_party_status.elem_dir_y_59 + 1);
        } else if ((item_elem_flags & 0x0100U) != 0U) {
            g_egcore_party_status.elem_dir_y_59 = (s8)(g_egcore_party_status.elem_dir_y_59 - 1);
        }
    }

    abs_x = (g_egcore_party_status.elem_dir_x_58 >= 0)
        ? (s32)g_egcore_party_status.elem_dir_x_58
        : -(s32)g_egcore_party_status.elem_dir_x_58;
    abs_y = (g_egcore_party_status.elem_dir_y_59 >= 0)
        ? (s32)g_egcore_party_status.elem_dir_y_59
        : -(s32)g_egcore_party_status.elem_dir_y_59;

    g_egcore_party_status.elem_bias_5a = 0;
    if (abs_y < abs_x) {
        g_egcore_party_status.elem_bias_5a = (g_egcore_party_status.elem_dir_x_58 <= 0) ? (s16)0x0400 : (s16)0x0800;
    } else if (abs_x < abs_y) {
        g_egcore_party_status.elem_bias_5a = (g_egcore_party_status.elem_dir_y_59 <= 0) ? (s16)0x0100 : (s16)0x0200;
    }

    g_egcore_party_status.elem_2c = eganim_w7_clamp_999(g_egcore_party_status.elem_2c);
    g_egcore_party_status.elem_2e = eganim_w7_clamp_999(g_egcore_party_status.elem_2e);
    g_egcore_party_status.elem_30 = eganim_w7_clamp_999(g_egcore_party_status.elem_30);
    g_egcore_party_status.elem_32 = eganim_w7_clamp_999(g_egcore_party_status.elem_32);
    g_egcore_party_status.elem_34 = eganim_w7_clamp_999(g_egcore_party_status.elem_34);
    g_egcore_party_status.def_44 = eganim_w7_clamp_999(g_egcore_party_status.def_44);
    g_egcore_party_status.def_46 = eganim_w7_clamp_999(g_egcore_party_status.def_46);
    g_egcore_party_status.attr_36 = eganim_w7_clamp_999(g_egcore_party_status.attr_36);
    g_egcore_party_status.attr_38 = eganim_w7_clamp_999(g_egcore_party_status.attr_38);
    g_egcore_party_status.attr_3a = eganim_w7_clamp_999(g_egcore_party_status.attr_3a);
    g_egcore_party_status.res_3c = eganim_w7_clamp_999(g_egcore_party_status.res_3c);
    g_egcore_party_status.res_3e = eganim_w7_clamp_999(g_egcore_party_status.res_3e);
    g_egcore_party_status.res_40 = eganim_w7_clamp_999(g_egcore_party_status.res_40);
    g_egcore_party_status.res_42 = eganim_w7_clamp_999(g_egcore_party_status.res_42);
    g_egcore_party_status.def_48 = eganim_w7_clamp_999(g_egcore_party_status.def_48);
    g_egcore_party_status.def_4a = eganim_w7_clamp_999(g_egcore_party_status.def_4a);
    g_egcore_party_status.def_4c = eganim_w7_clamp_999(g_egcore_party_status.def_4c);
    g_egcore_party_status.def_4e = eganim_w7_clamp_999(g_egcore_party_status.def_4e);
    g_egcore_party_status.def_50 = eganim_w7_clamp_999(g_egcore_party_status.def_50);
    g_egcore_party_status.def_52 = eganim_w7_clamp_999(g_egcore_party_status.def_52);
    g_egcore_party_status.def_54 = eganim_w7_clamp_999(g_egcore_party_status.def_54);

    g_egcore_party_status.rate_72 = 0U;
    g_egcore_party_status.rate_70 = 0U;
    g_egcore_party_status.rate_71 = 0U;

    for (i = 0; i < 5; i++) {
        u8 item_id = g_eganim_overlay_bank_slots[party_idx][i];
        if (item_id != 0xFFU) {
            EgAnimW7ItemParam *slot_item = g_egscript_inventory_blocks[(i * 100) + (s32)item_id][party_idx];
            g_egcore_party_status.rate_70 = (u8)(g_egcore_party_status.rate_70 + slot_item->rate_20);
            g_egcore_party_status.rate_71 = (u8)(g_egcore_party_status.rate_71 + slot_item->rate_21);
            g_egcore_party_status.rate_72 = (u8)(g_egcore_party_status.rate_72 + slot_item->rate_22);
        }
    }

    if (g_egcore_party_status.rate_70 >= 101U) {
        g_egcore_party_status.rate_70 = 100U;
    }
    if (g_egcore_party_status.rate_71 >= 101U) {
        g_egcore_party_status.rate_71 = 100U;
    }
    if (g_egcore_party_status.rate_72 >= 76U) {
        g_egcore_party_status.rate_72 = 75U;
    }
}

void EgAnim_EnqueueRenderPacket(EgAnimW7RenderPacket *packet) {
    s32 party_idx;
    s32 ratio;
    s32 tier_weight;
    s32 slot_idx;
    u16 tag_bits;
    EgAnimW7RenderActor *actor;
    u16 *timers[4];

    party_idx = (s32)(g_egcore_party_status.flags_00 & 1U);
    ratio = ((s32)packet->result_half * 100) / (s32)g_egcore_party_status.stat_24;

    if (ratio < 6) {
        tier_weight = 8;
    } else if (ratio < 11) {
        tier_weight = 10;
    } else if (ratio < 21) {
        tier_weight = 12;
    } else if (ratio < 31) {
        tier_weight = 15;
    } else if (ratio < 41) {
        tier_weight = 17;
    } else {
        tier_weight = 20;
    }

    timers[0] = &g_egcore_party_status.timer_60[party_idx];
    timers[1] = &g_egcore_party_status.timer_64[party_idx];
    timers[2] = &g_egcore_party_status.timer_68[party_idx];
    timers[3] = &g_egcore_party_status.timer_6c[party_idx];

    tag_bits = packet->tag_bits;
    actor = packet->actor;

    for (slot_idx = 3; slot_idx >= 0; slot_idx--) {
        if (((tag_bits >> (7 - slot_idx)) & 1U) != 0U) {
            s32 passed = 1;

            if (actor->state_141 == 3U) {
                u32 resist = (u32)actor->rig->properties->resist_f0[slot_idx];
                u32 roll = (((u32)(rand() & 0xFFFF) * 100U) >> 16)
                    + (u32)(((s32)g_egcore_party_status.stat_1e * 30) / 999);
                if (resist < roll) {
                    passed = 0;
                }
            }

            if (passed != 0) {
                u32 stat_thresh = (u32)(((s32)g_egcore_party_status.stat_20 * 100) / 999);
                u32 roll = ((u32)(rand() & 0xFFFF) * 100U) >> 16;

                if (roll >= stat_thresh) {
                    s32 base_dur;
                    s32 delta;
                    u32 cur;

                    if (slot_idx == 0) {
                        base_dur = 0x0E10;
                    } else if (slot_idx == 1) {
                        base_dur = 0x01C2;
                    } else {
                        base_dur = 0x4650;
                    }

                    delta = (((base_dur * tier_weight) / 10) * (100 - (s32)g_egcore_party_status.rate_72)) / 100;
                    cur = (u32)(*timers[slot_idx]);
                    if ((s32)(0xFFFFU - cur) < delta) {
                        *timers[slot_idx] = 0xFFFFU;
                    } else {
                        *timers[slot_idx] = (u16)(cur + (u32)delta);
                    }

                    if (slot_idx == 1) {
                        s32 max_dur = base_dur * 2;
                        if (max_dur < (s32)(*timers[1])) {
                            *timers[1] = (u16)max_dur;
                        }
                    } else {
                        if (*timers[slot_idx] > 0x8CA0U) {
                            *timers[slot_idx] = 0x8CA0U;
                        }
                    }
                }
            }
        }
    }
}

void EgAnim_UpdateStatusTimersAndRegen(void) {
    u8 action_mode;
    s32 party_idx;
    u32 rem;
    s32 i;

    if (g_egcore_overlay_locked != 0) {
        return;
    }

    action_mode = g_egfield_player_status.action_mode_40;
    if ((action_mode == 10U)
        || ((action_mode == 7U) && ((g_egfield_player_status.state_73 == 2) || (g_egfield_player_status.state_70 >= 2)))) {
        g_egcore_hud_overlay.counter_28 = 0xB4U;
        g_egfield_spawn_pos.stat_2a6 = 0;
    } else if ((action_mode == 7U) && (g_egfield_spawn_pos.node_118->mode_06 == 5U)) {
        if (((g_egcore_party_status.flags_00 >> 2) & 1U) != 0U) {
            f32 byte_03_f = (f32)(u8)(g_egcore_party_status.flags_00 >> 24);
            f32 thresh = g_egfield_player_status.float_94 * 255.0f;
            if (byte_03_f < thresh) {
                g_egfield_spawn_pos.stat_2a6 = 0;
            } else {
                s32 drain = (s32)(((f32)g_egfield_player_status.short_9a * g_egfield_player_status.float_94 * 255.0f) / byte_03_f);
                g_egfield_spawn_pos.stat_2a6 = (s16)((u32)g_egfield_spawn_pos.stat_2a6 - (u32)drain);
            }
        } else {
            g_egfield_spawn_pos.stat_2a6 = 0;
        }
    } else if (action_mode == 2U) {
        s32 s18 = (g_egcore_party_status.stat_18 < 300) ? 300 : ((g_egcore_party_status.stat_18 > 800) ? 800 : (s32)g_egcore_party_status.stat_18);
        s32 s1a = (g_egcore_party_status.stat_1a < 300) ? 300 : ((g_egcore_party_status.stat_1a > 800) ? 800 : (s32)g_egcore_party_status.stat_1a);
        s32 s24 = (g_egcore_party_status.stat_24 < 3000) ? 3000 : (s32)g_egcore_party_status.stat_24;
        s32 denom = (s24 * (s18 + s1a)) / 5;
        s32 step = ((s32)g_egfield_spawn_pos.stat_2a0 * 1000) / denom;
        if (step == 0) {
            g_egfield_spawn_pos.stat_2a6 = (s16)(g_egfield_spawn_pos.stat_2a6 - 1);
        } else {
            g_egfield_spawn_pos.stat_2a6 = (s16)(g_egfield_spawn_pos.stat_2a6 - step);
        }
        if (g_egfield_spawn_pos.stat_2a6 < 0) {
            g_egfield_spawn_pos.stat_2a6 = 0;
        }
        if ((u16)g_egfield_spawn_pos.stat_2a6 == 0U) {
            g_egcore_hud_overlay.counter_28 = 0x3CU;
        }
    } else if (action_mode != 9U) {
        if ((g_egcore_hud_overlay.counter_28 == 0U) && (g_egfield_spawn_pos.stat_2a0 > 0)) {
            s32 step = ((s32)g_egcore_party_status.stat_24 * (s32)g_egcore_party_status.stat_18 * 2)
                / ((s32)g_egfield_spawn_pos.stat_2a0 * 24);
            if (step == 0) {
                g_egfield_spawn_pos.stat_2a6 = (s16)(g_egfield_spawn_pos.stat_2a6 + 1);
            } else {
                g_egfield_spawn_pos.stat_2a6 = (s16)(g_egfield_spawn_pos.stat_2a6 + step);
            }
        }
    }

    if (g_egfield_spawn_pos.stat_2a0 < 0) {
        g_egfield_spawn_pos.stat_2a0 = 0;
    }
    if (g_egcore_party_status.stat_24 < g_egfield_spawn_pos.stat_2a0) {
        g_egfield_spawn_pos.stat_2a0 = g_egcore_party_status.stat_24;
    }
    if (g_egfield_spawn_pos.stat_2a6 < 0) {
        g_egfield_spawn_pos.stat_2a6 = 0;
    }
    if (g_egfield_spawn_pos.stat_2a0 < g_egfield_spawn_pos.stat_2a6) {
        g_egfield_spawn_pos.stat_2a6 = g_egfield_spawn_pos.stat_2a0;
    }

    rem = g_egequip_default_state_id % 1800U;
    for (i = 4; i >= 0; i--) {
        if (rem == (u32)(s32)g_egcore_hud_overlay.timer_targets[i]) {
            EgScript_UpdateEquipDurability(i, 2, 0);
        }
    }

    party_idx = (s32)(g_egcore_party_status.flags_00 & 1U);
    if (g_egcore_party_status.timer_60[party_idx] != 0U) {
        if ((g_egequip_default_state_id % 60U) == 0U) {
            s16 hp = (s16)((s32)g_egfield_spawn_pos.stat_2a0 - 8);
            g_egfield_spawn_pos.stat_2a0 = (hp < 0) ? (s16)0 : hp;
        }
        g_egcore_party_status.timer_60[party_idx] = (u16)(g_egcore_party_status.timer_60[party_idx] - 1U);
    }

    if (g_egcore_party_status.timer_64[party_idx] != 0U) {
        g_egcore_party_status.timer_64[party_idx] = (u16)(g_egcore_party_status.timer_64[party_idx] - 1U);
    }
    if (g_egcore_party_status.timer_68[party_idx] != 0U) {
        g_egcore_party_status.timer_68[party_idx] = (u16)(g_egcore_party_status.timer_68[party_idx] - 1U);
    }
    if (g_egcore_party_status.timer_6c[party_idx] != 0U) {
        g_egcore_party_status.timer_6c[party_idx] = (u16)(g_egcore_party_status.timer_6c[party_idx] - 1U);
    }

    if ((g_egfield_spawn_pos.stat_2a0 > 0) && (g_egfield_player_status.state_70 != 0)) {
        u32 period = 100U / (u32)(s32)g_egfield_player_status.state_70;
        if ((g_egequip_default_state_id % period) == 0U) {
            s16 hp = (s16)((s32)g_egfield_spawn_pos.stat_2a0 + 1);
            g_egfield_spawn_pos.stat_2a0 = (g_egcore_party_status.stat_24 < hp) ? g_egcore_party_status.stat_24 : hp;
        }
    }
}

u32 EgAnim_UpdateTexWorkFadeState(void) {
    EgAnimW7TexWorkBuf *work = g_eganim_tex_work_buf;
    s32 i;

    work->frame_counter_10++;
    if (work->slot_alphas_20[(s32)work->target_idx_02 - 1] == 0x80) {
        if (g_egcombat_color_slots[5] == 1U) {
            if (work->state_01 == 3U) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
                work = g_eganim_tex_work_buf;
                if (work->next_idx_03 < work->max_idx_04) {
                    work->next_idx_03 = (s8)((u8)work->target_idx_02 + 1U);
                    work->state_01 = 2U;
                } else {
                    work->state_01 = 4U;
                }
            }
        } else if (g_egcombat_color_slots[7] == 1U) {
            if (work->state_01 == 3U) {
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, -1, 0, 0x3F, -1);
                work = g_eganim_tex_work_buf;
                if (work->next_idx_03 >= 2) {
                    work->next_idx_03 = (s8)((u8)work->target_idx_02 - 1U);
                    work->state_01 = 2U;
                } else {
                    work->state_01 = 4U;
                }
            }
        }
    }

    work = g_eganim_tex_work_buf;
    if (work->state_01 != 4U) {
        for (i = 0; i < 8; i++) {
            s32 target = ((i == ((s32)work->target_idx_02 - 1)) || (i == ((s32)work->next_idx_03 - 1))) ? 0x80 : 0;
            Math_StepTowardS32(target, &work->slot_alphas_20[i], 8);
            work = g_eganim_tex_work_buf;
        }
    }

    if (work->state_01 == 1U) {
        if (work->slot_alphas_20[(s32)work->target_idx_02 - 1] == 0x80) {
            if (Math_StepTowardS32(0x80, &work->fade_alpha_14, 8) == -1) {
                g_eganim_tex_work_buf->state_01 = 3U;
            }
        }
    } else if (work->state_01 == 2U) {
        if (work->slot_alphas_20[(s32)work->target_idx_02 - 1] == 0x80) {
            if (Math_StepTowardS32(0, &work->fade_alpha_14, 8) == -1) {
                g_eganim_tex_work_buf->state_01 = 1U;
                g_eganim_tex_work_buf->target_idx_02 = g_eganim_tex_work_buf->next_idx_03;
            }
        }
    } else if (work->state_01 == 4U) {
        if (Math_StepTowardS32(0, &work->fade_alpha_14, 8) == -1) {
            for (i = 7; i >= 0; i--) {
                Math_StepTowardS32(0, &g_eganim_tex_work_buf->slot_alphas_20[i], 8);
            }
            work = g_eganim_tex_work_buf;
            if (work->slot_alphas_20[(s32)work->target_idx_02 - 1] == 0) {
                work->state_01 = 5U;
            }
        }
    }

    return (u32)g_eganim_tex_work_buf->state_01;
}

void EgAnim_DrawHudPanels(u32 alpha) {
    f32 x_coords[3];
    f32 y_coords[3];
    EgAnimW7Rgba rgba;
    u64 tex0_qwords[3];
    EgAnimW7SpriteQword *pkt_base;
    EgAnimW7SpriteQword *pkt_end;
    s32 i;

    for (i = 0; i < 3; i++) {
        x_coords[i] = g_eganim_w7_preview_x_coords[i];
        y_coords[i] = g_eganim_w7_preview_y_coords[i];
        tex0_qwords[i] = g_eganim_w7_preview_tex0_qwords[i];
    }

    rgba.r = alpha;
    rgba.g = alpha;
    rgba.b = alpha;
    rgba.a = 0x80U;

    pkt_base = eganim_w7_gif_qword_buf(g_egcore_gif_buffer_index);
    eganim_w7_write_qword_u32(&pkt_base[0], 0x8005U, 0x10000000U, 0x0EU, 0U);
    eganim_w7_write_qword_u64(&pkt_base[1], 0x00000000FFFF0000ULL, 0x3FULL);
    eganim_w7_write_qword_u64(&pkt_base[2], 5ULL, 8ULL);
    eganim_w7_write_qword_u64(&pkt_base[3], 0x00033001ULL, 0x47ULL);
    eganim_w7_write_qword_u64(&pkt_base[4], 0x44ULL, 0x42ULL);
    eganim_w7_write_qword_u64(&pkt_base[5], 0x60ULL, 0x14ULL);
    eganim_w7_send_scratchpad(pkt_base, &pkt_base[6]);
    eganim_w7_toggle_gif_buffer();

    for (i = 0; i < 3; i++) {
        const EgAnimW7SpriteDesc *desc = &g_eganim_w7_hud_panel_descs[i];
        s32 width = (s32)(f32)desc->width_08;
        s32 height = (s32)(f32)(desc->height_0c / 2);

        pkt_base = eganim_w7_gif_qword_buf(g_egcore_gif_buffer_index);
        eganim_w7_write_qword_u32(&pkt_base[0], 1U, 0x10000000U, 0x0EU, 0U);
        eganim_w7_write_qword_u64(&pkt_base[1], tex0_qwords[i], 6ULL);
        eganim_w7_write_qword_u32(&pkt_base[2], 0x8002U, 0x30AB4000U, 0x513U, 0U);

        pkt_end = EgBoot_AppendSpriteGifQuad(
            &pkt_base[3],
            eganim_w7_desc_as_qwords(desc),
            eganim_w7_rgba_as_qword(&rgba),
            (s32)x_coords[i],
            (s32)y_coords[i],
            width,
            height
        );
        eganim_w7_send_scratchpad(pkt_base, pkt_end);
        eganim_w7_toggle_gif_buffer();
    }
}

void EgAnim_DrawHudGaugeBar(void) {
    EgAnimW7HudMenuLayout *layout = g_eganim_hud_menu_layout;
    EgAnimW7Rgba rgba;
    f32 pos_x;
    f32 pos_y;
    s32 row;
    u32 x_bits;
    EgAnimW7SpriteQword *pkt_base;
    EgAnimW7SpriteQword *pkt_end;

    rgba.r = 0x70U;
    rgba.g = 0x70U;
    rgba.b = 0x70U;
    rgba.a = layout->alpha_20;

    pos_x = ((layout->flags_03 & 1U) != 0U) ? 336.0f : 56.0f;
    x_bits = (layout->val_14 >> 2) & 7U;
    pos_x += (f32)x_bits;

    row = (s32)(s8)layout->flags_03 / 2;
    pos_y = ((f32)row * 24.0f) + 48.0f + 4.0f;

    pkt_base = eganim_w7_gif_qword_buf(g_egcore_gif_buffer_index);
    eganim_w7_write_qword_u32(&pkt_base[0], 5U, 0x10000000U, 0x0EU, 0U);
    eganim_w7_write_qword_u64(&pkt_base[1], 0x00000000FFFF0000ULL, 0x3FULL);
    eganim_w7_write_qword_u64(&pkt_base[2], 0x00033001ULL, 0x47ULL);
    eganim_w7_write_qword_u64(&pkt_base[3], 0x44ULL, 0x42ULL);
    eganim_w7_write_qword_u64(&pkt_base[4], 0x60ULL, 0x14ULL);
    eganim_w7_write_qword_u64(&pkt_base[5], 0x8007FD05A130BA40ULL, 6ULL);
    eganim_w7_write_qword_u32(&pkt_base[6], 0x8002U, 0x30AB4000U, 0x513U, 0U);

    pkt_end = EgBoot_AppendSpriteGifQuad(
        &pkt_base[7],
        eganim_w7_desc_as_qwords(&g_eganim_w7_hud_gauge_desc),
        eganim_w7_rgba_as_qword(&rgba),
        (s32)pos_x,
        (s32)pos_y,
        (s32)(f32)g_eganim_w7_hud_gauge_desc.width_08,
        (s32)(f32)g_eganim_w7_hud_gauge_desc.height_0c
    );
    eganim_w7_send_scratchpad(pkt_base, pkt_end);
    eganim_w7_toggle_gif_buffer();
}

void EgAnim_DrawEquipSlotIcons(s32 slot_a, s32 slot_b) {
    EgAnimW7Rgba rgba_dark;
    EgAnimW7SpriteQword rgba_light;
    s32 slots[2];
    EgAnimW7SpriteQword *pkt_base;
    EgAnimW7SpriteQword *pkt_end;
    s32 i;

    slots[0] = slot_a;
    slots[1] = slot_b;

    rgba_dark.r = 0U;
    rgba_dark.g = 0U;
    rgba_dark.b = 0U;
    rgba_dark.a = 0x60U;

    rgba_light = g_eganim_w7_equip_rgba_qword;

    pkt_base = eganim_w7_gif_qword_buf(g_egcore_gif_buffer_index);
    eganim_w7_write_qword_u32(&pkt_base[0], 2U, 0x10000000U, 0x0EU, 0U);
    eganim_w7_write_qword_u64(&pkt_base[1], 0x00033001ULL, 0x47ULL);
    eganim_w7_write_qword_u64(&pkt_base[2], 0x44ULL, 0x42ULL);
    eganim_w7_write_qword_u32(&pkt_base[3], 0x8002U, 0x20234000U, 0x51U, 0U);

    pkt_end = EgBoot_AppendSpriteGifQuad(
        &pkt_base[4],
        NULL,
        eganim_w7_rgba_as_qword(&rgba_dark),
        0x176,
        0xCB,
        0xE0,
        0x0E
    );
    eganim_w7_send_scratchpad(pkt_base, pkt_end);
    eganim_w7_toggle_gif_buffer();

    for (i = 0; i < 2; i++) {
        const EgAnimW7SpriteDesc *frame_desc = &g_eganim_w7_equip_frame_descs[i];
        const EgAnimW7SpriteDesc *icon_desc = &g_eganim_w7_equip_slot_descs[slots[i]];
        f32 frame_x = ((f32)i * 100.0f) + 384.0f;
        f32 icon_x = ((f32)i * 100.0f) + 406.0f;

        pkt_base = eganim_w7_gif_qword_buf(g_egcore_gif_buffer_index);
        eganim_w7_write_qword_u32(&pkt_base[0], 4U, 0x10000000U, 0x0EU, 0U);
        eganim_w7_write_qword_u64(&pkt_base[1], 0x00033001ULL, 0x47ULL);
        eganim_w7_write_qword_u64(&pkt_base[2], 0x44ULL, 0x42ULL);
        eganim_w7_write_qword_u64(&pkt_base[3], 0x60ULL, 0x14ULL);
        eganim_w7_write_qword_u64(&pkt_base[4], 0x8007F18599307B20ULL, 6ULL);
        eganim_w7_write_qword_u32(&pkt_base[5], 0x8002U, 0x30AB4000U, 0x513U, 0U);

        pkt_end = EgBoot_AppendSpriteGifQuad(
            &pkt_base[6],
            eganim_w7_desc_as_qwords(frame_desc),
            &rgba_light,
            (s32)frame_x,
            0xCC,
            (s32)(f32)frame_desc->width_08,
            (s32)(f32)frame_desc->height_0c
        );

        eganim_w7_write_qword_u32(&pkt_end[0], 4U, 0x10000000U, 0x0EU, 0U);
        eganim_w7_write_qword_u64(&pkt_end[1], 0x00033001ULL, 0x47ULL);
        eganim_w7_write_qword_u64(&pkt_end[2], 0x44ULL, 0x42ULL);
        eganim_w7_write_qword_u64(&pkt_end[3], 0x60ULL, 0x14ULL);
        eganim_w7_write_qword_u64(&pkt_end[4], 0x8007FCC621412040ULL, 6ULL);
        eganim_w7_write_qword_u32(&pkt_end[5], 0x8002U, 0x30AB4000U, 0x513U, 0U);

        pkt_end = EgBoot_AppendSpriteGifQuad(
            &pkt_end[6],
            eganim_w7_desc_as_qwords(icon_desc),
            &rgba_light,
            (s32)icon_x,
            0xCD,
            (s32)(f32)icon_desc->width_08,
            (s32)(f32)icon_desc->height_0c
        );

        eganim_w7_send_scratchpad(pkt_base, pkt_end);
        eganim_w7_toggle_gif_buffer();
    }
}

EgAnimW7DetailSpriteWidget *EgAnim_CreateDetailSpriteWidget(
    s32 item_id,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    s32 init_now,
    s32 layer_z
) {
    EgAnimW7DetailSpriteWidget *widget = PoolAlpha_AllocSlot();
    EgAnimW7BoxRect rect;
    u8 icon_id;
    s32 slot_mod;
    u64 tex0;
    void *tex_entry;

    if (widget == NULL) {
        return NULL;
    }

    widget->active = 0U;
    widget->alpha_38 = (u8)alpha;
    widget->pos_x_2c = pos_x;
    widget->pos_y_30 = pos_y;
    widget->item_id_28 = item_id;
    widget->layer_z_34 = layer_z;
    widget->draw_pending_39 = 0U;

    rect.x = pos_x - 2;
    rect.y = pos_y - 2;
    rect.w = 0x5E;
    rect.h = 0x5E;
    widget->panel = EgWorld_CreateWindowRectTask(&rect, 0x00C0A020U, 0x00605010U, 0x00101010U, layer_z);

    icon_id = g_eganim_icon_lookup[item_id];
    slot_mod = item_id % 15;
    if (GlobalFlag_TestBitMask((s32)icon_id) != 0U) {
        u32 bank_off = g_eganim_texture_bank->entry_offsets_30[(s32)icon_id];
        tex_entry = eganim_w7_tex_bank_entry(g_eganim_texture_bank, bank_off);
    } else {
        u32 bank_off = g_eganim_texture_bank->fallback_off_0c + 0x10U;
        tex_entry = eganim_w7_tex_bank_entry(g_eganim_texture_bank, bank_off);
    }

    tex0 = (u64)((u32)slot_mod * 0x44U + 0x2740U)
        | 0x1D308000ULL
        | (0x8000ULL << 48)
        | ((u64)((u32)slot_mod * 0x44U + 0x2780U) << 37)
        | (0xB800ULL << 19);

    widget->tex0_20 = tex0;
    eganim_w7_write_tex0_at(tex_entry, tex0);
    EgField_UploadTexAndClut(tex_entry);

    if (init_now != 0) {
        TaskNode_ResetTransform(widget->panel);
        widget->sprite_a = NULL;
        widget->sprite_b = NULL;
        widget->sprite_c = NULL;
        widget->update_fn = EgAnim_InitListMenuSprites;
    } else {
        widget->panel->state_40 = 1;
        EgAnim_InitListMenuSprites(widget);
    }

    return widget;
}

void EgAnim_UpdateDualFadeTask(EgAnimW7DualFadeTask *task) {
    EgAnimW7DualFadeBody *body = &task->body;
    s32 i;

    if (body->paused_84 == 0) {
        EgAnimW7CameraScrollVel *scroll = body->cam_node_34->vel_ptr_14;

        if (g_egcombat_color_slots[4] != 0U) {
            scroll->vel_30 = 0.0f;
            scroll->pos_14 = g_eganim_w7_scroll_reset_pos;
            scroll->vel_34 = 0.0f;
            scroll->vel_38 = 0.0f;
        }

        scroll->step_24 = 0.0f;
        if (g_egcombat_color_slots[8] != 0U) {
            scroll->step_24 = g_eganim_w7_scroll_rate_fast;
        } else if (g_egcombat_color_slots[11] != 0U) {
            scroll->step_24 = g_eganim_w7_scroll_rate_slow;
        }

        if (g_egcombat_color_slots[12] != 0U) {
            scroll->vel_38 += body->delta_08;
            if (scroll->vel_38 > scroll->max_z_70) {
                scroll->vel_38 = scroll->max_z_70;
            }
        } else if (g_egcombat_color_slots[9] != 0U) {
            scroll->vel_38 -= body->delta_08;
            if (scroll->vel_38 < -task->limit_z_a0) {
                scroll->vel_38 = -task->limit_z_a0;
            }
        }

        if (g_egcombat_color_slots[0] != 0U) {
            scroll->vel_34 -= body->delta_04;
            if (scroll->vel_34 < -task->limit_y_9c) {
                scroll->vel_34 = -task->limit_y_9c;
            }
        } else if (g_egcombat_color_slots[1] != 0U) {
            scroll->vel_34 += body->delta_04;
            if (scroll->vel_34 > task->limit_y_9c) {
                scroll->vel_34 = task->limit_y_9c;
            }
        }

        if (g_egcombat_color_slots[2] != 0U) {
            scroll->vel_30 -= body->delta_00;
            if (scroll->vel_30 < -task->limit_x_98) {
                scroll->vel_30 = -task->limit_x_98;
            }
        } else if (g_egcombat_color_slots[3] != 0U) {
            scroll->vel_30 += body->delta_00;
            if (scroll->vel_30 > task->limit_x_98) {
                scroll->vel_30 = task->limit_x_98;
            }
        }
    }

    if ((g_egcombat_color_slots[7] == 1U) || (g_egcombat_color_slots[5] == 1U)) {
        EgAnimW7DualFadeSubObj *sub = &body->sub_70->obj;

        body->child_30->dismiss_20 = 1U;
        body->child_30 = NULL;

        for (i = 0; i < 12; i++) {
            if (body->slots_40[i] != NULL) {
                body->slots_40[i]->dismiss_06 = 1U;
            }
        }

        for (i = 0; i < 8; i++) {
            if (sub->ptrs_00[i] != NULL) {
                sub->ptrs_00[i]->dismiss_06 = 1U;
            }
            if (sub->ptrs_20[i] != NULL) {
                sub->ptrs_20[i]->dismiss_06 = 1U;
            }
            if ((i < 4) && (sub->panels_78[i] != NULL)) {
                sub->panels_78[i]->state_40 = 1;
            }
            if (i < 7) {
                if (sub->extra_40[i] != NULL) {
                    sub->extra_40[i]->dismiss_06 = 1U;
                }
                sub->panel_5c[i]->state_40 = 1;
            }
        }

        if (body->sub_70 != NULL) {
            body->sub_70->dismiss_06 = 1U;
        }

        EgWorld_StartFadeOut(body->fade_38);
        EgWorld_StartFadeOut(body->fade_3c);

        if (body->cam_node_34 != NULL) {
            body->cam_node_34->dismiss_18 = 1U;
            body->cam_node_34 = NULL;
        }

        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, 0x3C, 0, 0x40, -1);
        task->callback = EgWorld_FinishDualFadeTask;
    }
}
