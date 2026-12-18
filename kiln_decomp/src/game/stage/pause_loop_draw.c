#include "stage/pause_loop_draw.h"

static void egstage_w8_play_sfx(s32 slot) {
    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, slot, -1, 0, 0x3F, -1);
}

static s32 egstage_w8_tab_x_offset(u32 tab) {
    switch (tab) {
        case 0U:
            return 0x66;
        case 2U:
            return 0x52;
        case 3U:
            return 0x5D;
        case 1U:
        case 4U:
            return 0x70;
        case 5U:
            return 0x53;
        default:
            return 0;
    }
}

static s32 egstage_w8_row_dx_offset(u32 row) {
    switch (row) {
        case 0U:
            return 0x38;
        case 1U:
            return 0x5E;
        case 2U:
            return 0x2A;
        case 3U:
            return 0x4E;
        case 4U:
            return 0x5A;
        case 5U:
            return 0x46;
        default:
            return 0;
    }
}

static s32 egstage_w8_main_cursor_string_id(u32 cursor) {
    switch (cursor) {
        case 0U:
            return 0x0F;
        case 1U:
            return 0x10;
        case 2U:
            return 0x11;
        case 3U:
            return 0x12;
        case 4U:
            return 0x13;
        case 5U:
            return 0x14;
        default:
            return 0;
    }
}

static s32 egstage_w8_sub_cursor_string_id(u32 sub_cursor) {
    switch (sub_cursor) {
        case 0U:
            return 0x21;
        case 1U:
            return 0x22;
        case 2U:
            return 0x23;
        case 3U:
            return 0x24;
        case 4U:
            return 0x25;
        case 5U:
            return 0x26;
        default:
            return 0;
    }
}

static void egstage_w8_save_field_state(EgStageW8SubMenu *submenu) {
    EgStageW8EntityNode *spawn = &g_egfield_spawn_pos;

    submenu->saved_pos_150 = spawn->pos;
    submenu->saved_rot_160 = spawn->rot;
    submenu->saved_cam_pos_170 = g_egfield_w8_cam_pos[0];
    submenu->saved_cam_target_180 = g_egfield_w8_cam_pos[1];
    submenu->saved_mat_190 = spawn->render_data->mat_a;
    submenu->saved_mat_1d0 = spawn->render_data->mat_b;
}

static void egstage_w8_restore_field_state(const EgStageW8SubMenu *submenu) {
    EgStageW8EntityNode *spawn = &g_egfield_spawn_pos;

    spawn->pos = submenu->saved_pos_150;
    spawn->rot = submenu->saved_rot_160;
    g_egfield_w8_cam_pos[0] = submenu->saved_cam_pos_170;
    g_egfield_w8_cam_pos[1] = submenu->saved_cam_target_180;
    spawn->render_data->mat_a = submenu->saved_mat_190;
    spawn->render_data->mat_b = submenu->saved_mat_1d0;
}

static void egstage_w8_init_preview_lighting(EgStageW8SubMenu *submenu) {
    f32 zero_val;

    g_egstage_w8_menu_cam_xform.pos.x = 0.0f;
    g_egstage_w8_menu_cam_xform.pos.y = -1983.0f;
    g_egstage_w8_menu_cam_xform.pos.z = -4383.0f;
    g_egstage_w8_menu_cam_xform.rot.x = egstage_w8_bits_to_f32(0xBDB2B8C2U);
    g_egstage_w8_menu_cam_xform.rot.y = 0.0f;
    g_egstage_w8_menu_cam_xform.rot.z = 0.0f;

    submenu->preview_light_a_210 = g_egboot_vif_init_block_a;
    submenu->preview_light_b_250 = g_egboot_vif_init_block_b;

    zero_val = g_egstage_w8_menu_cam_xform.pos.x;
    submenu->preview_light_a_210.rows[0].x = -1.0f;
    submenu->preview_light_a_210.rows[0].y = zero_val;
    submenu->preview_light_a_210.rows[0].z = zero_val;
    submenu->preview_light_a_210.rows[1].x = -1.0f;
    submenu->preview_light_a_210.rows[1].y = zero_val;
    submenu->preview_light_a_210.rows[1].z = zero_val;
    submenu->preview_light_a_210.rows[2].x = -1.0f;
    submenu->preview_light_a_210.rows[2].y = zero_val;
    submenu->preview_light_a_210.rows[2].z = zero_val;

    submenu->preview_light_b_250.rows[0].x = 0.6f;
    submenu->preview_light_b_250.rows[0].y = 0.5f;
    submenu->preview_light_b_250.rows[0].z = 0.5f;
    submenu->preview_light_b_250.rows[3].x = 0.6640625f;
    submenu->preview_light_b_250.rows[3].y = 0.625f;
    submenu->preview_light_b_250.rows[3].z = 0.546875f;
}

