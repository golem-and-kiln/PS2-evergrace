#include "common.h"
#include "anim/hud_slot_overlay.h"

void EgAnim_RenderHudSlotOverlay(void) {
    EgAnimHudRgba color_a;
    EgAnimHudRgba color_b;
    char text_buf[32];
    u16 glyph_buf[48];
    EgAnimHudGifQuad *packet;
    EgAnimHudGifQuad *end_packet;
    u64 tex0_val;
    s32 slot_num;
    s32 slot_idx;
    s32 i;
    s32 glyph_count;
    const char *cursor;

    color_a.r = 0x20;
    color_a.g = 0x20;
    color_a.b = 0x20;
    color_a.a = g_eganim_tex_work_buf->mode_word;

    color_b.r = 0x60;
    color_b.g = 0x60;
    color_b.b = 0x60;
    color_b.a = g_eganim_tex_work_buf->mode_word;

    slot_num = g_eganim_tex_work_buf->slot_num;
    slot_idx = slot_num - 1;

    if (g_eganim_tex_work_buf->alpha_table[slot_idx] == 0x80U) {
        EgField_UploadTexAndClut(&g_eganim_tex_slots->pages[slot_idx]);
        tex0_val = (((u64)(slot_num + 0x3E8B)) << 37) | 0x8000000665421A40ULL;

        for (i = 0; i < 2; i += 1) {
            packet = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
            packet[0].u32x4[0] = 5;
            packet[0].u32x4[1] = 0x10000000;
            packet[0].u32x4[2] = 0xE;
            packet[0].u32x4[3] = 0;

            packet[1].u64x2[0] = 0xFFFFFFFFULL;
            packet[1].u64x2[1] = 0x3FULL;
            packet[2].u64x2[0] = 0x33001ULL;
            packet[2].u64x2[1] = 0x47ULL;
            packet[3].u64x2[0] = 0x44ULL;
            packet[3].u64x2[1] = 0x42ULL;
            packet[4].u64x2[0] = 0x60ULL;
            packet[4].u64x2[1] = 0x14ULL;
            packet[5].u64x2[0] = tex0_val;
            packet[5].u64x2[1] = 0x6ULL;

            packet[6].u32x4[0] = 0x8002;
            packet[6].u32x4[1] = 0x30AB4000;
            packet[6].u32x4[2] = 0x513;
            packet[6].u32x4[3] = 0;

            if (i == 0) {
                end_packet = EgBoot_AppendSpriteGifQuad(
                    &packet[7],
                    &g_eganim_fullscreen_sprite_desc,
                    &color_a,
                    1,
                    1,
                    0x280,
                    0xE0
                );
            } else {
                end_packet = EgBoot_AppendSpriteGifQuad(
                    &packet[7],
                    &g_eganim_fullscreen_sprite_desc,
                    &color_b,
                    0,
                    0,
                    0x280,
                    0xE0
                );
            }

            GifDma_SendScratchpadChain(
                g_egcore_gif_buffers[g_egcore_gif_buffer_index],
                (s32)(end_packet - g_egcore_gif_buffers[g_egcore_gif_buffer_index])
            );
            g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index == 0) ? 1 : 0;
        }
    }

    color_b.r = 0x80;
    color_b.g = 0x80;
    color_b.b = 0x80;
    color_b.a = g_eganim_tex_work_buf->alpha_table[g_eganim_tex_work_buf->slot_num - 1];

    glyph_count = 0;
    sprintf(
        text_buf,
        g_eganim_slot_fmt,
        (s32)g_eganim_tex_work_buf->slot_num,
        (s32)g_eganim_tex_work_buf->sub_num
    );

    cursor = text_buf;
    while (*cursor != '\0') {
        cursor = Font_DecodeNextGlyph(cursor, &glyph_buf[glyph_count]);
        glyph_count += 1;
    }

    EgBoot_DrawGlyphGrid(glyph_buf, &color_b, 0xC, 0xC, 0x230, 0xBF, 0x20, 1, glyph_count);
}

