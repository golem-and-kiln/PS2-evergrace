#include "menu/model_config_preview.h"

static void egmenu_w9_draw_config_sound(const EgMenuW9OptionsState *opt) {
    s32 bgm_bar_x;
    s32 se_bar_x;
    u32 flags_00;
    s32 stereo_enabled;
    s32 full_audio_alpha;
    s32 stereo_alpha;
    s32 mono_alpha;
    s32 stereo_glow;
    s32 mono_glow;

    egmenu_w9_reset_gif_cursor();
    bgm_bar_x = (((s32)g_egcore_party_status.bgm_vol * 3) >> 2) + 0xF8;
    EgCore_EmitDmaTexSprite(
        &g_egmenu_w7_hud_tex0_base,
        &g_egcombat_w6_hud_glyph_table[17],
        bgm_bar_x,
        0xB0,
        (s32)opt->alpha,
        0x80U,
        0x1D4C0);

    se_bar_x = (((s32)g_egcore_party_status.se_vol * 3) >> 2) + 0xF8;
    EgCore_EmitDmaTexSprite(
        &g_egmenu_w7_hud_tex0_base,
        &g_egcombat_w6_hud_glyph_table[17],
        se_bar_x,
        0xCA,
        (s32)opt->alpha,
        0x80U,
        0x1D4C0);

    EgCore_EmitDmaShadedColorRect(0xFF, 0xAC, 0xC0, 4, 0x40, 0x202000, 0x202000, 0x808000, 0x808000, 0x1D4C0);
    EgCore_EmitDmaShadedColorRect(0xFF, 0xC6, 0xC0, 4, 0x40, 0x202000, 0x202000, 0x808000, 0x808000, 0x1D4C0);
    EgCore_FlushGifPacket(0x24);

    EgCore_BeginGifTexPacket(&g_egmenu_w7_hud_tex0_digits);
    EgCore_DrawDigitString((s32)g_egcore_party_status.bgm_vol, 1, 0x1A4, 0xA7, (s32)opt->alpha, 0x1D4C0);
    EgCore_DrawDigitString((s32)g_egcore_party_status.se_vol, 1, 0x1A4, 0xC0, (s32)opt->alpha, 0x1D4C0);
    EgCore_FlushGifPacket(0x10);

    EgCore_DrawFormattedText(
        g_egmenu_w9_str_bgm,
        0xBE,
        0xA2,
        (s32)opt->alpha,
        0x1D4C0,
        0x80,
        (opt->sub_cursor == 0U) ? 1 : 0);
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_se,
        0xBE,
        0xBC,
        (s32)opt->alpha,
        0x1D4C0,
        0x80,
        (opt->sub_cursor == 1U) ? 1 : 0);

    flags_00 = g_egcore_party_status.flags_00;
    stereo_enabled = (s32)((flags_00 >> 6) & 1U);
    full_audio_alpha = (stereo_enabled != 0 && (flags_00 & 0x00FFFF00U) != 0U) ? 1 : 0;

    stereo_alpha = (full_audio_alpha != 0) ? (s32)opt->alpha : (s32)((u32)opt->alpha / 3U);
    stereo_glow = (opt->sub_cursor == 2U) ? stereo_enabled : 0;
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_stereo,
        0xFD,
        0xDC,
        stereo_alpha,
        0x1D4C0,
        0x80,
        stereo_glow);

    mono_alpha = (full_audio_alpha != 0) ? (s32)opt->alpha : (s32)((u32)opt->alpha / 3U);
    mono_glow = (opt->sub_cursor == 2U) ? (stereo_enabled ^ 1) : 0;
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_mono,
        0x168,
        0xDC,
        mono_alpha,
        0x1D4C0,
        0x80,
        mono_glow);
}

static void egmenu_w9_draw_config_vibration(const EgMenuW9OptionsState *opt) {
    s32 pad_supported;
    s32 vib_enabled;
    s32 on_alpha;
    s32 off_alpha;
    s32 on_glow;
    s32 off_glow;

    egmenu_w9_reset_gif_cursor();
    EgCore_FlushGifPacket(0x14);

    pad_supported = ((u32)g_egfield_pad_mode - 1U < 2U) ? 1 : 0;
    vib_enabled = (pad_supported != 0) ? (s32)((g_egcore_party_status.flags_00 >> 1) & 1U) : 0;

    on_alpha = (vib_enabled != 0) ? (s32)opt->alpha : (s32)((u32)opt->alpha / 3U);
    on_glow = vib_enabled;
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_on,
        0x104,
        0xC8,
        on_alpha,
        0x1D4C0,
        0x80,
        on_glow);

    off_alpha = (vib_enabled != 0) ? (s32)((u32)opt->alpha / 3U) : (s32)opt->alpha;
    off_glow = vib_enabled ^ 1;
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_off,
        0x166,
        0xC8,
        off_alpha,
        0x1D4C0,
        0x80,
        off_glow);
}

