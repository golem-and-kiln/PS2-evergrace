#include "common.h"
#include "stage/draw_preview_load.h"

static void egstage_w10_finish_single_equip_load(
    EgStageW10RenderBufferConfig *cfg,
    const EgStageW10Vec4 *pos,
    const EgStageW10Vec4 *rot,
    const EgStageW10Vec4 *scale,
    u32 state_flag
) {
    u16 item_u16 = (u16)cfg->item_id;
    s16 item_s16 = cfg->item_id;

    EgCore_InitDrawSlot(&cfg->rig_slot, 3, (s32)item_s16, 0);
    if ((u32)(item_u16 - 0x45U) >= 2U) {
        EgCore_ScrollModelUvCoords(&cfg->rig_slot, 0, (s32)(state_flag << 2));
    }
    cfg->rig_slot.anim_ptr_30 = egstage_w10_ptr_from_addr(cfg->slot_slice_ptrs[0]);
    cfg->rig_slot.tex_ptr_24 = g_eganim_slot_list[cfg->item_id];
    Memory_ZeroWords(&cfg->entity, 0x88);
    EgCore_InitEntitySlot(&cfg->entity, &cfg->rig_slot, 3, pos, rot, scale);
    cfg->entity.cb_124 = EgBoot_TransformProjectClipVerts;
    cfg->entity.cb_128 = NULL;
    cfg->entity.cb_12c = EgBoot_LightClampVerts;
    cfg->entity.cb_130 = EgBoot_SubmitMeshGifTextured;
}

static s32 egstage_w10_step_single_equip_load(
    EgStageW10RenderBufferConfig *cfg,
    s32 wait_mode,
    const EgStageW10Vec4 *pos,
    const EgStageW10Vec4 *rot,
    const EgStageW10Vec4 *scale
) {
    u32 saved_pool = g_egcore_draw_pool_cursor;
    u32 saved_slice = g_egcore_draw_slice_cursor;
    s32 done = 0;

    do {
        u32 pool_cursor = cfg->pool_cursor;
        s8 step = cfg->step;
        u32 state_flag = g_eganim_w8_state_flag_a;

        g_egcore_draw_pool_cursor = pool_cursor;
        g_egcore_draw_slice_cursor = cfg->slice_cursor;

        if ((u32)(s32)step < 6U) {
            switch ((s32)step) {
            case 0:
                cfg->step = 1;
                break;
            case 1:
                cfg->step = 2;
                break;
            case 2: {
                u32 tbl_off = 0xFF08U + ((u32)(s32)cfg->item_id << 5);
                u32 cd_off = egstage_w10_read_u32_at(g_egfield_w7_equip_mesh_table_ptr, tbl_off);
                u32 cd_size = egstage_w10_read_u32_at(g_egfield_w7_equip_mesh_table_ptr, tbl_off + 4U);

                EgUtil_StartCdRead(6, pool_cursor, cd_off, cd_size);
                cfg->step = 3;
                break;
            }
            case 3:
                if (EgUtil_PollCdStream(0) != 0) {
                    u8 *pkt_base = egstage_w10_u8_ptr_from_addr(pool_cursor);
                    u32 pkt_count = egstage_w10_read_u32_at(pkt_base, 0U);
                    u16 item_u16 = (u16)cfg->item_id;
                    EgStageW10TemplateMeta *meta;

                    if ((u32)(item_u16 - 0x45U) >= 2U) {
                        EgField_OffsetTexPacketChain(pkt_base + 0x10, 0U, state_flag << 2, pkt_count);
                        pkt_count = egstage_w10_read_u32_at(pkt_base, 0U);
                    }
                    EgField_AdvancePacketChainA(pkt_base + 0x10, pkt_count);

                    meta = g_eganim_slot_list[cfg->item_id];
                    if (meta != NULL && meta->tex_count_131 != 0U) {
                        u32 aligned = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10U);
                        s32 tex_bytes;

                        g_egcore_draw_slice_cursor = aligned;
                        cfg->slot_slice_ptrs[0] = aligned;
                        tex_bytes = EgBoot_DownloadGsTexture(
                            egstage_w10_ptr_from_addr(aligned),
                            0x1E40,
                            0,
                            0,
                            0x20,
                            (s32)meta->tex_count_131 << 6,
                            0
                        );
                        g_egcore_draw_slice_cursor += (u32)tex_bytes;
                    }
                    cfg->step = 4;
                }
                break;
            case 4: {
                u32 tbl_off = 0xFF10U + ((u32)(s32)cfg->item_id << 5);
                u32 cd_off = egstage_w10_read_u32_at(g_egfield_w7_equip_mesh_table_ptr, tbl_off);
                u32 cd_size = egstage_w10_read_u32_at(g_egfield_w7_equip_mesh_table_ptr, tbl_off + 4U);

                EgUtil_StartCdRead(6, g_egcore_draw_pool_cursor, cd_off, cd_size);
                Memory_ZeroWords(&cfg->rig_slot, 0x10);
                cfg->step = 5;
                break;
            }
            case 5:
                if (EgUtil_PollCdStream(0) != 0) {
                    done = 1;
                    egstage_w10_finish_single_equip_load(cfg, pos, rot, scale, state_flag);
                }
                break;
            default:
                break;
            }
        }

        cfg->pool_cursor = g_egcore_draw_pool_cursor;
        cfg->slice_cursor = g_egcore_draw_slice_cursor;
        g_egcore_draw_pool_cursor = saved_pool;
        g_egcore_draw_slice_cursor = saved_slice;
    } while ((wait_mode == 1) && (done == 0));

    return done;
}

