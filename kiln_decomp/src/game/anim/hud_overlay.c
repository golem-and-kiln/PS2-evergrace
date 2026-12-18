#include "anim/hud_overlay.h"

static void eganim_w10_draw_particles(void) {
    s32 idx;

    EgBoot_SetGsTest(0x47, 1, 4, 0x80, 3, 0, 0, 1, 3);
    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

    for (idx = 255; idx >= 0; idx--) {
        EgAnimW10InputLatch *latch = g_eganim_input_latch;
        if (latch->vecs_3f0[idx].w != 0.0f) {
            latch->slot_2.pos = latch->vecs_3f0[idx];
            latch->slot_2.rot.x = latch->rot_x_13f0[idx];
            latch->slot_2.rot.y = latch->rot_y_17f0[idx];
            latch->slot_2.rot.z = 0.0f;
            latch->slot_2.rot.w = 1.0f;
            EgBoot_DispatchNodeRender(&latch->slot_2, 0, EgBoot_UpdateNodeTransformPiZXY);
        }
    }
}

static void eganim_w10_draw_main_slots(const u64 *tex0_table, EgAnimW10SpriteUvDesc *uv_table) {
    EgAnimW10InputLatch *latch = g_eganim_input_latch;
    u32 color_mode;

    if ((latch->s16_1c46 == 0x19F) && (latch->s16_1c5a < 0x19)) {
        latch->s16_1c5a = (s16)(latch->s16_1c5a + 1);
    }

    uv_table[10].w = (u16)((s16)(((s32)latch->highlight_wipe_1c1b * 15) / 10));
    uv_table[10].h = 0x20U;
    uv_table[10].u1 = (f32)latch->highlight_wipe_1c1b * 0.0078125f;

    if (latch->cursor_index_1c0e < 5U) {
        EgCore_EmitDmaTexSprite(
            &tex0_table[14],
            &uv_table[10],
            0x1A9,
            ((s32)latch->cursor_index_1c0e << 5) + 0xF2,
            0x7FU,
            0x80U,
            2);
    }

    latch = g_eganim_input_latch;
    if (latch->s16_1c5a >= 2) {
        if (latch->cursor_index_1c0e == 0U) {
            if (latch->s16_1c4c >= 0x1A2) {
                latch->s16_1c4c = (s16)(latch->s16_1c4c - 1);
            }
        } else {
            if (latch->s16_1c4c < 0x1B5) {
                latch->s16_1c4c = (s16)(latch->s16_1c4c + 1);
            }
        }
        EgCore_EmitDmaTexSprite(&tex0_table[12], &uv_table[18], (s32)latch->s16_1c4c, 0xF7, latch->alpha_1c11, 0x30U, 3);
    }

    latch = g_eganim_input_latch;
    if (latch->s16_1c5a >= 7) {
        if (latch->cursor_index_1c0e == 1U) {
            if (latch->s16_1c4e >= 0x1A2) {
                latch->s16_1c4e = (s16)(latch->s16_1c4e - 1);
            }
        } else {
            if (latch->s16_1c4e < 0x1B5) {
                latch->s16_1c4e = (s16)(latch->s16_1c4e + 1);
            }
        }
        if (latch->save_tier_1c08 != 0U) {
            EgCore_EmitDmaTexSprite(&tex0_table[12], &uv_table[19], (s32)latch->s16_1c4e, 0x117, latch->alpha_1c11, 0x30U, 3);
        }
    }

    latch = g_eganim_input_latch;
    if (latch->s16_1c5a >= 0xC) {
        if (latch->cursor_index_1c0e == 2U) {
            if (latch->s16_1c50 >= 0x1A2) {
                latch->s16_1c50 = (s16)(latch->s16_1c50 - 1);
            }
        } else {
            if (latch->s16_1c50 < 0x1B5) {
                latch->s16_1c50 = (s16)(latch->s16_1c50 + 1);
            }
        }
        EgCore_EmitDmaTexSprite(&tex0_table[12], &uv_table[20], (s32)latch->s16_1c50, 0x137, latch->alpha_1c11, 0x30U, 3);
    }

    latch = g_eganim_input_latch;
    if (latch->s16_1c5a >= 0x11) {
        if (latch->cursor_index_1c0e == 3U) {
            if (latch->s16_1c52 >= 0x1A2) {
                latch->s16_1c52 = (s16)(latch->s16_1c52 - 1);
            }
        } else {
            if (latch->s16_1c52 < 0x1B5) {
                latch->s16_1c52 = (s16)(latch->s16_1c52 + 1);
            }
        }
        if (latch->save_tier_1c08 >= 2U) {
            EgCore_EmitDmaTexSprite(&tex0_table[12], &uv_table[25], (s32)latch->s16_1c52, 0x157, latch->alpha_1c11, 0x30U, 3);
        }
    }

    latch = g_eganim_input_latch;
    if (latch->s16_1c5a >= 0x16) {
        if (latch->cursor_index_1c0e == 4U) {
            if (latch->s16_1c54 >= 0x1A2) {
                latch->s16_1c54 = (s16)(latch->s16_1c54 - 1);
            }
        } else {
            if (latch->s16_1c54 < 0x1B5) {
                latch->s16_1c54 = (s16)(latch->s16_1c54 + 1);
            }
        }
        if (latch->save_tier_1c08 >= 2U) {
            EgCore_EmitDmaTexSprite(&tex0_table[12], &uv_table[26], (s32)latch->s16_1c54, 0x177, latch->alpha_1c11, 0x30U, 3);
        }
    }

    latch = g_eganim_input_latch;
    color_mode = (latch->cursor_index_1c0e == 0U) ? 0x00A08040U : 0x80U;
    EgCore_EmitDmaShadedTexAlphaQuad(
        &tex0_table[12],
        &uv_table[18],
        (s32)latch->s16_1c24,
        0xF5,
        (s32)latch->s16_1c26,
        0x109,
        (s32)latch->s16_1c28,
        0xF5,
        (s32)latch->s16_1c2a,
        0x109,
        eganim_w10_scale_coord((s32)latch->s16_1c24 - 0x161, 0x54),
        eganim_w10_scale_coord((s32)latch->s16_1c26 - 0x161, 0x54),
        eganim_w10_scale_coord((s32)latch->s16_1c28 - 0x1CA, 0x84),
        eganim_w10_scale_coord((s32)latch->s16_1c2a - 0x1CA, 0x84),
        color_mode,
        4);

    latch = g_eganim_input_latch;
    if (latch->save_tier_1c08 != 0U) {
        color_mode = (latch->cursor_index_1c0e == 1U) ? 0x00A08040U : 0x80U;
        EgCore_EmitDmaShadedTexAlphaQuad(
            &tex0_table[12],
            &uv_table[19],
            (s32)latch->s16_1c2c,
            0x115,
            (s32)latch->s16_1c2e,
            0x129,
            (s32)latch->s16_1c30,
            0x115,
            (s32)latch->s16_1c32,
            0x129,
            eganim_w10_scale_coord((s32)latch->s16_1c2c - 0x141, 0x6C),
            eganim_w10_scale_coord((s32)latch->s16_1c2e - 0x141, 0x6C),
            eganim_w10_scale_coord((s32)latch->s16_1c30 - 0x1A6, 0xA8),
            eganim_w10_scale_coord((s32)latch->s16_1c32 - 0x1A6, 0xA8),
            color_mode,
            4);
        latch = g_eganim_input_latch;
    }

    color_mode = (latch->cursor_index_1c0e == 2U) ? 0x00A08040U : 0x80U;
    EgCore_EmitDmaShadedTexAlphaQuad(
        &tex0_table[12],
        &uv_table[20],
        (s32)latch->s16_1c34,
        0x135,
        (s32)latch->s16_1c36,
        0x149,
        (s32)latch->s16_1c38,
        0x135,
        (s32)latch->s16_1c3a,
        0x149,
        eganim_w10_scale_coord((s32)latch->s16_1c34 - 0x11D, 0xCC),
        eganim_w10_scale_coord((s32)latch->s16_1c36 - 0x11D, 0xCC),
        eganim_w10_scale_coord((s32)latch->s16_1c38 - 0x182, 0xCC),
        eganim_w10_scale_coord((s32)latch->s16_1c3a - 0x182, 0xCC),
        color_mode,
        4);

    latch = g_eganim_input_latch;
    if (latch->save_tier_1c08 >= 2U) {
        color_mode = (latch->cursor_index_1c0e == 3U) ? 0x00A08040U : 0x80U;
        EgCore_EmitDmaShadedTexAlphaQuad(
            &tex0_table[12],
            &uv_table[25],
            (s32)latch->s16_1c3c,
            0x155,
            (s32)latch->s16_1c3e,
            0x169,
            (s32)latch->s16_1c40,
            0x155,
            (s32)latch->s16_1c42,
            0x169,
            eganim_w10_scale_coord((s32)latch->s16_1c3c - 0xF8, 0xB4),
            eganim_w10_scale_coord((s32)latch->s16_1c3e - 0xF8, 0xB4),
            eganim_w10_scale_coord((s32)latch->s16_1c40 - 0x15E, 0xF0),
            eganim_w10_scale_coord((s32)latch->s16_1c42 - 0x15E, 0xF0),
            color_mode,
            4);

        latch = g_eganim_input_latch;
        color_mode = (latch->cursor_index_1c0e == 4U) ? 0x00A08040U : 0x80U;
        EgCore_EmitDmaShadedTexAlphaQuad(
            &tex0_table[12],
            &uv_table[26],
            (s32)latch->s16_1c44,
            0x175,
            (s32)latch->s16_1c46,
            0x189,
            (s32)latch->s16_1c48,
            0x175,
            (s32)latch->s16_1c4a,
            0x189,
            eganim_w10_scale_coord((s32)latch->s16_1c44 - 0xF8, 0xB4),
            eganim_w10_scale_coord((s32)latch->s16_1c46 - 0xF8, 0xB4),
            eganim_w10_scale_coord((s32)latch->s16_1c48 - 0x15E, 0xF0),
            eganim_w10_scale_coord((s32)latch->s16_1c4a - 0x15E, 0xF0),
            color_mode,
            4);
    }
}