static void egmenu_w9_draw_config_analog(const EgMenuW9OptionsState *opt) {
    s32 analog_active;
    s32 vib_val;
    s32 bar_x;
    s32 opt_alpha;
    s32 off_alpha;
    s32 on_glow;
    s32 off_glow;

    egmenu_w9_reset_gif_cursor();
    vib_val = (s32)egmenu_w9_party_vib_byte(&g_egcore_party_status);
    bar_x = ((vib_val * 3) >> 2) + 0xF8;
    EgCore_EmitDmaTexSprite(
        &g_egmenu_w7_hud_tex0_base,
        &g_egcombat_w6_hud_glyph_table[17],
        bar_x,
        0xCD,
        (s32)opt->alpha,
        0x80U,
        0x1D4C0);

    EgCore_EmitDmaShadedColorRect(0xFF, 0xC7, 0xC0, 4, 0x40, 0x202000, 0x202000, 0x808000, 0x808000, 0x1D4C0);
    if (opt->sub_value != 0U) {
        s32 sub_w = ((s32)opt->sub_value * 3) >> 2;
        EgCore_EmitDmaShadedColorRect(0xFF, 0xE5, sub_w, 4, 0x40, 0x2020, 0x2020, 0x8080, 0x8080, 0x1D4C0);
    }
    EgCore_FlushGifPacket(0x24);

    analog_active = (g_egfield_pad_mode == 2U && ((g_egcore_party_status.flags_00 >> 2) & 1U) != 0U) ? 1 : 0;
    opt_alpha = (analog_active != 0) ? (s32)opt->alpha : (s32)((u32)opt->alpha / 3U);

    EgCore_BeginGifTexPacket(&g_egmenu_w7_hud_tex0_digits);
    EgCore_DrawDigitString(vib_val, 1, 0x1A9, 0xC1, opt_alpha, 0x1D4C0);
    EgCore_DrawDigitString((s32)opt->sub_value, 1, 0x1A9, 0xDF, opt_alpha, 0x1D4C0);
    EgCore_FlushGifPacket(0x10);

    EgCore_DrawFormattedText(
        g_egmenu_w9_str_analog,
        0xBE,
        0x9B,
        (s32)opt->alpha,
        0x1D4C0,
        0x80,
        (opt->sub_cursor == 0U) ? 1 : 0);
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_set,
        0xCA,
        0xBE,
        opt_alpha,
        0x1D4C0,
        0x80,
        (opt->sub_cursor == 1U) ? 1 : 0);
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_test,
        0xCA,
        0xDC,
        opt_alpha,
        0x1D4C0,
        0x80,
        (opt->sub_cursor == 2U) ? 1 : 0);

    on_glow = (opt->sub_cursor == 0U && g_egfield_pad_mode == 2U)
        ? (s32)((g_egcore_party_status.flags_00 >> 2) & 1U)
        : 0;
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_on,
        0x12B,
        0x9B,
        opt_alpha,
        0x1D4C0,
        0x80,
        on_glow);

    off_alpha = (analog_active != 0) ? (s32)((u32)opt->alpha / 3U) : (s32)opt->alpha;
    if (opt->sub_cursor != 0U) {
        off_glow = 0;
    } else if (g_egfield_pad_mode != 2U) {
        off_glow = 1;
    } else {
        off_glow = (s32)(((g_egcore_party_status.flags_00 >> 2) & 1U) ^ 1U);
    }
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_off,
        0x185,
        0x9B,
        off_alpha,
        0x1D4C0,
        0x80,
        off_glow);

    EgCore_DrawFormattedText(
        g_egmenu_w9_str_end,
        0x1A4,
        0xFA,
        (s32)opt->alpha,
        0x1D4C0,
        0x80,
        (opt->sub_cursor == 3U) ? 1 : 0);
}

static void egmenu_w9_draw_config_window_colors(const EgMenuW9OptionsState *opt) {
    s32 bar_r_x;
    s32 bar_g_x;
    s32 bar_b_x;

    egmenu_w9_reset_gif_cursor();
    bar_r_x = (((s32)g_egcore_party_status.window_rgb[0] * 3) >> 1) + 0xE9;
    EgCore_EmitDmaTexSprite(
        &g_egmenu_w7_hud_tex0_base,
        &g_egcombat_w6_hud_glyph_table[17],
        bar_r_x,
        0xB6,
        (s32)opt->alpha,
        0x80U,
        0x1D4C0);

    bar_g_x = (((s32)g_egcore_party_status.window_rgb[1] * 3) >> 1) + 0xE9;
    EgCore_EmitDmaTexSprite(
        &g_egmenu_w7_hud_tex0_base,
        &g_egcombat_w6_hud_glyph_table[17],
        bar_g_x,
        0xD4,
        (s32)opt->alpha,
        0x80U,
        0x1D4C0);

    bar_b_x = (((s32)g_egcore_party_status.window_rgb[2] * 3) >> 1) + 0xE9;
    EgCore_EmitDmaTexSprite(
        &g_egmenu_w7_hud_tex0_base,
        &g_egcombat_w6_hud_glyph_table[17],
        bar_b_x,
        0xF2,
        (s32)opt->alpha,
        0x80U,
        0x1D4C0);

    EgCore_EmitDmaShadedColorRect(0xF0, 0xB2, 0xC0, 4, 0x40, 0x200000, 0x200000, 0x800000, 0x800000, 0x1D4C0);
    EgCore_EmitDmaShadedColorRect(0xF0, 0xD0, 0xC0, 4, 0x40, 0x2000, 0x2000, 0x8000, 0x8000, 0x1D4C0);
    EgCore_EmitDmaShadedColorRect(0xF0, 0xEE, 0xC0, 4, 0x40, 0x120, 0x120, 0x180, 0x180, 0x1D4C0);
    EgCore_FlushGifPacket(0x24);

    EgCore_BeginGifTexPacket(&g_egmenu_w7_hud_tex0_digits);
    EgCore_DrawDigitString((s32)g_egcore_party_status.window_rgb[0], 1, 0x195, 0xAD, (s32)opt->alpha, 0x1D4C0);
    EgCore_DrawDigitString((s32)g_egcore_party_status.window_rgb[1], 1, 0x195, 0xCB, (s32)opt->alpha, 0x1D4C0);
    EgCore_DrawDigitString((s32)g_egcore_party_status.window_rgb[2], 1, 0x195, 0xE9, (s32)opt->alpha, 0x1D4C0);
    EgCore_FlushGifPacket(0x10);

    EgCore_DrawFormattedText(
        g_egmenu_w9_str_color_r,
        0xD2,
        0xA9,
        (s32)opt->alpha,
        0x1D4C0,
        0x40,
        (opt->sub_cursor == 0U) ? 1 : 0);
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_color_g,
        0xD2,
        0xC7,
        (s32)opt->alpha,
        0x1D4C0,
        0x40,
        (opt->sub_cursor == 1U) ? 1 : 0);
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_color_b,
        0xD2,
        0xE5,
        (s32)opt->alpha,
        0x1D4C0,
        0x40,
        (opt->sub_cursor == 2U) ? 1 : 0);
}

static s32 egmenu_w9_key_slot_highlighted(u32 packed, u32 slot_id) {
    if ((packed & 0xFFFFU) == (slot_id << 8)) {
        return 1;
    }
    if ((packed & 0x00FF00FFU) == ((slot_id << 16) | 1U)) {
        return 1;
    }
    return 0;
}

