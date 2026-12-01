#include "common.h"
#include "world/panel_create_draw.h"

void EgWorld_RunShopMenuLoop(void) {
    u32 saved_cursor;
    u32 aligned_cursor;
    EgWorldW8ShopMenuTask *shop_menu;
    s32 cat_a;

    saved_cursor = g_egcore_draw_pool_cursor;
    for (cat_a = 0; cat_a < 2; cat_a++) {
        s32 cat_b;
        for (cat_b = 0; cat_b < 5; cat_b++) {
            EgWorldW8EquipCatEntry *entry = &g_egworld_w7_equip_cat_table[cat_a][cat_b];
            s32 item_id;
            entry->item_count = 0;
            for (item_id = 1; item_id < 0x64; item_id++) {
                if (g_egscript_inventory_blocks[cat_a + (((cat_b * 0x64) + item_id) * 2)] != NULL) {
                    s32 count = entry->item_count;
                    entry->item_ids[count] = item_id;
                    entry->item_count = count + 1;
                    if (cat_b != 4) {
                        item_id += 2;
                    }
                }
            }
        }
    }

    aligned_cursor = Memory_AlignUp(g_egcore_draw_pool_cursor, 0x10U);
    g_egcore_draw_pool_cursor = aligned_cursor;
    g_egcore_draw_pool_cursor = (u32)EgWorld_InitRecordPool(eg_w8_record_pool_from_addr(aligned_cursor));
    shop_menu = EgWorld_CreateShopMenuTask();
    FlushCache(0);

    do {
        EgBoot_SyncAndSwapDisplayBuffers(0);
        EgWorld_PollPadInputsAndSyncSlots();
        EgWorld_AdjustFadeBanks();
        EgBoot_SubmitGifTriplet(0x14U, 8U, 1U);
        EgBoot_SetGsClamp(8, 1, 1, 0, 0, 0, 0);
        EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 0, 0, 0, 1, 3);
        EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[3], 0x1E40, 0, 0, 0x700, 0x20, 0);
        EgWorld_ProcessRecordPoolTasks();
        EgWorld_UpdateSoundChannels();
        g_egequip_default_state_id += 1U;
        sceGsSyncPath(0, 0);
        FlushCache(0);
    } while (shop_menu->exit_flag != 1);

    if (shop_menu != NULL) {
        shop_menu->header.active_flag = 1;
    }
    g_egcore_draw_pool_cursor = saved_cursor;

    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[0], 0x2740, 0, 0, 0x400, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[1], 0x2940, 0, 0, 0x400, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[2], 0x2B40, 0, 0, 0x400, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[3], 0x1E40, 0, 0, 0x700, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[4], 0x2D40, 0, 0, 0x100, 0x20, 0);
}

void *EgWorld_CreateGridSlotTask(
    s32 cat_a,
    s32 cat_b,
    s32 slot_index,
    s32 pos_x,
    s32 pos_y,
    s32 highlight_flag,
    s32 init_mode,
    s32 layer_flags) {
    EgWorldW8GridSlotTask *slot = eg_w8_as_grid_slot(PoolAlpha_AllocSlot());
    s32 local_rect[4];
    EgWorldW8EquipCatEntry *cat_entry;
    s32 found_id;
    void *tex_ptr;
    s32 slot_mod;
    u32 vram_tex;
    u32 vram_clut;
    u64 tex0;

    if (slot == NULL) {
        return NULL;
    }

    slot->header.type_id = 0;
    slot->body.pos_y = pos_y;
    slot->body.highlight_flag = (s8)highlight_flag;
    slot->body.pos_x = pos_x;
    slot->body.layer_flags = layer_flags;
    slot->body.fade_dir = 0;

    local_rect[0] = pos_x - 2;
    local_rect[1] = pos_y - 2;
    local_rect[2] = 0x5E;
    local_rect[3] = 0x5E;
    slot->body.icon_widget = EgWorld_CreateWindowRectTask(local_rect, 0x00C0A020U, 0x00605010U, 0x00101010U, layer_flags);

    cat_entry = &g_egworld_w7_equip_cat_table[cat_a][cat_b];
    if (cat_b == 4) {
        s32 candidate_id = cat_entry->item_ids[slot_index];
        found_id = -1;
        if (EgWorld_HasSlotItemValue(cat_a, 4, candidate_id) == 1) {
            found_id = cat_entry->item_ids[slot_index];
        }
    } else {
        s32 variant;
        found_id = -1;
        for (variant = 0; variant < 3; variant++) {
            s32 candidate_id = cat_entry->item_ids[slot_index];
            if (EgWorld_HasSlotItemValue(cat_a, cat_b, candidate_id + variant) == 1) {
                found_id = variant + cat_entry->item_ids[slot_index];
                break;
            }
        }
    }

    slot->body.item_id = found_id;
    if (found_id <= 0) {
        tex_ptr = eg_w8_get_default_tex_ptr(g_egworld_w7_equip_text_bank);
    } else {
        tex_ptr = eg_w8_get_equip_tex_ptr(g_egworld_w7_equip_text_bank, cat_a, cat_b, found_id);
    }

    slot_mod = slot_index % 15;
    vram_tex = (u32)((slot_mod * 0x44) + 0x2740) | 0x1D308000U;
    vram_clut = (u32)((slot_mod * 0x44) + 0x2780);
    tex0 = 0x8000000000000000ULL | 0x00000005C0000000ULL | ((u64)vram_clut << 37) | (u64)vram_tex;
    slot->body.tex0 = tex0;
    eg_w8_write_u64_at_10(tex_ptr, tex0);
    EgField_UploadTexAndClut(tex_ptr);

    if (init_mode == 0) {
        eg_w8_set_value_active_sub(slot->body.icon_widget, 1);
        EgWorld_InitSlotFocusTask(slot);
    } else {
        TaskNode_ResetTransform(slot->body.icon_widget);
        slot->body.sub_0c = NULL;
        slot->body.sub_04 = NULL;
        slot->body.sub_08 = NULL;
        eg_w8_set_task_callback(&slot->header, EgWorld_InitSlotFocusTask);
    }

    return slot;
}

