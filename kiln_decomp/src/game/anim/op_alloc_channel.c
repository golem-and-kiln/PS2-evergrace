#include "anim/op_alloc_channel.h"

static inline s32 eganim_w14_pad_repeat_pressed(u8 count) {
    return (count == 1U) || (count >= 0x1FU && (count & 3U) == 0U);
}

static void eganim_w14_update_bgm_volume(u8 fade) {
    s32 scaled = ((s32)g_egcombat_w6_bgm_base_volume * (s32)g_egcore_party_status.bytes.bgm_volume_scale_01) / 0xFF;
    EgWorld_StartStageBgm((scaled * (s32)fade) / 0x7F);
}

static void eganim_w14_upload_menu_gs_textures(s32 include_extra) {
    if (include_extra != 0) {
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[3], 0x1E40, 0, 0, 0x700, 0x20, 0);
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[5], 0x1A40, 0, 0, 0x800, 0x20, 0);
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[6], 0x2240, 0, 0, 0x200, 0x20, 0);
    }
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[0], 0x2740, 0, 0, 0x400, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[1], 0x2940, 0, 0, 0x400, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[2], 0x2B40, 0, 0, 0x400, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[4], 0x2D40, 0, 0, 0x100, 0x20, 0);
}

static void eganim_w14_set_menu_item_positions(EgAnimW14InputLatch *latch, s32 open_layout) {
    if (open_layout != 0) {
        latch->s16_1c48 = 0x167;
        latch->s16_1c4a = 0x167;
        latch->s16_1c24 = 0x16F;
        latch->s16_1c28 = 0x1C7;
        latch->s16_1c2c = 0x157;
        latch->s16_1c30 = 0x1AF;
        latch->s16_1c34 = 0x13F;
        latch->s16_1c38 = 0x197;
        latch->s16_1c3c = 0x127;
        latch->s16_1c40 = 0x17F;
        latch->s16_1c44 = 0x10F;
        latch->s16_1c60 = 0x98;
        latch->s16_1c68 = 0xB0;
        latch->s16_1c6c = 0x168;
        latch->s16_1c26 = 0x16F;
        latch->s16_1c2a = 0x1C7;
        latch->s16_1c2e = 0x157;
        latch->s16_1c32 = 0x1AF;
        latch->s16_1c36 = 0x13F;
        latch->s16_1c3a = 0x197;
        latch->s16_1c3e = 0x127;
        latch->s16_1c42 = 0x17F;
        latch->s16_1c46 = 0x10F;
        latch->s16_1c62 = 0x98;
        latch->s16_1c66 = 0x1B5;
        latch->s16_1c64 = 0x1B5;
        latch->s16_1c6a = 0xB0;
        latch->s16_1c6e = 0x168;
        latch->s16_1c54 = 0x1B5;
        latch->s16_1c52 = 0x1B5;
        latch->s16_1c4c = 0x1B5;
        latch->s16_1c70 = 0x36;
        latch->s16_1c50 = 0x1B5;
        latch->s16_1c4e = 0x1B5;
        latch->s16_1c72 = 0x36;
    } else {
        latch->s16_1c28 = 0x24B;
        latch->s16_1c4a = 0x24B;
        latch->s16_1c48 = 0x24B;
        latch->s16_1c42 = 0x24B;
        latch->s16_1c40 = 0x24B;
        latch->s16_1c3a = 0x24B;
        latch->s16_1c38 = 0x24B;
        latch->s16_1c32 = 0x24B;
        latch->s16_1c30 = 0x24B;
        latch->s16_1c2a = 0x24B;
        latch->s16_1c24 = 0x19F;
        latch->s16_1c60 = 0x20;
        latch->s16_1c64 = 0xE9;
        latch->s16_1c46 = 0x19F;
        latch->s16_1c44 = 0x19F;
        latch->s16_1c3e = 0x19F;
        latch->s16_1c3c = 0x19F;
        latch->s16_1c36 = 0x19F;
        latch->s16_1c34 = 0x19F;
        latch->s16_1c2e = 0x19F;
        latch->s16_1c2c = 0x19F;
        latch->s16_1c26 = 0x19F;
        latch->s16_1c6a = 0x20;
        latch->s16_1c68 = 0x20;
        latch->s16_1c62 = 0x20;
        latch->s16_1c66 = 0xE9;
        latch->s16_1c6e = 0x84;
        latch->s16_1c6c = 0x84;
    }
}

static void eganim_w14_step_panel_anim(EgAnimW14InputLatch *latch, s32 slide_out) {
    if (slide_out != 0) {
        if (latch->s16_1c20 >= -0xEC) {
            latch->s16_1c20 -= 12;
        }
        if (latch->s16_1c22 >= -0x63) {
            latch->s16_1c22 -= 4;
        }
        if (latch->lr_blend_weight_1c17 >= 0x41U) {
            latch->lr_blend_weight_1c17 = (u8)(latch->lr_blend_weight_1c17 - 4U);
        }
        if ((s8)latch->crossfade_t_1c18 >= 0) {
            latch->crossfade_t_1c18 = (u8)(latch->crossfade_t_1c18 + 2U);
        }
    } else {
        if (latch->s16_1c20 < 0xED) {
            latch->s16_1c20 += 12;
        }
        if (latch->s16_1c22 < 0x64) {
            latch->s16_1c22 += 4;
        }
        if (latch->lr_blend_weight_1c17 < 0x7CU) {
            latch->lr_blend_weight_1c17 = (u8)(latch->lr_blend_weight_1c17 + 4U);
        }
        if (latch->crossfade_t_1c18 != 0U) {
            latch->crossfade_t_1c18 = (u8)(latch->crossfade_t_1c18 - 2U);
        }
    }
}