static void egmenu_w9_draw_config_key_config(EgMenuW9OptionsState *opt) {
    static const char *const button_labels[8] = {
        g_egmenu_w9_str_btn_circle_or_f,
        g_egmenu_w9_str_btn_cross_or_c,
        g_egmenu_w9_str_btn_tri_or_t,
        g_egmenu_w9_str_btn_sq_or_s,
        g_egmenu_w9_str_btn_l1,
        g_egmenu_w9_str_btn_l2,
        g_egmenu_w9_str_btn_r1,
        g_egmenu_w9_str_btn_r2
    };
    s32 row;
    s32 slot_idx;

    if (opt->key_bind_bytes[0] == 0U) {
        opt->key_bind_bytes[2] = 0x0CU;
    }

    for (row = 0; row < 8; row++) {
        u32 slot_id = (u32)(row + EGMENU_W9_KEY_CONFIG_SLOT_MIN);
        u32 packed = egmenu_w9_key_bind_word(opt);
        s32 x = (row < 4) ? 0x31 : 0x28;
        s32 y = row * 0x18 + 0x6C;
        s32 color = (row < 4) ? 0x80 : 0x40;
        s32 glow = egmenu_w9_key_slot_highlighted(packed, slot_id);
        EgCore_DrawFormattedText(button_labels[row], x, y, (s32)opt->alpha, 0x1D4C0, color, glow);
    }

    for (slot_idx = EGMENU_W9_KEY_CONFIG_SLOT_MIN; slot_idx < EGMENU_W9_KEY_CONFIG_SLOT_MAX; slot_idx++) {
        char line_buf[64];
        u8 mode = opt->key_bind_bytes[0];
        u8 action_id = g_egcore_hud_overlay.raw_44[slot_idx];
        s32 glow;

        line_buf[0] = g_egmenu_w9_str_empty[0];
        if ((mode == 0U && (s32)opt->key_bind_bytes[1] == slot_idx) ||
            (mode == 1U && (s32)opt->key_bind_bytes[2] == slot_idx)) {
            memcpy(line_buf, g_egmenu_w9_str_key_y, 4U);
        }
        if (mode == 1U && (s32)opt->key_bind_bytes[1] == slot_idx) {
            memcpy(line_buf, g_egmenu_w9_str_key_b, 4U);
        }

        switch (action_id) {
        case 0U:
            strcat(line_buf, g_egmenu_w9_str_key_action_fwd);
            break;
        case 1U:
            strcat(line_buf, g_egmenu_w9_str_key_action_camera_view);
            break;
        case 2U:
            strcat(line_buf, g_egmenu_w9_str_key_action_left);
            break;
        case 3U:
            strcat(line_buf, g_egmenu_w9_str_key_action_right);
            break;
        case 4U:
            strcat(line_buf, g_egmenu_w9_str_key_action_event);
            break;
        case 5U:
            strcat(line_buf, g_egmenu_w9_str_key_action_dash);
            break;
        case 6U:
            strcat(line_buf, g_egmenu_w9_str_key_action_palmira);
            break;
        case 7U:
            strcat(line_buf, g_egmenu_w9_str_key_action_attack);
            break;
        case 8U:
            strcat(line_buf, g_egmenu_w9_str_key_action_use_item);
            break;
        case 9U:
            strcat(line_buf, g_egmenu_w9_str_key_action_easy_change);
            break;
        case 10U:
            strcat(line_buf, g_egmenu_w9_str_key_action_move_cam);
            break;
        case 11U:
            strcat(line_buf, g_egmenu_w9_str_key_action_cam_dist);
            break;
        default:
            break;
        }

        glow = ((s32)opt->key_bind_bytes[1] == slot_idx || (s32)opt->key_bind_bytes[2] == slot_idx) ? 1 : 0;
        EgCore_DrawFormattedText(line_buf, 0x5F, slot_idx * 0x18 + 0xC, (s32)opt->alpha, 0x1D4C0, 0x80, glow);
    }
}

static void egmenu_w9_draw_config_cursor(const EgMenuW9SubMenu *menu, const EgMenuW9OptionsState *opt) {
    s32 cursor_x = 0;
    s32 cursor_y = 0;

    if (opt->text_box.state == 0U) {
        cursor_x = 0x10;
        cursor_y = (s32)opt->cursor_row * 0x32 + 0x5E;
    } else if (opt->text_box.state == 2U) {
        switch (opt->cursor_row) {
        case 0U:
            if (opt->sub_cursor == 2U) {
                s32 stereo_flag = (s32)((g_egcore_party_status.flags_00 >> 6) & 1U);
                cursor_x = 0x14A - stereo_flag * 0x69;
                cursor_y = 0xE1;
            } else {
                cursor_x = 0xA0;
                cursor_y = (s32)opt->sub_cursor * 0x1A + 0xA5;
            }
            break;
        case 1U: {
            s32 vib_on = ((u32)g_egfield_pad_mode - 1U < 2U)
                ? (s32)((g_egcore_party_status.flags_00 >> 1) & 1U)
                : 0;
            cursor_x = 0x145 - vib_on * 0x64;
            cursor_y = 0xCC;
            break;
        }
        case 2U:
            if (opt->sub_cursor == 0U) {
                s32 analog_on = (g_egfield_pad_mode == 2U)
                    ? (s32)((g_egcore_party_status.flags_00 >> 2) & 1U)
                    : 0;
                cursor_x = 0x168 - analog_on * 0x5A;
                cursor_y = 0x9F;
            } else if (opt->sub_cursor == 3U) {
                cursor_x = 0x186;
                cursor_y = 0xFF;
            } else {
                cursor_x = 0xB4;
                cursor_y = (s32)opt->sub_cursor * 0x1E + 0xA5;
            }
            break;
        case 3U:
            cursor_x = 0xB4;
            cursor_y = (s32)opt->sub_cursor * 0x1E + 0xAB;
            break;
        case 4U:
            cursor_x = 0;
            cursor_y = -0x1E;
            break;
        default:
            break;
        }
    } else {
        return;
    }

    egmenu_w9_reset_gif_cursor();
    EgCore_EmitDmaTexSprite(
        &g_egmenu_w7_hud_tex0_base,
        &g_egcombat_w6_hud_glyph_table[15],
        cursor_x + (s32)menu->anim_x_393,
        cursor_y,
        0x7F,
        (u32)opt->alpha,
        0x1D4C0);
    EgCore_FlushGifPacket(0x1C);
}