static void eganim_w10_draw_extra_slots(const u64 *tex0_table, const EgAnimW10SpriteUvDesc *uv_table) {
    EgAnimW10InputLatch *latch = g_eganim_input_latch;
    u32 color_mode;

    EgCore_FlushGifPacket(0x1C);
    eganim_w10_reset_gif_cursor();

    latch = g_eganim_input_latch;
    if (latch->cursor_index_1c0e >= 5U) {
        EgCore_EmitDmaTexSprite(
            &tex0_table[14],
            &uv_table[10],
            0x2A,
            ((s32)latch->cursor_index_1c0e << 5) + 0xB2,
            0x7FU,
            0x80U,
            2);
        latch = g_eganim_input_latch;
    }

    if ((latch->save_tier_1c08 == 3U) || (latch->save_tier_1c08 == 5U)) {
        if (latch->s16_1c5a >= 0x16) {
            if (latch->cursor_index_1c0e == 5U) {
                if (latch->s16_1c70 >= 0x21) {
                    latch->s16_1c70 = (s16)(latch->s16_1c70 - 1);
                }
            } else {
                if (latch->s16_1c70 < 0x34) {
                    latch->s16_1c70 = (s16)(latch->s16_1c70 + 1);
                }
            }
            EgCore_EmitDmaTexSprite(&tex0_table[12], &uv_table[29], (s32)latch->s16_1c70, 0x157, latch->alpha_1c11, 0x30U, 3);
        }

        color_mode = (latch->cursor_index_1c0e == 5U) ? 0x00A08040U : 0x80U;
        EgCore_EmitDmaShadedTexAlphaQuad(
            &tex0_table[12],
            &uv_table[29],
            (s32)latch->s16_1c60,
            0x155,
            (s32)latch->s16_1c62,
            0x16C,
            (s32)latch->s16_1c64,
            0x155,
            (s32)latch->s16_1c66,
            0x16C,
            eganim_w10_scale_coord(0x98 - (s32)latch->s16_1c60, 0x78),
            eganim_w10_scale_coord(0x98 - (s32)latch->s16_1c62, 0x78),
            eganim_w10_scale_coord(0x198 - (s32)latch->s16_1c64, 0xCC),
            eganim_w10_scale_coord(0x198 - (s32)latch->s16_1c66, 0xCC),
            color_mode,
            4);
        latch = g_eganim_input_latch;
    }

    if ((latch->save_tier_1c08 == 4U) || (latch->save_tier_1c08 == 5U)) {
        u32 is_slot6 = ((latch->cursor_index_1c0e == 6U) && ((latch->save_tier_1c08 == 4U) || (latch->save_tier_1c08 == 5U))) ? 1U : 0U;

        if (latch->s16_1c5a >= 0x16) {
            if (is_slot6 != 0U) {
                if (latch->s16_1c72 >= 0x21) {
                    latch->s16_1c72 = (s16)(latch->s16_1c72 - 1);
                }
            } else {
                if (latch->s16_1c72 < 0x34) {
                    latch->s16_1c72 = (s16)(latch->s16_1c72 + 1);
                }
            }
            EgCore_EmitDmaTexSprite(&tex0_table[12], &uv_table[30], (s32)latch->s16_1c72, 0x177, latch->alpha_1c11, 0x30U, 3);
        }

        color_mode = (is_slot6 != 0U) ? 0x00A08040U : 0x80U;
        EgCore_EmitDmaShadedTexAlphaQuad(
            &tex0_table[12],
            &uv_table[30],
            (s32)latch->s16_1c68,
            0x175,
            (s32)latch->s16_1c6a,
            0x18C,
            (s32)latch->s16_1c6c,
            0x175,
            (s32)latch->s16_1c6e,
            0x18C,
            eganim_w10_scale_coord(0xB0 - (s32)latch->s16_1c68, 0x90),
            eganim_w10_scale_coord(0xB0 - (s32)latch->s16_1c6a, 0x90),
            eganim_w10_scale_coord(0x1B0 - (s32)latch->s16_1c6c, 0xE4),
            eganim_w10_scale_coord(0x1B0 - (s32)latch->s16_1c6e, 0xE4),
            color_mode,
            4);
    }

    EgCore_FlushGifPacket(0x34);
}

