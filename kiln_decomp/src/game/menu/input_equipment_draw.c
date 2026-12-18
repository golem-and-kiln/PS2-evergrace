#include "menu/input_equipment_draw.h"

static void egmenu_w6_play_sfx(s32 slot) {
    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, slot, -1, 0, 0x3F, -1);
}

static s32 egmenu_w6_handle_popup_dismiss(EgMenuW6SubMenu *submenu, u8 flag_3a8) {
    const u8 *pad = g_egcombat_color_slots[0].primary_levels;

    if (pad[4] == 1U) {
        submenu->repeat_state = 5U;
    }
    if (pad[5] == 1U) {
        submenu->repeat_state = 5U;
    }
    if (pad[7] == 1U) {
        submenu->repeat_state = 5U;
    }
    if (submenu->repeat_state != 5U) {
        return 0;
    }
    if ((pad[4] != 0U) || (pad[5] != 0U) || (pad[7] != 0U)) {
        return 0;
    }

    submenu->repeat_state = 0U;
    if (flag_3a8 != 0U) {
        submenu->secondary_box_state_3a8 = 3U;
    } else {
        submenu->primary_box_state_398 = 3U;
    }
    egmenu_w6_play_sfx(4);
    return 1;
}

void EgMenu_DrawTransitionScreen(s32 mode) {
    EgMenuW6SpriteQword color_qword = g_egmenu_w6_fade_color_qword;
    u16 glyph_ids[40];
    u32 half_len;
    u32 i;
    EgMenuW6SpriteQword *pkt;
    u32 *cur;
    EgMenuW6SpriteQword *out;
    u64 zbuf_page;
    s32 bar_x;

    EgBoot_SyncAndSwapDisplayBuffers(0);
    GifDma_SendDefaultChain();
    g_egboot_screen_offset_x = 180.0f;
    g_egboot_screen_offset_y = 50.0f;
    EgBoot_UpdateViewScreenMatrices(1);

    half_len = (u32)strlen(g_egmenu_w6_load_label) >> 1;
    if (half_len != 0U) {
        for (i = 0U; i < half_len; i++) {
            u16 char_code = (u16)((u32)(u8)g_egmenu_w6_load_label[i * 2U] |
                                  ((u32)(u8)g_egmenu_w6_load_label[i * 2U + 1U] << 8));
            glyph_ids[i] = (u16)EgAnim_LookupMappingId(&char_code, 1);
        }
    }
    (void)glyph_ids;

    EgBoot_DrawCenterFadeOverlay(0, 0, 0);

    pkt = egmenu_w6_gif_qword_buf(g_egcore_gif_buffer_index);
    zbuf_page = g_egcore_display_env.dispfb1 & 0x1FFULL;

    egmenu_w6_write_qword_u32(&pkt[0], 6U, 0x10000000U, 0xEU, 0U);
    egmenu_w6_write_qword_u64(&pkt[1], 0x00000000FFFFFFFFULL, 0x3FULL);
    egmenu_w6_write_qword_u64(&pkt[2], 0x0000000131000000ULL | zbuf_page, 0x4EULL);
    egmenu_w6_write_qword_u64(&pkt[3], 0x33001ULL, 0x47ULL);
    egmenu_w6_write_qword_u64(&pkt[4], 0x48ULL, 0x42ULL);
    egmenu_w6_write_qword_u64(&pkt[5], 0x60ULL, 0x14ULL);

    cur = egmenu_w6_qword_to_u32(&pkt[6]);
    if (mode == 0) {
        egmenu_w6_write_qword_u64(egmenu_w6_u32_to_qword(cur), 0x8007DC0665321A40ULL, 6ULL);
        cur += 4;
    } else if (mode == 1) {
        egmenu_w6_write_qword_u64(egmenu_w6_u32_to_qword(cur), 0x8007DC0665321E40ULL, 6ULL);
        cur += 4;
    } else if (mode == 2) {
        egmenu_w6_write_qword_u64(egmenu_w6_u32_to_qword(cur), 0x8007DC0665322340ULL, 6ULL);
        cur += 4;
    } else {
        cur[0] = 6U;
        cur[1] = 0U;
        cur += 2;
    }

    egmenu_w6_write_qword_u32(egmenu_w6_u32_to_qword(cur), 0x8002U, 0x308B4000U, 0x513U, 0U);
    out = EgBoot_AppendSpriteGifQuad(
        egmenu_w6_u32_to_qword(cur + 4),
        &g_egmenu_w6_transition_uvs[0],
        &color_qword,
        0,
        0,
        EGMENU_W6_TRANSITION_WIDTH,
        0xD0);
    egmenu_w6_send_scratchpad(pkt, out);

    bar_x = (EGMENU_W6_TRANSITION_WIDTH - g_egmenu_w6_transition_scroll) % EGMENU_W6_TRANSITION_WIDTH;
    egmenu_w6_toggle_gif_buffer();
    pkt = egmenu_w6_gif_qword_buf(g_egcore_gif_buffer_index);
    egmenu_w6_write_qword_u32(&pkt[0], 0x8004U, 0x30AB4000U, 0x513U, 0U);
    out = EgBoot_AppendSpriteGifQuad(
        &pkt[1],
        &g_egmenu_w6_transition_uvs[2],
        &color_qword,
        bar_x,
        0xC0,
        0x190,
        0x20);
    out = EgBoot_AppendSpriteGifQuad(
        out,
        &g_egmenu_w6_transition_uvs[2],
        &color_qword,
        bar_x + EGMENU_W6_TRANSITION_WIDTH,
        0xC0,
        0x190,
        0x20);
    egmenu_w6_send_scratchpad(pkt, out);

    egmenu_w6_toggle_gif_buffer();
    pkt = egmenu_w6_gif_qword_buf(g_egcore_gif_buffer_index);
    egmenu_w6_write_qword_u32(&pkt[0], 0x8002U, 0x10000000U, 0xEU, 0U);
    egmenu_w6_write_qword_u64(&pkt[1], 0x00000000FFFFFFFFULL, 0x3FULL);
    zbuf_page = ((g_egcore_display_env_flag != 0) ? g_egcore_display_env.dispfb1 : g_egcore_display_env.dispfb2) & 0x1FFULL;
    egmenu_w6_write_qword_u64(&pkt[2], 0x31000000ULL | zbuf_page, 0x4EULL);
    egmenu_w6_send_scratchpad(pkt, &pkt[3]);

    egmenu_w6_toggle_gif_buffer();
    g_egmenu_w6_transition_scroll += 1;
    g_egboot_screen_offset_x = 0.0f;
    g_egboot_screen_offset_y = 0.0f;
    EgBoot_UpdateViewScreenMatrices(1);
    sceGsSyncPath(0, 0);
}