static void egstage_w10_step_set_slot_upload(
    EgStageW10RenderBufferConfig *cfg,
    s32 slot_idx,
    u32 pool_cursor,
    u32 state_flag
) {
    s32 item_id = (s32)cfg->item_id;
    s32 cat = item_id / 10;
    s32 sub = item_id % 10;
    EgStageW10InvItem *inv = g_egscript_inventory_blocks[0][cat][sub];
    u8 tex_shift = (u8)((u32)inv->tex_shift_19 * (u32)slot_idx + state_flag);
    u8 *pkt_base = egstage_w10_u8_ptr_from_addr(pool_cursor);
    u32 pkt_count = egstage_w10_read_u32_at(pkt_base, 0U);

    cfg->slot_tex_flags[slot_idx] = tex_shift;
    if (pkt_count != 0U) {
        void *next_pkt = EgField_OffsetTexPacketChain(
            pkt_base + 0x10,
            0U,
            (u32)((s32)(s8)tex_shift << 2),
            pkt_count
        );
        EgField_AdvancePacketChainA(next_pkt, egstage_w10_read_u32_at(pkt_base, 0U));

        item_id = (s32)cfg->item_id;
        inv = g_egscript_inventory_blocks[0][item_id / 10][item_id % 10];
        if (inv != NULL && inv->tex_count_18 != 0U) {
            u32 aligned = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10U);
            s32 tex_bytes;

            g_egcore_draw_slice_cursor = aligned;
            cfg->slot_slice_ptrs[slot_idx] = aligned;
            item_id = (s32)cfg->item_id;
            inv = g_egscript_inventory_blocks[0][item_id / 10][item_id % 10];
            tex_bytes = EgBoot_DownloadGsTexture(
                egstage_w10_ptr_from_addr(aligned),
                0x1E40,
                0,
                0,
                0x20,
                (s32)inv->tex_count_18 << 6,
                0
            );
            g_egcore_draw_slice_cursor += (u32)tex_bytes;
        }
    } else {
        cfg->slot_slice_ptrs[slot_idx] = 0U;
    }
    cfg->step = (s8)((u8)cfg->step + 1U);
}