static void eganim_w10_draw_overlay_layers(const u64 *tex0_table, EgAnimW10SpriteUvDesc *uv_table) {
    EgAnimW10InputLatch *latch = g_eganim_input_latch;
    s32 i;

    if (latch->backdrop_alpha_1c16 != 0U) {
        EgCore_EmitDmaTexSprite(
            &tex0_table[6],
            &uv_table[3],
            0x5A - (s32)latch->s16_1c22,
            -2,
            latch->backdrop_alpha_1c16,
            0x80U,
            3);
        latch = g_eganim_input_latch;
    }

    if (latch->overlay_alpha_1c12 != 0U) {
        uv_table[9].w = 0x124U;
        uv_table[9].h = 0x1A2U;
        EgCore_EmitDmaTexSprite(
            &tex0_table[13],
            &uv_table[9],
            0xAD - (s32)latch->s16_1c22,
            0x11,
            latch->overlay_alpha_1c12,
            0x80U,
            3);
        latch = g_eganim_input_latch;
    }

    if ((latch->mode_1c0d == 8U) && (latch->tex_wipe_row_1c1c != 0U)) {
        EgCore_FlushGifPacket(0x1C);
        EgBoot_SetGsTest(0x47, 1, 4, 0x80, 3, 0, 0, 1, 3);
        EgBoot_DispatchNodeRender(&g_eganim_input_latch->slot_0, 0, EgBoot_UpdateNodeTransformPiZXY);
        EgBoot_SetGsTest(0x47, 1, 4, 0x80, 3, 0, 0, 1, 3);
        EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
        eganim_w10_reset_gif_cursor();
        latch = g_eganim_input_latch;
    }

    if (latch->overlay_alpha_1c12 != 0U) {
        u32 alpha_a = (u32)(((s32)latch->overlay_alpha_1c12 * (0x80 - (s32)latch->crossfade_t_1c18)) >> 7);
        u32 alpha_b;

        EgCore_EmitDmaTexSprite(&tex0_table[0], &uv_table[0], 0x9C - (s32)latch->s16_1c22, 0, alpha_a, 0x80U, 0x1775);
        latch = g_eganim_input_latch;
        alpha_a = (u32)(((s32)latch->overlay_alpha_1c12 * (0x80 - (s32)latch->crossfade_t_1c18)) >> 7);
        EgCore_EmitDmaTexSprite(&tex0_table[1], &uv_table[1], 0x178 - (s32)latch->s16_1c22, 1, alpha_a, 0x80U, 0x1775);
        latch = g_eganim_input_latch;
        alpha_a = (u32)(((s32)latch->overlay_alpha_1c12 * (0x80 - (s32)latch->crossfade_t_1c18)) >> 7);
        EgCore_EmitDmaTexSprite(&tex0_table[2], &uv_table[2], 0x178 - (s32)latch->s16_1c22, 0xDF, alpha_a, 0x80U, 0x1775);

        latch = g_eganim_input_latch;
        alpha_b = ((u32)latch->overlay_alpha_1c12 * (u32)latch->crossfade_t_1c18) >> 7;
        EgCore_EmitDmaTexSprite(&tex0_table[3], &uv_table[0], 0x9C - (s32)latch->s16_1c22, 0, alpha_b, 0x80U, 0x1775);
        latch = g_eganim_input_latch;
        alpha_b = ((u32)latch->overlay_alpha_1c12 * (u32)latch->crossfade_t_1c18) >> 7;
        EgCore_EmitDmaTexSprite(&tex0_table[4], &uv_table[1], 0x178 - (s32)latch->s16_1c22, 1, alpha_b, 0x80U, 0x1775);
        latch = g_eganim_input_latch;
        alpha_b = ((u32)latch->overlay_alpha_1c12 * (u32)latch->crossfade_t_1c18) >> 7;
        EgCore_EmitDmaTexSprite(&tex0_table[5], &uv_table[2], 0x178 - (s32)latch->s16_1c22, 0xDF, alpha_b, 0x80U, 0x1775);
        latch = g_eganim_input_latch;
    }

    if (latch->card_alpha_1c13 != 0U) {
        if (latch->mode_1c0d == 9U) {
            for (i = 0; i < 6; i++) {
                u32 val = latch->card_alpha_1c13;
                if ((i != 0) && (val < (u32)(1 + (i * 0x10)))) {
                    break;
                }
                uv_table[14].w = (u16)((val >> 1) + (u32)(0xE0 - (i * 8)));
                uv_table[14].h = (u16)((val >> 1) + (u32)(0x1C0 - (i * 8)));
                EgCore_EmitDmaTexSprite(
                    &tex0_table[17],
                    &uv_table[14],
                    (0xCA + (i * 4)) - (s32)(val >> 2),
                    (6 + (i * 4)) - (s32)(val >> 2),
                    (u32)(0x7F - (s32)val),
                    0x80U,
                    0x1776);
                latch = g_eganim_input_latch;
            }
        }
        EgCore_EmitDmaTexSprite(&tex0_table[16], &uv_table[13], 0x7D, 0x90, latch->card_alpha_1c13, 0x80U, 0x1776);
        latch = g_eganim_input_latch;
    }

    if (latch->sub_arrow_alpha_1c15 != 0U) {
        EgCore_EmitDmaTexSprite(&tex0_table[12], &uv_table[21], 0xAF, 0x154, latch->pulse_alpha_1c14, 0x80U, 0x1776);
        latch = g_eganim_input_latch;
        EgCore_EmitDmaTexSprite(&tex0_table[12], &uv_table[24], 0x159, 0x154, latch->pulse_alpha_1c14, 0x80U, 0x1776);
        latch = g_eganim_input_latch;
        EgCore_EmitDmaTexSprite(&tex0_table[12], &uv_table[31], 0xE4, 0x176, latch->sub_arrow_alpha_1c15, 0x80U, 0x1776);
        latch = g_eganim_input_latch;
        EgCore_EmitDmaTexSprite(&tex0_table[12], &uv_table[17], 0xC6, 0x18E, latch->sub_arrow_alpha_1c15, 0x80U, 0x1776);
        latch = g_eganim_input_latch;
    }

    if (latch->mode_1c0d == 12U) {
        u32 alpha_l = ((u32)latch->lr_blend_weight_1c17 * (u32)latch->submenu_alpha_1c19) >> 7;
        u32 alpha_r;
        u32 alpha_mid;
        s32 x_pos;

        EgCore_EmitDmaTexSprite(&tex0_table[18], &uv_table[15], 0x88, -0x40, alpha_l, 0x80U, 0x1776);
        latch = g_eganim_input_latch;
        alpha_r = (u32)(((0xBC - (s32)latch->lr_blend_weight_1c17) * (s32)latch->submenu_alpha_1c19) >> 7);
        EgCore_EmitDmaTexSprite(&tex0_table[19], &uv_table[16], -3, 0, alpha_r, 0x80U, 0x1776);

        latch = g_eganim_input_latch;
        uv_table[10].w = (u16)(latch->highlight_wipe_1c1b << 1);
        uv_table[10].h = 0x40U;
        uv_table[10].u1 = (f32)latch->highlight_wipe_1c1b * 0.0078125f;
        x_pos = (latch->cursor_index_1c0e == 0U) ? 0x177 : 0x2A;
        alpha_mid = (u32)(((s32)latch->submenu_alpha_1c19 * 127) >> 7);
        EgCore_EmitDmaTexSprite(&tex0_table[14], &uv_table[10], x_pos, 0x15A, alpha_mid, 0x80U, 0x1777);

        latch = g_eganim_input_latch;
        alpha_l = ((u32)latch->lr_blend_weight_1c17 * (u32)latch->submenu_alpha_1c19) >> 7;
        EgCore_EmitDmaTexSprite(&tex0_table[15], &uv_table[11], 0x170, 0x15A, alpha_l, 0x80U, 0x1778);
        latch = g_eganim_input_latch;
        alpha_r = (u32)(((0xBC - (s32)latch->lr_blend_weight_1c17) * (s32)latch->submenu_alpha_1c19) >> 7);
        EgCore_EmitDmaTexSprite(&tex0_table[15], &uv_table[12], 0x1C, 0x15A, alpha_r, 0x80U, 0x1778);
        latch = g_eganim_input_latch;
    }

    if ((latch->mode_1c0d == 13U) || (latch->mode_1c0d == 14U)) {
        u32 alpha_mid;
        s32 x_pos;

        if (latch->cursor_index_1c0e == 0U) {
            u32 alpha_l = ((u32)latch->lr_blend_weight_1c17 * (u32)latch->submenu_alpha_1c19) >> 7;
            EgCore_EmitDmaTexSprite(&tex0_table[18], &uv_table[15], 0x88, -0x40, alpha_l, 0x80U, 0x1776);
        } else {
            u32 alpha_r = (u32)(((0xBC - (s32)latch->lr_blend_weight_1c17) * (s32)latch->submenu_alpha_1c19) >> 7);
            EgCore_EmitDmaTexSprite(&tex0_table[19], &uv_table[16], -3, 0, alpha_r, 0x80U, 0x1776);
        }

        latch = g_eganim_input_latch;
        uv_table[10].w = (u16)(latch->highlight_wipe_1c1b << 1);
        uv_table[10].h = 0x40U;
        uv_table[10].u1 = (f32)latch->highlight_wipe_1c1b * 0.0078125f;
        x_pos = (latch->cursor_index_1c0e == 0U) ? 0x177 : 0x2A;
        alpha_mid = (u32)(((s32)latch->submenu_alpha_1c19 * 127) >> 7);
        EgCore_EmitDmaTexSprite(&tex0_table[14], &uv_table[10], x_pos, 0x15A, alpha_mid, 0x80U, 0x1777);

        latch = g_eganim_input_latch;
        if (latch->cursor_index_1c0e == 0U) {
            u32 alpha_l = ((u32)latch->lr_blend_weight_1c17 * (u32)latch->submenu_alpha_1c19) >> 7;
            EgCore_EmitDmaTexSprite(&tex0_table[15], &uv_table[11], 0x170, 0x15A, alpha_l, 0x80U, 0x1778);
        } else {
            u32 alpha_r = (u32)(((0xBC - (s32)latch->lr_blend_weight_1c17) * (s32)latch->submenu_alpha_1c19) >> 7);
            EgCore_EmitDmaTexSprite(&tex0_table[15], &uv_table[12], 0x1C, 0x15A, alpha_r, 0x80U, 0x1778);
        }
    }
}

