#include "menu/create_node_draw.h"

void EgMenu_DrawWindowFrame(s32 x, s32 y, s32 width, s32 height) {
    u32 tint;
    u32 red_val;
    u32 green_bits;
    u32 blue_bits;
    u32 rgb_combined;
    s32 half_w;
    s32 half_h;
    s32 right_x;
    s32 bot_y;
    s32 box_color;
    f32 u_half;
    f32 v_end;
    f32 u_tint;

    tint = g_eganim_window_tint_word;
    red_val = (tint >> 17U) & 0x7FU;
    green_bits = (tint >> 1U) & 0x7F00U;
    blue_bits = (tint << 15U) & 0x7F0000U;

    if (width < 8) {
        return;
    }

    rgb_combined = red_val | green_bits | blue_bits;
    if (rgb_combined <= 0xFFU) {
        red_val |= 0x100U;
    }

    EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 3, 0, 0, 1, 3);
    EgBoot_SetGsAlpha(0x42, 0, 1, 0, 1, 0);
    EgCore_BeginGifTexPacket(&g_egmenu_w7_hud_tex0_base);

    half_w = width / 2;
    if (height < 8) {
        half_h = 4;
    } else {
        half_h = height / 2;
    }

    u_half = (f32)half_w * 0.00390625f;
    v_end = (f32)(half_h + 0xBB) * 0.00390625f;

    g_egcombat_w6_hud_glyph_table[34].dx = (s16)half_w;
    g_egcombat_w6_hud_glyph_table[33].dx = (s16)half_w;
    g_egcombat_w6_hud_glyph_table[32].dx = (s16)half_w;
    g_egcombat_w6_hud_glyph_table[31].dx = (s16)half_w;
    g_egcombat_w6_hud_glyph_table[34].dy = (s16)half_h;
    g_egcombat_w6_hud_glyph_table[33].dy = (s16)half_h;
    g_egcombat_w6_hud_glyph_table[32].dy = (s16)half_h;
    g_egcombat_w6_hud_glyph_table[31].dy = (s16)half_h;

    g_egcombat_w6_hud_glyph_table[31].u0 = 0.0f;
    g_egcombat_w6_hud_glyph_table[31].u1 = u_half;
    g_egcombat_w6_hud_glyph_table[31].v1 = v_end;
    g_egcombat_w6_hud_glyph_table[34].u1 = 0.0f;
    g_egcombat_w6_hud_glyph_table[33].u0 = 0.0f;
    g_egcombat_w6_hud_glyph_table[32].u1 = 0.0f;
    g_egcombat_w6_hud_glyph_table[34].u0 = u_half;
    g_egcombat_w6_hud_glyph_table[33].u1 = u_half;
    g_egcombat_w6_hud_glyph_table[32].u0 = u_half;
    g_egcombat_w6_hud_glyph_table[34].v0 = v_end;
    g_egcombat_w6_hud_glyph_table[33].v0 = v_end;
    g_egcombat_w6_hud_glyph_table[32].v1 = v_end;

    EgCore_EmitDmaBoxOutline(
        egmenu_w11_glyph_as_box(&g_egcombat_w6_hud_glyph_table[31]),
        x,
        y,
        0x7F,
        0x80,
        0x0001E83E);

    right_x = (x + width) - half_w;
    EgCore_EmitDmaBoxOutline(
        egmenu_w11_glyph_as_box(&g_egcombat_w6_hud_glyph_table[32]),
        right_x,
        y,
        0x7F,
        0x80,
        0x0001E83E);

    bot_y = (y + height) - half_h;
    EgCore_EmitDmaBoxOutline(
        egmenu_w11_glyph_as_box(&g_egcombat_w6_hud_glyph_table[33]),
        x,
        bot_y,
        0x7F,
        0x80,
        0x0001E83E);

    EgCore_EmitDmaBoxOutline(
        egmenu_w11_glyph_as_box(&g_egcombat_w6_hud_glyph_table[34]),
        right_x,
        bot_y,
        0x7F,
        0x80,
        0x0001E83E);

    u_tint = (f32)(half_w + 0x80) * 0.00390625f;
    box_color = (s32)(red_val | green_bits | blue_bits);

    g_egcombat_w6_hud_glyph_table[31].u0 = 0.5f;
    g_egcombat_w6_hud_glyph_table[34].u1 = 0.5f;
    g_egcombat_w6_hud_glyph_table[33].u0 = 0.5f;
    g_egcombat_w6_hud_glyph_table[32].u1 = 0.5f;
    g_egcombat_w6_hud_glyph_table[31].u1 = u_tint;
    g_egcombat_w6_hud_glyph_table[34].u0 = u_tint;
    g_egcombat_w6_hud_glyph_table[33].u1 = u_tint;
    g_egcombat_w6_hud_glyph_table[32].u0 = u_tint;

    EgCore_EmitDmaBoxOutline(
        egmenu_w11_glyph_as_box(&g_egcombat_w6_hud_glyph_table[31]),
        x,
        y,
        0x60,
        box_color,
        0x0001E83E);

    EgCore_EmitDmaBoxOutline(
        egmenu_w11_glyph_as_box(&g_egcombat_w6_hud_glyph_table[32]),
        right_x,
        y,
        0x60,
        box_color,
        0x0001E83E);

    EgCore_EmitDmaBoxOutline(
        egmenu_w11_glyph_as_box(&g_egcombat_w6_hud_glyph_table[33]),
        x,
        bot_y,
        0x60,
        box_color,
        0x0001E83E);

    EgCore_EmitDmaBoxOutline(
        egmenu_w11_glyph_as_box(&g_egcombat_w6_hud_glyph_table[34]),
        right_x,
        bot_y,
        0x60,
        box_color,
        0x0001E83E);

    EgCore_FlushGifPacket(0x10);
}