void EgMenu_FlushPendingGsUploads(void) {
    s32 base_x = EGMENU_W6_SCREEN_OFF_X - ((s32)g_egfield_stage_work_a.scroll_x / 10);
    EgMenuW6SpriteQword *pkt;
    EgMenuW6SpriteQword *cur;
    s32 pending;
    s32 batch_count;
    s32 i;

    if (g_egscript_gs_upload_state == 0U) {
        return;
    }
    if (g_egscript_gs_upload_pending == 0) {
        return;
    }

    pkt = egmenu_w6_gif_qword_buf(g_egcore_gif_buffer_index);
    egmenu_w6_write_qword_u32(&pkt[0], 0x8002U, 0x10000000U, 0xEU, 0U);
    egmenu_w6_write_qword_u64(&pkt[1], 0x73001ULL, 0x47ULL);
    egmenu_w6_write_qword_u64(&pkt[2], 0x44ULL, 0x42ULL);
    egmenu_w6_send_scratchpad(pkt, &pkt[3]);

    egmenu_w6_toggle_gif_buffer();
    pkt = egmenu_w6_gif_qword_buf(g_egcore_gif_buffer_index);
    egmenu_w6_write_qword_u32(&pkt[0], 0x8000U, 0x2020C000U, 0x51U, 0U);
    cur = &pkt[1];
    pending = g_egscript_gs_upload_pending;
    batch_count = 0;

    for (i = 0; i < pending; i++) {
        const EgMenuW6GsUploadEntry *entry = &g_egmenu_w6_gs_upload_entries[i];

        if (entry->height != 0U) {
            s32 x0 = base_x + (s32)entry->x;
            s32 y0 = (s32)entry->y;

            cur[0] = g_egmenu_w6_upload_rgba_qword;
            egmenu_w6_write_qword_u32(
                &cur[1],
                (u32)(x0 << 4),
                (u32)((y0 + EGMENU_W6_SCREEN_OFF_Y) << 4),
                0x00FFFFFEU - (u32)entry->depth_level,
                0U);
            cur[2] = g_egmenu_w6_upload_rgba_qword;
            egmenu_w6_write_qword_u32(
                &cur[3],
                (u32)((x0 + (s32)entry->width) << 4),
                (u32)((y0 + (s32)entry->height + EGMENU_W6_SCREEN_OFF_Y) << 4),
                0x00FFFFFEU - ((u32)entry->depth_level << 2),
                0U);
            cur += 4;

            if (egmenu_w6_rem_qwords(pkt, cur) < 5) {
                pkt->w[0] = (u32)batch_count | 0x8000U;
                egmenu_w6_send_scratchpad(pkt, cur);
                batch_count = 0;
                egmenu_w6_toggle_gif_buffer();
                pkt = egmenu_w6_gif_qword_buf(g_egcore_gif_buffer_index);
                cur = pkt;
            } else {
                batch_count += 2;
            }
        }
    }

    if (batch_count > 0) {
        pkt->w[0] = (u32)batch_count | 0x8000U;
        egmenu_w6_send_scratchpad(pkt, cur);
        egmenu_w6_toggle_gif_buffer();
    }
}