void EgMenu_RenderConfigMenu(EgMenuW9SubMenu *menu) {
    EgMenuW9OptionsState *opt = &menu->options;
    u32 tint;
    s32 i;

    tint = ((u32)g_egcore_party_status.window_rgb[0] << 16) |
           ((u32)g_egcore_party_status.window_rgb[1] << 8) |
           (u32)g_egcore_party_status.window_rgb[2];
    if ((tint - 1U) < 0xFFU) {
        tint |= 0x100U;
    }
    g_egcore_hud_overlay.window_tint_04 = tint;

    egmenu_w9_update_options_menu_input(menu);

    if (menu->menu_state == 4U) {
        u8 a = opt->alpha;
        opt->alpha = (a < 0x7CU) ? (u8)(a + 4U) : 0x7FU;
    } else {
        u8 a = opt->alpha;
        opt->alpha = (a < 4U) ? 0U : (u8)(a - 4U);
        if (opt->alpha == 0U) {
            return;
        }
    }

    if (menu->menu_state == 4U && (g_egcore_hud_overlay.flags_2c & 0x10U) == 0U) {
        const char *title = StringTable_GetEntry(0, 10);
        EgCombat_InitTextBox(menu->text_box_3a8, 0, 0, 0x40, title);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
        g_egcore_hud_overlay.flags_2c |= 0x10U;
    }

    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
    egmenu_w9_reset_gif_cursor();
    EgCore_EmitDmaAaLine(0x18, 0x50, 0xF8, 0xFE, (s32)(opt->alpha >> 1), (s32)g_egcore_hud_overlay.window_tint_04, 4);
    EgCore_FlushGifPacket(0x14);
    egmenu_w9_reset_gif_cursor();

    if (menu->menu_state == 0U && menu->active_tab_kind_3fb != 4U) {
        EgCombat_DrawEquipHudSlots(-1, -1, -1, -1, opt);
    } else if (opt->text_box.state == 0U) {
        EgCombat_DrawEquipHudSlots(0, -1, 2, 3, opt);
    } else if (opt->cursor_row == 2U && opt->sub_cursor == 3U) {
        EgCombat_DrawEquipHudSlots(0, -1, 2, -1, opt);
    } else if (opt->cursor_row == 2U &&
               g_egfield_pad_mode == 2U &&
               ((g_egcore_party_status.flags_00 >> 2) & 1U) != 0U &&
               opt->sub_cursor == 1U) {
        EgCombat_DrawEquipHudSlots(0, 1, -1, -1, opt);
    } else if (opt->cursor_row == 4U) {
        EgCombat_DrawEquipHudSlots(0, -1, 2, 3, opt);
    } else {
        EgCombat_DrawEquipHudSlots(0, -1, 2, -1, opt);
    }

    EgCore_FlushGifPacket(0x1C);

    EgCore_DrawFormattedText(
        g_egmenu_w9_str_sound_volume,
        0x28,
        0x5C,
        (s32)opt->alpha,
        6,
        0x80,
        (menu->menu_state == 4U && opt->cursor_row == 0U) ? 1 : 0);
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_vibration_ctrl,
        0x28,
        0x8E,
        (s32)opt->alpha,
        6,
        0x80,
        (opt->cursor_row == 1U) ? 1 : 0);
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_button_analog,
        0x28,
        0xC0,
        (s32)opt->alpha,
        6,
        0x80,
        (opt->cursor_row == 2U) ? 1 : 0);
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_window_colors,
        0x28,
        0xF2,
        (s32)opt->alpha,
        6,
        0x80,
        (opt->cursor_row == 3U) ? 1 : 0);
    EgCore_DrawFormattedText(
        g_egmenu_w9_str_key_config,
        0x28,
        0x124,
        (s32)opt->alpha,
        6,
        0x80,
        (opt->cursor_row == 4U) ? 1 : 0);

    if (opt->text_box.state != 0U) {
        EgCombat_UpdateAndDrawTextBox(&opt->text_box, 1);
    }

    if (opt->text_box.state == 2U) {
        for (i = 0; i < 3; i++) {
            if (g_egcore_party_status.window_rgb[i] >= 0x81U) {
                g_egcore_party_status.window_rgb[i] = 0x80U;
            }
        }

        switch (opt->cursor_row) {
        case 0U:
            egmenu_w9_draw_config_sound(opt);
            break;
        case 1U:
            egmenu_w9_draw_config_vibration(opt);
            break;
        case 2U:
            egmenu_w9_draw_config_analog(opt);
            break;
        case 3U:
            egmenu_w9_draw_config_window_colors(opt);
            break;
        case 4U:
            egmenu_w9_draw_config_key_config(opt);
            break;
        default:
            break;
        }
    }

    if (menu->menu_state == 4U) {
        egmenu_w9_draw_config_cursor(menu, opt);
    }
}

static void egmenu_w9_send_scissor_dma(const EgMenuW9ViewportRect *rect) {
    volatile EgMenuW9ScissorPacket *pkt = EGMENU_W9_PKT_SCISSOR_UNCACHED;
    const u64 *env_regs;
    s32 offset_x;
    s32 offset_y;
    u64 xy_reg;
    u64 scax0;
    u64 scax1;
    u64 scay0;
    u64 scay1;
    u64 scissor_reg;

    pkt->gif_lo = 0x8002U;
    pkt->gif_hi = 0x10000000U;
    pkt->reg_lo = 0xEU;
    pkt->reg_hi = 0U;

    offset_x = (0x800 - (rect->x + (rect->w >> 1))) << 4;
    offset_y = (0x800 - ((rect->y + (rect->h >> 1)) >> 1)) << 4;
    if (g_eganim_active_buffer != 0) {
        offset_y += 8;
    }
    xy_reg = ((u64)(u32)offset_y << 32) | (u64)(u32)offset_x;

    env_regs = (g_egcore_display_env_flag != 0) ? &g_egcore_display_env.regs_a[0] : &g_egcore_display_env.regs_b[0];

    scax0 = (u64)(s64)rect->x;
    scax1 = ((u64)(s64)(rect->x + rect->w)) << 16;
    scay0 = ((u64)(u32)(rect->y >> 1)) << 32;
    scay1 = ((u64)(u32)((rect->y + rect->h) >> 1)) << 48;
    scissor_reg = scax0 | scax1 | scay0 | scay1;

    pkt->xyoffset = xy_reg;
    pkt->xyoffset_addr = env_regs[1];
    pkt->scissor = scissor_reg;
    pkt->scissor_addr = env_regs[3];

    egmenu_w9_wait_dmac_d2();
    egmenu_w9_kick_dmac_d2(EGMENU_W9_PKT_SCISSOR_PHYS, 3U);
}