void EgMenu_ConfirmEquipDetailSelect(EgMenuW11EquipMenuState *menu) {
    EgMenuW11ItemGridPanel *item_grid;
    EgMenuW11StatusPanel *status_panel;
    EgMenuW11GridSlotEntry *slot_entry;
    s32 slot_category;
    s32 item_id;
    s32 detail_arg;
    u32 parity;
    s32 equip_item_id;

    item_grid = menu->item_grid;
    status_panel = menu->status_panel;
    if (menu->voice_id != -1 && ActiveVoice_IsPresent(menu->voice_id) == 1) {
        return;
    }

    menu->voice_id = -1;
    slot_category = menu->slot_category;
    slot_entry = item_grid->slots[(item_grid->row_idx << 3) + item_grid->col_idx];
    item_id = slot_entry->item_id;

    item_grid->tint_alpha = 0U;
    status_panel->tint_alpha = 0U;

    if (menu->menu_kind != 5) {
        parity = g_egcore_party_status.flags_00 & 1U;
        EgStage_ConfigureRenderBuffer(4, (item_id * 10) | (s32)parity, 0x1F);
    } else {
        EgStage_ConfigureRenderBuffer(4, item_id * 10, 0x1F);
    }

    menu->selected_entry_idx = EgScript_GetOrSetSlotByte04(item_id / 100, item_id % 100, 5);

    detail_arg = (status_panel->slot_mode == 3) ? (item_id + 1) : item_id;
    menu->detail_panel = EgMenu_CreateDetailPanel(detail_arg);

    if (menu->menu_kind == 5) {
        menu->aux_panel = NULL;
    } else {
        switch ((u32)status_panel->slot_mode) {
        case 0U:
        case 1U:
            parity = g_egcore_party_status.flags_00 & 1U;
            equip_item_id = (slot_category * 100) + (s32)g_egcore_party_status.slots[parity].category_slots[slot_category];
            menu->aux_panel = EgMenu_CreateAuxPanel(item_id, equip_item_id);
            break;
        case 3U:
            menu->aux_panel = EgMenu_CreateAuxPanel(item_id + 1, item_id);
            break;
        case 2U:
        case 4U:
            menu->aux_panel = EgMenu_CreateAuxPanel(item_id, item_id);
            break;
        default:
            break;
        }
    }

    menu->arrow_nodes[0]->tint_alpha = 0U;
    menu->arrow_nodes[1]->tint_alpha = 0U;
    menu->arrow_nodes[2]->tint_alpha = 0U;
    menu->arrow_nodes[3]->tint_alpha = 0U;
    menu->callback = EgCombat_InitEquipDetailPanel;
}