static void egstage_w10_finish_set_equip_load(
    EgStageW10RenderBufferConfig *cfg,
    const EgStageW10Vec4 *pos,
    const EgStageW10Vec4 *rot,
    const EgStageW10Vec4 *scale,
    u32 state_flag
) {
    s32 item_id;

    EgCore_InitDrawSlot(&cfg->rig_slot, 4, (s32)cfg->item_id, 0);
    EgCore_ScrollModelUvCoords(&cfg->rig_slot, 0, (s32)(state_flag << 2));
    item_id = (s32)cfg->item_id;
    cfg->preview_dirty_06 = 0U;
    cfg->rig_slot.anim_ptr_30 = egstage_w10_ptr_from_addr(cfg->slot_slice_ptrs[0]);
    cfg->rig_slot.tex_ptr_24 = g_egscript_inventory_blocks[0][item_id / 10][item_id % 10];
    Memory_ZeroWords(&cfg->entity, 0x6C);
    EgCore_InitEntitySlot(&cfg->entity, &cfg->rig_slot, 4, pos, rot, scale);
    cfg->entity.cb_124 = EgBoot_TransformProjectClipVerts;
    cfg->entity.cb_128 = NULL;
    cfg->entity.cb_12c = EgBoot_LightClampVerts;
    cfg->entity.cb_130 = EgBoot_SubmitMeshGifTextured;
}

static s32 egstage_w10_step_set_equip_load(
    EgStageW10RenderBufferConfig *cfg,
    s32 wait_mode,
    const EgStageW10Vec4 *pos,
    const EgStageW10Vec4 *rot,
    const EgStageW10Vec4 *scale
) {
    u32 saved_pool = g_egcore_draw_pool_cursor;
    u32 saved_slice = g_egcore_draw_slice_cursor;
    s32 done = 0;

    do {
        s32 step = (s32)cfg->step;
        s32 slot_idx = step / 2;
        u32 pool_cursor = cfg->pool_cursor;
        u32 state_flag = g_eganim_w8_state_flag_b;

        g_egcore_draw_pool_cursor = pool_cursor;
        g_egcore_draw_slice_cursor = cfg->slice_cursor;

        if ((u32)step < 0x0CU) {
            switch (step) {
            case 0:
            case 2:
            case 4:
            case 6:
            case 8:
                if (((cfg->slot_mask >> slot_idx) & 1U) == 0U) {
                    cfg->slot_tex_flags[slot_idx] = (u8)state_flag;
                    cfg->slot_slice_ptrs[slot_idx] = 0U;
                    cfg->step = (s8)((u8)cfg->step + 2U);
                } else {
                    s32 item_id = (s32)cfg->item_id;
                    s32 cat = item_id / 10;
                    s32 sub = item_id % 10;
                    u32 tbl_off = 0x10F00U + ((u32)cat << 6) + ((u32)sub << 5);
                    u32 base_off = egstage_w10_read_u32_at(g_egfield_w7_equip_mesh_table_ptr, tbl_off);
                    u32 cd_size = egstage_w10_read_u32_at(g_egfield_w7_equip_mesh_table_ptr, tbl_off + 4U);

                    EgUtil_StartCdRead(7, pool_cursor, base_off + cd_size * (u32)slot_idx, cd_size);
                    cfg->step = (s8)((u8)cfg->step + 1U);
                }
                break;
            case 1:
            case 3:
            case 5:
            case 7:
            case 9:
                if (EgUtil_PollCdStream(0) != 0) {
                    egstage_w10_step_set_slot_upload(cfg, slot_idx, pool_cursor, state_flag);
                }
                break;
            case 10: {
                s32 item_id = (s32)cfg->item_id;
                s32 cat = item_id / 10;
                s32 sub = item_id % 10;
                u32 tbl_off = 0x10F08U + ((u32)cat << 6) + ((u32)sub << 5);
                u32 cd_off = egstage_w10_read_u32_at(g_egfield_w7_equip_mesh_table_ptr, tbl_off);
                u32 cd_size = egstage_w10_read_u32_at(g_egfield_w7_equip_mesh_table_ptr, tbl_off + 4U);

                EgUtil_StartCdRead(7, g_egcore_draw_pool_cursor, cd_off, cd_size);
                Memory_ZeroWords(&cfg->rig_slot, 0x10);
                cfg->step = 0xB;
                break;
            }
            case 11:
                if (EgUtil_PollCdStream(0) != 0) {
                    done = 1;
                    egstage_w10_finish_set_equip_load(cfg, pos, rot, scale, state_flag);
                }
                break;
            default:
                break;
            }
        }

        cfg->pool_cursor = g_egcore_draw_pool_cursor;
        cfg->slice_cursor = g_egcore_draw_slice_cursor;
        g_egcore_draw_pool_cursor = saved_pool;
        g_egcore_draw_slice_cursor = saved_slice;
    } while ((wait_mode == 1) && (done == 0));

    return done;
}