void EgAnim_InitEquipmentPreviewStats(void) {
    EgAnimEquipItemData *item_a;
    EgAnimEquipItemData *item_b;
    EgAnimEquipItemData *item_c;
    EgAnimEquipItemData *item_d;
    EgAnimEquipItemData *item_e;
    s32 is_alt;
    s32 set_idx;
    s32 col_idx;
    s32 sum_10;
    s32 sum_0e;
    s32 sum_14;
    s32 total_power;
    u16 power_bonus;

    g_egcore_party_status.sets[0].slots[5] = 0xFF;
    g_egcore_party_status.sets[1].slots[5] = 0xFF;
    g_egcore_party_status.sets[1].slots[7] = 0x63;

    g_egcore_party_status.base_stats[0] = 0;
    g_egcore_party_status.base_stats[2] = 0;
    g_egcore_party_status.base_stats[4] = 0;
    g_egcore_party_status.base_stats[6] = 0;
    g_egcore_party_status.base_stats[8] = 0;
    g_egcore_party_status.base_stats[1] = 0;
    g_egcore_party_status.base_stats[3] = 0;
    g_egcore_party_status.base_stats[5] = 0;
    g_egcore_party_status.base_stats[7] = 0;
    g_egcore_party_status.base_stats[9] = 0;

    g_egcore_party_status.sets[0].slots[0] = 0;
    g_egcore_party_status.sets[0].slots[1] = 0;
    g_egcore_party_status.sets[0].slots[2] = 0;
    g_egcore_party_status.sets[0].slots[3] = 0;
    g_egcore_party_status.sets[0].slots[4] = 0;
    g_egcore_party_status.sets[0].slots[6] = 0;
    g_egcore_party_status.sets[0].slots[7] = 0x63;

    g_egcore_party_status.sets[1].slots[0] = 0;
    g_egcore_party_status.sets[1].slots[1] = 0;
    g_egcore_party_status.sets[1].slots[2] = 0;
    g_egcore_party_status.sets[1].slots[3] = 0;
    g_egcore_party_status.sets[1].slots[4] = 0;
    g_egcore_party_status.sets[1].slots[6] = 0;

    EgAi_RebuildInventorySlotEntries();

    g_egcore_party_status.total_weight = 0;
    g_egcore_party_status.total_value = 0;

    g_egcore_party_status.equip_bonus[0] = 0;
    g_egcore_party_status.equip_bonus[2] = 0;
    g_egcore_party_status.equip_bonus[4] = 0;
    g_egcore_party_status.equip_bonus[6] = 0;
    g_egcore_party_status.equip_bonus[8] = 0;
    g_egcore_party_status.equip_bonus[1] = 0;
    g_egcore_party_status.equip_bonus[3] = 0;
    g_egcore_party_status.equip_bonus[5] = 0;
    g_egcore_party_status.equip_bonus[7] = 0;
    g_egcore_party_status.equip_bonus[9] = 0;

    EgAnim_RecalcPartyEquipStats();

    is_alt = (s32)(g_egcore_party_status.mode_flags & 1U);
    set_idx = (is_alt != 0) ? 0 : 1;
    col_idx = (is_alt != 0) ? 0 : 1;

    item_a = g_egscript_inventory_blocks[g_egcore_party_status.sets[set_idx].slots[0]][col_idx];
    item_b = g_egscript_inventory_blocks[g_egcore_party_status.sets[set_idx].slots[4] + 400][col_idx];
    item_c = g_egscript_inventory_blocks[g_egcore_party_status.sets[set_idx].slots[2] + 200][col_idx];
    item_d = g_egscript_inventory_blocks[g_egcore_party_status.sets[set_idx].slots[1] + 100][col_idx];
    item_e = g_egscript_inventory_blocks[g_egcore_party_status.sets[set_idx].slots[3] + 300][col_idx];

    sum_10 = (s32)item_a->stat_10 + (s32)item_b->stat_10 + (s32)item_c->stat_10 + (s32)item_d->stat_10 + (s32)item_e->stat_10;
    sum_0e = (s32)item_a->stat_0e + (s32)item_b->stat_0e + (s32)item_c->stat_0e + (s32)item_d->stat_0e + (s32)item_e->stat_0e;
    sum_14 = (s32)item_a->stat_14 + (s32)item_b->stat_14 + (s32)item_c->stat_14 + (s32)item_d->stat_14 + (s32)item_e->stat_14;

    total_power = (sum_10 * 6) + (sum_0e << 1) + (sum_14 << 1);
    power_bonus = g_egcore_party_status.power_bonus;

    g_egcore_hud_overlay.stat_40[is_alt] = (s16)power_bonus;
    g_egcore_hud_overlay.stat_40[1 - is_alt] = (s16)total_power;
    g_egcore_overlay_timer = power_bonus;

    g_egcore_hud_overlay.state_34 = 1;
    g_egcore_hud_overlay.stat_40[0] = 0;
    g_egcore_hud_overlay.stat_40[1] = 0;
    g_egcore_hud_overlay.state_36 = 0x26;
    g_egcore_hud_overlay.right_arrow_state_12 = 0xFF;
    g_egcore_hud_overlay.left_arrow_state_11 = 0xFF;
    g_egcore_hud_overlay.state_3e = -1;
    g_egcore_hud_overlay.hud_alert_flag_14 = 0;
    g_egcore_hud_overlay.state_38 = 0;
    g_egcore_hud_overlay.state_3a = 0;
    g_egcore_hud_overlay.state_3c = -1;
    g_egcore_hud_overlay.tint_word = 0;
    g_egcore_hud_overlay.hud_flag_13 = 0;
}