static void egmenu_w9_restore_scissor_dma(void) {
    volatile EgMenuW9ScissorPacket *pkt = EGMENU_W9_PKT_SCISSOR_UNCACHED;
    const u64 *env_regs;

    pkt->gif_lo = 0x8002U;
    pkt->gif_hi = 0x10000000U;
    pkt->reg_lo = 0xEU;
    pkt->reg_hi = 0U;

    env_regs = (g_egcore_display_env_flag != 0) ? &g_egcore_display_env.regs_a[0] : &g_egcore_display_env.regs_b[0];
    pkt->xyoffset = env_regs[0];
    pkt->xyoffset_addr = env_regs[1];
    pkt->scissor = env_regs[2];
    pkt->scissor_addr = env_regs[3];

    egmenu_w9_wait_dmac_d2();
    egmenu_w9_kick_dmac_d2(EGMENU_W9_PKT_SCISSOR_PHYS, 3U);
}

void EgMenu_RenderModelPreview(
    s32 mode,
    const EgMenuW9ViewportRect *rect,
    const EgMenuW9Vec4 *rot_vec,
    const EgMenuW9BoundsPair *bounds) {
    EgMenuW9EnvMatrices saved_env;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    f32 max_span;
    f32 center_x;
    f32 center_y;
    f32 center_z;
    f32 shared_scalar;

    egmenu_w9_reset_gif_cursor();
    EgBoot_SetGsTest(0x47, 1, 0, 0, 2, 0, 0, 1, 1);
    EgCore_EmitDmaAaLine(rect->x, rect->y, rect->w, rect->h, 0x80, 0, 0);
    EgCore_FlushGifPacket(0x14);
    sceGsSyncPath(0, 0);

    EgBoot_SetGsTest(0x47, 1, 5, 0x80, 1, 0, 0, 1, 3);
    saved_env = g_egfield_env_matrices;
    g_egfield_env_matrices.rows[12].x = 0.0f;
    g_egfield_env_matrices.rows[12].y = 0.0f;
    g_egfield_env_matrices.rows[12].z = 0.0f;
    g_egfield_env_matrices.rows[12].w = 1.0f;
    g_egfield_env_matrices.rows[13].x = 0.0f;
    g_egfield_env_matrices.rows[13].y = 0.0f;
    g_egfield_env_matrices.rows[13].z = 0.0f;
    g_egfield_env_matrices.rows[13].w = 1.0f;
    EgField_UpdateSkyMatrices();

    shared_scalar = g_eganim_shared_scalar;
    scale_x = (shared_scalar * (bounds->max_vec.x - bounds->min_vec.x)) / (f32)rect->w;
    scale_y = (shared_scalar * (bounds->max_vec.y - bounds->min_vec.y)) / (f32)rect->h;
    scale_z = (shared_scalar * (bounds->max_vec.z - bounds->min_vec.z)) / (f32)rect->w;

    center_x = (bounds->max_vec.x + bounds->min_vec.x) * 0.5f;
    center_y = (bounds->max_vec.y + bounds->min_vec.y) * 0.5f;
    center_z = (bounds->max_vec.z + bounds->min_vec.z) * 0.5f;

    max_span = 0.0f;
    if (scale_x > max_span) {
        max_span = scale_x;
    }
    if (scale_y > max_span) {
        max_span = scale_y;
    }
    if (scale_z > max_span) {
        max_span = scale_z;
    }

    egmenu_w9_send_scissor_dma(rect);

    if (mode == 4) {
        g_egworld_w7_mesh_ctx.pos_offset.x = -center_x;
        g_egworld_w7_mesh_ctx.pos_offset.y = -center_y;
        g_egworld_w7_mesh_ctx.pos_offset.z = (max_span - center_z) + 500.0f;
        g_egworld_w7_mesh_ctx.pos_offset.w = 1.0f;
        g_egworld_w7_mesh_ctx.rot_vec = *rot_vec;
        EgBoot_UploadNodeEquipTexture(&g_egworld_w7_mesh_ctx);
        EgBoot_DispatchNodeRender(&g_egworld_w7_mesh_ctx, 0, EgBoot_UpdateNodeTransformModeB);
    } else if (mode == 3) {
        g_egworld_w7_mesh_ctx.pos_offset.x = -center_x;
        g_egworld_w7_mesh_ctx.pos_offset.y = -center_y;
        g_egworld_w7_mesh_ctx.pos_offset.z = (max_span - center_z) + 500.0f;
        g_egworld_w7_mesh_ctx.pos_offset.w = 1.0f;
        g_egworld_w7_mesh_ctx.rot_vec = *rot_vec;
        EgBoot_UploadNodeEquipTexture(&g_egworld_w7_mesh_ctx);
        EgField_CancelActiveEntityAction(&g_egworld_w7_mesh_ctx, 1);
        EgBoot_DispatchNodeRender(&g_egworld_w7_mesh_ctx, 0, EgBoot_UpdateNodeTransformFlip);
    }

    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
    EgBoot_SetGsTest(0x47, 1, 5, 0x80, 1, 0, 0, 1, 3);
    egmenu_w9_restore_scissor_dma();

    g_egfield_env_matrices = saved_env;
    EgField_UpdateSkyMatrices();
}

static s32 egmenu_w9_voice_table_index(s32 slot_idx) {
    s32 idx = (slot_idx < 1) ? 3 : 4;
    if (slot_idx >= 4) {
        idx += 1;
    }
    if (slot_idx >= 6) {
        idx += 1;
    }
    return idx;
}

static void egmenu_w9_release_slot_voice(s32 slot_idx) {
    if (slot_idx < 0 || slot_idx >= 10) {
        return;
    }
    switch (slot_idx) {
    case 0:
    case 3:
    case 5:
    case 7: {
        s32 idx = egmenu_w9_voice_table_index(slot_idx);
        if (g_egscript_gs_packet_table[idx] != 0x64) {
            EgWorld_StopAndReleaseSoundHandle(&g_egscript_gs_packet_table[idx]);
        }
        break;
    }
    case 9:
        if (g_egfield_warp_sound_handle != 0x64) {
            EgWorld_StopAndReleaseSoundHandle(&g_egfield_warp_sound_handle);
        }
        break;
    case 1:
    case 2:
    case 4:
    case 6:
    case 8:
    default:
        break;
    }
}