void EgMenu_UploadVramTextures(u32 mask) {
    if (g_egcombat_submenu.slot_active_3c6 != 0U) {
        g_egcombat_submenu.active_side_3de = (u8)(g_egcore_party_status.active_side & 1U);
    }

    if ((mask & 2U) != 0U) {
        EgBoot_UploadGsTexture(
            g_egscript_vram_texture_handles[g_egcombat_submenu.active_side_3de],
            0x1C40,
            0,
            0,
            0x400,
            0x20,
            0);
    }
    if ((mask & 4U) != 0U) {
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[2], 0x1A40, 0, 0, 0x400, 0x20, 0);
    }
    if ((mask & 8U) != 0U) {
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[3], 0x1E40, 0, 0, 0x700, 0x20, 0);
    }
    if ((mask & 0x10U) != 0U) {
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[4], 0x21C0, 0, 0, 0x100, 0x20, 0);
    }
    if ((mask & 0x20U) != 0U) {
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[5], 0x1A40, 0, 0, 0x800, 0x20, 0);
    }
}

void EgMenu_RenderEquipPreview(EgMenuW6SubMenu *submenu) {
    s32 slot_order[EGMENU_W6_SLOT_COUNT];
    u32 timer = g_egequip_default_state_id;
    f32 bob_angle = (f32)(timer % EGMENU_W6_PREVIEW_PHASE_MOD) / 53.0f;
    f32 bob_y;
    s32 i;

    g_egfield_spawn_pos.body.scale = (f32)submenu->preview_angle / 53.0f;
    for (i = 0; i < EGMENU_W6_SLOT_COUNT; i++) {
        slot_order[i] = g_egmenu_w6_equip_slot_order[i];
    }

    bob_y = sinf(bob_angle) * 30.0f - 980.0f;
    g_egfield_spawn_pos.body.x = 290.0f;
    g_egfield_spawn_pos.body.y = bob_y;
    g_egfield_spawn_pos.body.z = -1400.0f;

    submenu->preview_x = 290.0f;
    submenu->preview_z = -1400.0f;
    submenu->preview_y = bob_y + 50.0f;
    submenu->preview_scale = g_egfield_spawn_pos.body.scale;

    EgField_UpdateSkyMatrices();
    EgBoot_UploadGsTexture(g_egmenu_w6_equip_bg_tex, 0x1EC0, 0, 0, 0x700, 0x20, 0);
    EgBoot_UploadGsTexture(g_egfield_equip_slots[0].rig_part->tex_data, 0x1E40, 0, 0, 0x100, 0x20, 0);
    GifDma_SendDefaultChain();

    for (i = 0; i < EGMENU_W6_SLOT_COUNT; i++) {
        EgMenuW6EntityNode *slot;
        EgMenuW6RenderData *slot_rd;

        if (i == 4) {
            u32 side;

            if (submenu->slot_active_3c6 == 0U) {
                continue;
            }
            if (submenu->equip_changed != 0U) {
                continue;
            }
            side = g_egcore_party_status.active_side & 1U;
            if (g_egcore_party_status.side_slots[side].category_slots[4] == 0U) {
                continue;
            }
        }

        slot = &g_egfield_equip_slots[slot_order[i]];
        slot_rd = g_egfield_equip_slots[i].render_data;
        *slot_rd = submenu->preview_render_data;

        if (submenu->phase == 1U) {
            if ((s32)submenu->equip.slot_category == slot_order[i]) {
                f32 glow_angle = (f32)(g_egequip_default_state_id % EGMENU_W6_GLOW_PHASE_MOD) / 14.0f;
                f32 glow_div = sinf(glow_angle) + 2.0f;

                slot_rd->color[0] /= glow_div;
                slot_rd->color[1] /= glow_div;
                slot_rd->color[2] /= glow_div;
                g_egfield_spawn_pos.highlight_ctrl->intensity = 1.0f;
            } else {
                g_egfield_spawn_pos.highlight_ctrl->intensity = g_egmenu_w6_dim_intensity_a;
            }
        } else {
            g_egfield_spawn_pos.highlight_ctrl->intensity = g_egmenu_w6_dim_intensity_b;
        }

        if (submenu->slot_active_3c6 != 0U) {
            u32 side = g_egcore_party_status.active_side & 1U;
            submenu->slot_valid[i] = (u8)EgScript_GetOrSetSlotBrokenFlag(
                slot_order[i],
                (s32)g_egcore_party_status.side_slots[side].category_slots[0],
                2);
        }

        if (submenu->slot_valid[i] == 0U) {
            slot->draw_cb = EgBoot_SubmitMeshGifTextured;
        } else {
            slot->draw_cb = EgBoot_SubmitMeshGifAlpha;
        }

        *g_egfield_spawn_pos.render_data = *slot_rd;
        slot->q100 = g_egfield_spawn_pos.q100;
        slot->body = g_egfield_spawn_pos.body;

        if (i == 4) {
            f32 sub_angle = (f32)(g_egequip_default_state_id % EGMENU_W6_PREVIEW_PHASE_MOD) / 53.0f;
            slot->body.x = -480.0f;
            slot->body.z = 1200.0f;
            slot->body.scale = g_egmenu_w6_head_preview_scale;
            slot->body.y = sinf(sub_angle) * 30.0f - 2800.0f;
        }

        EgBoot_DispatchNodeRender(slot, 0, EgBoot_UpdateNodeTransformPiZXY);
    }

    EgMenu_UploadVramTextures(0x18U);
}