void EgAnim_DrawMenuWindowFrame(s32 x, s32 y, s32 w, s32 h) {
    EgAnimHudRgba color;
    EgAnimHudGifQuad *packet;
    EgAnimHudGifQuad *end_packet;
    u32 shifted_tint;
    u64 frame_reg;
    s32 inner_h;
    s32 is_short;
    s32 edge_h;
    s32 inner_w;
    s32 right_x;
    s32 edge_right_x;
    s32 bottom_y;
    s32 mid_y;
    s32 mid_h;

    shifted_tint = g_eganim_window_tint_word >> 1;
    color.r = ((shifted_tint & 0x7F0000U) + 0x400000U) >> 16;
    color.g = ((shifted_tint & 0x007F00U) + 0x004000U) >> 8;
    color.b = (shifted_tint & 0x7FU) + 0x40U;
    color.a = 0x40U;

    inner_h = h - 2;
    if (inner_h < 4) {
        return;
    }

    is_short = (inner_h < 0x11) ? 1 : 0;
    edge_h = (inner_h < 0x10) ? (inner_h / 2) : 8;

    frame_reg = 0x31000000ULL | (0x8000ULL << 17) | (g_egcore_zbuf_base_page.u64x2[0] & 0x1FFULL);

    packet = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    packet[0].u32x4[0] = 5;
    packet[0].u32x4[1] = 0x10000000;
    packet[0].u32x4[2] = 0xE;
    packet[0].u32x4[3] = 0;

    packet[1].u64x2[0] = frame_reg;
    packet[1].u64x2[1] = 0x4EULL;
    packet[2].u64x2[0] = 0x33001ULL;
    packet[2].u64x2[1] = 0x47ULL;
    packet[3].u64x2[0] = 0x44ULL;
    packet[3].u64x2[1] = 0x42ULL;
    packet[4].u64x2[0] = 0x60ULL;
    packet[4].u64x2[1] = 0x14ULL;
    packet[5].u64x2[0] = 0x8007FF055930BB38ULL;
    packet[5].u64x2[1] = 0x6ULL;

    packet[6].u32x4[0] = (is_short != 0) ? 0x800C : 0x8012;
    packet[6].u32x4[1] = 0x30AB4000;
    packet[6].u32x4[2] = 0x513;
    packet[6].u32x4[3] = 0;

    inner_w = w - 0x1A;
    right_x = x + 0x10;
    edge_right_x = x + w - 0xA;
    bottom_y = y + inner_h - edge_h;

    end_packet = EgBoot_AppendSpriteGifQuad(&packet[7], &g_eganim_window_slices[0], &color, x, y, 0x10, edge_h);
    end_packet = EgBoot_AppendSpriteGifQuad(end_packet, &g_eganim_window_slices[1], &color, edge_right_x, y, 0x10, edge_h);
    end_packet = EgBoot_AppendSpriteGifQuad(end_packet, &g_eganim_window_slices[2], &color, x, bottom_y, 0x10, edge_h);
    end_packet = EgBoot_AppendSpriteGifQuad(end_packet, &g_eganim_window_slices[3], &color, edge_right_x, bottom_y, 0x10, edge_h);
    end_packet = EgBoot_AppendSpriteGifQuad(end_packet, &g_eganim_window_slices[6], &color, right_x, y, inner_w, edge_h);
    end_packet = EgBoot_AppendSpriteGifQuad(end_packet, &g_eganim_window_slices[7], &color, right_x, bottom_y, inner_w, edge_h);

    if (is_short == 0) {
        mid_y = y + 8;
        mid_h = inner_h - 0x10;
        end_packet = EgBoot_AppendSpriteGifQuad(end_packet, &g_eganim_window_slices[4], &color, x, mid_y, 0x10, mid_h);
        end_packet = EgBoot_AppendSpriteGifQuad(end_packet, &g_eganim_window_slices[5], &color, edge_right_x, mid_y, 0x10, mid_h);
        end_packet = EgBoot_AppendSpriteGifQuad(end_packet, &g_eganim_window_slices[8], &color, right_x, mid_y, inner_w, mid_h);
    }

    GifDma_SendScratchpadChain(
        g_egcore_gif_buffers[g_egcore_gif_buffer_index],
        (s32)(end_packet - g_egcore_gif_buffers[g_egcore_gif_buffer_index])
    );
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index == 0) ? 1 : 0;

    packet = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    packet[0].u32x4[0] = 0x8001;
    packet[0].u32x4[1] = 0x10000000;
    packet[0].u32x4[2] = 0xE;
    packet[0].u32x4[3] = 0;

    if (g_egcore_display_env_flag != 0) {
        packet[1] = g_eganim_zbuf_restore_b;
    } else {
        packet[1] = g_egcore_zbuf_base_page;
    }

    GifDma_SendScratchpadChain(g_egcore_gif_buffers[g_egcore_gif_buffer_index], 2);
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index == 0) ? 1 : 0;
}