static void egmenu_w9_load_slot_sound(const EgMenuW9LoadReq *req, s32 slot_idx, u32 *pool_cursor) {
    if (req->player_idx != 0U) {
        return;
    }
    if (req->sound_enable == 0U) {
        g_egcombat_slot_counters[slot_idx] = (u32)(uintptr_t)pool_cursor;
        return;
    }
    if (slot_idx == 9) {
        EgWorld_ReloadSoundHandleBank(&g_egfield_warp_sound_handle, pool_cursor, 0x5010U);
        return;
    }
    if (slot_idx != 5) {
        s32 idx = egmenu_w9_voice_table_index(slot_idx);
        u32 bank_id = (slot_idx < 1) ? 0x69010U : ((slot_idx < 4) ? 0x78010U : 0x7D010U);
        EgWorld_ReloadSoundHandleBank(&g_egscript_gs_packet_table[idx], pool_cursor, bank_id);
    }
}

static void egmenu_w9_clear_slot_cache(void) {
    s32 i;
    for (i = 0; i < EGMENU_W9_SLOT_CACHE_LEN; i++) {
        g_egmenu_w9_slot_tags[i] = -1;
        g_egmenu_w9_slot_buffers[i] = 0U;
    }
}

static void egmenu_w9_download_slot_slices(const EgMenuW9LoadReq *req, s32 slot_idx, u32 *pool_cursor) {
    s32 remaining = (s32)pool_cursor[0] - 1;
    u32 *cursor = pool_cursor + 4;

    while (remaining != -1) {
        u32 entry_id = cursor[0];
        u32 slice_w = cursor[1];
        s32 tag;
        u32 packet_count;
        void *packet_data;
        u8 *slice_cur;
        size_t align_rem;
        s32 dl_bytes;

        cursor += 4;
        tag = EgScript_AllocSlotTag(g_egfield_w7_equip_slot_id_remaps[(s32)req->player_idx * 11 + slot_idx]);
        packet_count = cursor[0];
        packet_data = EgField_OffsetTexPacketChain(egmenu_w9_packet_after_header(cursor), 0U, (u32)((tag << 2) - 0x20), packet_count);
        cursor = egmenu_w9_advance_packet_chain(tag, packet_data, packet_count);
        remaining--;

        slice_cur = (u8 *)g_egcore_draw_slice_cursor;
        align_rem = ((uintptr_t)slice_cur) & 0xFU;
        if (align_rem != 0U) {
            slice_cur += (0x10U - align_rem);
        }
        g_egcore_draw_slice_cursor = slice_cur;
        g_egmenu_w9_slot_buffers[entry_id] = (u32)(uintptr_t)slice_cur;
        g_egmenu_w9_slot_tags[entry_id] = tag;
        dl_bytes = EgBoot_DownloadGsTexture(g_egcore_draw_slice_cursor, 0x1E40, 0, 0, (s32)(slice_w << 6), 0x20, 0);
        egmenu_w9_advance_slice_bytes(dl_bytes);
    }
}

static void egmenu_w9_attach_secondary_slots(const EgMenuW9LoadReq *req, s32 slot_idx) {
    u32 *cursor = g_egcore_draw_pool_cursor;
    s32 remaining = (s32)cursor[0] - 1;

    cursor += 4;
    g_egcore_draw_pool_cursor = cursor;

    while (remaining != -1) {
        u32 entry_id = cursor[0];
        s32 tag;
        u32 *data_ptr;

        cursor += 4;
        g_egcore_draw_pool_cursor = cursor;
        tag = g_egmenu_w9_slot_tags[entry_id];
        if (tag == -1) {
            tag = EgScript_AllocSlotTag(g_egfield_w7_equip_slot_id_remaps[(s32)req->player_idx * 11 + slot_idx]);
        }
        remaining--;

        EgMenu_RegisterQueueSlot((s32)req->player_idx, slot_idx, tag, (s32)entry_id, g_egmenu_w9_slot_buffers[entry_id]);
        EgCore_InitDrawSlot(&g_egscript_render_slot_pool[tag], 5, (s32)entry_id, tag);
        EgCore_ScrollModelUvCoords(&g_egscript_render_slot_pool[tag], 0, (tag << 2) - 0x20);
        g_egactor_lookup_table_a[entry_id] = (u8)tag;

        data_ptr = g_egcore_draw_pool_cursor;
        cursor = data_ptr + 4;
        g_egscript_render_slot_pool[tag].tex_buf_30 = g_egmenu_w9_slot_buffers[entry_id];
        g_egscript_render_slot_pool[tag].pool_ptr_24 = data_ptr;
        g_egcore_draw_pool_cursor = cursor;
    }
}