static void egstage_w8_init_menu_widgets(EgStageW8SubMenu *submenu) {
    s32 i;

    g_egcore_hud_overlay.category_15 = 0xFFU;
    g_egcore_hud_overlay.stat_sum_18 = (s16)g_egcore_party_status.hp_24;
    submenu->slot_active_3c6 = 1U;
    submenu->active_side_3de = (u8)(g_egcore_party_status.flags_00 & 1U);
    submenu->main_panel.tab_mode = (submenu->panel_lit_flag_390 == 0U) ? 1U : 0U;
    submenu->equip_394 = 0U;
    submenu->text_box_398.state = 0U;
    submenu->text_box_3a8.state = 0U;
    submenu->main_panel.timer_c = 0U;
    submenu->main_panel.timer_d = 0U;
    submenu->main_panel.timer_e = 0U;
    submenu->main_panel.timer_f = 0U;
    submenu->main_panel.cursor = 0U;
    submenu->main_panel.sub_cursor = ((g_egcore_hud_overlay.flags_2c & 0x200U) != 0U) ? 0U : 5U;
    g_egcore_hud_overlay.flags_2c |= 0x200U;

    submenu->panel.alpha = 0U;
    submenu->equip.alpha = 0U;
    submenu->status.alpha = 0U;
    submenu->item.fade_wait_a8 = 0U;
    submenu->sub_overlay_4c4 = 0U;
    submenu->submenu_lock_4e8 = 0U;
    submenu->panel.state = 0U;
    submenu->main_panel.alpha = 0U;
    submenu->equip.step = 0U;
    submenu->equip.pad_09 = 0U;
    submenu->equip.slot_category = 0U;

    for (i = 4; i >= 0; i--) {
        submenu->equip.slot_anim_timers[i] = 0x40U;
        submenu->equip.slot_pos[i].x = 0x20E;
        submenu->equip.slot_pos[i].y = 0x20;
    }

    submenu->equip.pending_431 = 0U;
    EgScript_ScanMinimumSlot(submenu);
    submenu->status.text_box.state = 0U;
    submenu->item.fade_wait_a9 = 0U;
    EgScript_RebuildEquipSlotList(&submenu->item.max_count);
    submenu->sub_mode_4c5 = 0U;
    submenu->cursor_4c6 = 0U;
    submenu->sub_val_4c7 = 0U;
    submenu->sub_state_4c8 = 0U;
    submenu->text_box_state_4b4 = 0U;
}

static void egstage_w8_update_overlay_and_equip_change(EgStageW8SubMenu *submenu) {
    if (g_egscript_overlay_config.active != 0U) {
        s32 step_res;

        g_egscript_overlay_config.mode_flag = 1U;
        step_res = EgWorld_StepFloatTowards(
            &g_egscript_overlay_config.secondary_alpha,
            g_egscript_overlay_config.primary_alpha,
            g_egscript_overlay_config.scale_w);
        if (step_res != -1) {
            g_egscript_overlay_config.mode_flag = 0U;
        }
        if ((g_egscript_overlay_config.mode_flag == 1U) && (g_egscript_overlay_config.secondary_alpha == 0.0f)) {
            submenu->equip.pending_431 = 0U;
            submenu->equip_changed = 0U;
            g_egscript_overlay_config.active = 0U;
        }
    }

    if ((submenu->equip.pending_431 != 0U) &&
        (g_egscript_overlay_config.secondary_alpha == 128.0f) &&
        (EgCombat_UpdateAllRenderSlots(1) != 0)) {
        u32 prev_side;
        u32 new_side;

        EgMenu_UploadVramTextures(0x18U);
        EgMenu_RebuildPlayer0FullEquipSlots();

        if (submenu->equip.pending_431 == 2U) {
            prev_side = ((g_egcore_party_status.flags_00 & 1U) != 0U) ? 0U : 1U;
            g_egcore_hud_overlay.saved_hp_40[prev_side] = (s16)g_egfield_spawn_pos.saved_hp_timer_2a0;
        }

        EgAnim_RecalcPartyEquipStats();

        if (submenu->equip.pending_431 == 2U) {
            new_side = g_egcore_party_status.flags_00 & 1U;
            if (g_egcore_hud_overlay.saved_hp_40[new_side] == 0) {
                g_egcore_hud_overlay.saved_hp_40[new_side] = (s16)g_egcore_party_status.hp_24;
            }
            g_egfield_spawn_pos.saved_hp_timer_2a0 = (u16)g_egcore_hud_overlay.saved_hp_40[new_side];
        }

        g_egcore_hud_overlay.stat_sum_18 = (s16)g_egcore_party_status.hp_24;
        EgCore_UpdateModelMatrixAndQuad(&g_egfield_spawn_pos);
        submenu->equip.pending_431 = 0U;
        submenu->equip_changed = 0U;

        if (EgScript_RebuildEquipSlotList(&submenu->item.max_count) != 0) {
            EgCombat_InitTextBox(&submenu->text_box_398, 0, 0, 0x80, StringTable_GetEntry(0, 0x15));
            egstage_w8_play_sfx(4);
        }
        EgScript_InitOverlayState(0);
    }
}