static void eganim_w14_step_slot_pair(s16 *a0, s16 *b0, s16 *a1, s16 *b1) {
    if (*a0 < 0x24B) {
        *a0 += 12;
    } else if (*b0 < 0x19F) {
        *b0 += 12;
    } else if (*a1 < 0x24B) {
        *a1 += 12;
    } else if (*b1 < 0x19F) {
        *b1 += 12;
    }
}

static s32 eganim_w14_handle_menu_slide_in(EgAnimW14InputLatch *latch) {
    eganim_w14_step_slot_pair(&latch->s16_1c28, &latch->s16_1c24, &latch->s16_1c2a, &latch->s16_1c26);
    eganim_w14_step_slot_pair(&latch->s16_1c30, &latch->s16_1c2c, &latch->s16_1c32, &latch->s16_1c2e);
    eganim_w14_step_slot_pair(&latch->s16_1c38, &latch->s16_1c34, &latch->s16_1c3a, &latch->s16_1c36);
    eganim_w14_step_slot_pair(&latch->s16_1c40, &latch->s16_1c3c, &latch->s16_1c42, &latch->s16_1c3e);
    eganim_w14_step_slot_pair(&latch->s16_1c48, &latch->s16_1c44, &latch->s16_1c4a, &latch->s16_1c46);

    if (latch->s16_1c60 >= 0x21) {
        latch->s16_1c60 -= 12;
    } else if (latch->s16_1c64 >= 0xEA) {
        latch->s16_1c64 -= 12;
    } else if (latch->s16_1c62 >= 0x21) {
        latch->s16_1c62 -= 12;
    } else if (latch->s16_1c66 >= 0xEA) {
        latch->s16_1c66 -= 12;
    }

    if (latch->s16_1c68 >= 0x21) {
        latch->s16_1c68 -= 12;
        return 1;
    }
    if (latch->s16_1c6c >= 0x85) {
        latch->s16_1c6c -= 12;
        return 1;
    }
    if (latch->s16_1c6a >= 0x21) {
        latch->s16_1c6a -= 12;
        return 1;
    }
    if (latch->s16_1c6e >= 0x85) {
        latch->s16_1c6e -= 12;
        return 1;
    }
    return 0;
}

static void eganim_w14_step_menu_autoload(EgAnimW14InputLatch *latch) {
    u8 state = latch->autoload_state_1c1e;

    if (state == 0U) {
        g_eganim_subsys_request.done_0f = 0U;
        latch->autoload_state_1c1e = 1U;
    } else if (state == 1U) {
        s32 rc = EgWorld_ScanMemCardPresence(&g_eganim_subsys_request);
        if (rc != 0) {
            g_eganim_subsys_request.done_0f = 0U;
            if (rc != -1 && g_eganim_subsys_request.save_found_02 != 0U) {
                if (latch->save_tier_1c08 < 2U) {
                    latch->save_tier_1c08 = 1U;
                    latch->autoload_state_1c1e = 2U;
                }
            } else {
                latch->save_tier_1c08 = 0U;
            }
            latch->confirm_hold_1c0f = 0U;
        }
    } else if (state == 2U) {
        s32 rc = EgWorld_AutoLoadNewestSave(&g_eganim_subsys_request);
        if (rc != 0) {
            g_eganim_subsys_request.done_0f = 0U;
            latch->autoload_state_1c1e = 1U;
            latch->save_tier_1c08 = 2U;
            if (EgScript_CalcFlagCompletionPercent() >= 100) {
                latch->save_tier_1c08 = 3U;
            }
            if (EgScript_CalcSlotGroupCompletionPercent(0) +
                EgScript_CalcSlotGroupCompletionPercent(1) >= 200) {
                latch->save_tier_1c08 = (latch->save_tier_1c08 == 3U) ? 5U : 4U;
            }
        }
        latch->confirm_hold_1c0f = 0U;
    }
}

static void eganim_w14_step_cursor_vertical(EgAnimW14InputLatch *latch, s32 delta) {
    u8 tier = latch->save_tier_1c08;
    u8 cur = latch->cursor_index_1c0e;

    switch (tier) {
        case 0:
            latch->cursor_index_1c0e = (cur == 0U) ? 2U : 0U;
            break;
        case 1:
            latch->cursor_index_1c0e = (u8)(((s32)cur + ((delta < 0) ? 2 : 1)) % 3);
            break;
        case 2:
            latch->cursor_index_1c0e = (u8)(((s32)cur + ((delta < 0) ? 4 : 1)) % 5);
            break;
        case 3:
        case 4:
            if (cur < 5U) {
                latch->cursor_index_1c0e = (u8)(((s32)cur + ((delta < 0) ? 4 : 1)) % 5);
            }
            break;
        case 5:
            if (cur < 5U) {
                latch->cursor_index_1c0e = (u8)(((s32)cur + ((delta < 0) ? 4 : 1)) % 5);
            } else {
                latch->cursor_index_1c0e = (u8)((((s32)cur - 4) % 2) + 5);
            }
            break;
        default:
            break;
    }

    latch->highlight_wipe_1c1b = 0U;
    latch->s32_1c74 = 0;
    latch->s16_1c56 = 0;
    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
}