void EgMenu_UpdateConfigPanelInput(EgMenuW6SubMenu *submenu) {
    const u8 *pad = g_egcombat_color_slots[0].primary_levels;
    EgMenuW6Panel400 *panel = &submenu->panel;
    u8 flag_3a8;
    u8 cursor;

    if (submenu->phase != 6U) {
        return;
    }
    flag_3a8 = submenu->secondary_box_state_3a8;
    if ((flag_3a8 & 1U) != 0U) {
        return;
    }
    if ((panel->state & 1U) != 0U) {
        return;
    }

    if (flag_3a8 != 0U) {
        egmenu_w6_handle_popup_dismiss(submenu, 1U);
        return;
    }

    if (panel->state != 0U) {
        if (pad[7] == 1U) {
            submenu->repeat_state = 4U;
        }
        if (pad[5] == 1U) {
            submenu->repeat_state = 4U;
        }
        if ((submenu->repeat_state == 4U) && (pad[5] == 0U) && (pad[7] == 0U)) {
            submenu->repeat_state = 0U;
            panel->state = 3U;
            panel->toggle_flag = 0U;
            egmenu_w6_play_sfx(4);
        }

        if ((egmenu_w6_pad_repeat(pad[0]) != 0) || (egmenu_w6_pad_repeat(pad[1]) != 0)) {
            panel->toggle_flag = (panel->toggle_flag == 0U) ? 1U : 0U;
            cursor = panel->cursor_index;
            if ((cursor == 0U) || (cursor == 5U) || (cursor == 8U)) {
                egmenu_w6_play_sfx(0);
            }
        }
        return;
    }

    if (pad[7] == 1U) {
        submenu->repeat_state = 4U;
    }
    if ((submenu->repeat_state == 4U) && (pad[7] == 0U)) {
        submenu->phase = 0U;
        submenu->repeat_state = 0U;
        panel->cursor_index = 0U;
        panel->toggle_flag = 0U;
        egmenu_w6_play_sfx(2);
        return;
    }

    if (egmenu_w6_pad_repeat(pad[0]) != 0) {
        panel->cursor_index = (u8)((panel->cursor_index + 8U) % EGMENU_W6_PANEL_ITEM_COUNT);
        egmenu_w6_play_sfx(0);
    } else if (egmenu_w6_pad_repeat(pad[1]) != 0) {
        panel->cursor_index = (u8)((panel->cursor_index + 1U) % EGMENU_W6_PANEL_ITEM_COUNT);
        egmenu_w6_play_sfx(0);
    }

    if (pad[5] == 1U) {
        submenu->repeat_state = 3U;
    }
    if ((submenu->repeat_state != 3U) || (pad[5] != 0U)) {
        return;
    }

    submenu->repeat_state = 0U;
    panel->state = 1U;
    panel->val_0a = 0;
    panel->val_0c = 0;
    panel->val_0e = 0x18E;
    panel->alpha = 0x80U;
    panel->msg_ptr = StringTable_GetEntry(0, -1);

    cursor = panel->cursor_index;
    if ((cursor == 4U) || (cursor == 6U) || (cursor == 7U)) {
        panel->pos_y = 0x94U;
    } else if (cursor == 1U) {
        panel->pos_y = 0xA6U;
    } else {
        panel->pos_y = 0xB8U;
    }

    panel->toggle_flag = 0U;
    egmenu_w6_play_sfx(1);
}