static s32 egstage_w8_step_menu_timers_and_hints(EgStageW8SubMenu *submenu) {
    EgStageW8MainPanel *main_panel = &submenu->main_panel;
    u32 anim_phase;

    if (submenu->menu_state == 0U) {
        if (main_panel->alpha != 0x80U) {
            main_panel->alpha += 4U;
        }
    } else {
        if (main_panel->alpha != 0U) {
            main_panel->alpha -= 4U;
        }
        if ((submenu->menu_state == 0x0EU) && (main_panel->alpha == 0U)) {
            submenu->menu_state = 0x0FU;
            return 1;
        }
    }

    if ((main_panel->tab_mode & 1U) != 0U) {
        if (main_panel->timer_c != 0U) {
            main_panel->timer_c -= 1U;
        } else if (main_panel->tab_mode == 3U) {
            main_panel->timer_d = 0x1AU;
        } else if (main_panel->timer_d < 0x1AU) {
            main_panel->timer_d += 1U;
        }
    } else {
        if (main_panel->tab_mode == 2U) {
            main_panel->timer_d = 0U;
        }
        if (main_panel->timer_d != 0U) {
            main_panel->timer_d -= 1U;
        } else if (main_panel->timer_c < 0x19U) {
            main_panel->timer_c += 1U;
        } else {
            main_panel->tab_mode = 0U;
        }
    }

    if ((submenu->menu_state == 0U) || (submenu->menu_state == 0x0EU)) {
        if (main_panel->timer_e != 0U) {
            main_panel->timer_e -= 1U;
        }
        if (main_panel->timer_f != 0U) {
            main_panel->timer_f -= 1U;
        }
    } else {
        if (main_panel->timer_e < 0x1AU) {
            main_panel->timer_e += 1U;
        }
        if (main_panel->timer_f < 0x1EU) {
            main_panel->timer_f += 1U;
        }
    }

    if ((submenu->menu_state == 0U) &&
        (main_panel->tab_mode == 1U) &&
        ((g_egcore_hud_overlay.flags_2c & 1U) == 0U)) {
        EgCombat_InitTextBox(&submenu->text_box_3a8, 0, 0, 0x40, StringTable_GetEntry(0, 6));
        egstage_w8_play_sfx(4);
        g_egcore_hud_overlay.flags_2c |= 1U;
    }

    if ((submenu->panel_lit_flag_390 == 1U) &&
        (submenu->menu_state == 0U) &&
        (main_panel->tab_mode == 0U) &&
        ((g_egcore_hud_overlay.flags_2c & 0x100U) == 0U)) {
        EgCombat_InitTextBox(&submenu->text_box_3a8, 0, 0, 0x40, StringTable_GetEntry(0, 0x0E));
        egstage_w8_play_sfx(4);
        g_egcore_hud_overlay.flags_2c |= 0x100U;
    }

    anim_phase = (g_egequip_default_state_id >> 1) % 0x0CU;
    if (anim_phase == 7U) {
        submenu->anim_x_393 = 4U;
    } else if (anim_phase == 8U) {
        submenu->anim_x_393 = 2U;
    } else if (anim_phase >= 9U) {
        submenu->anim_x_393 = 0U;
    } else {
        submenu->anim_x_393 = (u8)anim_phase;
    }

    return 0;
}