static s32 eganim_w14_handle_timeout_fade(EgAnimW14InputLatch *latch, s32 is_menu_mode) {
    if (latch->fade_1c1a != 0x7FU) {
        eganim_w14_update_bgm_volume(latch->fade_1c1a);
    }

    if (latch->s16_1c56 != 0xD44) {
        latch->s16_1c56++;
        if (0xD44 - (s32)latch->s16_1c56 < 100) {
            latch->s32_1c74 = 1;
        }
        return 0;
    }

    if (is_menu_mode != 0) {
        if (latch->submenu_alpha_1c19 != 0U) {
            u8 val = (u8)(latch->submenu_alpha_1c19 - 4U);
            latch->submenu_alpha_1c19 = val;
            latch->alpha_1c10 = val;
            latch->backdrop_alpha_1c16 = val;
            latch->overlay_alpha_1c12 = val;
            return 0;
        }
    } else if (latch->alpha_1c10 >= 5U) {
        u8 val = (u8)(latch->alpha_1c10 - 4U);
        latch->alpha_1c10 = val;
        latch->overlay_alpha_1c12 = val;
        latch->backdrop_alpha_1c16 = val;
        latch->sub_arrow_alpha_1c15 = val;
        latch->pulse_alpha_1c14 = val;
        latch->card_alpha_1c13 = val;
        return 0;
    }

    latch->fade_1c1a--;
    if (latch->fade_1c1a == 1U) {
        EgWorld_RestoreSoundBankFadeStates();
        Memory_ZeroWords(eganim_w14_latch_words_1c0c(latch), 0x15U);
        EgAnim_UploadFontTexturePages();
        return 1;
    }

    if (is_menu_mode != 0) {
        latch->alpha_1c10 = 0U;
        latch->submenu_alpha_1c19 = 0U;
        latch->backdrop_alpha_1c16 = 0U;
        latch->overlay_alpha_1c12 = 0U;
    } else {
        latch->alpha_1c10 = 0U;
        latch->backdrop_alpha_1c16 = 0U;
        latch->sub_arrow_alpha_1c15 = 0U;
        latch->pulse_alpha_1c14 = 0U;
        latch->card_alpha_1c13 = 0U;
        latch->overlay_alpha_1c12 = 0U;
    }
    return 0;
}

static s32 eganim_w14_step_case_10(EgAnimW14InputLatch *latch) {
    u32 phase = (g_egequip_default_state_id + 0x40U) & 0x7FU;

    latch->pulse_alpha_1c14 = (u8)((phase < 0x40U) ? (phase << 1) : ((0x7FU - phase) << 1));
    if (latch->sub_arrow_alpha_1c15 != 0x7CU) {
        latch->sub_arrow_alpha_1c15 = (u8)(latch->sub_arrow_alpha_1c15 + 4U);
    }
    latch->backdrop_alpha_1c16 = latch->sub_arrow_alpha_1c15;

    if (latch->alpha_1c10 == 0x80U) {
        if (g_egcombat_color_slots[0xE] != 0U) {
            latch->confirm_hold_1c0f = 1U;
        }
        if (latch->alpha_1c10 == 0x80U &&
            latch->confirm_hold_1c0f == 1U &&
            g_egcombat_color_slots[0xE] == 0U) {
            latch->mode_1c0d = 11U;
            latch->confirm_hold_1c0f = 0U;
            eganim_w14_set_menu_item_positions(latch, 1);
            latch->submenu_alpha_1c19 = 0x80U;
            latch->s32_1c74 = 0;
            latch->s16_1c56 = 0;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 5, -1, 0, 0x3F, -1);
            return 0;
        }
    }

    return eganim_w14_handle_timeout_fade(latch, 0);
}

static void eganim_w14_apply_menu_confirm(EgAnimW14InputLatch *latch) {
    EgAnimW14MenuOverlay *overlay = g_eganim_menu_overlay;
    u8 selection = latch->cursor_index_1c0e;

    switch (selection) {
        case 0:
            latch->mode_1c0d = 12U;
            latch->cursor_index_1c0e = 0U;
            latch->highlight_wipe_1c1b = 0U;
            latch->s16_1c20 = 9;
            latch->lr_blend_weight_1c17 = 0x5C;
            latch->submenu_alpha_1c19 = 0x80U;
            latch->s32_1c74 = 0;
            latch->s16_1c56 = 0;
            break;
        case 1:
            latch->mode_1c0d = 15U;
            latch->alpha_1c10 = 0U;
            latch->s32_1c74 = 0;
            latch->s16_1c56 = 0;
            overlay->state_391 = 5U;
            overlay->confirm_lock_4ea = 0U;
            g_eganim_subsys_request.active_00 = 0U;
            latch->s32_1c5c = 3;
            break;
        case 2:
            latch->mode_1c0d = 15U;
            latch->alpha_1c10 = 0U;
            latch->s32_1c74 = 0;
            latch->s16_1c56 = 0;
            overlay->state_391 = 4U;
            overlay->sub_mode_4c5 = 0U;
            overlay->cursor_4c6 = 0U;
            overlay->pad_4c4 = 0U;
            latch->s32_1c5c = 3;
            break;
        case 3:
        case 4:
        case 5:
        case 6: {
            static const u8 s_sub_states[4] = { 12U, 13U, 20U, 21U };
            latch->mode_1c0d = 15U;
            latch->alpha_1c10 = 0U;
            latch->s32_1c74 = 0;
            latch->s16_1c56 = 0;
            overlay->state_391 = s_sub_states[selection - 3U];
            latch->s32_1c5c = 0x00027100;
            break;
        }
        default:
            break;
    }

    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
}