static void egmenu_w6_equip_step_up_multi(EgMenuW6EquipState *equip, s32 steps) {
    s32 i;
    s32 last_step = steps - 1;

    for (i = last_step; i >= 0; i--) {
        u32 side = g_egcore_party_status.active_side & 1U;
        s32 next_idx = EgScript_StepActiveSlotItemId((s32)side, (s32)equip->slot_category, (s32)equip->item_index, 0);

        if (next_idx >= (s32)equip->item_index) {
            break;
        }
        equip->item_index = (u8)next_idx;
        equip->cursor_row = (u8)(equip->cursor_row - 1U);
        if ((equip->cursor_row % 3U) == 2U) {
            equip->scroll_dir = 0U;
            equip->scroll_offset = (u8)(equip->scroll_offset - 1U);
        }
    }

    if (steps > 1) {
        equip->scroll_offset = (u8)(equip->cursor_row / 3U);
    }
    egmenu_w6_play_sfx((i == last_step) ? 3 : 0);
}

static void egmenu_w6_equip_step_down_multi(EgMenuW6EquipState *equip, s32 steps) {
    s32 i;
    s32 last_step = steps - 1;

    for (i = last_step; i >= 0; i--) {
        u32 side = g_egcore_party_status.active_side & 1U;
        s32 next_idx = EgScript_StepActiveSlotItemId((s32)side, (s32)equip->slot_category, (s32)equip->item_index, 1);

        if (next_idx <= (s32)equip->item_index) {
            break;
        }
        equip->item_index = (u8)next_idx;
        equip->cursor_row = (u8)(equip->cursor_row + 1U);
        if ((equip->cursor_row % 3U) == 0U) {
            equip->scroll_dir = 1U;
            equip->scroll_offset = (u8)(equip->scroll_offset + 1U);
        }
    }

    if (steps > 1) {
        equip->scroll_offset = (u8)(equip->cursor_row / 3U);
    }
    egmenu_w6_play_sfx((i == last_step) ? 3 : 0);
}

