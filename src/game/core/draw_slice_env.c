#include "core/draw_slice_env.h"

void EgCore_InitDrawSliceDisplayEnv(void) {
    u8 *pkt = eg_align_draw_slice_cursor();
    u64 tex_reg = g_egcore_display_env.tex_env_a[2] & 0x1FFULL;
    u32 slot_idx;
    u32 reg_idx;

    eg_write_quad4_u32(pkt, 0x00U, 0x10000008U, 0U, 0U, 0U);
    g_egcore_w7_env_pkt_head = pkt;
    eg_write_quad4_u32(pkt, 0x10U, 0U, 0U, 0U, 0x6C07C005U);
    eg_write_quad4_u32(pkt, 0x20U, 0x00008006U, 0x10000000U, 0x0000000EU, 0U);
    eg_set_draw_slice_cursor(pkt);

    eg_write_u64_at(pkt, 0x30U, 0x000400D2ULL);
    eg_write_u64_at(pkt, 0x38U, 0x0000004DULL);
    eg_write_u64_at(pkt, 0x40U, 0x0000000131000000ULL | tex_reg);
    eg_write_u64_at(pkt, 0x48U, 0x0000004FULL);
    eg_write_u64_at(pkt, 0x50U, 0x0000780000007800ULL);
    eg_write_u64_at(pkt, 0x58U, 0x00000019ULL);
    eg_write_u64_at(pkt, 0x60U, 0x00FF000000FF0000ULL);
    eg_write_u64_at(pkt, 0x68U, 0x00000041ULL);
    eg_write_u64_at(pkt, 0x70U, 0x00030000ULL);
    eg_write_u64_at(pkt, 0x78U, 0x00000048ULL);
    eg_write_u64_at(pkt, 0x80U, 0x00000005ULL);
    eg_write_u64_at(pkt, 0x88U, 0x00000009ULL);

    eg_write_quad4_u32(pkt, 0x90U, 0x10000006U, 0U, 0U, 0U);
    eg_write_quad4_u32(pkt, 0xA0U, 0U, 0U, 0U, 0x6C05C00CU);
    eg_write_quad4_u32(pkt, 0xB0U, 0x00008002U, 0x21034000U, 0x00000041U, 0U);
    eg_write_quad4_u32(pkt, 0xC0U, 0U, 0U, 0U, 0U);
    eg_write_quad4_u32(pkt, 0xD0U, 0x00007800U, 0x00007800U, 0U, 0U);
    eg_write_quad4_u32(pkt, 0xE0U, 0U, 0U, 0U, 0U);
    eg_write_quad4_u32(pkt, 0xF0U, 0x00008800U, 0x00008800U, 0U, 0U);
    eg_write_quad4_u32(pkt, 0x100U, 0x10000003U, 0U, 0U, 0U);
    eg_write_quad4_u32(pkt, 0x110U, 0U, 0U, 0U, 0x6C02C011U);
    eg_write_quad4_u32(pkt, 0x120U, 0x00008001U, 0x10000000U, 0x0000000EU, 0U);
    eg_write_u64_at(pkt, 0x130U, 0x00FF000000FF0000ULL);
    eg_write_u64_at(pkt, 0x138U, 0x00000041ULL);
    eg_write_quad4_u32(pkt, 0x140U, 0x10000001U, 0U, 0U, 0U);
    eg_write_quad4_u32(pkt, 0x150U, 0U, 0U, 0U, 0x15000600U);
    eg_write_quad4_u32(pkt, 0x160U, 0x60000000U, 0U, 0U, 0U);

    for (slot_idx = 0U; slot_idx < 2U; slot_idx++) {
        u32 base_off = 0x170U + slot_idx * 0xB0U;
        const u64 *src_regs = (slot_idx == 0U)
            ? g_egcore_display_env.tex_env_b
            : g_egcore_display_env.tex_env_a;

        if (slot_idx == 0U) {
            g_egboot_gs_offset_target_b = pkt + base_off;
        } else {
            g_egboot_gs_offset_target_a = pkt + base_off;
        }

        eg_write_quad4_u32(pkt, base_off + 0x00U, 0x10000007U, 0U, 0U, 0U);
        eg_write_quad4_u32(pkt, base_off + 0x10U, 0U, 0U, 0U, 0x6C06C005U);
        eg_write_quad4_u32(pkt, base_off + 0x20U, 0x00008005U, 0x10000000U, 0x0000000EU, 0U);

        for (reg_idx = 0U; reg_idx < 8U; reg_idx++) {
            eg_write_u64_at(pkt, base_off + 0x30U + reg_idx * 8U, src_regs[reg_idx]);
        }

        eg_write_u64_at(pkt, base_off + 0x70U, 0ULL);
        eg_write_u64_at(pkt, base_off + 0x78U, 9ULL);
        eg_write_quad4_u32(pkt, base_off + 0x80U, 0x10000001U, 0U, 0U, 0U);
        eg_write_quad4_u32(pkt, base_off + 0x90U, 0U, 0U, 0U, 0x15000620U);
        eg_write_quad4_u32(pkt, base_off + 0xA0U, 0x60000000U, 0U, 0U, 0U);
    }

    eg_set_draw_slice_cursor(pkt + 0x2D0U);
}