static void egstage_w8_draw_menu_strips_and_labels(EgStageW8SubMenu *submenu) {
    EgStageW8MainPanel *main_panel = &submenu->main_panel;
    const void *base_tex;
    s32 tab;
    s32 row;

    EgMenu_UploadVramTextures(0x0EU);
    EgBoot_SubmitGifTriplet(0x14U, 8U, 0U);
    EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 0, 0, 0, 1, 3);
    egstage_w8_reset_gif_cursor();

    base_tex = (submenu->panel_lit_flag_390 != 0U) ? &g_egstage_w8_hud_tex0_lit_tbl[0] : &g_egstage_w8_hud_tex0_dim_tbl[0];
    EgCore_EmitDmaTexSprite(base_tex, &g_egstage_w8_hud_glyph_a[0], 0, 0, 0x80, 0x80U, 1);

    base_tex = (submenu->panel_lit_flag_390 != 0U) ? &g_egstage_w8_hud_tex0_lit_tbl[1] : &g_egstage_w8_hud_tex0_dim_tbl[1];
    EgCore_EmitDmaTexSprite(base_tex, &g_egstage_w8_hud_glyph_a[0], 0x100, 0, 0x80, 0x80U, 1);

    base_tex = (submenu->panel_lit_flag_390 != 0U) ? &g_egstage_w8_hud_tex0_lit_tbl[2] : &g_egstage_w8_hud_tex0_dim_tbl[2];
    EgCore_EmitDmaTexSprite(base_tex, &g_egstage_w8_hud_glyph_a[1], 0x200, 0, 0x80, 0x80U, 1);
    EgCore_EmitDmaTexSprite(base_tex, &g_egstage_w8_hud_glyph_a[2], 0x200, 0x100, 0x80, 0x80U, 1);

    EgCore_FlushGifPacket(0x1C);
    EgBoot_SubmitGifTriplet(0x14U, 8U, 1U);
    egstage_w8_reset_gif_cursor();

    if ((submenu->panel_lit_flag_390 == 1U) && ((main_panel->timer_d != 0x1AU) || (main_panel->cursor != 0U))) {
        s32 tab_z = 0;
        s32 step_limit = 0x19;

        for (tab = 5; tab >= 0; tab--) {
            s32 y = (((s32)main_panel->timer_c < step_limit) ? (s32)main_panel->timer_c : step_limit) * 8 + 0x1F;
            s32 z_val;
            u32 color = (main_panel->cursor == (u8)tab) ? 0x80U : 0x40U;

            if ((main_panel->tab_mode >= 2U) && ((s32)main_panel->cursor == tab)) {
                z_val = 0x14;
            } else {
                z_val = tab_z + 2;
            }
            EgCore_EmitDmaTexSprite(&g_egstage_w8_hud_tex0_lit_tbl[3], &g_egcombat_w6_hud_glyph_table[8], 0x32, y, 0x80, color, z_val);
            tab_z += 3;
            step_limit -= 5;
        }
    }

    if (main_panel->tab_mode < 2U) {
        s32 base_y = 0xCD;
        s32 base_x = -0x23C;
        const void *strip_tex = (submenu->panel_lit_flag_390 != 0U) ? &g_egstage_w8_hud_tex0_lit_tbl[3] : &g_egmenu_w7_hud_tex0_base;

        for (row = 5; row >= 0; row--) {
            s32 x = (s32)main_panel->timer_d * 0x16 + base_x;
            s32 y = base_y + 0x1F;
            s32 z_val;
            u32 color;

            if (row != (s32)main_panel->sub_cursor) {
                x -= (s32)main_panel->timer_e * 0x16;
            }
            if (x >= 1) {
                x = 0;
            }
            if (row == (s32)main_panel->sub_cursor) {
                y -= (s32)main_panel->timer_f * 7;
            }
            if (y <= 0x1E) {
                y = 0x1F;
            }
            z_val = (row == (s32)main_panel->sub_cursor) ? 0x1C : 0x17;
            color = (row == (s32)main_panel->sub_cursor) ? 0x80U : 0x40U;
            EgCore_EmitDmaTexSprite(strip_tex, &g_egcombat_w6_hud_glyph_table[7], x, y, 0x80, color, z_val);
            base_y -= 0x29;
            base_x += 0x42;
        }
    }

    if ((main_panel->tab_mode == 1U) && (egstage_w8_panel_timers_df_mask(main_panel) == 0x1A00U)) {
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[15],
            (s32)submenu->anim_x_393 + 0x14,
            (s32)main_panel->sub_cursor * 0x29 + 0x2E,
            (s32)main_panel->alpha,
            0x80U,
            0x1F);
    } else if (main_panel->timer_c == 0x19U) {
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[15],
            (s32)submenu->anim_x_393 + 0x1E,
            (s32)main_panel->cursor * 0x28 + 0x2E,
            (s32)main_panel->alpha,
            0x80U,
            0x1F);
    }

    EgCore_FlushGifPacket(0x1C);
    EgBoot_SetGsTest(0x47, 1, 4, 0x80, 3, 0, 0, 1, 3);
    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

    egstage_w8_reset_gif_cursor();
    EgCore_EmitDmaAaLine(0x1E0, 0xEC, 0x94, 0x66, 0x40, (s32)g_egcore_hud_overlay.window_tint_04, 2);
    EgCore_EmitDmaAaLine(0x3C, 0x18A, 0x208, 0x20, 0x40, (s32)g_egcore_hud_overlay.window_tint_04, 2);
    EgCore_FlushGifPacket(0x14);

    egstage_w8_reset_gif_cursor();
    EgBoot_SetGsTest(0x47, 1, 0, 0, 3, 0, 0, 1, 3);

    if ((submenu->panel_lit_flag_390 == 1U) && ((main_panel->timer_d != 0x1AU) || (main_panel->cursor != 0U))) {
        for (tab = 5; tab >= 0; tab--) {
            s32 x_base = egstage_w8_tab_x_offset((u32)tab);
            s32 step_x = tab * 5;
            s32 y = (((s32)main_panel->timer_c < step_x) ? (s32)main_panel->timer_c : step_x) * 8 + 0x28;
            s32 z_val;
            u32 color = ((s32)main_panel->cursor == tab) ? 0x80U : 0x40U;

            if ((main_panel->tab_mode >= 2U) && ((s32)main_panel->cursor == tab)) {
                z_val = 0x15;
            } else {
                z_val = (5 - tab) * 3 + 3;
            }

            EgCore_EmitDmaTexSprite(
                &g_egcombat_w6_hud_slot_tex_pair[0],
                &g_egstage_w8_hud_glyph_a[10 + tab],
                x_base - 2,
                y + 2,
                0x7F,
                0x20U,
                z_val);
            EgCore_EmitDmaTexSprite(
                &g_egcombat_w6_hud_slot_tex_pair[0],
                &g_egstage_w8_hud_glyph_a[10 + tab],
                x_base,
                y,
                0x7F,
                color,
                z_val + 1);
        }
    }

    if (main_panel->tab_mode < 2U) {
        for (row = 5; row >= 0; row--) {
            s32 x = (s32)main_panel->timer_d * 0x16 + ((5 - row) * 0x42 - 0x23C);
            s32 y = row * 0x29 + 0x28;
            s32 z_val = (row == (s32)main_panel->sub_cursor) ? 0x20 : 0x19;
            s32 glyph_idx = (row != 0) ? (row + 3) : 9;
            s32 dx = egstage_w8_row_dx_offset((u32)row);
            u32 color = 0x6CU;

            if (row != (s32)main_panel->sub_cursor) {
                x -= (s32)main_panel->timer_e * 0x16;
            }
            if (x >= 1) {
                x = 0;
            }
            if (row == (s32)main_panel->sub_cursor) {
                y -= (s32)main_panel->timer_f * 7;
            }
            if (y <= 0x27) {
                y = 0x28;
            }

            EgCore_EmitDmaTexSprite(
                &g_egcombat_w6_hud_slot_tex_pair[0],
                &g_egstage_w8_hud_glyph_a[glyph_idx],
                x + dx + 2,
                y + 2,
                0x7F,
                0x20U,
                z_val);

            if ((submenu->menu_state == 0U) && ((s32)main_panel->sub_cursor == row)) {
                color = egstage_w8_glow_color();
            }
            EgCore_EmitDmaTexSprite(
                &g_egcombat_w6_hud_slot_tex_pair[0],
                &g_egstage_w8_hud_glyph_a[glyph_idx],
                x + dx,
                y,
                0x7F,
                color,
                z_val + 1);
        }
    }

    if (main_panel->tab_mode < 2U) {
        if (submenu->menu_state != 0U) {
            EgCombat_DrawEquipHudSlots(-1, -1, -1, -1, egstage_w8_main_panel_bytes(main_panel));
        } else if (main_panel->text_box.state != 0U) {
            if (main_panel->cursor == 2U) {
                EgCombat_DrawEquipHudSlots(-1, -1, 2, 3, egstage_w8_main_panel_bytes(main_panel));
            } else {
                EgCombat_DrawEquipHudSlots(-1, -1, -1, -1, egstage_w8_main_panel_bytes(main_panel));
            }
        } else {
            EgCombat_DrawEquipHudSlots(0, -1, 2, 3, egstage_w8_main_panel_bytes(main_panel));
        }
    } else {
        EgCombat_DrawEquipHudSlots(-1, -1, -1, -1, egstage_w8_main_panel_bytes(main_panel));
    }

    EgCore_FlushGifPacket(0x1C);
}