void EgMenu_UpdateEquipmentInput(EgMenuW6SubMenu *submenu) {
    const u8 *pad = g_egcombat_color_slots[0].primary_levels;
    EgMenuW6EquipState *equip = &submenu->equip;
    u8 flag_398;
    u8 flag_3a8;

    if (submenu->phase == 0xEU) {
        return;
    }
    if (equip->fade_wait != 0U) {
        return;
    }
    if (submenu->lock_timer != EGMENU_W6_EQUIP_LOCK_TICKS) {
        return;
    }
    if (submenu->phase != 1U) {
        return;
    }

    flag_398 = submenu->primary_box_state_398;
    if ((flag_398 & 1U) != 0U) {
        return;
    }
    flag_3a8 = submenu->secondary_box_state_3a8;
    if ((flag_3a8 & 1U) != 0U) {
        return;
    }

    if ((flag_3a8 != 0U) || (flag_398 != 0U)) {
        egmenu_w6_handle_popup_dismiss(submenu, flag_3a8);
        return;
    }

    if (pad[4] == 1U) {
        submenu->repeat_state = 1U;
    }
    if ((submenu->repeat_state == 1U) && (pad[4] == 0U)) {
        u32 side = g_egcore_party_status.active_side & 1U;
        u8 slot_cat = equip->slot_category;
        u8 item_id;

        submenu->repeat_state = 0U;
        if (equip->step != 0U) {
            item_id = equip->item_index;
        } else {
            item_id = g_egcore_party_status.side_slots[side].category_slots[slot_cat];
        }
        EgCombat_InitTextBox(
            &submenu->primary_box_state_398,
            0,
            0,
            0x40,
            g_egscript_inventory_blocks[slot_cat][item_id][side]->desc);
        egmenu_w6_play_sfx(4);
        return;
    }

    if (pad[7] == 1U) {
        submenu->repeat_state = 4U;
    }
    if ((submenu->repeat_state == 4U) && (pad[7] == 0U)) {
        submenu->repeat_state = 0U;
        if (equip->step != 0U) {
            equip->step = (u8)(equip->step - 1U);
        } else {
            u32 side = g_egcore_party_status.active_side & 1U;
            submenu->phase = 0U;
            equip->slot_category = 0U;
            equip->item_index = (u8)PackedLookup_FindFirstActive((s32)side, 0);
            equip->cursor_row = 0U;
        }
        egmenu_w6_play_sfx(2);
        return;
    }

    if (pad[5] == 1U) {
        submenu->repeat_state = 3U;
    }
    if ((submenu->repeat_state == 3U) && (pad[5] == 0U)) {
        submenu->repeat_state = 0U;
        if (equip->step == 0U) {
            u32 side = g_egcore_party_status.active_side & 1U;
            equip->item_index = (u8)PackedLookup_FindFirstActive((s32)side, (s32)equip->slot_category);
            equip->step = 1U;
            equip->scroll_dir = 0U;
            equip->cursor_row = 0U;
            equip->scroll_offset = 0U;
            egmenu_w6_play_sfx(1);
            return;
        }
        if (equip->step == 1U) {
            u8 slot_cat = equip->slot_category;
            if (slot_cat == 0U) {
                equip->side_sel = 0U;
                equip->step = 2U;
                egmenu_w6_play_sfx(1);
                return;
            } else {
                u32 side = g_egcore_party_status.active_side & 1U;
                u8 cur_item = g_egcore_party_status.side_slots[side].category_slots[slot_cat];
                u8 new_item = equip->item_index;

                if (cur_item != new_item) {
                    if ((slot_cat == 4U) && (cur_item == 0U)) {
                        submenu->equip_changed = 1U;
                    }
                    g_egcore_party_status.side_slots[side].category_slots[slot_cat] = new_item;
                    equip->dirty = 1U;
                }
                equip->step = 0U;
                egmenu_w6_play_sfx(5);
                return;
            }
        }
        if (equip->step == 2U) {
            u32 side = g_egcore_party_status.active_side & 1U;
            u8 new_item = equip->item_index;

            if (equip->side_sel == 0U) {
                u8 cur_main = g_egcore_party_status.side_slots[side].category_slots[0];
                if (cur_main != new_item) {
                    u8 cur_sub = g_egcore_party_status.side_slots[side].category_slots[5];
                    if (new_item == cur_sub) {
                        g_egcore_party_status.side_slots[side].category_slots[5] = cur_main;
                        equip->slot_category = 6U;
                    }
                    equip->dirty = 1U;
                    g_egcore_party_status.side_slots[side].category_slots[0] = new_item;
                }
            } else {
                u8 cur_sub = g_egcore_party_status.side_slots[side].category_slots[5];
                if (cur_sub != new_item) {
                    u8 cur_main = g_egcore_party_status.side_slots[side].category_slots[0];
                    if (new_item != cur_main) {
                        g_egcore_party_status.side_slots[side].category_slots[5] = new_item;
                        equip->dirty = 1U;
                        equip->slot_category = 5U;
                    } else if (cur_sub != 0xFFU) {
                        equip->slot_category = 6U;
                        g_egcore_party_status.side_slots[side].category_slots[0] = cur_sub;
                        g_egcore_party_status.side_slots[side].category_slots[5] = new_item;
                        equip->dirty = 1U;
                    }
                }
            }
            equip->step = 0U;
            egmenu_w6_play_sfx(6);
            return;
        }
        return;
    }

    if (egmenu_w6_pad_repeat(pad[0]) != 0) {
        if (equip->step == 0U) {
            equip->slot_category = (u8)((equip->slot_category + 4U) % 5U);
            egmenu_w6_play_sfx(0);
        } else if (equip->step == 1U) {
            egmenu_w6_equip_step_up_multi(equip, 3);
        }
        return;
    }

    if (egmenu_w6_pad_repeat(pad[1]) != 0) {
        if (equip->step == 0U) {
            equip->slot_category = (u8)((equip->slot_category + 1U) % 5U);
            egmenu_w6_play_sfx(0);
        } else if (equip->step == 1U) {
            egmenu_w6_equip_step_down_multi(equip, 3);
        }
        return;
    }

    if (egmenu_w6_pad_repeat(pad[2]) != 0) {
        if (equip->step == 0U) {
            equip->slot_category = (u8)((equip->slot_category + 4U) % 5U);
            egmenu_w6_play_sfx(0);
        } else if (equip->step == 1U) {
            egmenu_w6_equip_step_up_multi(equip, 1);
        } else if (equip->step == 2U) {
            equip->side_sel = (equip->side_sel == 0U) ? 1U : 0U;
            egmenu_w6_play_sfx(0);
        }
        return;
    }

    if (egmenu_w6_pad_repeat(pad[3]) != 0) {
        if (equip->step == 0U) {
            equip->slot_category = (u8)((equip->slot_category + 1U) % 5U);
            egmenu_w6_play_sfx(0);
        } else if (equip->step == 1U) {
            egmenu_w6_equip_step_down_multi(equip, 1);
        } else if (equip->step == 2U) {
            equip->side_sel = (equip->side_sel == 0U) ? 1U : 0U;
            egmenu_w6_play_sfx(0);
        }
    }
}