s32 EgStage_StepEquipPreviewLoad(s32 wait_mode) {
    EgStageW10RenderBufferConfig *cfg = &g_egscript_render_buffer_config;
    EgStageW10Vec4 pos;
    EgStageW10Vec4 rot;
    EgStageW10Vec4 scale;
    u8 mode_type;

    memset(&pos, 0, sizeof(pos));
    pos.w = 1.0f;
    memset(&rot, 0, sizeof(rot));
    rot.w = 1.0f;
    scale = g_egstage_w10_unit_scale_vec;

    mode_type = cfg->mode_type;
    if (mode_type == 3U) {
        return egstage_w10_step_single_equip_load(cfg, wait_mode, &pos, &rot, &scale);
    }
    if (mode_type == 4U) {
        return egstage_w10_step_set_equip_load(cfg, wait_mode, &pos, &rot, &scale);
    }
    return -1;
}

static void egstage_w10_draw_help_topics(
    const EgStageW10SubMenu *submenu,
    const EgStageW10HelpPanel *panel
) {
    static const char *const topic_strings[EGSTAGE_W10_HELP_TOPIC_COUNT] = {
        g_egstage_w10_str_topic_palmira_armaments,
        g_egstage_w10_str_topic_quick_change,
        g_egstage_w10_str_topic_palmira_action,
        g_egstage_w10_str_topic_item,
        g_egstage_w10_str_topic_palmira_piece,
        g_egstage_w10_str_topic_power_gauge,
        g_egstage_w10_str_topic_update_armaments,
        g_egstage_w10_str_topic_repair_armaments,
        g_egstage_w10_str_topic_attributes,
    };
    s32 i;

    for (i = 0; i < EGSTAGE_W10_HELP_TOPIC_COUNT; i++) {
        s32 y = 0x5C + (i * 0x18);
        s32 pulse;

        if (i == 0) {
            pulse = ((submenu->menu_state == 6U) && (panel->cursor == 0U)) ? 1 : 0;
        } else {
            pulse = ((s32)panel->cursor == i) ? 1 : 0;
        }
        EgCore_DrawFormattedText(
            topic_strings[i],
            0x32,
            y,
            (s32)panel->alpha,
            4,
            0x80,
            pulse
        );
    }
}

static void egstage_w10_draw_help_body(const EgStageW10HelpPanel *panel) {
    s32 skip_lines = 0;
    u8 cursor = panel->cursor;
    const char *text = NULL;
    s32 x;
    s32 y;

    if ((panel->page != 0U) && ((cursor == 0U) || (cursor == 5U) || (cursor == 8U))) {
        skip_lines = 9;
    }
    if (cursor >= EGSTAGE_W10_HELP_TOPIC_COUNT) {
        return;
    }

    switch (cursor) {
    case 0U:
        text = g_egstage_w10_str_help_palmira_armaments;
        break;
    case 1U:
        text = g_egstage_w10_str_help_quick_change;
        break;
    case 2U:
        text = g_egstage_w10_str_help_palmira_action;
        break;
    case 3U:
        text = g_egstage_w10_str_help_item;
        break;
    case 4U:
        text = g_egstage_w10_str_help_palmira_piece;
        break;
    case 5U:
        text = g_egstage_w10_str_help_power_gauge;
        break;
    case 6U:
        text = g_egstage_w10_str_help_update_armaments;
        break;
    case 7U:
        text = g_egstage_w10_str_help_repair_armaments;
        break;
    case 8U:
        text = g_egstage_w10_str_help_attributes;
        break;
    default:
        break;
    }

    if (text != NULL) {
        x = 0x14A - ((s32)panel->text_box.target_width / 2);
        y = 0xEA - ((s32)panel->text_box.target_height >> 1);
        EgCore_DrawFormattedText(
            text,
            x,
            y,
            (s32)panel->alpha,
            0x1D4C0,
            skip_lines | 0x80,
            0
        );
    }
}

