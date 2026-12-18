#include "common.h"
#include "anim/pad_buffered_draw.h"

static s32 EgAnim_LoadPadS32(const u8 *source_bytes) {
    EgAnimWordBytes converter;

    converter.bytes[0] = source_bytes[0];
    converter.bytes[1] = source_bytes[1];
    converter.bytes[2] = source_bytes[2];
    converter.bytes[3] = source_bytes[3];
    return converter.as_s32;
}

static void EgAnim_StorePadS16(u8 *target_bytes, s16 short_value) {
    EgAnimShortBytes converter;

    converter.as_s16 = short_value;
    target_bytes[0] = converter.bytes[0];
    target_bytes[1] = converter.bytes[1];
}

void EgAnim_ClearGsTextureMemory(void) {
    EgAnimGsLoadImage load_image;
    u32 tex_pixels[0x4000];
    u32 fill_word_a;
    u32 fill_word_b;
    s32 y;
    s32 x;
    s32 vram_page;

    memset(&fill_word_a, 0, 4);
    memset(&fill_word_b, 0, 4);

    for (y = 0; y < 0x80; y++) {
        for (x = 0; x < 0x80; x++) {
            tex_pixels[y * 0x80 + x] = fill_word_a;
        }
    }
    for (x = 0; x < 0x80; x++) {
        tex_pixels[x] = fill_word_b;
    }
    for (y = 0; y < 0x80; y++) {
        tex_pixels[y * 0x80] = fill_word_b;
    }

    for (vram_page = 0; vram_page < 0x200; vram_page++) {
        sceGsSetDefLoadImage(&load_image, (s16)(vram_page * 0x20), 2, 0, 0, 0, 0x80, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&load_image, tex_pixels);
        while ((EG_ANIM_DMAC_D2_CHCR & 0x100U) != 0U ||
               (EG_ANIM_GIF_STAT & 0xC00U) != 0U) {
        }
    }
    g_eganim_draw_queue_count = 0;
}

s32 EgAnim_RunMenuConfirmLoop(void) {
    s32 retries = 0;
    s32 poll_status;

    g_eganim_subsys_request.active_flag = 0;
    while (1) {
        poll_status = EgWorld_StepMemCardSaveSub(&g_eganim_subsys_request);
        if (poll_status == -1) {
            retries++;
            if (retries == 5) {
                break;
            }
        } else if (poll_status != 0) {
            break;
        }
    }

    if (poll_status == 1) {
        return 0;
    }

    {
        s32 preset_index = (poll_status == 2) ? 1 : 0;

        EgCombat_InitTextBox(&g_eganim_menu_overlay->state, 0, 0, 0x40,
                                    &g_eganim_style_presets[preset_index]);
        EgWorld_PlaySoundEffect(g_egscript_gs_packet_table.handle, 4, -1, 0, 0x3F, -1);
        EgCore_InitDrawSliceDisplayEnv();
        EgCore_InitDrawSliceTexEnv();

        while (1) {
            u8 menu_state;

            EgBoot_SyncAndSwapDisplayBuffers(0);
            menu_state = g_eganim_menu_overlay->state;
            if (menu_state == 0U) {
                return poll_status;
            }
            if (menu_state == 2U) {
                EgWorld_PollPadInputsAndSyncSlots();
                if (g_egcombat_color_slots.confirm_pressed != 0U) {
                    g_eganim_input_latch->latch_state = 1U;
                }
                if (g_eganim_input_latch->latch_state == 1U) {
                    if (g_egcombat_color_slots.confirm_pressed == 0U) {
                        g_eganim_input_latch->latch_state = 0U;
                        g_eganim_menu_overlay->state = 3U;
                        poll_status = 0;
                        EgWorld_PlaySoundEffect(g_egscript_gs_packet_table.handle, 0, -1, 0, 0x3F, -1);
                    }
                }
                if (g_egcombat_color_slots.cancel_pressed != 0U) {
                    g_eganim_input_latch->latch_state = 2U;
                }
                if (g_eganim_input_latch->latch_state == 2U &&
                    g_egcombat_color_slots.cancel_pressed == 0U) {
                    g_eganim_input_latch->latch_state = 0U;
                    poll_status = 1;
                    g_eganim_menu_overlay->state = 3U;
                    EgWorld_PlaySoundEffect(g_egscript_gs_packet_table.handle, 0, -1, 0, 0x3F, -1);
                }
            }
            EgBoot_SubmitGifTriplet(0x14, 8, 1);
            EgBoot_SetGsTest(0x47, 1, 4, 0x80, 0, 0, 0, 1, 3);
            g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
            EgCore_EmitDmaAaLine(0, 0, 0x280, 0x1C0, 0x80, 0, 1);
            EgCore_FlushGifPacket(0x14);
            EgCombat_UpdateAndDrawTextBox(&g_eganim_menu_overlay->state, 2);
            FlushCache(0);
            while ((EG_ANIM_DMAC_D2_CHCR & 0x100U) != 0U) {
            }
            EgWorld_UpdateSoundChannels();
            sceGsSyncPath(0, 0);
        }
    }
}