static void eganim_w10_draw_sound_options_menu(const u64 *tex0_table, const EgAnimW10SpriteUvDesc *uv_table) {
    s32 base_alpha = (s32)g_eganim_input_latch->submenu_alpha_1c19 - 1;
    EgAnimW10MenuOverlay *menu = g_eganim_menu_overlay;
    u8 tb_state;
    u8 cursor;
    s32 bar_x;
    s32 bar_y;
    s32 stereo_on;
    s32 alpha_on;
    s32 alpha_off;
    s32 pulse_on;
    s32 pulse_off;

    EgCombat_UpdateAndDrawTextBox(&menu->text_box_4b4, 1);
    menu = g_eganim_menu_overlay;
    tb_state = menu->text_box_4b4.state;
    if (tb_state != 2U) {
        return;
    }

    eganim_w10_reset_gif_cursor();
    EgCore_EmitDmaTexSprite(
        &tex0_table[20],
        &uv_table[27],
        (((s32)g_egcore_party_status.bytes.digit_level_03 * 3) >> 2) + 0xE4,
        0x11D,
        (u32)base_alpha,
        0x80U,
        0x0001FBD0);

    menu = g_eganim_menu_overlay;
    cursor = menu->cursor_4c6;
    if (cursor == 0U) {
        s32 x_shift = 0;
        if (g_egcombat_color_slots.mode_40 == tb_state) {
            x_shift = (s32)((g_egcore_party_status.flags_00 >> 2) & 1U);
        }
        bar_x = (0x156 - (s32)menu->anim_phase_393) - (x_shift * 0x50);
        bar_y = 0xF9;
    } else if (cursor == 3U) {
        bar_x = 0x177 - (s32)menu->anim_phase_393;
        bar_y = 0x147;
    } else {
        bar_x = 0xA0 - (s32)menu->anim_phase_393;
        bar_y = ((s32)cursor * 0x1A) + 0xF9;
    }
    EgCore_EmitDmaTexSprite(&tex0_table[20], &uv_table[28], bar_x, bar_y, 0x7FU, (u32)base_alpha, 0x0001FBD0);

    EgCore_EmitDmaShadedColorRect(0xEB, 0x117, 0xC0, 4, 0x40, 0x00202000, 0x00202000, 0x00808000, 0x00808000, 0x0001FBD0);

    menu = g_eganim_menu_overlay;
    if (menu->sub_val_4c7 != 0U) {
        EgCore_EmitDmaShadedColorRect(
            0xEB,
            0x131,
            ((s32)menu->sub_val_4c7 * 3) >> 2,
            4,
            0x40,
            0x2020,
            0x2020,
            0x8080,
            0x8080,
            0x0001FBD0);
    }

    EgCore_FlushGifPacket(0x24);
    EgCore_BeginGifTexPacket(&tex0_table[21]);

    stereo_on = (g_egcombat_color_slots.mode_40 == 2U) && (((g_egcore_party_status.flags_00 >> 2) & 1U) != 0U);
    alpha_on = (stereo_on != 0) ? base_alpha : (base_alpha / 3);
    alpha_off = (stereo_on != 0) ? (base_alpha / 3) : base_alpha;

    EgCore_DrawDigitString((s32)g_egcore_party_status.bytes.digit_level_03, 1, 0x195, 0x111, alpha_on, 0x0001FBD0);
    EgCore_DrawDigitString((s32)g_eganim_menu_overlay->sub_val_4c7, 1, 0x195, 0x12B, alpha_on, 0x0001FBD0);
    EgCore_FlushGifPacket(0x10);

    menu = g_eganim_menu_overlay;
    EgCore_DrawFormattedText(
        g_eganim_w10_str_analog,
        0xAA,
        0xF4,
        base_alpha,
        0x0001FBD0,
        0x80,
        (menu->cursor_4c6 < 1U) ? 1 : 0);

    EgCore_DrawFormattedText(
        g_eganim_w10_str_set,
        0xB6,
        0x10E,
        alpha_on,
        0x0001FBD0,
        0x80,
        (g_eganim_menu_overlay->cursor_4c6 == 1U) ? 1 : 0);

    EgCore_DrawFormattedText(
        g_eganim_w10_str_test,
        0xB6,
        0x128,
        alpha_on,
        0x0001FBD0,
        0x80,
        (g_eganim_menu_overlay->cursor_4c6 == 2U) ? 1 : 0);

    pulse_on = ((g_eganim_menu_overlay->cursor_4c6 == 0U) && (stereo_on != 0)) ? 1 : 0;
    EgCore_DrawFormattedText(g_eganim_w10_str_jp_on, 0x11D, 0xF4, alpha_on, 0x0001FBD0, 0x80, pulse_on);

    pulse_off = ((g_eganim_menu_overlay->cursor_4c6 == 0U) && (stereo_on == 0)) ? 1 : 0;
    EgCore_DrawFormattedText(g_eganim_w10_str_jp_off, 0x171, 0xF4, alpha_off, 0x0001FBD0, 0x80, pulse_off);

    EgCore_DrawFormattedText(
        g_eganim_w10_str_end,
        0x190,
        0x142,
        base_alpha,
        0x0001FBD0,
        0x80,
        (g_eganim_menu_overlay->cursor_4c6 == 3U) ? 1 : 0);
}

