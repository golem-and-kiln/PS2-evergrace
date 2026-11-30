#include "anim/draw_text_grid.h"

void EgAnim_DrawTextGrid(
    const u16 *glyph_buf,
    const u8 *attr_buf,
    s32 box_x,
    s32 box_y,
    s32 cols,
    s32 rows,
    s32 max_count) {
    EgAnimW9SpriteQword *pkt_base;
    u64 zbuf_val;
    s32 header_init_count;
    s32 row;

    header_init_count = 0;
    Memory_ZeroWords(eganim_w9_scratchpad_words(0x10U), 0x10U);
    Memory_ZeroWords(eganim_w9_scratchpad_words(0x160U), 0x10U);

    pkt_base = eganim_w9_gif_qword_buf(g_egcore_gif_buffer_index);
    eganim_w9_write_qword_u32(&pkt_base[0], 0x8005U, 0x10000000U, 0x0EU, 0U);
    zbuf_val = (g_egcore_zbuf_base_page & 0x1FFULL) | 0x0000000131000000ULL;
    eganim_w9_write_qword_u64(&pkt_base[1], zbuf_val, 0x4EULL);
    eganim_w9_write_qword_u64(&pkt_base[2], 0x00033001ULL, 0x47ULL);
    eganim_w9_write_qword_u64(&pkt_base[3], 0x44ULL, 0x42ULL);
    eganim_w9_write_qword_u64(&pkt_base[4], 0x60ULL, 0x14ULL);
    eganim_w9_write_qword_u64(&pkt_base[5], 0x8007FC6555407FE0ULL, 6ULL);
    eganim_w9_send_scratchpad(pkt_base, &pkt_base[6]);
    eganim_w9_toggle_gif_buffer();

    if ((rows <= 0) || (max_count <= 0)) {
        return;
    }

    for (row = 0; (row < rows) && ((row * cols) < max_count); row++) {
        s32 col;
        s32 row_y;

        if (cols <= 0) {
            continue;
        }

        row_y = (row << 4) + 0x790;
        for (col = 0; (col < cols) && (((row * cols) + col) < max_count); col++) {
            u16 glyph_id;
            u8 attr;
            s32 col_x;
            s32 main_x1_raw;
            s32 main_y1_raw;
            EgAnimW9SpriteQword glyph_color;

            glyph_id = *glyph_buf++;
            attr = *attr_buf++;
            EgAnim_InitGridSpritesB(glyph_id, eganim_w9_scratchpad_base());
            EgBoot_UploadGsTexture(eganim_w9_scratchpad_base(), 0x3FE0, 0, 0, 0x20, 0x20, 0x14);

            pkt_base = eganim_w9_gif_qword_buf(g_egcore_gif_buffer_index);
            if (header_init_count < 2) {
                pkt_base[0] = g_eganim_w9_glyph_gif_header[0];
                pkt_base[1] = g_eganim_w9_glyph_gif_header[1];
                pkt_base[2] = g_eganim_w9_glyph_gif_header[2];
                header_init_count++;
            }

            col_x = (col * 14) + 0x6C0;
            main_x1_raw = box_x + 14 + col_x;
            main_y1_raw = box_y + 16 + row_y;
            glyph_color = g_eganim_w9_glyph_colors[attr];

            eganim_w9_write_qword_u32(&pkt_base[3], 0x40U, 0U, 0U, 0U);
            eganim_w9_write_qword_u32(&pkt_base[4], 0x20U, 0x20U, 0x20U, 0x80U);
            eganim_w9_write_qword_u32(
                &pkt_base[5],
                (u32)((box_x + 1 + col_x) << 4),
                (u32)((box_y + 1 + row_y) << 4),
                0U,
                0U);
            eganim_w9_write_qword_u32(&pkt_base[6], 0x1C0U, 0x200U, 0U, 0U);
            eganim_w9_write_qword_u32(&pkt_base[7], 0x20U, 0x20U, 0x20U, 0x80U);
            eganim_w9_write_qword_u32(
                &pkt_base[8],
                (u32)((main_x1_raw + 1) << 4),
                (u32)((main_y1_raw + 1) << 4),
                0U,
                0U);
            eganim_w9_write_qword_u32(&pkt_base[9], 0x40U, 0U, 0U, 0U);
            pkt_base[10] = glyph_color;
            eganim_w9_write_qword_u32(
                &pkt_base[11],
                (u32)((box_x + col_x) << 4),
                (u32)((box_y + row_y) << 4),
                0U,
                0U);
            eganim_w9_write_qword_u32(&pkt_base[12], 0x1C0U, 0x200U, 0U, 0U);
            pkt_base[13] = glyph_color;
            eganim_w9_write_qword_u32(
                &pkt_base[14],
                (u32)(main_x1_raw << 4),
                (u32)(main_y1_raw << 4),
                0U,
                0U);

            eganim_w9_send_scratchpad(pkt_base, &pkt_base[15]);
            eganim_w9_toggle_gif_buffer();
        }
    }
}