void EgAnim_FlushDoubleBufferedDraw(s32 arg_a, s32 arg_b, s32 arg_c) {
    s32 pass_count = 1;

    sceGsSyncPath(0, 0);
    FlushCache(0);
    while ((EG_ANIM_DMAC_D2_CHCR & 0x100U) != 0U) {
    }

    EgBoot_SyncAndSwapDisplayBuffers(0);
    while (pass_count != -1) {
        EgBoot_DrawCenterFadeOverlay(arg_a, arg_b, arg_c);
        pass_count--;
        sceGsSyncPath(0, 0);
        FlushCache(0);
        while ((EG_ANIM_DMAC_D2_CHCR & 0x100U) != 0U) {
        }
        EgBoot_SyncAndSwapDisplayBuffers(0);
    }

    sceGsSyncPath(0, 0);
    FlushCache(0);
    while ((EG_ANIM_DMAC_D2_CHCR & 0x100U) != 0U) {
    }
}

void EgAnim_DrawHudCounterText(void) {
    char text_buf[32];
    u16 glyph_buf[16];
    u32 color_rgba[4];
    EgAnimHudMenuLayout *layout = g_eganim_hud_menu_layout;
    s32 glyph_count = 0;

    color_rgba[0] = 0x80U;
    color_rgba[1] = 0x80U;
    color_rgba[2] = 0x80U;
    color_rgba[3] = (u32)EgAnim_LoadPadS32(&layout->pad_40024[0x14]);

    sprintf(text_buf, g_eganim_hud_counter_fmt,
            (s32)(s8)layout->pad_40004[0], (s32)(s8)layout->pad_40004[2]);
    if (text_buf[0] != '\0') {
        const u8 *cursor = (const u8 *)text_buf;

        while (*cursor != '\0') {
            cursor = Font_DecodeNextGlyph(cursor, &glyph_buf[glyph_count]);
            glyph_count++;
        }
    }
    EgBoot_DrawGlyphGrid(glyph_buf, color_rgba, 0xC, 0xC, 0x230, 0xBF, 0x20, 1, glyph_count);
}

void EgAnim_PresentBufferedScreen(void) {
    s32 play_mode = g_eganim_play_mode;
    s32 active_buf = g_eganim_active_buffer;
    s32 slot_parity;
    s32 disp_offset;
    u8 *source_addr;

    if (play_mode == 0) {
        return;
    }
    if (play_mode == 2) {
        g_eganim_saved_buffer = active_buf;
    }
    play_mode--;
    g_eganim_play_mode = play_mode;
    slot_parity = (g_eganim_saved_buffer + play_mode) % 2;

    if (active_buf == 0) {
        disp_offset = (s32)((g_egcore_display_env.dispfb_1 & 0x1FFU) << 5);
    } else {
        disp_offset = (s32)((g_egcore_display_env.dispfb_0 & 0x1FFU) << 5);
    }

    sceGsSyncPath(0, 0);
    source_addr = g_eganim_copy_buffers[slot_parity];
    EgBoot_DownloadGsTexture(source_addr, disp_offset, 0, 0, 0x280, 0x64, 0);
    EgBoot_DownloadGsTexture(source_addr + 0x3E800, disp_offset, 0, 0x64, 0x280, 0x64, 0);
    EgBoot_DownloadGsTexture(source_addr + 0x7D000, disp_offset, 0, 0xC8, 0x280, 0x18, 0);
    sceGsSyncPath(0, 0);
}

const u8 *EgAnim_DecodeNextGlyph(const u8 *text, u16 *out_glyph) {
    u8 lead_byte = text[0];

    if ((u8)(lead_byte + 0x80U) < 0x21U || lead_byte >= 0xE0U) {
        u16 local_key = (u16)((u16)lead_byte | ((u16)text[1] << 8));
        *out_glyph = (u16)EgAnim_LookupMappingId(&local_key, 0);
        return text + 2;
    }

    {
        s32 table_idx = 0;
        const EgAnimIdMapping *mapping_table = g_eganim_id_map_table;
        u16 target_key;
        s32 i;

        while (g_eganim_ascii_map[table_idx].ascii_char != NULL &&
               *g_eganim_ascii_map[table_idx].ascii_char != lead_byte) {
            table_idx++;
        }
        target_key = *g_eganim_ascii_map[table_idx].sjis_key;
        for (i = 0; i < 0xC40; i++) {
            if (mapping_table[i].keys[1] == target_key) {
                *out_glyph = mapping_table[i].result_id;
                return text + 1;
            }
        }
        return NULL;
    }
}