void EgCore_InitDrawSliceTexEnv(void) {
    u8 *pkt = eg_align_draw_slice_cursor();
    u32 slot_idx;

    eg_set_draw_slice_cursor(pkt);

    for (slot_idx = 0U; slot_idx < 2U; slot_idx++) {
        u32 base_off = slot_idx * 0xA0U;
        u64 frame_reg = ((slot_idx == 0U)
            ? g_egcore_display_env.tex_env_b[2]
            : g_egcore_display_env.tex_env_a[2]) & 0x1FFULL;

        g_egcore_w7_tex_env_targets_a[slot_idx] = pkt + base_off;
        eg_write_quad4_u32(pkt, base_off + 0x00U, 0x10000006U, 0U, 0U, 0U);
        eg_write_quad4_u32(pkt, base_off + 0x10U, 0U, 0U, 0U, 0x6C05C005U);
        eg_write_quad4_u32(pkt, base_off + 0x20U, 0x00008004U, 0x10000000U, 0x0000000EU, 0U);
        eg_write_u64_at(pkt, base_off + 0x30U, 5ULL);
        eg_write_u64_at(pkt, base_off + 0x38U, 9ULL);
        eg_write_u64_at(pkt, base_off + 0x40U, 0x0005000FULL);
        eg_write_u64_at(pkt, base_off + 0x48U, 0x48ULL);
        eg_write_u64_at(pkt, base_off + 0x50U, 0x44ULL);
        eg_write_u64_at(pkt, base_off + 0x58U, 0x43ULL);
        eg_write_u64_at(pkt, base_off + 0x60U, 0x0000000131000000ULL | frame_reg);
        eg_write_u64_at(pkt, base_off + 0x68U, 0x4FULL);
        eg_write_quad4_u32(pkt, base_off + 0x70U, 0x10000001U, 0U, 0U, 0U);
        eg_write_quad4_u32(pkt, base_off + 0x80U, 0U, 0U, 0U, 0x15000620U);
        eg_write_quad4_u32(pkt, base_off + 0x90U, 0x60000000U, 0U, 0U, 0U);
    }

    for (slot_idx = 0U; slot_idx < 2U; slot_idx++) {
        u32 base_off = 0x140U + slot_idx * 0x80U;
        u64 frame_reg = ((slot_idx == 0U)
            ? g_egcore_display_env.tex_env_b[2]
            : g_egcore_display_env.tex_env_a[2]) & 0x1FFULL;

        g_egcore_w7_tex_env_targets_b[slot_idx] = pkt + base_off;
        eg_write_quad4_u32(pkt, base_off + 0x00U, 0x10000004U, 0U, 0U, 0U);
        eg_write_quad4_u32(pkt, base_off + 0x10U, 0U, 0U, 0U, 0x6C03C005U);
        eg_write_quad4_u32(pkt, base_off + 0x20U, 0x00008002U, 0x10000000U, 0x0000000EU, 0U);
        eg_write_u64_at(pkt, base_off + 0x30U, 0ULL);
        eg_write_u64_at(pkt, base_off + 0x38U, 9ULL);
        eg_write_u64_at(pkt, base_off + 0x40U, 0x0000000031000000ULL | frame_reg);
        eg_write_u64_at(pkt, base_off + 0x48U, 0x4FULL);
        eg_write_quad4_u32(pkt, base_off + 0x50U, 0x10000001U, 0U, 0U, 0U);
        eg_write_quad4_u32(pkt, base_off + 0x60U, 0U, 0U, 0U, 0x15000620U);
        eg_write_quad4_u32(pkt, base_off + 0x70U, 0x60000000U, 0U, 0U, 0U);
    }

    eg_set_draw_slice_cursor(pkt + 0x240U);
}