s32 EgMenu_LoadEquipSlotModel(const EgMenuW9LoadReq *req, s32 sync_mode) {
    EgMenuW9Vec4 vec_zero_a;
    EgMenuW9Vec4 vec_zero_b;
    EgMenuW9Vec4 unit_scale;
    s32 slot_idx;
    s32 item_id;
    s32 category_id;
    s32 alt_slot;
    s32 slot_xor_5;
    EgMenuW9RigPart *rig;
    EgMenuW9EquipSlot *equip_slot;
    EgMenuW9EquipSlot *body_slot;
    u32 *tex_bank_0;
    u32 *tex_bank_1;
    u32 *tex_bank_b;
    u8 *actor_base;
    s32 variant_offset;
    const EgMenuW9EquipMeshEntry *mesh_entry;

    slot_idx = (s32)req->slot_index;
    slot_xor_5 = slot_idx ^ 5;
    alt_slot = (slot_xor_5 != 0) ? slot_idx : 0;
    item_id = (s32)req->item_id;
    category_id = (s32)req->category_id;

    memset(&vec_zero_a, 0, sizeof(vec_zero_a));
    vec_zero_a.w = 1.0f;
    memset(&vec_zero_b, 0, sizeof(vec_zero_b));
    vec_zero_b.w = 1.0f;
    unit_scale = g_egmenu_w9_unit_scale_vec;

    if (req->player_idx == 0U) {
        rig = &g_egfield_player_rigs[slot_idx];
        equip_slot = &g_egfield_equip_slots[slot_idx];
        body_slot = egmenu_w9_spawn_body_slot();
        tex_bank_0 = g_egfield_w7_equip_tex_bank_a0;
        tex_bank_1 = g_egfield_w7_equip_tex_bank_a1;
        tex_bank_b = g_egmenu_w6_equip_bg_tex;
        actor_base = g_egfield_spawn_pos;
    } else {
        rig = &g_egrender_secondary_templates[slot_idx];
        equip_slot = &g_egmenu_alt_sub_entities[slot_idx];
        body_slot = egmenu_w9_root_body_slot();
        tex_bank_0 = g_egfield_w7_equip_tex_bank_c0;
        tex_bank_1 = g_egfield_w7_equip_tex_bank_c1;
        tex_bank_b = g_egfield_w7_equip_tex_bank_b0;
        actor_base = g_egboot_root_scene_node;
    }

    if (item_id == 0x63) {
        egmenu_w9_release_slot_voice(slot_idx);
        EgScript_FreeSlotTag(g_egfield_w7_equip_slot_id_remaps[(s32)req->player_idx * 11 + slot_idx]);
        EgCombat_ResetQueueRow((s32)req->player_idx, slot_idx);
        Memory_ZeroWords(g_egcore_draw_pool_cursor, egmenu_w9_ptr_word_diff(req->pool_end_addr, g_egcore_draw_pool_cursor));
        egmenu_w9_zero_slice_words(req->slice_end_addr);
        egmenu_w9_zero_slot(equip_slot);
        egmenu_w9_zero_rig(rig);
        equip_slot->rig_110 = rig;
        rig->item_id_02 = (s16)item_id;
        rig->inv_entry_24 = g_egscript_inventory_blocks[alt_slot][item_id][category_id];
        return 1;
    }

    if (item_id == 0xFF) {
        egmenu_w9_release_slot_voice(slot_idx);
        EgScript_FreeSlotTag(g_egfield_w7_equip_slot_id_remaps[(s32)req->player_idx * 11 + slot_idx]);
        EgCombat_ResetQueueRow((s32)req->player_idx, slot_idx);
        Memory_ZeroWords(g_egcore_draw_pool_cursor, egmenu_w9_ptr_word_diff(req->pool_end_addr, g_egcore_draw_pool_cursor));
        egmenu_w9_zero_slice_words(req->slice_end_addr);
        egmenu_w9_zero_slot(equip_slot);
        egmenu_w9_zero_rig(rig);
        equip_slot->rig_110 = NULL;
        rig->inv_entry_24 = NULL;
        rig->item_id_02 = (s16)item_id;
        return 1;
    }

    variant_offset = EgScript_GetGroupSlotByte04(category_id, slot_idx, item_id);
    if (variant_offset == -1) {
        variant_offset = 0;
    }

    mesh_entry = &g_egfield_w7_equip_mesh_table_ptr[(alt_slot * 100 + item_id) * 2 + category_id];

    if (g_egcombat_active_render_slot < 10) {
        if (g_egcombat_active_render_slot < 0) {
            if (g_egcombat_active_render_slot == -1) {
                EgScript_FreeSlotTag(g_egfield_w7_equip_slot_id_remaps[(s32)req->player_idx * 11 + slot_idx]);
                EgCombat_ResetQueueRow((s32)req->player_idx, slot_idx);
                egmenu_w9_clear_slot_cache();
            }
            g_egcombat_active_render_slot = 0;
        }

        if (mesh_entry->size_a != 0U) {
            if (sync_mode == 0) {
                if (g_egcombat_active_render_slot == 0) {
                    EgUtil_StartCdRead(4, g_egcore_draw_pool_cursor, (s32)mesh_entry->sector_a, (s32)mesh_entry->size_a);
                    g_egcombat_active_render_slot = 1;
                    return 0;
                }
                if (g_egcombat_active_render_slot == 1) {
                    if (EgUtil_PollCdStream(0) == 0) {
                        return 0;
                    }
                    egmenu_w9_load_slot_sound(req, slot_idx, g_egcore_draw_pool_cursor);
                    egmenu_w9_advance_pool_qwords(mesh_entry->size_a << 11);
                    g_egcombat_active_render_slot = 2;
                    return 0;
                }
                if (g_egcombat_active_render_slot == 2) {
                    if (req->sound_enable != 0U && req->player_idx == 0U && EgWorld_PollAndReleaseActiveVoice(0) == 0) {
                        return 0;
                    }
                    g_egcombat_active_render_slot = 10;
                }
            } else if (sync_mode == 1) {
                EgUtil_StartCdRead(4, g_egcore_draw_pool_cursor, (s32)mesh_entry->sector_a, (s32)mesh_entry->size_a);
                EgUtil_PollCdStream(1);
                egmenu_w9_load_slot_sound(req, slot_idx, g_egcore_draw_pool_cursor);
                egmenu_w9_advance_pool_qwords(mesh_entry->size_a << 11);
                if (req->sound_enable != 0U) {
                    EgWorld_PollAndReleaseActiveVoice(1);
                }
                g_egcombat_active_render_slot = 10;
            }
        } else {
            g_egcombat_active_render_slot = 10;
        }
    }

    if (g_egcombat_active_render_slot < 20) {
        if (mesh_entry->size_b != 0U) {
            if (sync_mode == 0) {
                if (g_egcombat_active_render_slot == 10) {
                    EgUtil_StartCdRead(4, g_egcore_draw_pool_cursor, (s32)mesh_entry->sector_b, (s32)mesh_entry->size_b);
                    g_egcombat_active_render_slot = 11;
                    return 0;
                }
                if (g_egcombat_active_render_slot == 11) {
                    if (EgUtil_PollCdStream(0) == 0) {
                        return 0;
                    }
                    g_egcombat_active_render_slot = 20;
                }
            } else if (sync_mode == 1) {
                EgUtil_StartCdRead(4, g_egcore_draw_pool_cursor, (s32)mesh_entry->sector_b, (s32)mesh_entry->size_b);
                EgUtil_PollCdStream(1);
                g_egcombat_active_render_slot = 20;
            }
            egmenu_w9_download_slot_slices(req, slot_idx, g_egcore_draw_pool_cursor);
        } else {
            g_egcombat_active_render_slot = 20;
        }
    }

    if (g_egcombat_active_render_slot < 30) {
        if (mesh_entry->size_c != 0U) {
            if (sync_mode == 0) {
                if (g_egcombat_active_render_slot == 20) {
                    u32 sector_c = mesh_entry->sector_c + (u32)(variant_offset * (s32)mesh_entry->size_c);
                    EgUtil_StartCdRead(4, g_egcore_draw_pool_cursor, (s32)sector_c, (s32)mesh_entry->size_c);
                    g_egcombat_active_render_slot = 21;
                    return 0;
                }
                if (g_egcombat_active_render_slot == 21) {
                    if (EgUtil_PollCdStream(0) == 0) {
                        return 0;
                    }
                    g_egcombat_active_render_slot = 30;
                }
            } else if (sync_mode == 1) {
                u32 sector_c = mesh_entry->sector_c + (u32)(variant_offset * (s32)mesh_entry->size_c);
                EgUtil_StartCdRead(4, g_egcore_draw_pool_cursor, (s32)sector_c, (s32)mesh_entry->size_c);
                EgUtil_PollCdStream(1);
                g_egcombat_active_render_slot = 30;
            }

            if (alt_slot != 0) {
                EgBoot_UploadGsTexture(tex_bank_b, 0x1EC0, 0, 0, 0x700, 0x20, 0);
            }
            if (g_egcore_draw_pool_cursor[0] != 0U) {
                u32 packet_count = g_egcore_draw_pool_cursor[0];
                u32 cbp_off = (u32)req->player_idx * 0x340U;
                void *pkt_head = egmenu_w9_packet_after_header(g_egcore_draw_pool_cursor);
                if (slot_idx == 5) {
                    cbp_off |= 0x20U;
                }
                EgField_OffsetTexPacketChain(pkt_head, 0x400U, cbp_off, packet_count);
                EgField_AdvancePacketChainA(pkt_head, packet_count);
            }
            if (alt_slot == 0) {
                u32 *dl_buf = (slot_xor_5 != 0) ? tex_bank_0 : tex_bank_1;
                EgBoot_DownloadGsTexture(dl_buf, 0x1E40, 0, 0, 0x100, 0x20, 0);
            } else {
                EgBoot_DownloadGsTexture(tex_bank_b, 0x1EC0, 0, 0, 0x700, 0x20, 0);
            }
        } else {
            g_egcombat_active_render_slot = 30;
        }
    }

    if (mesh_entry->size_d != 0U) {
        if (sync_mode == 0) {
            if (g_egcombat_active_render_slot == 30) {
                Memory_ZeroWords(g_egcore_draw_pool_cursor, egmenu_w9_ptr_word_diff(req->pool_end_addr, g_egcore_draw_pool_cursor));
                egmenu_w9_zero_slice_words(req->slice_end_addr);
                EgUtil_StartCdRead(4, g_egcore_draw_pool_cursor, (s32)mesh_entry->sector_d, (s32)mesh_entry->size_d);
                g_egcombat_active_render_slot = 31;
                return 0;
            }
            if (g_egcombat_active_render_slot == 31) {
                if (EgUtil_PollCdStream(0) == 0) {
                    return 0;
                }
                g_egcombat_active_render_slot = -1;
            }
        } else if (sync_mode == 1) {
            Memory_ZeroWords(g_egcore_draw_pool_cursor, egmenu_w9_ptr_word_diff(req->pool_end_addr, g_egcore_draw_pool_cursor));
            egmenu_w9_zero_slice_words(req->slice_end_addr);
            EgUtil_StartCdRead(4, g_egcore_draw_pool_cursor, (s32)mesh_entry->sector_d, (s32)mesh_entry->size_d);
            EgUtil_PollCdStream(1);
            g_egcombat_active_render_slot = -1;
        }
    } else {
        g_egcombat_active_render_slot = -1;
    }

    egmenu_w9_zero_slot(equip_slot);
    egmenu_w9_zero_rig(rig);

    if (slot_idx == 9) {
        EgCore_InitDrawSlot(rig, 0, item_id, 9);
    } else {
        EgCore_InitDrawSlot(rig, 6, item_id, slot_idx);
        if (alt_slot == 0) {
            rig->tex_bank_30 = (slot_xor_5 != 0) ? tex_bank_0 : tex_bank_1;
        }
    }

    if (slot_idx != 5) {
        EgCore_ScrollModelUvCoords(rig, 0x400, (s32)req->player_idx * 0x340);
    } else {
        EgCore_ScrollModelUvCoords(rig, 0x400, ((s32)req->player_idx * 0x340) | 0x20);
    }

    if (slot_idx != 9) {
        rig->inv_entry_24 = g_egscript_inventory_blocks[alt_slot][item_id][category_id];
    } else {
        rig->inv_entry_24 = NULL;
    }

    rig->attach_data_28 = (g_egcore_draw_pool_cursor[0] != 0U) ? (g_egcore_draw_pool_cursor + 4) : NULL;
    egmenu_w9_advance_pool_qwords((g_egcore_draw_pool_cursor[0] << 2) + 0x10U);
    EgMenu_InitActionTimeline(egmenu_w9_actor_attach_slot(actor_base, slot_idx), rig->attach_data_28);

    egmenu_w9_attach_secondary_slots(req, slot_idx);

    if (slot_idx != 4) {
        s32 bone_a = -1;
        s32 bone_b = -1;
        s32 set_bones = 0;

        if (category_id == 0) {
            bone_a = EgField_AllocTrackLink(rig, 0x13);
            bone_b = EgField_AllocTrackLink(rig, 0xB);
            set_bones = 1;
        } else if (category_id == 1) {
            bone_a = EgField_AllocTrackLink(rig, 0x19);
            bone_b = EgField_AllocTrackLink(rig, 0x13);
            set_bones = 1;
        }
        if (set_bones != 0) {
            if (req->player_idx == 0U) {
                g_egfield_upper_bone_indices[0] = bone_a;
                g_egfield_upper_bone_indices[1] = bone_b;
            } else {
                g_egfield_w7_upper_bone_indices_p1[0] = bone_a;
                g_egfield_w7_upper_bone_indices_p1[1] = bone_b;
            }
        }
    }

    if (slot_idx == 9) {
        EgCore_InitEntitySlot(body_slot, rig, 0, &vec_zero_a, &vec_zero_b, &unit_scale);
        equip_slot->rig_110 = body_slot->rig_110;
        egmenu_w9_set_slot_callbacks(equip_slot);
    } else {
        EgCore_InitEntitySlot(equip_slot, rig, 6, &vec_zero_a, &vec_zero_b, &unit_scale);
        egmenu_w9_set_slot_callbacks(equip_slot);
    }

    equip_slot->anim_state_118 = body_slot->anim_state_118;
    equip_slot->fade_ctrl_11c = body_slot->fade_ctrl_11c;
    equip_slot->render_data_120 = body_slot->render_data_120;
    return 1;
}