static s32 eganim_w14_step_case_11(EgAnimW14InputLatch *latch) {
    if (latch->pulse_alpha_1c14 >= 5U) {
        latch->pulse_alpha_1c14 = (u8)(latch->pulse_alpha_1c14 - 4U);
    }
    if (latch->sub_arrow_alpha_1c15 != 0U) {
        latch->sub_arrow_alpha_1c15 = (u8)(latch->sub_arrow_alpha_1c15 - 4U);
    }
    latch->card_alpha_1c13 = latch->sub_arrow_alpha_1c15;
    latch->alpha_1c11 = latch->overlay_alpha_1c12;

    eganim_w14_step_panel_anim(latch, 0);
    if (eganim_w14_handle_menu_slide_in(latch) != 0) {
        return 0;
    }

    eganim_w14_step_menu_autoload(latch);

    if (latch->submenu_alpha_1c19 == 0x80U) {
        if (eganim_w14_pad_repeat_pressed(g_egcombat_color_slots[0]) != 0) {
            eganim_w14_step_cursor_vertical(latch, -1);
        } else if (eganim_w14_pad_repeat_pressed(g_egcombat_color_slots[2]) != 0) {
            u8 tier = latch->save_tier_1c08;
            if (tier == 4U && latch->cursor_index_1c0e < 5U) {
                latch->cursor_index_1c0e = 6U;
                latch->highlight_wipe_1c1b = 0U;
                latch->s32_1c74 = 0;
                latch->s16_1c56 = 0;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
            } else if (tier == 3U && latch->cursor_index_1c0e < 5U) {
                latch->cursor_index_1c0e = 5U;
                latch->highlight_wipe_1c1b = 0U;
                latch->s32_1c74 = 0;
                latch->s16_1c56 = 0;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
            } else if (tier == 5U && latch->cursor_index_1c0e < 5U) {
                latch->cursor_index_1c0e = (latch->cursor_index_1c0e < 4U) ? 5U : 6U;
                latch->highlight_wipe_1c1b = 0U;
                latch->s32_1c74 = 0;
                latch->s16_1c56 = 0;
                EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
            }
        } else if (eganim_w14_pad_repeat_pressed(g_egcombat_color_slots[3]) != 0) {
            u8 tier = latch->save_tier_1c08;
            if (tier >= 3U && tier <= 5U) {
                if (latch->cursor_index_1c0e == 6U) {
                    latch->cursor_index_1c0e = 4U;
                    latch->highlight_wipe_1c1b = 0U;
                    latch->s32_1c74 = 0;
                    latch->s16_1c56 = 0;
                    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
                } else if (latch->cursor_index_1c0e >= 5U) {
                    latch->cursor_index_1c0e = 3U;
                    latch->highlight_wipe_1c1b = 0U;
                    latch->s32_1c74 = 0;
                    latch->s16_1c56 = 0;
                    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, -1, 0, 0x3F, -1);
                }
            }
        } else if (eganim_w14_pad_repeat_pressed(g_egcombat_color_slots[1]) != 0) {
            eganim_w14_step_cursor_vertical(latch, 1);
        }
    }

    if ((latch->save_tier_1c08 == 1U && latch->cursor_index_1c0e >= 3U) ||
        (latch->save_tier_1c08 == 0U && latch->cursor_index_1c0e != 0U && latch->cursor_index_1c0e != 2U)) {
        latch->cursor_index_1c0e = 0U;
        latch->highlight_wipe_1c1b = 0U;
        latch->s16_1c56 = 0;
        latch->s32_1c74 = 0;
    }

    if ((s8)latch->highlight_wipe_1c1b >= 0) {
        latch->highlight_wipe_1c1b = (u8)(latch->highlight_wipe_1c1b + 4U);
    }

    if (latch->submenu_alpha_1c19 == 0x80U) {
        if (g_egcombat_color_slots[0xE] != 0U) {
            latch->confirm_hold_1c0f = 1U;
        }
        if (g_egcombat_color_slots[5] != 0U) {
            latch->confirm_hold_1c0f = 1U;
        }
        if (latch->submenu_alpha_1c19 == 0x80U &&
            latch->confirm_hold_1c0f == 1U &&
            g_egcombat_color_slots[0xE] == 0U &&
            g_egcombat_color_slots[5] == 0U) {
            latch->confirm_hold_1c0f = 0U;
            eganim_w14_apply_menu_confirm(latch);
            return 0;
        }
    }

    return eganim_w14_handle_timeout_fade(latch, 1);
}

static void eganim_w14_handle_new_game_confirm(EgAnimW14InputLatch *latch) {
    u8 saved_bytes[12];
    u32 saved_word_04;
    u32 saved_flags_2c;
    s32 i;

    latch->confirm_hold_1c0f = 0U;
    latch->autoload_state_1c1e = 0U;
    latch->save_tier_1c08 = 0U;

    /* Replace original dynamic stack alloca around Memory_ZeroWords / InitEquipmentPreviewStats */
    saved_word_04 = g_egcore_hud_overlay.saved_tint_word_04;
    for (i = 11; i >= 0; i--) {
        saved_bytes[i] = g_egcore_hud_overlay.saved_bytes_44[i];
    }
    saved_flags_2c = g_egcore_hud_overlay.flags_2c & 0x40000000U;
    Memory_ZeroWords(eganim_w14_hud_overlay_words(&g_egcore_hud_overlay), 0x1CU);
    EgAnim_InitEquipmentPreviewStats();
    g_egcore_hud_overlay.saved_tint_word_04 = saved_word_04;
    g_egcore_hud_overlay.flags_2c = saved_flags_2c;
    for (i = 11; i >= 0; i--) {
        g_egcore_hud_overlay.saved_bytes_44[i] = saved_bytes[i];
    }

    for (i = 4; i >= 0; i--) {
        g_egcore_hud_overlay.timer_targets[i] = (s16)(((u32)(rand() & 0xFFFF) * 0x708U) >> 16);
    }

    EgStage_ClearSaveChunkB();

    if (g_egcombat_color_slots[0x40] == 2U &&
        (g_egcore_hud_overlay.flags_2c & 0x40000000U) == 0U) {
        EgAnimW14MenuOverlay *overlay = g_eganim_menu_overlay;
        latch->mode_1c0d = 13U;
        overlay->state_391 = 11U;
        overlay->sub_mode_4c5 = 2U;
        overlay->cursor_4c6 = 0U;
        overlay->sub_val_4c7 = 0U;
        overlay->sub_state_4c8 = 0U;
        EgCombat_InitTextBox(&overlay->text_box_4b4, 0, 0, 0x40, g_eganim_w14_str_attack_pressure_help);
        overlay->text_box_4b4.bytes[0xA] = 0xFFU;
    } else {
        latch->mode_1c0d = 14U;
    }

    g_egfield_spawn_pos.stat_2a0 = 0x270F;
    g_egcore_party_status.flags_00 =
        (g_egcore_party_status.flags_00 & 0xFFFFFFFEU) | (u32)(latch->cursor_index_1c0e & 1U);
    g_egequip_reward_table = ((g_egcore_party_status.flags_00 & 1U) != 0U) ? 0x26 : 1;
    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 0, -1, 0, 0x3F, -1);
}