void EgCore_UpdateHudOverlay(s32 mode) {
    u32 phase;
    f32 pulse_sin;
    s32 timer_val;
    s32 max_gauge;
    f32 target_gauge;

    if (g_egcore_overlay_locked != 0) {
        if ((s8)g_egcore_hud_overlay.alpha >= 0) {
            g_egcore_hud_overlay.alpha = (u8)(g_egcore_hud_overlay.alpha + 4U);
        }
    } else if (g_egcore_hud_overlay.alpha != 0U) {
        g_egcore_hud_overlay.alpha = (u8)(g_egcore_hud_overlay.alpha - 4U);
    }

    if (mode != 0) {
        g_egcore_hud_overlay.alpha = 0U;
    }

    g_egcore_hud_overlay.alpha &= 0xFCU;
    phase = g_egequip_default_state_id % 0x14DU;
    pulse_sin = sinf((f32)phase / 53.0f);
    g_egcore_hud_overlay.wave_alpha = (s8)((s32)(pulse_sin * 48.0f) - 0x80);

    timer_val = g_egcore_overlay_timer;
    max_gauge = g_egcore_party_status.max_gauge;
    if (timer_val < 0) {
        timer_val = 0;
    } else if (max_gauge < timer_val) {
        timer_val = max_gauge;
    }

    target_gauge = ((f32)timer_val * 119.0f) / (f32)max_gauge;
    EgWorld_StepFloatTowards(&g_egcore_hud_overlay.pulse_value, target_gauge, 8.0f);

    if (g_egcore_hud_overlay.primary_timer != 0U) {
        g_egcore_hud_overlay.primary_timer--;
    }
    if (g_egcore_hud_overlay.secondary_timer != 0U) {
        g_egcore_hud_overlay.secondary_timer--;
    }

    if (mode == 0) {
        if (g_egcore_hud_overlay.active_flag != 0U) {
            g_egcore_hud_overlay.active_flag--;
        }
        if (g_egcore_hud_overlay.pos_x < 0x154) {
            g_egcore_hud_overlay.pos_x = (s16)(g_egcore_hud_overlay.pos_x + 8);
        }
        if (g_egcore_hud_overlay.pos_y < 0x184) {
            g_egcore_hud_overlay.pos_y = (s16)(g_egcore_hud_overlay.pos_y + 4);
        }
    } else if (mode == 1) {
        if (g_egcore_hud_overlay.pos_x >= 0xF5) {
            g_egcore_hud_overlay.pos_x = (s16)(g_egcore_hud_overlay.pos_x - 8);
        }
        if (g_egcore_hud_overlay.pos_y >= 0x161) {
            g_egcore_hud_overlay.pos_y = (s16)(g_egcore_hud_overlay.pos_y - 4);
        }
    }
}

