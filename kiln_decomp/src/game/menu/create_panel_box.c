#include "menu/create_panel_box.h"

void EgMenu_UpdateBatchPassNodes(EgMenuW12BatchPassNode *node) {
    s32 i;

    if (node->close_flag != 0) {
        for (i = 0; i < 32; i++) {
            if (node->sub_nodes[i] != NULL) {
                node->sub_nodes[i]->close_flag = 1;
            }
        }
        EgCombat_InitFadeTask(node->layout);
        node->callback = EgCombat_CancelEffectTaskD;
        return;
    }

    node->layout->tint_alpha = node->tint_alpha;
    for (i = 0; i < 32; i++) {
        if (node->sub_nodes[i] != NULL) {
            node->sub_nodes[i]->tint_alpha = node->tint_alpha;
        }
    }
}

void EgMenu_StepCurrencyBox(EgMenuW12CurrencyPanel *panel) {
    u32 parity;

    if (panel->close_flag != 0) {
        if (panel->category_node != NULL) {
            panel->category_node->close_flag = 1U;
        }
        if (panel->label_node != NULL) {
            panel->label_node->close_flag = 1U;
        }
        if (panel->value_node != NULL) {
            panel->value_node->close_flag = 1U;
        }
        EgCombat_InitFadeTask(panel->layout);
        panel->callback = EgCombat_CancelEffectTaskB;
        return;
    }

    parity = g_egcore_party_status.parity & 1U;
    panel->value_node->data.num.value = g_egcore_party_status.scores[parity];
}

EgMenuW12PanelLayout *EgMenu_CreateBoxAnimNode(
    const EgMenuW12BoxRect *rect,
    u32 color_a,
    u32 color_b,
    u32 color_c,
    s32 priority) {
    EgMenuW12PanelLayout *layout;

    layout = egmenu_w12_alloc_panel_layout();
    if (layout == NULL) {
        return NULL;
    }

    layout->slot_kind = 2U;
    egmenu_w12_copy_box_rect(&layout->target_rect, rect);
    layout->color_a = color_a;
    layout->color_b = color_b;
    layout->color_c = color_c;
    layout->priority = priority;
    layout->callback = NULL;
    return layout;
}

void EgMenu_OpenBoxPanel(EgMenuW12PanelLayout *layout) {
    layout->cur_rect.x = layout->target_rect.x;
    layout->cur_rect.y = layout->target_rect.y;
    layout->cur_rect.w = layout->target_rect.w;
    layout->cur_rect.h = 0;
    layout->state = 1;
    layout->callback = EgMenu_StepOpenBoxPanel;
    EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, 0x3C, 0, 0x40, 0x7F);
}

EgMenuW12RenderNode *EgMenu_CreateTextNode(
    s32 x,
    s32 y,
    const char *text,
    s32 alpha,
    s32 priority,
    s32 flags) {
    EgMenuW12RenderNode *node;

    node = egmenu_w12_alloc_render_node();
    if (node == NULL) {
        return NULL;
    }

    node->slot_kind = 3U;
    node->data.text.x = x;
    node->data.text.y = y;
    node->data.text.text = text;
    node->data.text.alpha = alpha;
    node->data.text.priority = priority;
    node->data.text.flags = flags;
    node->callback = NULL;
    return node;
}

EgMenuW12AuxPanel *EgMenu_CreateAuxPanel(s32 item_id, s32 equip_item_id) {
    EgMenuW12AuxPanel *panel;
    EgMenuW12PanelLayout *layout;

    panel = egmenu_w12_alloc_aux_panel();
    if (panel == NULL) {
        return NULL;
    }

    panel->slot_kind = 1U;
    layout = EgMenu_CreateBoxAnimNode(
        &g_egmenu_w12_aux_panel_box_spec.rect,
        g_egmenu_w12_aux_panel_box_spec.color_a,
        g_egmenu_w12_aux_panel_box_spec.color_b,
        g_egmenu_w12_aux_panel_box_spec.color_c,
        g_egmenu_w12_aux_panel_box_spec.priority);
    panel->layout = layout;
    EgMenu_OpenBoxPanel(layout);
    panel->item_a_id = item_id;
    panel->item_b_id = equip_item_id;
    panel->callback = EgCombat_InitEquipStatCompare;
    panel->refresh_flag = 0;
    return panel;
}