static s32 eganim_w14_step_case_12(EgAnimW14InputLatch *latch) {
    if (latch->alpha_1c11 == 0x7FU) {
        latch->alpha_1c11 = 0x7CU;
    } else if (latch->alpha_1c11 != 0U) {
        latch->alpha_1c11 = (u8)(latch->alpha_1c11 - 4U);
    }

    if (eganim_w14_pad_repeat_pressed(g_egcombat_color_slots[2]) != 0 ||
        eganim_w14_pad_repeat_pressed(g_egcombat_color_slots[3]) != 0) {
        latch->cursor_index_1c0e = (latch->cursor_index_1c0e == 0U) ? 1U : 0U;
        latch->highlight_wipe_1c1b = 0U;
        latch->s32_1c74 = 0;
        latch->s16_1c56 = 0;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 6, -1, 0, 0x3F, -1);
    }

    if ((s8)latch->highlight_wipe_1c1b >= 0) {
        latch->highlight_wipe_1c1b = (u8)(latch->highlight_wipe_1c1b + 8U);
    }

    eganim_w14_step_panel_anim(latch, (latch->cursor_index_1c0e != 0U) ? 1 : 0);

    if (latch->submenu_alpha_1c19 == 0x80U) {
        if (g_egcombat_color_slots[0xE] != 0U) {
            latch->confirm_hold_1c0f = 1U;
        }
        if (g_egcombat_color_slots[5] != 0U) {
            latch->confirm_hold_1c0f = 1U;
        }
        if (g_egcombat_color_slots[7] != 0U) {
            latch->confirm_hold_1c0f = 2U;
        }

        if (latch->confirm_hold_1c0f == 2U && g_egcombat_color_slots[7] == 0U) {
            latch->confirm_hold_1c0f = 0U;
            latch->mode_1c0d = 11U;
            latch->cursor_index_1c0e = 0U;
            eganim_w14_set_menu_item_positions(latch, 0);
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, -1, 0, 0x3F, -1);
            return 0;
        }

        if (latch->confirm_hold_1c0f == 1U &&
            g_egcombat_color_slots[0xE] == 0U &&
            g_egcombat_color_slots[5] == 0U) {
            eganim_w14_handle_new_game_confirm(latch);
            return 0;
        }
    }

    return eganim_w14_handle_timeout_fade(latch, 1);
}

static void eganim_w14_step_case_13(EgAnimW14InputLatch *latch) {
    EgAnimW14MenuOverlay *overlay = g_eganim_menu_overlay;
    u8 tb_state;

    eganim_w14_step_panel_anim(latch, (latch->cursor_index_1c0e != 0U) ? 1 : 0);

    overlay->state_391 = 4U;
    overlay->sub_mode_4c5 = 2U;
    tb_state = overlay->text_box_4b4.bytes[0];
    if (tb_state == 2U) {
        if (g_egcombat_color_slots[7] == 1U) {
            latch->next_submode_1c0b = 9U;
        }
        if (g_egcombat_color_slots[5] == 1U) {
            latch->next_submode_1c0b = 11U;
        }
        EgStage_UpdateOptionsMenuInput(overlay);
        tb_state = overlay->text_box_4b4.bytes[0];
    }

    if (tb_state == 0U) {
        latch->mode_1c0d = (u8)(latch->next_submode_1c0b + 3U);
        if (latch->next_submode_1c0b == 9U) {
            g_egcore_hud_overlay.flags_2c &= 0xBFFFFFFFU;
        }
    }
}

static void eganim_w14_step_case_14(EgAnimW14InputLatch *latch) {
    s32 i;

    if (latch->state_1c0c == 1U) {
        latch->state_1c0c = 2U;
        latch->result_1c0a = 0U;
        for (i = 255; i >= 0; i--) {
            if ((s32)latch->vecs_3f0[i].w != 0) {
                latch->state_1c0c = 1U;
                break;
            }
        }
        return;
    }

    eganim_w14_update_bgm_volume(latch->fade_1c1a);
    if (latch->submenu_alpha_1c19 != 0U) {
        u8 val = (u8)(latch->submenu_alpha_1c19 - 4U);
        latch->submenu_alpha_1c19 = val;
        latch->alpha_1c10 = val;
        latch->backdrop_alpha_1c16 = val;
        latch->overlay_alpha_1c12 = val;
    } else if (latch->fade_1c1a != 1U) {
        latch->fade_1c1a--;
    } else {
        latch->state_1c0c = 1U;
    }
}