void EgAnim_RenderDualBgLayerPass(void) {
    EgAnimHudRgba color;
    EgAnimHudGifQuad *packet;
    EgAnimHudGifQuad *end_packet;
    u64 tex0_val;

    color.r = 0x80;
    color.g = 0x80;
    color.b = 0x80;
    color.a = g_eganim_hud_menu_layout->alpha_a;

    EgField_UploadTexAndClut(&g_eganim_bg_tex_arena->primary_page);

    packet = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    packet[0].u32x4[0] = 5;
    packet[0].u32x4[1] = 0x10000000;
    packet[0].u32x4[2] = 0xE;
    packet[0].u32x4[3] = 0;

    packet[1].u64x2[0] = 0xFFFFFFFFULL;
    packet[1].u64x2[1] = 0x3FULL;
    packet[2].u64x2[0] = 0x33001ULL;
    packet[2].u64x2[1] = 0x47ULL;
    packet[3].u64x2[0] = 0x44ULL;
    packet[3].u64x2[1] = 0x42ULL;
    packet[4].u64x2[0] = 0x60ULL;
    packet[4].u64x2[1] = 0x14ULL;
    packet[5].u64x2[0] = 0x4007E40665321A40ULL;
    packet[5].u64x2[1] = 0x6ULL;

    packet[6].u32x4[0] = 0x8002;
    packet[6].u32x4[1] = 0x30AB4000;
    packet[6].u32x4[2] = 0x513;
    packet[6].u32x4[3] = 0;

    end_packet = EgBoot_AppendSpriteGifQuad(
        &packet[7],
        &g_eganim_bg_sprite_descs[0],
        &color,
        0,
        0,
        0x200,
        0x100
    );

    GifDma_SendScratchpadChain(
        g_egcore_gif_buffers[g_egcore_gif_buffer_index],
        (s32)(end_packet - g_egcore_gif_buffers[g_egcore_gif_buffer_index])
    );
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index == 0) ? 1 : 0;

    color.a = g_eganim_hud_menu_layout->alpha_b;
    EgField_UploadTexAndClut(&g_eganim_bg_tex_arena->layer_pages[g_eganim_hud_menu_layout->layer_slot]);

    tex0_val = (((u64)((s32)g_eganim_hud_menu_layout->layer_slot + 0x3E9F)) << 37) | 0x4000000665421A40ULL;

    packet = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    packet[0].u32x4[0] = 5;
    packet[0].u32x4[1] = 0x10000000;
    packet[0].u32x4[2] = 0xE;
    packet[0].u32x4[3] = 0;

    packet[1].u64x2[0] = 0xFFFFFFFFULL;
    packet[1].u64x2[1] = 0x3FULL;
    packet[2].u64x2[0] = 0x33001ULL;
    packet[2].u64x2[1] = 0x47ULL;
    packet[3].u64x2[0] = 0x44ULL;
    packet[3].u64x2[1] = 0x42ULL;
    packet[4].u64x2[0] = 0x60ULL;
    packet[4].u64x2[1] = 0x14ULL;
    packet[5].u64x2[0] = tex0_val;
    packet[5].u64x2[1] = 0x6ULL;

    packet[6].u32x4[0] = 0x8002;
    packet[6].u32x4[1] = 0x30AB4000;
    packet[6].u32x4[2] = 0x513;
    packet[6].u32x4[3] = 0;

    end_packet = EgBoot_AppendSpriteGifQuad(
        &packet[7],
        &g_eganim_bg_sprite_descs[1],
        &color,
        0x80,
        0,
        0x200,
        0x100
    );

    GifDma_SendScratchpadChain(
        g_egcore_gif_buffers[g_egcore_gif_buffer_index],
        (s32)(end_packet - g_egcore_gif_buffers[g_egcore_gif_buffer_index])
    );
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index == 0) ? 1 : 0;
}