EgMenuW12TargetListCtrl *EgMenu_CreateWindowPanelNode(void) {
    EgMenuW12TargetListCtrl *ctrl;
    EgMenuW12PanelLayout *layout;

    ctrl = egmenu_w12_alloc_target_list_ctrl();
    if (ctrl == NULL) {
        return NULL;
    }

    ctrl->slot_kind = 1U;
    layout = EgMenu_CreateBoxAnimNode(
        &g_egmenu_w12_target_list_box_spec.rect,
        g_egmenu_w12_target_list_box_spec.color_a,
        g_egmenu_w12_target_list_box_spec.color_b,
        g_egmenu_w12_target_list_box_spec.color_c,
        g_egmenu_w12_target_list_box_spec.priority);
    ctrl->layout = layout;
    EgMenu_OpenBoxPanel(layout);
    ctrl->list_mode_70 = 0;
    ctrl->callback = EgCombat_InitWindowPanelNodes;
    ctrl->scroll_idx = 0;
    ctrl->list_offset_78 = 0;
    ctrl->cursor_idx = 0;
    ctrl->list_count_80 = 0;
    ctrl->refresh_needed = 0;
    ctrl->list_state_88 = 0;
    return ctrl;
}

void EgMenu_StartItemGridAfterVoice(EgMenuW12EquipMenuState *menu) {
    EgMenuW12StatusPanel *status_panel;

    status_panel = menu->status_panel;
    if (menu->voice_id != -1 && ActiveVoice_IsPresent(menu->voice_id) == 1) {
        return;
    }

    menu->voice_id = -1;
    menu->preview_summary = EgCombat_AllocTargetHudNode(status_panel->slot_mode);
    menu->item_grid = EgCombat_AllocBatchPassNode();
    menu->callback = EgMenu_WaitItemGridOpen;
}

EgMenuW12DetailPanel *EgMenu_CreateDetailPanel(s32 item_id) {
    EgMenuW12DetailPanel *panel;
    EgMenuW12PanelLayout *layout;

    panel = egmenu_w12_alloc_detail_panel();
    if (panel == NULL) {
        return NULL;
    }

    panel->slot_kind = 1U;
    layout = EgMenu_CreateBoxAnimNode(
        &g_egmenu_w12_detail_panel_box_spec.rect,
        g_egmenu_w12_detail_panel_box_spec.color_a,
        g_egmenu_w12_detail_panel_box_spec.color_b,
        g_egmenu_w12_detail_panel_box_spec.color_c,
        g_egmenu_w12_detail_panel_box_spec.priority);
    panel->layout = layout;
    EgMenu_OpenBoxPanel(layout);
    panel->item_id = item_id;
    panel->callback = EgCombat_AttachEffectUpdaterA;
    panel->reserved_44 = 0;
    panel->refresh_flag = 0;
    return panel;
}

EgMenuW12CurrencyPanel *EgMenu_CreateCurrencyBox(s32 category_idx) {
    EgMenuW12CurrencyPanel *panel;
    EgMenuW12PanelLayout *layout;

    panel = egmenu_w12_alloc_currency_panel();
    if (panel == NULL) {
        return NULL;
    }

    panel->slot_kind = 1U;
    layout = EgMenu_CreateBoxAnimNode(
        &g_egmenu_w12_currency_box_spec.rect,
        g_egmenu_w12_currency_box_spec.color_a,
        g_egmenu_w12_currency_box_spec.color_b,
        g_egmenu_w12_currency_box_spec.color_c,
        g_egmenu_w12_currency_box_spec.priority);
    panel->layout = layout;
    EgMenu_OpenBoxPanel(layout);
    panel->category_idx = category_idx;
    panel->callback = EgMenu_InitCurrencyBox;
    panel->close_flag = 0;
    return panel;
}

void EgMenu_DrawScreenFadeOverlay(s32 alpha) {
    EgBoot_SetGsAlpha(0x42, 1, 0, 0, 2, 0);
    g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    EgCore_EmitDmaAaLine(0, 0, 0x280, 0x1C0, 0x40, alpha, 0x00F42400);
    EgCore_FlushGifPacket(0x14);
}