static void egstage_w10_draw_help_arrows(
    const EgStageW10SubMenu *submenu,
    const EgStageW10HelpPanel *panel
) {
    if (panel->text_box.state == 0U) {
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[15],
            0x1A - (s32)submenu->anim_x_393,
            ((s32)panel->cursor * 0x18) + 0x5F,
            0x7F,
            (u32)panel->alpha,
            0x1D4C0
        );
        return;
    }

    if ((panel->text_box.state == 2U) &&
        ((panel->cursor == 0U) || (panel->cursor == 5U) || (panel->cursor == 8U))) {
        if (panel->page != 0U) {
            EgCore_EmitDmaTexSprite(
                &g_egmenu_w7_hud_tex0_base,
                &g_egcombat_w6_hud_glyph_table[17],
                0x1EF,
                0x97 - (s32)submenu->anim_x_393,
                0x7F,
                (u32)panel->alpha,
                0x1D4C0
            );
        } else {
            EgCore_EmitDmaTexSprite(
                &g_egmenu_w7_hud_tex0_base,
                &g_egcombat_w6_hud_glyph_table[18],
                0x1EF,
                (s32)submenu->anim_x_393 + 0x11D,
                0x7F,
                (u32)panel->alpha,
                0x1D4C0
            );
        }
    }
}

void EgStage_UpdateAndDrawHelpMenu(EgStageW10SubMenu *submenu) {
    EgStageW10HelpPanel *panel = &submenu->help_panel;
    u8 *slot_states = egstage_w10_help_slot_bytes(panel);

    EgMenu_UpdateConfigPanelInput(submenu);

    if (submenu->menu_state == 6U) {
        panel->alpha = (panel->alpha < 0x7CU) ? (u8)(panel->alpha + 4U) : 0x7FU;
    } else {
        panel->alpha = (panel->alpha < 4U) ? 0U : (u8)(panel->alpha - 4U);
        if (panel->alpha == 0U) {
            return;
        }
    }

    if ((submenu->menu_state == 6U) && ((g_egcore_hud_overlay.flags_2c & 0x20U) == 0U)) {
        const u8 *title = StringTable_GetEntry(0, 0xB);
        EgCombat_InitTextBox(&submenu->text_box_3a8, 0, 0, 0x40, title);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
        g_egcore_hud_overlay.flags_2c |= 0x20U;
    }

    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
    egstage_w10_reset_gif_cursor();
    EgCore_EmitDmaAaLine(0x18, 0x50, 0xF8, 0xFE, (s32)(panel->alpha >> 1), (s32)g_egcore_hud_overlay.window_tint_04, 2);
    EgCore_FlushGifPacket(0x14);
    egstage_w10_reset_gif_cursor();

    if ((submenu->menu_state == 0U) && (submenu->main_panel.sub_cursor != 0U)) {
        EgCombat_DrawEquipHudSlots(-1, -1, -1, -1, slot_states);
    } else if (panel->text_box.state == 0U) {
        EgCombat_DrawEquipHudSlots(-1, -1, 2, 3, slot_states);
    } else {
        EgCombat_DrawEquipHudSlots(-1, -1, -1, 3, slot_states);
    }
    EgCore_FlushGifPacket(0x1C);

    egstage_w10_draw_help_topics(submenu, panel);
    if (panel->text_box.state != 0U) {
        EgCombat_UpdateAndDrawTextBox(&panel->text_box, 1);
    }
    if (panel->text_box.state == 2U) {
        egstage_w10_draw_help_body(panel);
    }

    egstage_w10_reset_gif_cursor();
    if (submenu->menu_state == 6U) {
        egstage_w10_draw_help_arrows(submenu, panel);
    }
    EgCore_FlushGifPacket(0x1C);
}