void EgMenu_StepAndDrawTextBox(EgMenuW11TextBoxState *box) {
    s32 draw_x;
    s32 draw_y;
    s32 draw_w;
    s32 draw_h;

    if (box->state == 0U) {
        return;
    }

    switch (box->state) {
    case 1U: {
        s32 cur_w = (s32)box->cur_width;
        s32 tgt_w = (s32)box->target_width;
        if (cur_w < tgt_w) {
            if ((tgt_w - cur_w) < 0x28) {
                box->cur_width = box->target_width;
            } else {
                box->cur_width = (s16)(cur_w + 0x28);
            }
        }
        if (box->cur_width == box->target_width) {
            u32 cur_h = (u32)box->cur_height;
            u32 tgt_h = (u32)box->target_height;
            if (cur_h < tgt_h) {
                if ((tgt_h - cur_h) < 0x14U) {
                    box->cur_height = box->target_height;
                } else {
                    box->cur_height = (u8)(cur_h + 0x14U);
                }
            }
            if (box->cur_height == box->target_height) {
                box->state = 2U;
            }
        }
        break;
    }
    case 2U:
        break;
    case 3U:
        if (box->cur_height != 0U) {
            if ((u32)box->cur_height < 0x14U) {
                box->cur_height = 0U;
            } else {
                box->cur_height = (u8)(box->cur_height - 0x14U);
            }
        }
        if (box->cur_height == 0U) {
            s32 cur_w = (s32)box->cur_width;
            if (cur_w > 0) {
                if (cur_w < 0x28) {
                    box->cur_width = 0;
                } else {
                    box->cur_width = (s16)(cur_w - 0x28);
                }
                if (box->cur_width == 0) {
                    box->state = 0U;
                }
            }
        }
        if (box->cur_width == 0 && box->cur_height == 0U) {
            box->state = 0U;
        }
        break;
    default:
        break;
    }

    draw_w = (s32)box->cur_width;
    draw_h = (s32)box->cur_height;
    draw_x = (s32)box->pos_x;
    draw_y = (s32)box->pos_y;

    if (draw_x == 0) {
        draw_x = 0x140 - (draw_w / 2);
    }
    if (draw_y == 0) {
        draw_y = 0xE0 - (draw_h >> 1);
    } else {
        draw_y = draw_y + (((s32)box->target_height - draw_h) / 2);
    }

    EgMenu_DrawWindowFrame(draw_x, draw_y, draw_w, draw_h);
}

void EgMenu_FormatSignedInt(char *buf, s32 value, s32 width, s32 show_plus) {
    s32 is_neg;
    s32 digit_count;
    s32 tmp;
    s32 i;
    s32 pos;

    is_neg = 0;
    if (value < 0) {
        value = -value;
        is_neg = 1;
    }

    if (value == 0) {
        s32 pad_end = width - 1;
        if (pad_end > 0) {
            for (i = 0; i < pad_end; i++) {
                buf[i] = ' ';
            }
        }
        buf[width - 1] = '0';
        buf[width] = '\0';
        return;
    }

    digit_count = 0;
    tmp = value;
    while (tmp > 0) {
        digit_count++;
        tmp /= 10;
    }

    if (show_plus != 0) {
        digit_count++;
    } else if (is_neg != 0) {
        digit_count++;
    }

    if (digit_count < width) {
        digit_count = width;
        if (digit_count > 0) {
            for (i = 0; i < width; i++) {
                buf[i] = ' ';
            }
        }
    }

    if (show_plus != 0 || is_neg != 0) {
        buf[0] = (is_neg != 0) ? '-' : '+';
    }

    if (digit_count <= 0) {
        buf[0] = '\0';
        return;
    }

    pos = digit_count - 1;
    tmp = value;
    while (tmp > 0) {
        buf[pos] = (char)((tmp % 10) + '0');
        tmp /= 10;
        pos--;
    }
    buf[digit_count] = '\0';
}