void EgMenu_OpenTargetPreviewArrows(EgMenuW12TargetPreviewCtrl *ctrl) {
    if (ctrl->voice_id != -1 && ActiveVoice_IsPresent(ctrl->voice_id) == 1) {
        return;
    }

    ctrl->voice_id = -1;
    ctrl->currency_panel = EgMenu_CreateCurrencyBox(ctrl->category_idx);
    ctrl->list_ctrl = EgMenu_CreateWindowPanelNode();
    ctrl->callback = EgMenu_InitTargetPreviewArrows;
}

void EgMenu_StepEquipCloseFade(EgMenuW12EquipMenuState *menu) {
    if (menu->close_stage < 0x20) {
        g_egfield_spawn_pos.active_flag = 1U;
        g_egfield_spawn_pos.fade_val = (f32)(menu->close_stage * 4);
        menu->close_stage += 1;
        return;
    }

    g_egfield_spawn_pos.active_flag = 0U;
    g_egfield_spawn_pos.fade_val = 128.0f;
    menu->callback = EgMenu_ConfirmEquipMenuClose;
    egmenu_w12_assign_spawn_slots();
}

EgMenuW12EffectPanel *EgMenu_CreateEffectPreviewPanel(void) {
    EgMenuW12EffectPanel *panel;
    EgMenuW12PanelLayout *layout;

    panel = egmenu_w12_alloc_effect_panel();
    if (panel == NULL) {
        return NULL;
    }

    panel->slot_kind = 1U;
    layout = EgMenu_CreateBoxAnimNode(
        &g_egmenu_w12_effect_panel_box_spec.rect,
        g_egmenu_w12_effect_panel_box_spec.color_a,
        g_egmenu_w12_effect_panel_box_spec.color_b,
        g_egmenu_w12_effect_panel_box_spec.color_c,
        g_egmenu_w12_effect_panel_box_spec.priority);
    panel->layout = layout;
    EgMenu_OpenBoxPanel(layout);
    panel->close_flag = 0;
    panel->callback = EgCombat_AttachEffectUpdaterB;
    return panel;
}

void EgMenu_StepBatchPassSetup(EgMenuW12BatchPassNode *node) {
    s32 idx;

    if (node->layout->state == 1) {
        return;
    }

    EgCombat_PopulateBatchPassHandles(node);
    idx = (node->row_idx * 8) + node->col_idx;
    node->sub_nodes[idx]->selected = 1;
    node->callback = EgMenu_UpdateBatchPassNodes;
}

void EgMenu_StartEquipCloseFade(EgMenuW12EquipMenuState *menu) {
    if (EgCombat_UpdateAllRenderSlots(0) == 0) {
        return;
    }

    menu->equip_substate_54 = 0;
    EgMenu_RebuildPlayer0FullEquipSlots();
    EgAnim_RecalcPartyEquipStats();
    EgScript_TriggerSideCompletion();
    menu->callback = EgMenu_StepEquipCloseFade;
    g_egscript_overlay_config.active_mask |= 1U;
}

void EgMenu_CloseTargetPreviewArrows(EgMenuW12TargetPreviewCtrl *ctrl) {
    if (ctrl->voice_id != -1 && ActiveVoice_IsPresent(ctrl->voice_id) == 1) {
        return;
    }

    ctrl->voice_id = -1;
    ctrl->close_done = 1;
    ctrl->callback = NULL;
}

void EgMenu_InitEmptyTextBox(EgMenuW12TextBoxState *box) {
    box->text_alpha = 0U;
    box->pos_x = 0;
    box->pos_y = 0;
    box->state = 1U;
    box->text = StringTable_GetEntry(0, -1);
    box->target_height = 0x86U;
    box->target_width = 0xFC;
}

void EgMenu_UpdateEffectPreviewPanel(EgMenuW12EffectPanel *panel) {
    if (panel->close_flag == 0) {
        return;
    }

    if (panel->child_node != NULL) {
        panel->child_node->close_flag = 1U;
    }
    EgCombat_InitFadeTask(panel->layout);
    panel->callback = EgMenu_CancelEffectPreviewPanel;
}

void EgMenu_DismissTargetPreviewArrows(EgMenuW12TargetPreviewCtrl *ctrl) {
    if (ctrl->preview_node->active_flag == 1) {
        return;
    }

    ctrl->nodes[0]->tint_alpha = 1U;
    ctrl->nodes[1]->tint_alpha = 1U;
    ctrl->nodes[2]->tint_alpha = 1U;
    ctrl->nodes[3]->tint_alpha = 1U;
    ctrl->callback = EgCombat_UpdateTargetPreviewInput;
}