static void eganim_w14_step_case_15(EgAnimW14InputLatch *latch) {
    EgAnimW14MenuOverlay *overlay = g_eganim_menu_overlay;

    latch->autoload_state_1c1e = 0U;
    if (latch->s16_1c56 != 0xD44 && (s8)latch->alpha_1c10 >= 0) {
        latch->alpha_1c10 = (u8)(latch->alpha_1c10 + 4U);
    } else {
        u8 sub_state = overlay->state_391;
        if (sub_state == 12U) {
            EgAnim_ResetDrawQueueCount();
            EgWorld_RunSelectMenuLoop(0);
            latch->mode_1c0d = 16U;
            overlay->state_391 = 0U;
        } else if (sub_state == 13U) {
            EgAnim_ResetDrawQueueCount();
            EgWorld_RunShopMenuLoop();
            latch->mode_1c0d = 16U;
            overlay->state_391 = 0U;
        } else if (sub_state == 20U) {
            EgAnim_ResetDrawQueueCount();
            EgAnim_RunHudMenuArenaLoop();
            eganim_w14_upload_menu_gs_textures(1);
            latch->mode_1c0d = 16U;
            overlay->state_391 = 0U;
        } else if (sub_state == 21U) {
            EgAnim_ResetDrawQueueCount();
            EgAnim_RunTexWorkFadeLoop();
            eganim_w14_upload_menu_gs_textures(1);
            latch->mode_1c0d = 16U;
            latch->alpha_1c10 = 0U;
            overlay->state_391 = 0U;
        } else if (sub_state == 14U || sub_state == 0U) {
            latch->mode_1c0d = 16U;
        }
    }

    latch->overlay_alpha_1c12 = (u8)(0x80U - latch->alpha_1c10);
    latch->backdrop_alpha_1c16 = latch->overlay_alpha_1c12;
}

static s32 eganim_w14_step_case_16(EgAnimW14InputLatch *latch) {
    if (latch->alpha_1c10 != 0U) {
        latch->alpha_1c10 = (u8)(latch->alpha_1c10 - 4U);
    }

    latch->overlay_alpha_1c12 = (u8)(0x7FU - latch->alpha_1c10);
    latch->backdrop_alpha_1c16 = latch->overlay_alpha_1c12;

    if (latch->alpha_1c10 == 4U && g_eganim_menu_overlay->state_391 == 14U) {
        latch->state_1c0c = 2U;
        return 1;
    }

    if (latch->alpha_1c10 == 0U) {
        latch->mode_1c0d = 11U;
        latch->s16_1c56 = 0;
    }
    return 0;
}

static void eganim_w14_update_bg_scroll_textures(EgAnimW14InputLatch *latch) {
    static const s16 s_tbp_list[4] = { 0x3540, 0x3640, 0x3740, 0x3840 };
    u8 scroll = latch->bg_scroll_phase_1c1d;
    s32 i;

    if (scroll != 0U) {
        u32 rows = (u32)scroll << 1;
        u32 src_off = (0x200U - rows) << 7;
        for (i = 0; i < 4; i++) {
            const u8 *src = (const u8 *)latch->tex_ptrs_1bf0[i + 1] + src_off;
            EgAnim_EnqueueTexUpload(
                (u32)(uintptr_t)src,
                s_tbp_list[i],
                0,
                0,
                0x80,
                (s16)rows
            );
        }
    }

    {
        u32 rows = (u32)scroll << 1;
        s16 rem = (s16)(0x200U - rows);
        for (i = 0; i < 4; i++) {
            EgAnim_EnqueueTexUpload(
                (u32)(uintptr_t)latch->tex_ptrs_1bf0[i + 1],
                s_tbp_list[i],
                0,
                (s16)rows,
                0x80,
                rem
            );
        }
    }

    if ((g_egequip_default_state_id & 1U) != 0U) {
        latch->bg_scroll_phase_1c1d = (u8)(latch->bg_scroll_phase_1c1d - 1U);
    }
}

static void eganim_w14_update_particles(EgAnimW14InputLatch *latch) {
    const f32 scale_2pow_m31 = eganim_w14_f32_from_bits(0x30000000U);
    const f32 pi_f = eganim_w14_f32_from_bits(0x40490FDBU);
    const f32 rot_step_scale = 0.05f;
    s32 spawn_count = 0;
    s32 i;

    for (i = 255; i >= 0; i--) {
        f32 dx;
        f32 dy;

        if (latch->vecs_3f0[i].w == 0.0f) {
            continue;
        }

        dx = (f32)rand() * 10.0f * scale_2pow_m31;
        dx += (latch->mode_1c0d == 6U) ? 90.0f : 60.0f;
        latch->vecs_3f0[i].x += dx;

        dy = (f32)rand() * 10.0f * scale_2pow_m31;
        dy += (latch->mode_1c0d == 6U) ? 60.0f : 40.0f;
        latch->vecs_3f0[i].y -= dy;

        if (6500.0f < latch->vecs_3f0[i].x || latch->vecs_3f0[i].y < -6500.0f) {
            latch->vecs_3f0[i].w = 0.0f;
        } else {
            latch->rot_x_13f0[i] = EgUtil_WrapAngle(
                latch->rot_x_13f0[i] + ((f32)rand() * rot_step_scale * scale_2pow_m31)
            );
            latch->rot_y_17f0[i] = EgUtil_WrapAngle(
                latch->rot_y_17f0[i] + ((f32)rand() * rot_step_scale * scale_2pow_m31)
            );
        }
    }

    if ((u8)(latch->mode_1c0d - 6U) < 2U && latch->s16_1c56 == 0) {
        s16 t = latch->s16_1c58;
        if (t == 10 || t == 30) {
            spawn_count = 1;
        } else if (t < 70) {
            spawn_count = 0;
        } else if (t < 230) {
            spawn_count = rand() % ((32 - ((s32)t % 10)) / 10);
        } else {
            spawn_count = (t == 260 || t == 300) ? 1 : 0;
        }
        latch->s16_1c58 = (s16)(t + 1);
        if (latch->s16_1c58 == 150) {
            latch->mode_1c0d = 7U;
        }
    } else if (latch->mode_1c0d < 14U &&
               latch->fade_1c1a == 0x7FU &&
               latch->s32_1c74 != 1 &&
               latch->state_1c0c == 0U) {
        spawn_count = ((rand() % 3) == 0) ? 1 : 0;
    }

    while (spawn_count > 0) {
        spawn_count--;
        for (i = 255; i >= 0; i--) {
            if (latch->vecs_3f0[i].w == 0.0f) {
                latch->vecs_3f0[i].x = -6500.0f;
                latch->vecs_3f0[i].y = ((f32)rand() * 17500.0f * scale_2pow_m31) - 6500.0f;
                latch->vecs_3f0[i].w = 1.0f;
                latch->vecs_3f0[i].z = ((f32)rand() * 2000.0f * scale_2pow_m31) + 7000.0f;
                latch->rot_x_13f0[i] = (f32)rand() * pi_f * scale_2pow_m31;
                latch->rot_y_17f0[i] = (f32)rand() * pi_f * scale_2pow_m31;
                break;
            }
        }
    }
}