static void egstage_w8_draw_swap_dialog(const EgStageW8MainPanel *main_panel) {
    if (main_panel->text_box.state == 2U) {
        if (main_panel->cursor == 2U) {
            u32 col_top = (main_panel->sub_cursor != 0U) ? 0x20U : 0x60U;
            u32 col_bot = (main_panel->sub_cursor == 0U) ? 0x20U : 0x60U;

            egstage_w8_reset_gif_cursor();
            EgCore_EmitDmaRotatedTexQuad(&g_egstage_w8_hud_tex0_lit_tbl[5], &g_egstage_w8_swap_box_glyphs[0], 0x17C, 0xA0, 0x7F, col_top, 0x1D0D8);
            EgCore_EmitDmaRotatedTexQuad(&g_egstage_w8_hud_tex0_lit_tbl[5], &g_egstage_w8_swap_box_glyphs[1], 0xC6, 0xBE, 0x7F, col_bot, 0x1D0D8);
            EgCore_FlushGifPacket(0x34);

            if (main_panel->sub_cursor != 0U) {
                EgCore_DrawFormattedText(g_egstage_w8_str_d_daruis, 0x125, 0xC0, 0x7F, 0x1D4C0, 0x40, 0);
                EgCore_DrawFormattedText(g_egstage_w8_str_r_sharline, 0xFD, 0xE8, 0x7F, 0x1D4C0, 0x40, 1);
            } else {
                EgCore_DrawFormattedText(g_egstage_w8_str_r_daruis, 0x125, 0xC0, 0x7F, 0x1D4C0, 0x40, 1);
                EgCore_DrawFormattedText(g_egstage_w8_str_d_sharline, 0xFD, 0xE8, 0x7F, 0x1D4C0, 0x40, 0);
            }
        } else {
            EgCore_DrawFormattedText(g_egstage_w8_str_swap_prompt, 0xDC, 0xC0, 0x7F, 0x1D4C0, 0x40, 0);
        }
    }

    EgBoot_SetGsTest(0x47, 1, 0, 0, 3, 0, 0, 1, 3);
    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
}

static s32 egstage_w8_update_preview_rotation(EgStageW8SubMenu *submenu) {
    if (submenu->lock_timer == 0x24U) {
        if ((submenu->menu_state == 2U) ||
            (g_egmenu_fx_player_state->state_04 == 0x21U) ||
            (g_egcombat_color_slots[0].btn_square == 1U)) {
            submenu->lock_timer = 0x21U;
        }
    }

    if (submenu->lock_timer == 0x21U) {
        return 0;
    }

    if (g_egcombat_color_slots[1].dir_up != 0U) {
        if (g_egcombat_color_slots[1].dir_right != 0U) {
            submenu->preview_angle = 0x74;
        } else {
            submenu->preview_angle = (s16)(((s32)submenu->preview_angle + 0x14C) % (s32)EGSTAGE_W8_PREVIEW_PHASE_MOD);
        }
    } else if (g_egcombat_color_slots[1].dir_right != 0U) {
        submenu->preview_angle = (s16)(((s32)submenu->preview_angle + 1) % (s32)EGSTAGE_W8_PREVIEW_PHASE_MOD);
    }

    return (submenu->lock_timer == 0x24U) ? 1 : 0;
}

static void egstage_w8_handle_popup_dismiss(EgStageW8SubMenu *submenu) {
    const EgStageW8PadInput *pad = &g_egcombat_color_slots[0];

    if ((pad->btn_confirm == 1U) || (pad->btn_cross == 1U) || (pad->btn_cancel == 1U)) {
        submenu->repeat_state = 5U;
    }
    if ((submenu->repeat_state != 5U) || (egstage_w8_pad_confirm_cross_cancel_mask(pad) != 0U)) {
        return;
    }

    submenu->repeat_state = 0U;
    if (submenu->text_box_3a8.state != 0U) {
        submenu->text_box_3a8.state = 3U;
    } else {
        submenu->text_box_398.state = 3U;
    }
    egstage_w8_play_sfx(4);
}

static void egstage_w8_handle_confirm_dialog(EgStageW8SubMenu *submenu) {
    EgStageW8MainPanel *main_panel = &submenu->main_panel;
    const EgStageW8PadInput *pad = &g_egcombat_color_slots[0];

    if (pad->btn_cancel == 1U) {
        submenu->repeat_state = 4U;
    }
    if ((submenu->repeat_state == 4U) && (pad->btn_cancel == 0U)) {
        submenu->repeat_state = 0U;
        main_panel->text_box.state = 3U;
        egstage_w8_play_sfx(4);
    }

    if (pad->btn_cross == 1U) {
        submenu->repeat_state = 3U;
    }
    if ((submenu->repeat_state == 3U) && (pad->btn_cross == 0U)) {
        submenu->repeat_state = 0U;
        if (main_panel->cursor == 2U) {
            u32 active_side = g_egcore_party_status.flags_00 & 1U;
            if ((u32)main_panel->sub_cursor != active_side) {
                u32 new_side;

                EgEquip_UpdateLockedTarget();
                g_egcore_hud_overlay.save_slot_34[active_side] = (s16)g_egequip_reward_table;
                g_egcore_hud_overlay.save_area_38[active_side] = (s16)g_eganim_default_area;
                g_egcore_hud_overlay.save_target_3c[active_side] = (s16)g_egequip_locked_target_id;
                g_egcore_party_status.flags_00 = (g_egcore_party_status.flags_00 & ~1U) | (u32)(main_panel->sub_cursor & 1U);
                EgScript_ScanMinimumSlot(submenu);
                submenu->equip_394 = 2U;
                submenu->menu_state = 0x0EU;
                submenu->equip.pending_431 = 2U;

                new_side = g_egcore_party_status.flags_00 & 1U;
                g_eganim_scene_slot = (s32)new_side;
                g_egcombat_prev_menu_state = (s32)g_egcore_hud_overlay.save_slot_34[new_side];
                g_egequip_locked_target_id = (u16)g_egcore_hud_overlay.save_target_3c[new_side];
                EgScript_InitOverlayState(1);
                egstage_w8_play_sfx(0x0E);
            } else {
                egstage_w8_play_sfx(4);
            }
        }
        if (main_panel->cursor == 5U) {
            submenu->equip_394 = 1U;
            submenu->menu_state = 0x0EU;
            EgScript_InitOverlayState(1);
            egstage_w8_play_sfx(0x0E);
        }
        main_panel->text_box.state = 3U;
    }

    if (main_panel->cursor == 2U) {
        if (egstage_w8_pad_repeat(pad->dir_up) != 0) {
            main_panel->sub_cursor = (main_panel->sub_cursor == 0U) ? 1U : 0U;
            egstage_w8_play_sfx(0);
        } else if (egstage_w8_pad_repeat(pad->dir_down) != 0) {
            main_panel->sub_cursor = (main_panel->sub_cursor == 0U) ? 1U : 0U;
            egstage_w8_play_sfx(0);
        }
    }
}