void EgAnim_DrawHudBanner(void) {
    EgAnimW9SpriteQword rgba_palette[3];
    const EgAnimW9SpriteDesc *title_desc;
    const EgAnimW9SpriteDesc *sub_desc;
    EgAnimW9SpriteQword *pkt_base;
    EgAnimW9SpriteQword *pkt_end;
    f32 pos_x;
    f32 pos_y;
    s32 i;

    rgba_palette[0] = g_eganim_w7_equip_rgba_qword;
    rgba_palette[1] = g_eganim_w9_hud_banner_rgba_pairs[0];
    rgba_palette[2] = g_eganim_w9_hud_banner_rgba_pairs[1];

    pos_x = g_eganim_hud_menu_layout->pos_x_18;
    pos_y = g_eganim_hud_menu_layout->pos_y_1c;
    title_desc = &g_eganim_w9_hud_banner_descs[12];
    sub_desc = &g_eganim_w9_hud_banner_descs[13];

    pkt_base = eganim_w9_gif_qword_buf(g_egcore_gif_buffer_index);
    eganim_w9_write_qword_u32(&pkt_base[0], 5U, 0x10000000U, 0x0EU, 0U);
    eganim_w9_write_qword_u64(&pkt_base[1], 0x00000000FFFFFFFFULL, 0x3FULL);
    eganim_w9_write_qword_u64(&pkt_base[2], 0x00033001ULL, 0x47ULL);
    eganim_w9_write_qword_u64(&pkt_base[3], 0x44ULL, 0x42ULL);
    eganim_w9_write_qword_u64(&pkt_base[4], 0x60ULL, 0x14ULL);
    eganim_w9_write_qword_u64(&pkt_base[5], 0x8007F086213120C0ULL, 6ULL);
    eganim_w9_write_qword_u32(&pkt_base[6], 0x8002U, 0x30AB4000U, 0x513U, 0U);

    pkt_end = EgBoot_AppendSpriteGifQuad(
        &pkt_base[7],
        eganim_w9_desc_as_qwords(title_desc),
        &rgba_palette[0],
        (s32)pos_x,
        (s32)pos_y,
        (s32)(f32)title_desc->width_08,
        (s32)(f32)title_desc->height_0c);
    eganim_w9_send_scratchpad(pkt_base, pkt_end);
    eganim_w9_toggle_gif_buffer();

    pos_x += 32.0f;
    pos_y += 5.0f;

    for (i = 0; i < 2; i++) {
        f32 offset;

        offset = (f32)(1 - i);
        pkt_base = eganim_w9_gif_qword_buf(g_egcore_gif_buffer_index);
        eganim_w9_write_qword_u32(&pkt_base[0], 1U, 0x10000000U, 0x0EU, 0U);
        eganim_w9_write_qword_u64(&pkt_base[1], 0x8007FCC621412040ULL, 6ULL);
        eganim_w9_write_qword_u32(&pkt_base[2], 0x8002U, 0x30AB4000U, 0x513U, 0U);

        pkt_end = EgBoot_AppendSpriteGifQuad(
            &pkt_base[3],
            eganim_w9_desc_as_qwords(sub_desc),
            &rgba_palette[1 + i],
            (s32)(pos_x - offset),
            (s32)(pos_y + offset),
            (s32)(f32)sub_desc->width_08,
            (s32)(f32)sub_desc->height_0c);
        eganim_w9_send_scratchpad(pkt_base, pkt_end);
        eganim_w9_toggle_gif_buffer();
    }
}