s32 EgAnim_OpAllocChannelSlot(void *ctx, EgAnimW14AllocChannelOp *op) {
    void *target = EgRender_ResolveTarget(op->target_kind, op->target_id, ctx);
    /* Uninitialized $s1 in original MIPS on the allocation path; initialize cleanly to 0. */
    s32 slot_found = 0;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (g_eganim_w6_channel_slots[i].active_04 != 0U &&
            g_eganim_w6_channel_slots[i].target_08 == target) {
            return -1;
        }
    }

    for (i = 0; i < 16; i++) {
        if (g_eganim_w6_channel_slots[i].active_04 != 1U) {
            g_eganim_w6_channel_slots[i].active_04 = 1U;
            g_eganim_w6_channel_slots[i].val_06 = -1;
            g_eganim_w6_channel_slots[i].target_08 = target;
            g_eganim_w6_channel_slots[i].channel_owner_00 = op->channel_owner_08;
            g_eganim_w6_channel_slots[i].mode_05 = op->mode_0c;
        }
    }

    op->active = 0;
    return (slot_found != 0) ? 16 : -1;
}

void EgAnim_EnqueueWaveTexUpload(
    u32 src_addr,
    s16 tbp,
    s16 dsax,
    s16 dsay,
    s16 width,
    s16 height,
    s16 amp,
    s16 freq_shift,
    s16 wave_height) {
    s32 count = g_eganim_draw_queue_count;
    EgAnimW14DrawQueueEntry *entry;

    if (count >= 17) {
        return;
    }

    g_eganim_draw_queue_count = count + 1;
    entry = &g_eganim_w7_draw_queue[count];
    entry->val_06 = wave_height;
    entry->mode_00 = 3U;
    entry->tbp_04 = tbp;
    entry->w_08 = dsax;
    entry->h_0a = dsay;
    entry->stride_0c = width;
    entry->lines_0e = height;
    entry->src_14 = src_addr;
    entry->s16_pair.val_10 = amp;
    entry->s16_pair.val_12 = freq_shift;
}