static void egstage_w8_skip_locked_swap_option(EgStageW8MainPanel *main_panel, u8 fallback_cursor) {
    u32 side;

    if (g_egequip_reward_table == 0x0FU) {
        main_panel->cursor = fallback_cursor;
        return;
    }
    if ((u16)(g_egequip_reward_table - 0x11U) < 2U) {
        return;
    }
    if (g_egequip_reward_table == 0x24U) {
        return;
    }

    side = g_egcore_party_status.flags_00 & 1U;
    if ((side == 0U) && (g_egcore_hud_overlay.save_slot_34[1] == 0x1D) && (FlagTable_GetBit(0, 0) != 0)) {
        main_panel->cursor = fallback_cursor;
        side = g_egcore_party_status.flags_00 & 1U;
    }
    if ((side == 1U) && (g_egcore_hud_overlay.save_slot_34[0] == 0x10) && (FlagTable_GetBit(1, 1) != 0)) {
        main_panel->cursor = fallback_cursor;
    }
}

static void egstage_w8_handle_main_menu_input(EgStageW8SubMenu *submenu) {
    EgStageW8MainPanel *main_panel = &submenu->main_panel;
    const EgStageW8PadInput *pad = &g_egcombat_color_slots[0];

    if (main_panel->tab_mode == 0U) {
        if (pad->btn_confirm == 1U) {
            submenu->repeat_state = 1U;
        }
        if ((submenu->repeat_state == 1U) && (pad->btn_confirm == 0U)) {
            s32 str_idx = egstage_w8_main_cursor_string_id((u32)main_panel->cursor);

            submenu->repeat_state = 0U;
            EgCombat_InitTextBox(&submenu->text_box_398, 0, 0, 0x40, StringTable_GetEntry(0, str_idx));
            egstage_w8_play_sfx(4);
        }

        if (egstage_w8_pad_repeat(pad->dir_up) != 0) {
            main_panel->cursor = (u8)(((s32)main_panel->cursor + 5) % 6);
            if (main_panel->cursor == 2U) {
                egstage_w8_skip_locked_swap_option(main_panel, 1U);
            }
            egstage_w8_play_sfx(0);
        } else if (egstage_w8_pad_repeat(pad->dir_down) != 0) {
            main_panel->cursor = (u8)(((s32)main_panel->cursor + 1) % 6);
            if (main_panel->cursor == 2U) {
                egstage_w8_skip_locked_swap_option(main_panel, 3U);
            }
            egstage_w8_play_sfx(0);
        }
    } else {
        if (pad->btn_confirm == 1U) {
            submenu->repeat_state = 1U;
        }
        if ((submenu->repeat_state == 1U) && (pad->btn_confirm == 0U)) {
            s32 str_idx = egstage_w8_sub_cursor_string_id((u32)main_panel->sub_cursor);

            submenu->repeat_state = 0U;
            EgCombat_InitTextBox(&submenu->text_box_398, 0, 0, 0x40, StringTable_GetEntry(0, str_idx));
            egstage_w8_play_sfx(4);
        }

        if (egstage_w8_pad_repeat(pad->dir_up) != 0) {
            main_panel->sub_cursor = (u8)(((s32)main_panel->sub_cursor + 5) % 6);
            egstage_w8_play_sfx(0);
        } else if (egstage_w8_pad_repeat(pad->dir_down) != 0) {
            main_panel->sub_cursor = (u8)(((s32)main_panel->sub_cursor + 1) % 6);
            egstage_w8_play_sfx(0);
        }
    }

    if (pad->btn_cancel == 1U) {
        submenu->repeat_state = 4U;
        return;
    }
    if (pad->btn_cross == 1U) {
        submenu->repeat_state = 3U;
        return;
    }

    if ((submenu->repeat_state == 4U) && (pad->btn_cancel == 0U)) {
        submenu->repeat_state = 0U;
        if ((main_panel->tab_mode == 0U) || (submenu->panel_lit_flag_390 == 0U)) {
            submenu->equip_394 = 0U;
            submenu->menu_state = 0x0EU;
            EgScript_InitOverlayState(1);
            egstage_w8_play_sfx(0x0E);
        } else {
            main_panel->tab_mode = 0U;
            egstage_w8_play_sfx(2);
        }
        return;
    }

    if ((submenu->repeat_state != 3U) || (pad->btn_cross != 0U)) {
        return;
    }

    submenu->repeat_state = 0U;
    if (main_panel->tab_mode != 0U) {
        submenu->confirm_lock_4ea = 0U;
        submenu->menu_state = main_panel->sub_cursor + 1U;
        g_eganim_subsys_request = 0U;
        if (submenu->menu_state == 2U) {
            submenu->status.selected_slot = (u8)PackedLookup_FindFirstActive((s32)(g_egcore_party_status.flags_00 & 1U), 8);
            submenu->status.scroll_1c = 0U;
        }
        egstage_w8_play_sfx(1);
        return;
    }

    submenu->panel.alpha = 0U;
    submenu->equip.alpha = 0U;
    submenu->status.alpha = 0U;
    submenu->item.fade_wait_a8 = 0U;
    submenu->sub_overlay_4c4 = 0U;
    submenu->submenu_lock_4e8 = 0U;

    switch (main_panel->cursor) {
        case 0U:
            main_panel->tab_mode = 1U;
            main_panel->sub_cursor = ((g_egcore_hud_overlay.flags_2c & 0x200U) != 0U) ? 0U : 5U;
            submenu->confirm_lock_4ea = 0U;
            g_egcore_hud_overlay.flags_2c |= 0x200U;
            break;
        case 1U:
            submenu->equip_394 = 3U;
            submenu->menu_state = 0x0EU;
            g_egcombat_prev_menu_state = 0x23;
            EgScript_InitOverlayState(1);
            break;
        case 3U:
        case 4U:
            main_panel->tab_mode = 3U;
            submenu->menu_state = 5U;
            submenu->confirm_lock_4ea = 1U;
            g_eganim_subsys_request = 0U;
            break;
        case 2U:
        case 5U:
            submenu->slot_active_3c6 = 0U;
            main_panel->sub_cursor = (u8)(g_egcore_party_status.flags_00 & 1U);
            EgMenu_InitEmptyTextBox(&main_panel->text_box);
            egstage_w8_play_sfx(4);
            break;
        default:
            break;
    }

    egstage_w8_play_sfx(1);
}