static s32 egstage_w10_find_equipped_row(const EgStageW10ItemState *item) {
    u32 party_idx = g_egcore_party_status.flags_00 & 1U;
    u8 equipped_id = g_egcore_party_status.side_equip_slots[party_idx][7];
    s32 count;
    s32 idx;

    if (equipped_id == 0x63U) {
        return 0;
    }

    count = (s32)item->max_count;
    if (count == 0) {
        return 1;
    }

    for (idx = 0; idx < count; idx++) {
        u32 cur_party = g_egcore_party_status.flags_00 & 1U;
        u8 cur_id = g_egcore_party_status.side_equip_slots[cur_party][7];

        if ((item->item_types[idx] == g_egcore_hud_overlay.slot_cat_13[cur_party]) &&
            (item->item_ids[idx] == cur_id)) {
            return idx + 1;
        }
    }
    return count + 1;
}

static void egstage_w10_append_registered_prefix(char *line_buf, u8 cat_type) {
    u32 party_idx = g_egcore_party_status.flags_00 & 1U;
    u8 slot_item = g_egcore_party_status.side_equip_slots[party_idx][cat_type];

    line_buf[0] = g_egmenu_w9_str_empty[0];
    if (EgScript_GetOrSetSlotBrokenFlag((s32)cat_type, (s32)slot_item, 2) != 0) {
        strcat(line_buf, g_egstage_w10_str_item_registered);
    }
}

static void egstage_w10_draw_item_row(
    const EgStageW10SubMenu *submenu,
    const EgStageW10ItemState *item,
    s32 list_idx,
    s32 row
) {
    if (list_idx == 0) {
        u32 party_idx = g_egcore_party_status.flags_00 & 1U;
        const EgStageW10InvItem *empty_item = g_egscript_inventory_blocks[7][99][party_idx];
        s32 pulse = ((submenu->menu_state == 3U) && (item->cursor == 0U)) ? 1 : 0;

        EgCore_DrawFormattedText(
            empty_item->name_58,
            0x62,
            0x5C,
            (s32)item->alpha,
            4,
            0x40,
            pulse
        );
        return;
    }

    {
        char line_buf[64];
        s32 entry_idx = list_idx - 1;
        u8 cat_type = item->item_types[entry_idx];
        s32 y = (row * 0x18) + 0x5C;
        s32 pulse;
        u32 party_idx;
        const EgStageW10InvItem *inv_item;

        egstage_w10_append_registered_prefix(line_buf, cat_type);

        switch (cat_type) {
        case 0U:
            strcat(line_buf, g_egstage_w10_str_cat_weapon);
            break;
        case 1U:
            strcat(line_buf, g_egstage_w10_str_cat_head);
            break;
        case 2U:
            strcat(line_buf, g_egstage_w10_str_cat_body);
            break;
        case 3U:
            strcat(line_buf, g_egstage_w10_str_cat_foot);
            break;
        case 4U:
            strcat(line_buf, g_egstage_w10_str_cat_acc);
            break;
        default:
            break;
        }

        pulse = ((submenu->menu_state == 3U) && ((s32)item->cursor == list_idx)) ? 1 : 0;
        EgCore_DrawFormattedText(
            line_buf,
            0x2E,
            y,
            (s32)item->alpha,
            0x1D4C0,
            0x80,
            pulse
        );

        egstage_w10_append_registered_prefix(line_buf, cat_type);
        party_idx = g_egcore_party_status.flags_00 & 1U;
        inv_item = g_egscript_inventory_blocks[7][item->item_ids[entry_idx]][party_idx];
        strcat(line_buf, inv_item->name_58);

        pulse = ((submenu->menu_state == 3U) && ((s32)item->cursor == list_idx)) ? 1 : 0;
        EgCore_DrawFormattedText(
            line_buf,
            0x62,
            y,
            (s32)item->alpha,
            0x1D4C0,
            0x40,
            pulse
        );
    }
}