void EgAnim_RenderMenuAndHudOverlay(void) {
    u64 tex0_table[26];
    EgAnimW10SpriteUvDesc uv_table[33];
    EgAnimW10InputLatch *latch;
    s32 flushed_flag;

    memcpy(tex0_table, g_eganim_w10_tex0_table, sizeof(tex0_table));
    memcpy(uv_table, g_eganim_w10_uv_table, sizeof(uv_table));

    EgBoot_SubmitGifTriplet(0x14U, 8U, 1U);
    flushed_flag = 0;

    latch = g_eganim_input_latch;
    if (latch->mode_1c0d < 6U) {
        EgBoot_SetGsTest(0x47, 1, 4, 0x80, 0, 0, 0, 1, 3);
        eganim_w10_reset_gif_cursor();
        EgCore_EmitDmaAaLine(0, 0, 0x280, 0x1C0, 0x80, 0U, 1);
        EgCore_FlushGifPacket(0x14);
    } else {
        EgCore_UpdateCompassStripQuads();
        EgBoot_SetGsTest(0x47, 1, 4, 0x80, 3, 0, 0, 1, 3);
        EgBoot_DispatchNodeRender(&g_eganim_input_latch->slot_1, 0, EgBoot_UpdateNodeTransformPiZXY);
    }

    EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 0, 0, 0, 1, 3);
    eganim_w10_reset_gif_cursor();

    latch = g_eganim_input_latch;
    if ((latch->mode_1c0d < 7U) && (latch->alpha_1c11 != 0U)) {
        EgCore_EmitDmaTexSprite(&tex0_table[22], &uv_table[4], 0, 0, latch->alpha_1c11, 0x80U, 3);
        EgCore_EmitDmaTexSprite(&tex0_table[23], &uv_table[5], 0x1FF, 0, g_eganim_input_latch->alpha_1c11, 0x80U, 3);
        EgCore_EmitDmaTexSprite(&tex0_table[24], &uv_table[6], 0x1FF, 0xFF, g_eganim_input_latch->alpha_1c11, 0x80U, 3);
    }

    EgCore_FlushGifPacket(0x1C);
    if (g_eganim_input_latch->fade_1c1a == 0x7FU) {
        eganim_w10_draw_particles();
    }

    EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 3, 0, 0, 1, 3);
    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
    eganim_w10_reset_gif_cursor();

    latch = g_eganim_input_latch;
    switch (latch->mode_1c0d) {
        case 1:
        case 2:
            EgCore_EmitDmaTexSprite(&tex0_table[25], &uv_table[32], 0, 0, latch->alpha_1c10, 0x80U, 2);
            break;

        case 4:
        case 5:
            EgCore_EmitDmaTexSprite(&tex0_table[10], &uv_table[7], 0x40, 0xC8, latch->alpha_1c10, 0x80U, 2);
            break;

        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            EgBoot_SetGsTest(0x47, 1, 4, 0x80, 3, 0, 0, 1, 3);
            EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

            latch = g_eganim_input_latch;
            if (((u32)(latch->mode_1c0d - 11U) < 2U) && (latch->alpha_1c11 != 0U)) {
                eganim_w10_draw_main_slots(tex0_table, uv_table);
            }

            eganim_w10_draw_overlay_layers(tex0_table, uv_table);

            latch = g_eganim_input_latch;
            if ((latch->mode_1c0d == 11U) && (latch->alpha_1c11 != 0U)) {
                flushed_flag = 1;
                eganim_w10_draw_extra_slots(tex0_table, uv_table);
            }
            break;

        case 0:
        case 3:
        case 6:
        default:
            break;
    }

    if (flushed_flag == 0) {
        EgCore_FlushGifPacket(0x1C);
    }

    if (g_eganim_input_latch->mode_1c0d == 13U) {
        eganim_w10_draw_sound_options_menu(tex0_table, uv_table);
    }

    latch = g_eganim_input_latch;
    if ((u32)(latch->fade_1c1a - 1U) < 0x7FU) {
        EgBoot_SetGsTest(0x47, 1, 4, 0x80, 3, 0, 0, 1, 3);
        EgBoot_SetGsAlpha(0x42, 1, 2, 2, 2, (s32)g_eganim_input_latch->fade_1c1a);
        eganim_w10_reset_gif_cursor();
        EgCore_EmitDmaAaLine(0, 0, 0x280, 0x1C0, (s32)g_eganim_input_latch->fade_1c1a, 0U, 0x177A);
        EgCore_FlushGifPacket(0x14);
    }

    if (g_eganim_input_latch->fade_1c1a != 0x7FU) {
        eganim_w10_draw_particles();
    }

    if (g_eganim_menu_overlay->state_391 != 0x15U) {
        latch = g_eganim_input_latch;
        if ((latch->mode_1c0d >= 0xFU) && (latch->alpha_1c10 != 0U)) {
            EgAnim_DrawHudPanels((u32)latch->alpha_1c10);
        }
    }
}