s32 EgStage_RunPauseMenuLoop(void) {
    EgStageW8SubMenu *submenu = &g_egcombat_submenu;
    EgStageW8EntityNode *spawn = &g_egfield_spawn_pos;
    u32 saved_frame_id;

    if ((g_egfield_dialog_flag != 0) && (*g_egstage_w8_dialog_state_ptr == 1U)) {
        submenu->panel_lit_flag_390 = 1U;
        EgEquip_UpdateLockedTarget();
        saved_frame_id = g_egequip_default_state_id;
    } else {
        if (g_egrender_input_trigger != 1U) {
            return 0;
        }
        submenu->panel_lit_flag_390 = 0U;
        saved_frame_id = g_egequip_default_state_id;
    }

    submenu->saved_frame_id_3d0 = saved_frame_id;
    submenu->repeat_state = 0U;
    submenu->menu_state = 0U;
    egstage_w8_play_sfx(0x0E);
    g_eganim_script_paused.sub_flag = 1U;
    EgScript_InitOverlayState(1);

    for (;;) {
        EgBoot_SyncAndSwapDisplayBuffers(0);
        EgField_UpdatePausedPlayerIdle();
        EgBoot_UpdateFogMipAndOverlayState();
        if (g_egscript_overlay_config.mode_flag != 0U) {
            break;
        }
        EgBoot_StepAndRenderFrame(1);
        EgAnim_ProcessDrawQueue();
        EgWorld_UpdateSoundChannels();
        sceGsSyncPath(0, 0);
        FlushCache(0);
        egstage_w8_wait_gif_dma();
    }

    g_egscript_overlay_config.active = 0U;
    sceGsSyncPath(0, 0);
    EgWorld_AdvanceAllActiveChannelFlags();
    EgRender_ClearObjectSlots(spawn);

    submenu->slot_valid[0] = g_egfield_player_rigs[0].rig_valid_02;
    submenu->slot_valid[1] = g_egfield_player_rigs[1].rig_valid_02;
    submenu->slot_valid[2] = g_egfield_player_rigs[2].rig_valid_02;
    submenu->slot_valid[3] = g_egfield_player_rigs[3].rig_valid_02;
    submenu->slot_valid[4] = g_egfield_player_rigs[7].rig_valid_02;
    submenu->active_side_3c5 = (u8)(g_egcore_party_status.flags_00 & 1U);
    EgField_UpdateUpperBodyAim(-1);

    egstage_w8_save_field_state(submenu);

    submenu->saved_intensity_3cc = spawn->highlight_ctrl->intensity;
    spawn->highlight_ctrl->intensity = egstage_w8_bits_to_f32(0x3F4CCCCDU);
    spawn->color_100.x = 128.0f;
    spawn->color_100.y = 128.0f;
    spawn->color_100.z = 128.0f;
    if (g_egfield_player_status.move_mode == 0x0EU) {
        g_egfield_player_status.move_mode = 0U;
    }

    submenu->lock_timer = 0x24U;
    submenu->preview_angle = 0x74;
    submenu->saved_pool_cursor_3b8 = g_egcore_draw_pool_cursor;
    submenu->saved_slice_cursor_3bc = g_egcore_draw_slice_cursor;
    g_egcore_draw_pool_cursor = Memory_AlignUp(g_egcore_draw_pool_cursor, 0x10U);
    g_egcore_draw_slice_cursor = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10U);

    EgCore_InitEntitySlot(submenu, g_egai_w6_render_ctx_base, 7, NULL, NULL, NULL);
    submenu->render_data_120 = egstage_w8_alloc_render_data();
    submenu->scale_w_0c = 1.0f;
    submenu->cb_124 = EgBoot_TransformProjectClipVerts;
    submenu->cb_128 = NULL;
    submenu->cb_12c = EgBoot_LightClampVerts;
    submenu->cb_130 = EgBoot_SubmitMeshGifTextured;

    egstage_w8_init_preview_lighting(submenu);
    EgCore_InitProbeVolume(spawn, spawn->render_data);
    EgCore_InitProbeVolume(submenu, submenu->render_data_120);
    EgMenu_UploadVramTextures(0x18U);

    egstage_w8_init_menu_widgets(submenu);

    EgCore_UpdateModelMatrixAndQuad(spawn);
    EgCore_ClearHudTempBuffer();
    EgBoot_UpdateViewScreenMatrices(0);
    spawn->render_data->mat_a = submenu->preview_light_a_210;
    spawn->render_data->mat_b = submenu->preview_light_b_250;

    for (;;) {
        EgBoot_SyncAndSwapDisplayBuffers(0);
        EgWorld_PollPadInputsAndSyncSlots();
        if (submenu->menu_state == 0x0FU) {
            break;
        }
        EgUtil_NextCounter();
        EgCore_UpdateHudOverlay(1);
        EgStage_UpdateAndDrawMainMenu(submenu);
        EgCore_DrawHudOverlayAndRadar(1);
        if (submenu->main_panel.timer_d == 0x1AU) {
            EgStage_UpdateAndDrawHelpMenu(submenu);
            EgMenu_RenderEquipmentMenu(submenu);
            EgMenu_RenderStatusMenu(submenu);
            EgStage_UpdateAndDrawItemMenu(submenu);
            EgMenu_RenderConfigMenu(submenu);
            EgCombat_UpdateLoadMenuOverlay(submenu);
        }
        EgCombat_UpdateAndDrawTextBox(&submenu->text_box_398, 2);
        EgCombat_UpdateAndDrawTextBox(&submenu->text_box_3a8, 1);
        if (g_egscript_overlay_config.active != 0U) {
            EgBoot_DispatchOverlayCmd();
        }
        EgWorld_UpdateSoundChannels();
        FlushCache(0);
        egstage_w8_wait_gif_dma();
        sceGsSyncPath(0, 0);
        g_egequip_default_state_id += 1U;
    }

    g_egscript_overlay_config.active = 0U;
    EgBoot_UpdateViewScreenMatrices(1);
    sceGsSyncPath(0, 0);
    egstage_w8_restore_field_state(submenu);

    g_egcore_draw_pool_cursor = submenu->saved_pool_cursor_3b8;
    g_egcore_draw_slice_cursor = submenu->saved_slice_cursor_3bc;
    EgWorld_AdvanceAllActiveChannelFlags();
    EgMenu_ClearDrawPackets();
    sceGsSyncPath(0, 0);
    EgRender_AssignObjectSlots(spawn);

    spawn->highlight_ctrl->intensity = submenu->saved_intensity_3cc;
    g_egequip_default_state_id = submenu->saved_frame_id_3d0;
    EgWorld_ApplyRemappedTables(1);
    g_egfield_player_status.timer_18 = (s32)g_egequip_default_state_id - 0x3C;
    g_egfield_player_status.timer_1c = (s32)g_egequip_default_state_id - 0x3C;

    return (s32)submenu->equip_394;
}