void EgStage_UpdateAndDrawItemMenu(EgStageW10SubMenu *submenu) {
    EgStageW10ItemState *item = &submenu->item;
    u8 *slot_states = egstage_w10_item_slot_bytes(item);
    s32 eq_row;
    s32 rel_row;
    s32 list_idx;
    s32 row;

    if (item->refresh_pending != 0U) {
        if (EgCombat_UpdateAllRenderSlots(0) != 0) {
            EgMenu_RebuildPlayer0FullEquipSlots();
            EgAnim_RecalcPartyEquipStats();
            item->refresh_pending = 0U;
        }
    }

    EgMenu_UpdateItemMenuInput(submenu);

    if (submenu->menu_state == 3U) {
        item->alpha = (item->alpha < 0x7CU) ? (u8)(item->alpha + 4U) : 0x7FU;
    } else {
        item->alpha = (item->alpha < 4U) ? 0U : (u8)(item->alpha - 4U);
        if (item->alpha == 0U) {
            return;
        }
    }

    if ((submenu->menu_state == 3U) && ((g_egcore_hud_overlay.flags_2c & 8U) == 0U)) {
        const u8 *title = StringTable_GetEntry(0, 9);
        EgCombat_InitTextBox(&submenu->text_box_3a8, 0, 0, 0x40, title);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
        g_egcore_hud_overlay.flags_2c |= 8U;
    }

    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
    egstage_w10_reset_gif_cursor();
    EgCore_EmitDmaAaLine(0x18, 0x50, 0xE8, 0xFE, (s32)(item->alpha >> 1), (s32)g_egcore_hud_overlay.window_tint_04, 2);
    EgCore_FlushGifPacket(0x14);
    egstage_w10_reset_gif_cursor();

    if (submenu->menu_state == 3U) {
        EgCore_EmitDmaTexSprite(
            &g_egmenu_w7_hud_tex0_base,
            &g_egcombat_w6_hud_glyph_table[15],
            0x1A - (s32)submenu->anim_x_393,
            ((s32)item->scroll_offset * 0x18) + 0x5F,
            0x7F,
            (u32)item->alpha,
            3
        );
    }

    eq_row = egstage_w10_find_equipped_row(item);
    rel_row = (s32)item->cursor - (s32)item->scroll_offset;
    if (eq_row >= rel_row) {
        s32 hl_y0 = ((eq_row - rel_row) * 0x18) + 0x64;
        s32 hl_y1 = ((eq_row - rel_row) * 0x18) + 0x74;
        EgCore_EmitDmaShadedAlphaQuad(
            0x73,
            hl_y0,
            0x69,
            hl_y1,
            0xE1,
            hl_y0,
            0xEB,
            hl_y1,
            0,
            0x60,
            0,
            0x60,
            0x0030A030U,
            3
        );
    }

    if ((submenu->menu_state == 0U) && (submenu->main_panel.sub_cursor != 3U)) {
        EgCombat_DrawEquipHudSlots(-1, -1, -1, -1, slot_states);
    } else {
        EgCombat_DrawEquipHudSlots(0, -1, 2, 3, slot_states);
    }
    EgCore_FlushGifPacket(0x1C);

    row = 0;
    list_idx = (s32)item->cursor - (s32)item->scroll_offset;
    while ((row < EGSTAGE_W10_ITEM_VISIBLE_ROWS) && (list_idx < (s32)item->max_count)) {
        egstage_w10_draw_item_row(submenu, item, list_idx, row);
        row++;
        list_idx++;
    }

    if ((submenu->equip.fade_wait != 0U) && (submenu->equip.slot_category == 7U)) {
        u32 party_idx;

        EgMenu_ResetPlayerRigEffects();
        party_idx = g_egcore_party_status.flags_00 & 1U;
        FadeSlot_Allocate(
            7,
            (s32)g_egcore_party_status.side_equip_slots[party_idx][7],
            (s32)party_idx
        );
        submenu->equip.fade_wait = 0U;
        item->refresh_pending = 1U;
    }
}