void EgWorld_DrawMenuBoxBorder(
    const EgWorldW8MenuRect *rect,
    s32 color_a,
    s32 color_b,
    s32 color_line,
    s32 z_val) {
    s32 half_w = rect->w >> 1;
    s32 half_h = rect->h >> 1;

    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    EgCore_EmitDmaAaLine(rect->x, rect->y, rect->w, rect->h, 0x60, color_line, z_val - 1);

    EgCore_EmitDmaShadedColorRect(rect->x, rect->y, half_w, rect->h, 0x80, color_b, color_b, color_a, color_a, z_val);
    EgCore_EmitDmaShadedColorRect(rect->x + half_w, rect->y, half_w, rect->h, 0x80, color_a, color_a, color_b, color_b, z_val);
    EgCore_EmitDmaShadedColorRect((rect->x + rect->w) - 2, rect->y, 2, half_h, 0x80, color_b, color_a, color_b, color_a, z_val);
    EgCore_EmitDmaShadedColorRect((rect->x + rect->w) - 2, rect->y + half_h, 2, half_h, 0x80, color_a, color_b, color_a, color_b, z_val);
    EgCore_EmitDmaShadedColorRect(rect->x, (rect->y + rect->h) - 2, half_w, 2, 0x80, color_b, color_b, color_a, color_a, z_val);
    EgCore_EmitDmaShadedColorRect(rect->x + half_w, (rect->y + rect->h) - 2, half_w, 2, 0x80, color_a, color_a, color_b, color_b, z_val);
    EgCore_EmitDmaShadedColorRect(rect->x, rect->y, 2, half_h, 0x80, color_b, color_a, color_b, color_a, z_val);
    EgCore_EmitDmaShadedColorRect(rect->x, rect->y + half_h, 2, half_h, 0x80, color_a, color_b, color_a, color_b, z_val);

    EgCore_FlushGifPacket(0x24);
}