void EgStage_UpdateAndDrawMainMenu(EgStageW8SubMenu *submenu) {
    EgStageW8MainPanel *main_panel = &submenu->main_panel;

    egstage_w8_update_overlay_and_equip_change(submenu);

    if (egstage_w8_step_menu_timers_and_hints(submenu) != 0) {
        return;
    }

    egstage_w8_draw_menu_strips_and_labels(submenu);

    if ((submenu->equip.pending_431 == 0U) || (g_egscript_overlay_config.secondary_alpha < 128.0f)) {
        EgField_UpdateEntityAnim(&g_egfield_spawn_pos, (s32)submenu->lock_timer, 1);
        if ((g_egfield_spawn_pos.anim_state_118->state_04 == 0x21U) &&
            ((s32)g_egfield_spawn_pos.anim_state_118->duration_08 < ((s32)g_egfield_spawn_pos.anim_state_118->frame_06 + 2))) {
            submenu->lock_timer = 0x24U;
        }
        EgMenu_RenderEquipPreview(submenu);
    }

    EgCore_InitProbeVolume(submenu, submenu->render_data_120);
    EgBoot_DispatchNodeRender(submenu, 0, EgBoot_UpdateNodeTransformPiZXY);

    if (main_panel->text_box.state != 0U) {
        EgMenu_StepAndDrawTextBox(&main_panel->text_box);
    }

    egstage_w8_draw_swap_dialog(main_panel);

    if ((submenu->menu_state == 0x0EU) ||
        (submenu->equip.pending_431 != 0U) ||
        (submenu->item.fade_wait_a9 != 0U)) {
        return;
    }

    if (egstage_w8_update_preview_rotation(submenu) == 0) {
        return;
    }

    if ((submenu->menu_state != 0U) ||
        (main_panel->tab_mode >= 2U) ||
        ((u32)(main_panel->timer_c - 1U) < 0x18U) ||
        ((u32)(main_panel->timer_d - 1U) < 0x19U) ||
        ((u32)(main_panel->timer_e - 1U) < 0x19U) ||
        ((u32)(main_panel->timer_f - 1U) < 0x1DU) ||
        ((submenu->text_box_3a8.state & 1U) != 0U) ||
        ((submenu->text_box_398.state & 1U) != 0U) ||
        ((main_panel->text_box.state & 1U) != 0U)) {
        return;
    }

    if ((submenu->text_box_3a8.state != 0U) || (submenu->text_box_398.state != 0U)) {
        egstage_w8_handle_popup_dismiss(submenu);
    } else if (main_panel->text_box.state != 0U) {
        egstage_w8_handle_confirm_dialog(submenu);
    } else {
        egstage_w8_handle_main_menu_input(submenu);
    }
}