void EgCore_DrawWindowTintFrame(s32 x, s32 y, s32 width, s32 height, s32 z_val) {
    u32 tint = g_eganim_window_tint_word;
    u32 col_rb = (((tint >> 17) & 0x7FU) << 16) | ((tint >> 1) & 0x7F00U);
    u32 col_r = (tint >> 1) & 0x7FU;
    u32 color_sum = col_rb | col_r;
    s32 half_w = (width + (s32)((u32)width >> 31)) >> 1;
    s32 half_h = (height + (s32)((u32)height >> 31)) >> 1;
    s32 edge_w = half_w - 2;
    s32 edge_h = half_h - 2;
    s32 inner_x = x + 2;
    s32 inner_y = y + 2;
    s32 mid_x = x + half_w;
    s32 mid_y = y + half_h;
    s32 right_x = x + width - 5;
    s32 bot_y = y + height - 4;
    s32 frame_color;

    if ((s32)color_sum <= 0xFF) {
        col_r |= 0x100U;
    }
    frame_color = (s32)(col_rb | col_r);

    EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 3, 0, 0, 1, 3);
    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    EgCore_EmitDmaAaLine(x, y, width, height, 0x60, frame_color, z_val);

    EgCore_EmitDmaShadedColorRect(inner_x, inner_y, edge_w, 2, 0x60, 0x00404060, 0x00404060, 0x004040A0, 0x004040A0, z_val);
    EgCore_EmitDmaShadedColorRect(mid_x, inner_y, edge_w, 2, 0x60, 0x004040A0, 0x004040A0, 0x00404060, 0x00404060, z_val);
    EgCore_EmitDmaShadedColorRect(inner_x, inner_y, 3, edge_h, 0x60, 0x00404060, 0x004040A0, 0x00404060, 0x004040A0, z_val);
    EgCore_EmitDmaShadedColorRect(inner_x, mid_y, 3, edge_h, 0x60, 0x004040A0, 0x00404060, 0x004040A0, 0x00404060, z_val);
    EgCore_EmitDmaShadedColorRect(right_x, inner_y, 3, edge_h, 0x60, 0x00404060, 0x004040A0, 0x00404060, 0x004040A0, z_val);
    EgCore_EmitDmaShadedColorRect(right_x, mid_y, 3, edge_h, 0x60, 0x004040A0, 0x00404060, 0x004040A0, 0x00404060, z_val);
    EgCore_EmitDmaShadedColorRect(inner_x, bot_y, edge_w, 2, 0x60, 0x00404060, 0x00404060, 0x004040A0, 0x004040A0, z_val);
    EgCore_EmitDmaShadedColorRect(mid_x, bot_y, edge_w, 2, 0x60, 0x004040A0, 0x004040A0, 0x00404060, 0x00404060, z_val);

    EgCore_FlushGifPacket(0x24);
}