void EgAnim_InitDefaultStreamLayout(void) {
    Memory_ZeroWords(&g_eganim_stream_monitor, 0x19A);
    g_eganim_stream_monitor.flags |= 0x8U;

    EgAnim_StorePadS16(&g_eganim_stream_monitor.pad_04[0x06], 0x1A4);
    EgAnim_StorePadS16(&g_eganim_stream_monitor.pad_04[0x1C], -1);
    EgAnim_StorePadS16(&g_eganim_stream_monitor.pad_04[0x1E], -1);
    EgAnim_StorePadS16(&g_eganim_stream_monitor.pad_26[0x0A], 0x1E);
    EgAnim_StorePadS16(&g_eganim_stream_monitor.pad_26[0x0C], 0xA0);
    EgAnim_StorePadS16(&g_eganim_stream_monitor.pad_26[0x0E], 0x244);
    EgAnim_StorePadS16(&g_eganim_stream_monitor.pad_26[0x10], 0x3A);
    EgAnim_StorePadS16(&g_eganim_stream_monitor.pad_3C[0x00], -2);
    EgAnim_StorePadS16(&g_eganim_stream_monitor.pad_3C[0x02], 0x50);
    EgAnim_StorePadS16(&g_eganim_stream_monitor.pad_3C[0x04], 0x38);
    EgAnim_StorePadS16(&g_eganim_stream_monitor.pad_3C[0x06], 0x48);

    g_eganim_stream_monitor.active_track = 4;
    g_eganim_stream_monitor.pending_count = 4;
    g_eganim_stream_pos_x = 0x28;
    g_eganim_stream_box_x = 0x28;
    g_eganim_stream_box_y = 0xA5;
    g_eganim_stream_pos_y = 3;
}

EgAnimHudWidget *EgAnim_CreateIconWidget(s32 row_index, s32 item_index) {
    EgAnimHudWidget *widget = PoolAlpha_AllocSlot();

    if (widget == NULL) {
        return NULL;
    }
    widget->pad_04[0] = 0;
    {
        u8 tex_index = g_eganim_icon_lookup[item_index];
        EgAnimTextureDesc *tex_desc = &g_eganim_texture_bank->entries[tex_index];
        s32 x = g_eganim_panel_origin.origin_x + 8;
        s32 y = g_eganim_panel_origin.origin_y + row_index * 0x12 + 1;

        widget->view.handle.panel =
            EgWorld_CreateMenuSpriteTask(x, y, tex_desc, 0x7F, 0x00F43400U, 0x40, 0);
        widget->view.metrics.pos_x = item_index;
        widget->step_fn = NULL;
    }
    return widget;
}

EgAnimDetailPanel *EgAnim_CreateDetailPanel(s32 panel_mode, s32 slot_index) {
    EgAnimDetailPanel *panel = PoolAlpha_AllocSlot();
    EgAnimBoxTemplate *box_template;
    EgAnimChildGrid *child_grid;
    s32 i;

    if (panel == NULL || g_eganim_slot_list[slot_index] == NULL) {
        return NULL;
    }
    panel->init_flag = 0;

    if (panel_mode == 1) {
        box_template = &g_eganim_box_template_a;
        panel->slot_value = 0;
    } else {
        box_template = &g_eganim_box_template_b;
        EgStage_ConfigureRenderBuffer(3, slot_index, 0);
        panel->slot_value = EgAnim_CreateCommandWaitWidget();
    }

    panel->tex_bank = g_eganim_texture_bank;
    panel->slot_index = slot_index;
    panel->box_a = EgWorld_CreateWindowRectTask(box_template,
                                          box_template->arg_a,
                                          box_template->arg_b,
                                          box_template->arg_c,
                                          box_template->arg_d);
    TaskNode_ResetTransform(panel->box_a);

    panel->box_b = EgWorld_CreateWindowRectTask(&g_eganim_box_template_c,
                                          g_eganim_box_template_c.arg_a,
                                          g_eganim_box_template_c.arg_b,
                                          g_eganim_box_template_c.arg_c,
                                          g_eganim_box_template_c.arg_d);
    TaskNode_ResetTransform(panel->box_b);

    panel->state_30 = 0;
    panel->refresh_flag_40 = 0;
    for (i = 0; i < 10; i++) {
        panel->entries[i] = 0;
    }

    child_grid = PoolAlpha_AllocSlot();
    panel->child_grid = child_grid;
    for (i = 0; i < 8; i++) {
        child_grid->group_a[i] = 0;
        child_grid->group_b[i] = 0;
        if (i < 7) {
            child_grid->group_c[i] = 0;
            child_grid->group_d[i] = 0;
        }
        if (i < 4) {
            child_grid->group_e[i] = 0;
        }
    }

    panel->panel_mode = (u8)panel_mode;
    panel->child_flag = 0;
    panel->slot_data = g_eganim_slot_list[slot_index];
    panel->tex_desc = &panel->tex_bank->entries[slot_index];
    panel->step_fn = EgAnim_InitDualFadeTask;
    return panel;
}