void EgMenu_CommitEquipSelection(EgMenuW11EquipMenuState *menu) {
    EgMenuW11PreviewSummary *preview_summary;
    EgMenuW11DetailPanel *detail_panel;
    EgMenuW11AuxPanel *aux_panel;
    EgMenuW11ItemGridPanel *item_grid;
    EgMenuW11StatusPanel *status_panel;
    EgMenuW11PanelLayout *detail_layout;
    EgMenuW11GridSlotEntry *slot_entry;
    s32 item_id;

    preview_summary = menu->preview_summary;
    detail_panel = menu->detail_panel;
    aux_panel = menu->aux_panel;
    item_grid = menu->item_grid;
    status_panel = menu->status_panel;
    detail_layout = detail_panel->layout;

    if (detail_layout->state_flag == 3) {
        return;
    }
    if (aux_panel != NULL && aux_panel->layout->state_flag == 3) {
        return;
    }

    if (detail_layout != NULL) {
        detail_layout->closed_flag = 1U;
    }
    if (aux_panel != NULL && aux_panel->layout != NULL) {
        aux_panel->layout->closed_flag = 1U;
    }

    EgMenu_CollectEquipInventory(menu->slot_category, status_panel->slot_mode);
    EgMenu_ResetBatchPassSubNodes(item_grid);

    slot_entry = item_grid->slots[(item_grid->row_idx << 3) + item_grid->col_idx];
    slot_entry->selected = 1;
    item_id = slot_entry->item_id;

    if (item_id == -1) {
        preview_summary->stat_val = -1;
        preview_summary->item_id = -1;
        preview_summary->item_param = -1;
    } else {
        u32 parity = g_egcore_party_status.flags_00 & 1U;
        preview_summary->item_id = item_id;
        preview_summary->item_param = slot_entry->item_param;
        preview_summary->stat_val = EgAi_UpdateSlotEntryCount((item_id * 10) | (s32)parity, 0, 2);
    }

    preview_summary->active = 1;
    item_grid->tint_alpha = 1U;
    status_panel->tint_alpha = 1U;
    menu->arrow_nodes[0]->tint_alpha = 1U;
    menu->arrow_nodes[1]->tint_alpha = 1U;
    menu->arrow_nodes[2]->tint_alpha = 1U;
    menu->arrow_nodes[3]->tint_alpha = 1U;
    menu->callback = EgCombat_HandleItemGridInput;
}

void EgMenu_StepDetailValueBox(EgMenuW11DetailValuePanel *panel) {
    const EgMenuW11InventoryEntry *inv_entry;

    if (panel->close_flag != 0) {
        if (panel->title_node != NULL) {
            panel->title_node->close_flag = 1U;
        }
        if (panel->val_a_node != NULL) {
            panel->val_a_node->close_flag = 1U;
        }
        if (panel->unit_node != NULL) {
            panel->unit_node->close_flag = 1U;
        }
        if (panel->val_b_node != NULL) {
            panel->val_b_node->close_flag = 1U;
        }
        EgCombat_InitFadeTask(panel->layout);
        panel->callback = EgCombat_CancelEffectTaskC;
        return;
    }

    if (panel->refresh_flag == 0) {
        return;
    }

    inv_entry = g_egscript_inventory_blocks[panel->category_idx].entries[g_egcore_party_status.flags_00 & 1U];
    if (inv_entry != NULL) {
        panel->title_text = egmenu_w11_entry_label(inv_entry);
    } else {
        panel->title_text = NULL;
    }

    panel->title_node->data.view.text_ptr = panel->title_text;
    panel->val_a_node->data.view.value = panel->value_a;
    panel->val_b_node->data.view.value = panel->value_b;

    if (panel->title_text == NULL) {
        panel->title_node->tint_alpha = 0U;
        panel->val_a_node->tint_alpha = 0U;
        panel->unit_node->tint_alpha = 0U;
        panel->val_b_node->tint_alpha = 0U;
    } else {
        panel->title_node->tint_alpha = 1U;
        panel->val_a_node->tint_alpha = 1U;
        panel->unit_node->tint_alpha = 1U;
        panel->val_b_node->tint_alpha = 1U;
    }
}