void EgCore_DrawWindowBorderBox(s32 x, s32 y, s32 width, s32 height, s32 z_val) {
    u32 tint = g_eganim_window_tint_word;
    u32 col_g = (tint >> 1) & 0x7F00U;
    u32 col_r = (tint >> 17) & 0x7FU;
    u32 col_b = (tint << 15) & 0x7F0000U;
    u32 color_sum = col_r | col_g | col_b;
    s32 box_color;
    s32 height_small;

    if ((s32)color_sum <= 0xFF) {
        col_r |= 0x100U;
    }
    box_color = (s32)(col_r | col_g | col_b);

    EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 3, 0, 0, 1, 3);
    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
    EgCore_BeginGifTexPacket(&g_egcore_w7_window_tex0);

    if (width < 0x20 || height < 0x20) {
        g_egcore_w7_border_boxes[8].w = (s16)width;
        g_egcore_w7_border_boxes[8].h = (s16)height;
        EgCore_EmitDmaBoxOutline(&g_egcore_w7_border_boxes[8], x, y, 0x60, box_color, z_val);
    } else {
        s32 right_x = x + width - 0x10;
        s32 bot_y = y + height - 0x10;
        EgCore_EmitDmaBoxOutline(&g_egcore_w7_border_boxes[0], x, y, 0x60, box_color, z_val);
        EgCore_EmitDmaBoxOutline(&g_egcore_w7_border_boxes[1], x, bot_y, 0x60, box_color, z_val);
        EgCore_EmitDmaBoxOutline(&g_egcore_w7_border_boxes[2], right_x, y, 0x60, box_color, z_val);
        EgCore_EmitDmaBoxOutline(&g_egcore_w7_border_boxes[3], right_x, bot_y, 0x60, box_color, z_val);
    }

    height_small = (height < 0x21) ? 1 : 0;
    if (height_small == 0) {
        s16 inner_h = (s16)(height - 0x20);
        g_egcore_w7_border_boxes[4].h = inner_h;
        g_egcore_w7_border_boxes[5].h = inner_h;
        EgCore_EmitDmaBoxOutline(&g_egcore_w7_border_boxes[4], x, y + 0x10, 0x60, box_color, z_val);
        EgCore_EmitDmaBoxOutline(&g_egcore_w7_border_boxes[5], x + width - 0x10, y + 0x10, 0x60, box_color, z_val);
    }

    if (width >= 0x21) {
        s16 inner_w = (s16)(width - 0x20);
        s32 inner_x = x + 0x10;
        g_egcore_w7_border_boxes[7].w = inner_w;
        g_egcore_w7_border_boxes[6].w = inner_w;
        EgCore_EmitDmaBoxOutline(&g_egcore_w7_border_boxes[6], inner_x, y, 0x60, box_color, z_val);
        EgCore_EmitDmaBoxOutline(&g_egcore_w7_border_boxes[7], inner_x, y + height - 0x10, 0x60, box_color, z_val);
        if (height_small == 0) {
            g_egcore_w7_border_boxes[8].w = inner_w;
            g_egcore_w7_border_boxes[8].h = (s16)(height - 0x20);
            EgCore_EmitDmaBoxOutline(&g_egcore_w7_border_boxes[8], inner_x, y + 0x10, 0x60, box_color, z_val);
        }
    }

    EgCore_FlushGifPacket(0x10);
}

void EgCore_DrawDigitString(s32 value, s32 flags, s32 x, s32 y, s32 color, s32 z_val) {
    u8 buf[32];
    s32 flag_byte = flags & 0xFF;
    s32 small_mode = flag_byte & 1;
    s32 shadow_flag = flag_byte & 4;
    s32 glyph_color;
    u8 *cursor;

    if ((flag_byte & 2) != 0) {
        eg_format_s32(buf, g_egcore_w7_fmt_zero, value);
    } else {
        eg_format_s32(buf, g_egcore_w7_fmt_plain, value);
    }

    if ((flag_byte & 0x10) != 0) {
        glyph_color = 0x003030B0;
    } else if ((flag_byte & 0x20) != 0) {
        glyph_color = 0x00C03030;
    } else if ((flag_byte & 0x40) != 0) {
        glyph_color = 0x00207070;
    } else {
        glyph_color = 0x00000080;
    }

    if (buf[0] == 0U) {
        return;
    }

    {
        s32 glyph_w = small_mode + 8;
        s32 glyph_h = 16 - (small_mode << 2);
        s32 stride_x = glyph_w + 1;
        s32 stride_y = glyph_h + 1;
        EgCoreBoxOutlineSpec spec;

        cursor = buf;
        while (*cursor != 0U) {
            if (*cursor != 0x20U) {
                s32 digit = (s32)((s8)*cursor) - 0x30;
                s32 row = digit / 5;
                s32 col = digit % 5;
                f32 u0 = (f32)(col * stride_x) + 17.0f;
                f32 v0 = (f32)small_mode * 35.0f + 14.0f + (f32)(row * stride_y);
                f32 u1 = u0 + (f32)glyph_w;
                f32 v1 = v0 + (f32)glyph_h;

                spec.w = (s16)glyph_w;
                spec.h = (s16)glyph_h;
                spec.u0 = u0 * 0.0078125f;
                spec.v0 = v0 * 0.0078125f;
                spec.u1 = u1 * 0.0078125f;
                spec.v1 = v1 * 0.0078125f;

                if (shadow_flag != 0) {
                    EgCore_EmitDmaBoxOutline(&spec, x + 2, y + 2, 0x20, color, z_val);
                }
                EgCore_EmitDmaBoxOutline(&spec, x, y, glyph_color, color, z_val);
            }
            cursor++;
            x += 10;
        }
    }
}