void EgWorld_InitItemListPanel(EgWorldW8ItemListTask *task) {
    EgWorldW8ItemListBody *body = &task->body;
    EgWorldW8ItemListParentBox *parent_box = body->parent_box;
    s32 box_x;
    s32 box_y;
    s32 box_h;
    s32 box_w;
    s32 tab_x;
    void *tab_b;
    void *tab_c;
    s32 slot_idx;
    s32 row;

    if (parent_box->ready_flag != 1) {
        return;
    }

    eg_w8_set_task_callback(&task->header, EgWorld_UpdateEquipGridScroll);
    box_w = parent_box->width;
    box_x = parent_box->pos_x;
    box_y = parent_box->pos_y;
    box_h = parent_box->height;

    if (body->mode == -1) {
        body->empty_box = EgWorld_CreateMenuBoxTask(
            box_x + 2,
            (box_y + (box_w / 2)) - 0x1E,
            eg_w8_ptr_as_s32(g_egworld_w8_empty_box_preset),
            0x7F,
            0x00F43400,
            0x40,
            0);
        body->arrow_pair = EgWorld_CreateMenuArrowPairTask(0, 1);
        return;
    }

    body->tab_box_a = EgWorld_CreateBobbingArrowTask(
        eg_w8_preset_u64_ptr(g_egworld_w8_item_tab_presets, 0),
        eg_w8_preset_s32_ptr(g_egworld_w8_item_tab_presets, 8),
        box_x - 0x0F,
        box_y + 6,
        0x12,
        &body->cursor_index,
        2,
        0x7F,
        0x00808080U,
        0x00F43400U);

    tab_x = (box_x + box_h) - 0x14;
    tab_b = EgWorld_CreateBobbingArrowTask(
        eg_w8_preset_u64_ptr(g_egworld_w8_item_tab_presets, 0x20),
        eg_w8_preset_s32_ptr(g_egworld_w8_item_tab_presets, 0x28),
        tab_x,
        box_y + 2,
        0,
        NULL,
        3,
        0x7F,
        0x00808080U,
        0x00F43400U);
    body->tab_box_b = tab_b;
    eg_w8_set_header_visible(tab_b, 0);

    tab_c = EgWorld_CreateBobbingArrowTask(
        eg_w8_preset_u64_ptr(g_egworld_w8_item_tab_presets, 0x40),
        eg_w8_preset_s32_ptr(g_egworld_w8_item_tab_presets, 0x48),
        tab_x,
        (box_y + box_w) - 0x0C,
        0,
        NULL,
        4,
        0x7F,
        0x00808080U,
        0x00F43400U);
    body->tab_box_c = tab_c;
    eg_w8_set_header_visible(tab_c, 0);

    slot_idx = body->scroll_offset;
    for (row = 0; row < 10; row++) {
        s32 in_range;
        for (;;) {
            u32 active = GlobalFlag_TestBitMask((s32)g_eganim_icon_lookup[slot_idx]);
            s32 count = (s32)g_eganim_list_entry_count;
            if (active != 0U) {
                in_range = (slot_idx < count) ? 1 : 0;
                break;
            }
            slot_idx++;
            if (slot_idx >= count) {
                in_range = 0;
                break;
            }
        }
        if (in_range != 0) {
            body->icon_widgets[row] = EgAnim_CreateIconWidget(row, slot_idx);
        } else {
            body->icon_widgets[row] = NULL;
        }
        slot_idx++;
    }
}

void EgWorld_DrawTexturedQuad(
    const u64 *header_desc,
    const EgWorldW8QuadUv *uv,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    s32 tint_rgb,
    s32 z_val) {
    u32 *cursor;
    u32 *vtx;
    s32 y_accum;
    s32 x_accum;
    s32 uv_h;
    s32 uv_w;
    s32 is_scalar_tint;
    s32 tint_b;
    s32 tint_g;
    s32 tint_r;
    s32 i;

    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);

    cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    cursor[0] = 1U;
    cursor[1] = 0x10000000U;
    cursor[2] = 0x0000000EU;
    cursor[3] = 0U;
    eg_w8_gif_write_u64(cursor, 4, *header_desc);
    eg_w8_gif_write_u64(cursor, 6, 6ULL);
    cursor[8] = 2U;
    cursor[9] = ((alpha ^ 0x80) != 0) ? 0x302B4000U : 0x300B4000U;
    g_egcore_gif_cursor = &cursor[10];

    vtx = g_egcore_gif_cursor;
    vtx[0] = 0x00000512U;
    vtx[1] = 0U;
    g_egcore_gif_cursor = &vtx[2];

    is_scalar_tint = (tint_rgb < 0x100) ? 1 : 0;
    tint_b = (s32)((u32)tint_rgb >> 16);
    tint_g = (tint_rgb >> 8) & 0xFF;
    tint_r = tint_rgb & 0xFF;
    y_accum = pos_y + 0xF200;
    x_accum = pos_x + 0x6C00;
    uv_h = (s32)uv->h;
    uv_w = (s32)uv->w;

    for (i = 0; i < 2; i++) {
        u32 *out = g_egcore_gif_cursor;
        f32 u_coord = (i == 0) ? uv->u0 : uv->u1;
        f32 v_coord = (i == 0) ? uv->v0 : uv->v1;

        eg_w8_gif_write_f32(out, 0, u_coord);
        eg_w8_gif_write_f32(out, 1, v_coord);
        eg_w8_gif_write_f32(out, 2, 1.0f);
        out[3] = 0U;

        if (is_scalar_tint != 0) {
            out[4] = (u32)tint_rgb;
            out[5] = (u32)tint_rgb;
            out[6] = (u32)tint_rgb;
        } else {
            out[4] = (u32)tint_b;
            out[5] = (u32)tint_g;
            out[6] = (u32)tint_r;
        }

        out[7] = (u32)alpha;
        out[8] = (u32)x_accum;
        out[9] = (u32)(y_accum >> 1);
        out[10] = (u32)z_val;
        out[11] = 0U;

        y_accum += uv_w;
        x_accum += uv_h;
        g_egcore_gif_cursor = &out[12];
    }

    EgCore_FlushGifPacket(0x1C);
}