void EgMenu_StepEquipmentMenu(EgMenuW6SubMenu *submenu) {
    EgMenuW6EquipState *equip = &submenu->equip;
    s32 i;

    EgMenu_UpdateEquipmentInput(submenu);

    for (i = 4; i >= 0; i--) {
        u8 timer = equip->slot_anim_timers[i];

        if ((s32)equip->slot_category == i) {
            if (timer < 0x7CU) {
                equip->slot_anim_timers[i] = (u8)(timer + 4U);
            }
        } else if ((submenu->phase == 1U) && (equip->step == 0U)) {
            if (timer < 0x40U) {
                timer = (u8)(timer + 4U);
                equip->slot_anim_timers[i] = timer;
            }
            if (timer >= 0x41U) {
                equip->slot_anim_timers[i] = (u8)(timer - 2U);
            }
        } else if (timer >= 2U) {
            equip->slot_anim_timers[i] = (u8)(timer - 2U);
        }
    }

    if (equip->dirty == 0U) {
        return;
    }

    EgMenu_ResetPlayerRigEffects();
    if (equip->slot_category == 6U) {
        u32 side_a = g_egcore_party_status.active_side & 1U;
        u32 side_b;

        equip->slot_category = 0U;
        FadeSlot_Allocate(0U, g_egcore_party_status.side_slots[side_a].category_slots[0], side_a);
        side_b = g_egcore_party_status.active_side & 1U;
        FadeSlot_Allocate(5U, g_egcore_party_status.side_slots[side_b].category_slots[5], side_b);
        submenu->lock_timer = EGMENU_W6_EQUIP_LOCK_TICKS;
    } else {
        u32 side = g_egcore_party_status.active_side & 1U;
        u32 cat = equip->slot_category;

        FadeSlot_Allocate(cat, g_egcore_party_status.side_slots[side].category_slots[cat], side);
        if (equip->slot_category == 5U) {
            equip->slot_category = 0U;
        }
        g_egcore_hud_overlay.equip_timers[equip->slot_category] =
            (u16)(g_egequip_default_state_id % EGMENU_W6_HUD_ANIM_MOD);
        submenu->lock_timer = EGMENU_W6_EQUIP_LOCK_TICKS;
    }

    equip->dirty = 0U;
    equip->fade_wait = 1U;
    EgAnim_RecalcPartyEquipStats();
    EgScript_InitOverlayState(1);
}