void EgCore_BuildHudStripQuads(void) {
    u32 indices[11];
    u8 *pkt_start;
    u32 write_off = 0U;
    u32 idx;
    u32 x_coord = 0x7D00U;
    u32 tex_u = 0x790U;

    for (idx = 0U; idx < 11U; idx++) {
        indices[idx] = g_egcore_w7_hud_strip_indices[idx];
    }

    EgCore_InitHudStripPalette();
    pkt_start = eg_align_draw_slice_cursor();
    eg_set_draw_slice_cursor(pkt_start);

    for (idx = 0U; idx < 10U; idx++) {
        u32 idx0;
        u32 idx1;
        u32 pal0_off;
        u32 pal1_off;
        u32 x_left;
        u32 x_right;
        u32 u_shifted;
        EgCoreHudStripQuad quad;

        if (idx == 5U) {
            continue;
        }

        idx0 = indices[idx];
        idx1 = indices[idx + 1U];
        pal0_off = idx0 * 3U;
        pal1_off = idx1 * 3U;
        x_left = x_coord;
        x_right = x_coord + 0x400U;
        x_coord = x_right;
        u_shifted = tex_u << 4;
        tex_u += 0x40U;

        quad.header.words[0] = 0x00008004U;
        quad.header.words[1] = 0x20064000U;
        quad.header.words[2] = 0x00000041U;
        quad.header.words[3] = 0U;

        quad.verts[0].r = g_egcore_w7_hud_strip_palette[pal1_off + 0U];
        quad.verts[0].g = g_egcore_w7_hud_strip_palette[pal1_off + 1U];
        quad.verts[0].b = g_egcore_w7_hud_strip_palette[pal1_off + 2U];
        quad.verts[0].a = 0x7FU;
        quad.verts[0].flags_x = 0x6C00U;
        quad.verts[0].y_coord = x_left;
        quad.verts[0].z_depth = 0x10U;
        quad.verts[0].pad_1c = 0U;

        quad.verts[1].r = g_egcore_w7_hud_strip_palette[pal0_off + 0U];
        quad.verts[1].g = g_egcore_w7_hud_strip_palette[pal0_off + 1U];
        quad.verts[1].b = g_egcore_w7_hud_strip_palette[pal0_off + 2U];
        quad.verts[1].a = 0x7FU;
        quad.verts[1].flags_x = 0x6C00U;
        quad.verts[1].y_coord = u_shifted;
        quad.verts[1].z_depth = 0x10U;
        quad.verts[1].pad_1c = 0U;

        quad.verts[2].r = g_egcore_w7_hud_strip_palette[pal1_off + 0U];
        quad.verts[2].g = g_egcore_w7_hud_strip_palette[pal1_off + 1U];
        quad.verts[2].b = g_egcore_w7_hud_strip_palette[pal1_off + 2U];
        quad.verts[2].a = 0x7FU;
        quad.verts[2].flags_x = 0x9400U;
        quad.verts[2].y_coord = x_left;
        quad.verts[2].z_depth = 0x10U;
        quad.verts[2].pad_1c = 0U;

        quad.verts[3].r = g_egcore_w7_hud_strip_palette[pal0_off + 0U];
        quad.verts[3].g = g_egcore_w7_hud_strip_palette[pal0_off + 1U];
        quad.verts[3].b = g_egcore_w7_hud_strip_palette[pal0_off + 2U];
        quad.verts[3].a = 0x7FU;
        quad.verts[3].flags_x = 0x9400U;
        quad.verts[3].y_coord = u_shifted;
        quad.verts[3].z_depth = 0x10U;
        quad.verts[3].pad_1c = 0U;

        eg_write_strip_quad(pkt_start, write_off, &quad);
        write_off += 0x90U;
    }

    g_egcore_hud_strip_quads = pkt_start;
    eg_set_draw_slice_cursor(pkt_start + write_off);
    g_egfield_render_settings.strip_quad_qwords = write_off >> 4;
}