void EgWorld_UpdatePanelPairCleanup(EgWorldW8DetailPreviewTask *task) {
    EgWorldW8DetailPreviewBody *body = &task->body;
    s32 i;

    if (g_egcombat_color_slots[7] != 1U && g_egcombat_color_slots[5] != 1U) {
        return;
    }

    if (body->desc_box != NULL) {
        eg_w8_set_header_active(body->desc_box, 1);
    }
    if (body->name_box != NULL) {
        eg_w8_set_header_active(body->name_box, 1);
    }
    if (body->skill_header_box != NULL) {
        eg_w8_set_header_active(body->skill_header_box, 1);
    }
    if (body->cat_box != NULL) {
        eg_w8_set_header_active(body->cat_box, 1);
    }
    if (body->header_icon_a != NULL) {
        eg_w8_set_header_active(body->header_icon_a, 1);
    }
    if (body->header_icon_b != NULL) {
        eg_w8_set_header_active(body->header_icon_b, 1);
    }

    eg_w8_set_arrow_active_sub(body->arrow_pair, 1);
    eg_w8_set_parent_active_sub(body->parent_task, 1);

    for (i = 0; i < 5; i++) {
        if (body->stat_icons[i] != NULL) {
            eg_w8_set_header_active(body->stat_icons[i], 1);
        }
        eg_w8_set_value_active_sub(body->stat_values[i], 1);
    }

    for (i = 0; i < 7; i++) {
        if (body->attr_icons[i] != NULL) {
            eg_w8_set_header_active(body->attr_icons[i], 1);
        }
        eg_w8_set_value_active_sub(body->attr_values_a[i], 1);
        eg_w8_set_value_active_sub(body->attr_values_b[i], 1);
    }

    for (i = 0; i < 3; i++) {
        if (body->skill_boxes[i] != NULL) {
            eg_w8_set_header_active(body->skill_boxes[i], 1);
        }
    }

    EgWorld_StartFadeOut(body->fade_task_b);
    EgWorld_StartFadeOut(body->fade_task_a);

    if (body->parent_task != NULL) {
        eg_w8_set_parent_active_sub(body->parent_task, 1);
        body->parent_task = NULL;
    }

    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, 0x3C, 0, 0x40, -1);
    eg_w8_set_task_callback(&task->header, EgWorld_FinishPanelPairTask);
}

void *EgWorld_CreateEquipDetailPanel(s32 cat_a, s32 cat_b) {
    EgWorldW8EquipDetailTask *panel = eg_w8_as_equip_detail(PoolAlpha_AllocSlot());
    EgWorldW8EquipCatEntry *cat_entry;
    s32 cur_x;
    s32 cur_y;
    s32 i;

    if (panel == NULL) {
        return NULL;
    }

    panel->header.type_id = 0;
    cat_entry = &g_egworld_w7_equip_cat_table[cat_a][cat_b];

    panel->body.base_x = 0x30;
    panel->body.base_y = 0x50;
    panel->body.row_step_y = 0x6E;
    panel->body.layer_flags = 0x00F43400U;
    panel->body.cat_entry = cat_entry;
    panel->body.reserved_3c[0] = 0;
    panel->body.reserved_3c[1] = 0;
    panel->body.reserved_3c[2] = 0;
    panel->body.reserved_3c[3] = 0;
    panel->body.col_step_x = 0x72;
    panel->body.cat_b = cat_b;
    panel->body.cat_a = cat_a;
    panel->body.reserved_68 = 0;
    panel->body.reserved_6c = 0;
    panel->body.reserved_74 = 0;
    panel->body.reserved_75 = 0;

    cur_x = 0x30;
    cur_y = 0x50;
    for (i = 0; i < 15; i++) {
        if ((i % 5) == 0) {
            if (i > 0) {
                cur_y += panel->body.row_step_y;
                cur_x = panel->body.base_x;
            }
        } else {
            cur_x += panel->body.col_step_x;
        }

        if (i < cat_entry->item_count) {
            panel->body.slots[i] = EgWorld_CreateGridSlotTask(
                cat_a,
                cat_b,
                i,
                cur_x,
                cur_y,
                ((u32)i < 1U) ? 1 : 0,
                1,
                (s32)panel->body.layer_flags);
        } else {
            panel->body.slots[i] = NULL;
        }
    }

    GifDma_SendDefaultChain();
    eg_w8_set_task_callback(&panel->header, EgWorld_InitEquipSlotGridArrows);
    return panel;
}