void EgMenu_UpdateTargetPreviewActions(EgMenuW11TargetPreviewCtrl *ctrl) {
    EgMenuW11PreviewNode *preview_node;
    EgMenuW11PreviewLayout *preview_layout;

    preview_node = ctrl->preview_node;

    if (g_egcombat_color_slots.btn_cross == 1U) {
        ctrl->nodes[0]->tint_alpha = 0U;
        ctrl->nodes[1]->tint_alpha = 0U;
        ctrl->nodes[2]->tint_alpha = 0U;
        ctrl->nodes[3]->tint_alpha = 0U;
        ctrl->voice_id = 0x73;
        atof(0x73);
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 1, 0x3C, 0, 0x40, 0x7F);
        ctrl->callback = EgCombat_UpdatePromptChannel6B;
    } else if (g_egcombat_color_slots.btn_cancel == 1U) {
        preview_node->trigger_flag = 1;
        ctrl->callback = EgMenu_DismissTargetPreviewArrows;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 2, 0x3C, 0, 0x40, 0x7F);
        return;
    }

    preview_layout = preview_node->layout;
    preview_layout->rot_step = 0.0f;
    if (g_egcombat_color_slots.btn_l1 != 0U) {
        preview_layout->rot_step = 0.05f;
    } else if (g_egcombat_color_slots.btn_r2 != 0U) {
        preview_node->layout->rot_step = -0.05f;
    }
}

EgMenuW11BodyVecNode *EgMenu_CreateBodyVecNode(
    s32 type_id,
    const s32 *rect,
    const f32 *bounds,
    const EgMenuW11Vec4f *vec_a,
    const EgMenuW11Vec4f *vec_b) {
    EgMenuW11BodyVecNode *node;

    node = egmenu_w11_alloc_body_vec_node();
    if (node == NULL) {
        return NULL;
    }

    node->type_id = type_id;
    node->slot_kind = 6U;
    egmenu_w11_copy_rect(node->rect, rect);
    egmenu_w11_copy_bounds(node->bounds, bounds);
    node->active_state_60 = 0;
    node->vec_a = *vec_a;
    node->vec_b = *vec_b;
    node->callback = EgCombat_StepAndWrapBodyVec;
    return node;
}

void EgMenu_CloseAuxPanel(EgMenuW11AuxPanel *panel) {
    s32 i;

    if (panel->refresh_flag == 0) {
        return;
    }

    for (i = 0; i < 5; i++) {
        panel->compare_nodes_a[i]->close_flag_40 = 1;
        if (panel->label_nodes[i] != NULL) {
            panel->label_nodes[i]->close_flag = 1U;
        }
    }

    if (panel->extra_node_28 != NULL) {
        panel->extra_node_28->close_flag = 1U;
    }
    if (panel->extra_node_2c != NULL) {
        panel->extra_node_2c->close_flag = 1U;
    }

    for (i = 0; i < 7; i++) {
        panel->value_nodes_a[i]->close_flag_40 = 1;
        panel->value_nodes_b[i]->close_flag_40 = 1;
        if (panel->bar_nodes[i] != NULL) {
            panel->bar_nodes[i]->close_flag = 1U;
        }
    }

    EgCombat_InitFadeTask(panel->layout);
    panel->callback = EgCombat_CancelEffectTaskF;
}

void EgMenu_ResetPlayerRigEffects(void) {
    egmenu_w11_cleanup_rig_tasks(&g_egfield_player_rigs[0]);
    egmenu_w11_cleanup_rig_tasks(&g_egfield_player_rigs[1]);
    egmenu_w11_cleanup_rig_tasks(&g_egfield_player_rigs[2]);
    egmenu_w11_cleanup_rig_tasks(&g_egfield_player_rigs[3]);
    egmenu_w11_cleanup_rig_tasks(&g_egfield_player_rigs[5]);
    egmenu_w11_cleanup_rig_tasks(&g_egfield_player_rigs[7]);

    egmenu_w11_clear_rig_effects(&g_egfield_player_rigs[0]);
    egmenu_w11_clear_rig_effects(&g_egfield_player_rigs[1]);
    egmenu_w11_clear_rig_effects(&g_egfield_player_rigs[2]);
    egmenu_w11_clear_rig_effects(&g_egfield_player_rigs[3]);
    egmenu_w11_clear_rig_effects(&g_egfield_player_rigs[5]);
    egmenu_w11_clear_rig_effects(&g_egfield_player_rigs[7]);
}