void EgAnim_UpdateStatusPreviewMenu(void) {
    EgAnimW14InputLatch *latch = g_eganim_input_latch;
    u8 mode = latch->mode_1c0d;
    s32 skip_post_update = 0;

    switch (mode) {
        case 0:
            latch->s16_1c56++;
            if (latch->s16_1c56 == 60) {
                latch->mode_1c0d = 1U;
                EgField_UploadTexAndClut(g_egscript_active_tex_packet);
                GifDma_SendDefaultChain();
                g_eganim_input_latch->s32_1c74 = 0;
            }
            EgUtil_PollCdStream(0);
            break;

        case 1:
            latch->alpha_1c10++;
            if (latch->alpha_1c10 == 0x7FU) {
                latch->mode_1c0d = 2U;
            }
            EgUtil_PollCdStream(0);
            break;

        case 2:
            if (latch->s16_1c56 != 0) {
                latch->s16_1c56--;
            } else if (latch->alpha_1c10 != 0U) {
                latch->alpha_1c10--;
            } else {
                eganim_w14_upload_menu_gs_textures(0);
                g_eganim_input_latch->mode_1c0d = 3U;
            }
            EgUtil_PollCdStream(0);
            break;

        case 3:
            latch->s16_1c56++;
            if (latch->s16_1c56 == 30) {
                latch->mode_1c0d = 4U;
                g_eganim_input_latch->s16_1c56 = 60;
            }
            EgUtil_PollCdStream(0);
            break;

        case 4:
            latch->alpha_1c10++;
            if (latch->alpha_1c10 == 0x7FU) {
                latch->mode_1c0d = 5U;
            }
            EgUtil_PollCdStream(0);
            break;

        case 5: {
            u8 bank_flag;

            if (latch->s16_1c56 != 0) {
                latch->s16_1c56--;
            } else if (latch->alpha_1c10 != 0U) {
                latch->alpha_1c10--;
            }

            bank_flag = latch->tex_bank_pending_1c09;
            if (bank_flag == 1U) {
                if (EgUtil_PollCdStream(0) == 1) {
                    EgStage_LoadAnimTextureBank(1);
                    g_eganim_input_latch->tex_bank_pending_1c09 = 0U;
                }
                bank_flag = g_eganim_input_latch->tex_bank_pending_1c09;
            }

            if (bank_flag == 0U && g_eganim_input_latch->alpha_1c10 == 0U) {
                s32 total;

                EgWorld_LoadCdArchive(0, eganim_w14_ptr_add_bytes(g_egboot_main_heap_ptr, 0x700000U), 0xA00000);
                latch = g_eganim_input_latch;
                latch->mode_1c0d = 6U;
                latch->fade_1c1a = 1U;
                latch->tex_bank_pending_1c09 = 0U;
                eganim_w14_upload_menu_gs_textures(1);

                g_eganim_subsys_request.done_0f = 0U;
                while (EgWorld_ScanMemCardPresence(&g_eganim_subsys_request) == 0) {
                }
                if (g_eganim_subsys_request.save_found_02 != 0U) {
                    g_eganim_subsys_request.done_0f = 0U;
                    while (EgWorld_AutoLoadNewestSave(&g_eganim_subsys_request) == 0) {
                    }
                }

                g_eganim_input_latch->save_tier_1c08 = (u8)((g_eganim_subsys_request.save_found_02 != 0U) ? 2U : 0U);
                if (EgScript_CalcFlagCompletionPercent() >= 100) {
                    g_eganim_input_latch->save_tier_1c08 = 3U;
                }
                total = EgScript_CalcSlotGroupCompletionPercent(0) +
                        EgScript_CalcSlotGroupCompletionPercent(1);
                if (total >= 200) {
                    g_eganim_input_latch->save_tier_1c08 =
                        (g_eganim_input_latch->save_tier_1c08 == 3U) ? 5U : 4U;
                }
            }
            break;
        }

        case 6: {
            u8 fade = latch->fade_1c1a;
            if (fade == 0x7EU) {
                latch->fade_1c1a = 0x7FU;
            } else if (fade != 0x7FU) {
                latch->fade_1c1a = (u8)(fade + 2U);
            }
            if (latch->s16_1c58 == 1) {
                EgWorld_FadeOutSoundHandleSlot(0, 0);
            }
            if (latch->fade_1c1a != 0U) {
                eganim_w14_update_bgm_volume(latch->fade_1c1a);
            }
            break;
        }

        case 7:
            if (latch->fade_1c1a != 0x7FU) {
                latch->fade_1c1a++;
            }
            if (latch->fade_1c1a != 0U) {
                eganim_w14_update_bgm_volume(latch->fade_1c1a);
            }
            if ((s8)latch->alpha_1c10 >= 0) {
                latch->alpha_1c10 = (u8)(latch->alpha_1c10 + 4U);
            }
            if (latch->alpha_1c10 == 0x80U) {
                if (latch->alpha_1c11 != 0U) {
                    latch->alpha_1c11 = (u8)(latch->alpha_1c11 - 4U);
                }
            } else {
                latch->alpha_1c11 = latch->alpha_1c10;
            }
            if (latch->alpha_1c11 == 0U) {
                if (latch->overlay_alpha_1c12 < 0x7FU) {
                    latch->overlay_alpha_1c12 = (u8)(latch->overlay_alpha_1c12 + 2U);
                }
                if (latch->overlay_alpha_1c12 == 0x80U) {
                    latch->overlay_alpha_1c12 = 0x7FU;
                }
                if (latch->overlay_alpha_1c12 == 0x7FU && (g_egequip_default_state_id % 0x58U) == 0x16U) {
                    latch->mode_1c0d = 8U;
                }
            }
            break;

        case 8:
            if (latch->tex_wipe_row_1c1c != 0U) {
                u32 row_off = (0x80U - (u32)latch->tex_wipe_row_1c1c) << 7;
                const u8 *src = (const u8 *)latch->tex_ptrs_1bf0[0] + row_off;
                EgAnim_EnqueueTexUpload(
                    (u32)(uintptr_t)src,
                    0x2740,
                    0,
                    0,
                    0x80,
                    (s16)latch->tex_wipe_row_1c1c
                );
            }
            EgAnim_EnqueueTexUpload(
                (u32)(uintptr_t)latch->fill_buf_1c04,
                0x2740,
                0,
                0,
                0x80,
                (s16)(0x80U - (u32)latch->tex_wipe_row_1c1c)
            );
            latch->tex_wipe_row_1c1c++;
            if (latch->tex_wipe_row_1c1c == 0x80U) {
                latch->mode_1c0d = 9U;
            }
            break;

        case 9:
            if (latch->card_alpha_1c13 < 0x7FU) {
                latch->card_alpha_1c13 = (u8)(latch->card_alpha_1c13 + 4U);
            }
            if (latch->card_alpha_1c13 == 0x80U) {
                latch->card_alpha_1c13 = 0x7FU;
                latch->mode_1c0d = 10U;
            }
            break;

        case 10:
            skip_post_update = eganim_w14_step_case_10(latch);
            break;

        case 11:
            skip_post_update = eganim_w14_step_case_11(latch);
            break;

        case 12:
            skip_post_update = eganim_w14_step_case_12(latch);
            break;

        case 13:
            eganim_w14_step_case_13(latch);
            break;

        case 14:
            eganim_w14_step_case_14(latch);
            break;

        case 15:
            eganim_w14_step_case_15(latch);
            break;

        case 16:
            skip_post_update = eganim_w14_step_case_16(latch);
            break;

        default:
            break;
    }

    if (skip_post_update != 0) {
        return;
    }

    latch = g_eganim_input_latch;
    if ((u8)(latch->mode_1c0d - 6U) < 8U) {
        eganim_w14_update_bg_scroll_textures(latch);
    }
    eganim_w14_update_particles(latch);
}