void EgMenu_UpdateItemMenuInput(EgMenuW6SubMenu *submenu) {
    const u8 *pad = g_egcombat_color_slots[0].primary_levels;
    EgMenuW6ItemState *item = &submenu->item;
    u8 flag_398;
    u8 flag_3a8;
    s32 max_count;

    if (submenu->phase != 3U) {
        return;
    }
    if (item->fade_wait != 0U) {
        return;
    }
    flag_398 = submenu->primary_box_state_398;
    if ((flag_398 & 1U) != 0U) {
        return;
    }
    flag_3a8 = submenu->secondary_box_state_3a8;
    if ((flag_3a8 & 1U) != 0U) {
        return;
    }

    if ((flag_398 != 0U) || (flag_3a8 != 0U)) {
        egmenu_w6_handle_popup_dismiss(submenu, flag_3a8);
        return;
    }

    if (pad[7] == 1U) {
        submenu->repeat_state = 4U;
    }
    if ((submenu->repeat_state == 4U) && (pad[7] == 0U)) {
        submenu->phase = 0U;
        submenu->repeat_state = 0U;
        egmenu_w6_play_sfx(2);
        return;
    }

    max_count = (s32)item->max_count;
    if (max_count == 0) {
        return;
    }

    if (pad[4] == 1U) {
        submenu->repeat_state = 1U;
    }
    if ((submenu->repeat_state == 1U) && (pad[4] == 0U)) {
        u32 side = g_egcore_party_status.active_side & 1U;
        u32 item_id = (item->selected_row != 0U) ? (u32)item->item_ids[item->selected_row - 1U] : 0x63U;

        submenu->repeat_state = 0U;
        EgCombat_InitTextBox(
            &submenu->primary_box_state_398,
            0,
            0,
            0x40,
            g_egscript_inventory_blocks[7][item_id][side]->desc);
        egmenu_w6_play_sfx(4);
        return;
    }

    if (pad[5] == 1U) {
        submenu->repeat_state = 3U;
    }
    if ((submenu->repeat_state == 3U) && (pad[5] == 0U)) {
        u32 side = g_egcore_party_status.active_side & 1U;
        u8 row = item->selected_row;

        submenu->repeat_state = 0U;
        if (row == 0U) {
            if (g_egcore_party_status.side_slots[side].category_slots[7] == 0x63U) {
                return;
            }
            g_egcore_party_status.side_slots[side].category_slots[7] = 0x63U;
            submenu->equip.dirty = 1U;
            submenu->equip.slot_category = 7U;
            egmenu_w6_play_sfx(1);
            return;
        } else {
            u8 slot_id = item->slot_ids[row - 1U];
            u8 item_id = item->item_ids[row - 1U];

            if (EgScript_GetOrSetSlotBrokenFlag((s32)slot_id, (s32)g_egcore_party_status.side_slots[side].category_slots[0], 2) != 0) {
                egmenu_w6_play_sfx(3);
                return;
            }

            side = g_egcore_party_status.active_side & 1U;
            if (g_egcore_hud_overlay.item_slots[side] != slot_id) {
                if (g_egcore_party_status.side_slots[side].category_slots[7] != item_id) {
                    g_egcore_party_status.side_slots[side].category_slots[7] = item_id;
                    g_egcore_hud_overlay.item_slots[side] = slot_id;
                    submenu->equip.slot_category = 7U;
                    submenu->equip.dirty = 1U;
                    egmenu_w6_play_sfx(1);
                    return;
                }
                g_egcore_hud_overlay.item_slots[side] = slot_id;
                egmenu_w6_play_sfx(1);
                return;
            } else if (g_egcore_party_status.side_slots[side].category_slots[7] != item_id) {
                g_egcore_party_status.side_slots[side].category_slots[7] = item_id;
                g_egcore_hud_overlay.item_slots[side] = slot_id;
                submenu->equip.slot_category = 7U;
                submenu->equip.dirty = 1U;
                egmenu_w6_play_sfx(1);
                return;
            }
            return;
        }
    }

    if (max_count < 2) {
        return;
    }

    if (egmenu_w6_pad_repeat(pad[0]) != 0) {
        s32 n = (s32)item->max_count;
        s32 next_row = ((s32)item->selected_row + n - 1) % n;

        item->selected_row = (u8)next_row;
        if (next_row == (n - 1)) {
            item->scroll_pos = (n < 11) ? (u8)next_row : 9U;
        } else if (item->scroll_pos != 0U) {
            item->scroll_pos = (u8)(item->scroll_pos - 1U);
        }
        egmenu_w6_play_sfx(0);
    }

    if (egmenu_w6_pad_repeat(pad[1]) != 0) {
        s32 n = (s32)item->max_count;
        s32 next_row = ((s32)item->selected_row + 1) % n;

        item->selected_row = (u8)next_row;
        if (next_row == 0) {
            item->scroll_pos = 0U;
        } else if (item->scroll_pos != 9U) {
            item->scroll_pos = (u8)(item->scroll_pos + 1U);
        }
        egmenu_w6_play_sfx(0);
    }
}