void EgMenu_StepSlideTask(EgMenuW11SlideTask *task) {
    s32 step;
    s32 dir;
    s32 offset;

    if (task->close_request != 0) {
        if (task->child_node != NULL) {
            task->child_node->close_flag = 1U;
        }
        if (task != NULL) {
            task->close_flag = 1U;
        }
        return;
    }

    step = task->anim_step;
    dir = (task->slide_dir == 0) ? 1 : -1;
    if (step < 0xF) {
        offset = (step * dir) << 3;
    } else {
        offset = ((0x1E - step) * dir) << 3;
    }

    task->child_node->data.sprite.pos_x = (task->base_x << 4) + offset;
    task->child_node->data.sprite.pos_y = ((*(task->row_idx_ptr) * task->row_stride) + task->base_y) << 4;
    task->anim_step = (step + 1) % 0x1E;
}

EgMenuW11RenderNode *EgMenu_CreateSpriteNode(
    const void *tex_a,
    const void *tex_b,
    s32 x,
    s32 y,
    s32 priority,
    u32 color,
    s32 alpha) {
    EgMenuW11RenderNode *node;

    node = egmenu_w11_alloc_render_node();
    if (node == NULL) {
        return NULL;
    }

    node->slot_kind = 5U;
    egmenu_w11_copy_u64(&node->data.sprite.tex0, tex_a);
    egmenu_w11_copy_glyph_uv(node->data.sprite.glyph_uv, tex_b);
    node->data.sprite.pos_x = x;
    node->data.sprite.pos_y = y;
    node->data.sprite.priority = priority;
    node->data.sprite.color = color;
    node->data.sprite.alpha = alpha;
    node->callback = NULL;
    return node;
}

EgMenuW11RenderNode *EgMenu_CreateNumberNode(
    s32 x,
    s32 y,
    s32 value,
    s32 digits,
    s32 zero_pad,
    s32 alpha,
    u32 color,
    s32 priority) {
    EgMenuW11RenderNode *node;

    node = egmenu_w11_alloc_render_node();
    if (node == NULL) {
        return NULL;
    }

    node->slot_kind = 4U;
    node->data.num.x = x;
    node->data.num.y = y;
    node->data.num.value = value;
    node->data.num.digits = digits;
    node->data.num.zero_pad = zero_pad;
    node->data.num.alpha = alpha;
    node->data.num.color = color;
    node->data.num.priority = priority;
    node->callback = NULL;
    return node;
}

void EgMenu_StepLoadConfirmFade(EgMenuW11LoadMenuState *menu) {
    u8 box_state;
    u8 latch;

    if (menu->menu_state != 5U) {
        return;
    }

    box_state = menu->primary_box.state;
    if ((box_state & 1U) != 0U) {
        return;
    }

    if (g_egcombat_color_slots.btn_cancel == 1U) {
        menu->confirm_latch = 4U;
    }
    latch = menu->confirm_latch;

    if (latch == 4U && g_egcombat_color_slots.btn_cancel == 0U) {
        menu->confirm_latch = 0U;
        menu->primary_box.state = 3U;
        EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, -1, 0, 0x3F, -1);
        return;
    }

    if (menu->status_fade_flag == 1U && box_state == 0U) {
        menu->status_fade_flag = 0U;
        menu->menu_state = 0U;
    }
}

void EgMenu_RegisterQueueSlot(s32 player_idx, s32 slot_idx, s32 tag, s32 entry_id, u32 buf_addr) {
    EgMenuW11QueueRow *row;
    s32 idx;

    row = &g_egcombat_queue_banks[player_idx].rows[slot_idx];
    idx = 0;
    while (idx < EGMENU_W11_QUEUE_ROW_CAP && row->tags[idx] != 0xFFU) {
        idx++;
    }

    row->tags[idx] = (u8)tag;
    row->entry_ids[idx] = (u8)entry_id;
    row->buf_addrs[idx] = buf_addr;
}
