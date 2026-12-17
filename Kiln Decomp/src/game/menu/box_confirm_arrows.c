#include "menu/box_confirm_arrows.h"

void EgMenu_InitCurrencyBox(EgMenuW8CurrencyPanel *panel) {
    EgMenuW8PanelLayout *layout;
    EgMenuW8CategoryLabel *category;
    s32 text_width;
    s32 offset_x;
    u32 parity;
    s32 currency;

    layout = panel->layout;
    if (layout->closed_flag == 1) {
        return;
    }

    category = &g_egmenu_w8_status_category_labels[panel->category_idx];
    text_width = (s32)category->char_count * g_egcombat_font_char_width;
    offset_x = (layout->width - text_width) / 2;
    panel->category_node = EgMenu_CreateTextNode(
        layout->base_x + offset_x,
        layout->base_y + 6,
        category->text,
        0x7F,
        layout->priority + 1,
        0x80);

    panel->label_node = EgMenu_CreateTextNode(
        layout->base_x + 8,
        layout->base_y + 0x1E,
        g_egmenu_w8_currency_label,
        0x7F,
        layout->priority + 1,
        0x80);

    parity = g_egcore_party_status.parity & 1U;
    currency = g_egcore_party_status.scores[parity];
    panel->value_node = EgMenu_CreateNumberNode(
        layout->base_x + 0xB0,
        layout->base_y + 0x24,
        currency,
        4,
        0,
        0x7F,
        0x00808080U,
        layout->priority + 1);

    panel->callback = EgMenu_StepCurrencyBox;
}

void EgMenu_InitDetailValueBox(EgMenuW8DetailValuePanel *panel) {
    EgMenuW8PanelLayout *layout;

    layout = panel->layout;
    if (layout->closed_flag == 1) {
        return;
    }

    panel->title_node = EgMenu_CreateTextNode(
        layout->base_x + 8,
        layout->base_y + 6,
        panel->title_text,
        0x7F,
        layout->priority + 1,
        0x40);

    panel->val_a_node = EgMenu_CreateNumberNode(
        layout->base_x + 0xC0,
        layout->base_y + 0x0C,
        panel->value_a,
        4,
        0,
        0x7F,
        0x00808080U,
        layout->priority + 1);

    panel->unit_node = EgMenu_CreateTextNode(
        layout->base_x + 0x60,
        layout->base_y + 0x1C,
        g_egmenu_w8_unit_label,
        0x7F,
        layout->priority + 1,
        0x80);

    panel->val_b_node = EgMenu_CreateNumberNode(
        layout->base_x + 0xC0,
        layout->base_y + 0x22,
        panel->value_b,
        4,
        0,
        0x7F,
        0x00808080U,
        layout->priority + 1);

    if (panel->title_text == NULL) {
        panel->title_node->tint_alpha = 0U;
        panel->val_a_node->tint_alpha = 0U;
        panel->unit_node->tint_alpha = 0U;
        panel->val_b_node->tint_alpha = 0U;
    }

    panel->callback = EgMenu_StepDetailValueBox;
}

void EgMenu_ConfirmEquipMenuClose(EgMenuW8EquipMenuState *menu) {
    EgMenuW8DetailPanel *detail_panel;
    EgMenuW8AuxPanel *aux_panel;
    EgMenuW8StatusPanel *status_panel;
    s32 i;

    detail_panel = menu->detail_panel;
    aux_panel = menu->aux_panel;
    status_panel = menu->status_panel;

    if (menu->voice_id != -1 && ActiveVoice_IsPresent(menu->voice_id) == 1) {
        return;
    }

    menu->voice_id = -1;

    if (detail_panel->bg_node != NULL) {
        detail_panel->bg_node->close_flag = 1U;
    }
    if (detail_panel->border_node != NULL) {
        detail_panel->border_node->close_flag = 1U;
    }
    if (detail_panel->sub_node != NULL) {
        detail_panel->sub_node->close_flag = 1U;
    }
    if (detail_panel->title_node != NULL) {
        detail_panel->title_node->close_flag = 1U;
    }
    if (detail_panel->desc_node != NULL) {
        detail_panel->desc_node->close_flag = 1U;
    }
    for (i = 0; i < 3; i += 1) {
        if (detail_panel->extra_nodes[i] != NULL) {
            detail_panel->extra_nodes[i]->close_flag = 1U;
        }
    }

    if (status_panel->slot_mode == 4) {
        detail_panel->header_node_a->header_trigger_2c = 1;
        detail_panel->header_node_b->header_trigger_2c = 1;
    }

    detail_panel->refresh_flag = 1;
    if (aux_panel != NULL) {
        aux_panel->refresh_flag = 1;
    }

    menu->callback = EgMenu_CommitEquipSelection;
}

void EgMenu_InitDialogArrows(EgMenuW8DialogCtrl *ctrl) {
    if (ctrl->panel_a->layout->closed_flag == 1) {
        return;
    }
    if (ctrl->panel_b->layout->closed_flag == 1) {
        return;
    }

    ctrl->arrow_nodes[0] = EgMenu_CreateSpriteNode(
        &g_egmenu_w8_cursor_sprite_styles[0].header,
        g_egmenu_w8_cursor_sprite_styles[0].uv_data,
        0x17C0,
        0x1A00,
        0x7F,
        0x00808080U,
        0x00F42C00);

    ctrl->arrow_nodes[1] = EgMenu_CreateSpriteNode(
        &g_egmenu_w8_cursor_sprite_styles[3].header,
        g_egmenu_w8_cursor_sprite_styles[3].uv_data,
        0x1960,
        0x1A20,
        0x7F,
        0x00808080U,
        0x00F42C00);

    ctrl->arrow_nodes[2] = EgMenu_CreateSpriteNode(
        &g_egmenu_w8_cursor_sprite_styles[1].header,
        g_egmenu_w8_cursor_sprite_styles[1].uv_data,
        0x1E00,
        0x1A00,
        0x7F,
        0x00808080U,
        0x00F42C00);

    ctrl->arrow_nodes[3] = EgMenu_CreateSpriteNode(
        &g_egmenu_w8_cursor_sprite_styles[4].header,
        g_egmenu_w8_cursor_sprite_styles[4].uv_data,
        0x1FA0,
        0x1A20,
        0x7F,
        0x00808080U,
        0x00F42C00);

    ctrl->callback = EgCombat_HandleDialogInput;
}

void EgMenu_ConfirmTargetConsume(EgMenuW8TargetPreviewCtrl *ctrl) {
    EgMenuW8TargetListCtrl *list_ctrl;
    EgMenuW8PreviewNode *preview_node;
    s32 target_idx;
    s32 slot_idx;
    u32 parity;
    s32 cost;
    s32 cursor_idx;

    list_ctrl = ctrl->list_ctrl;
    preview_node = ctrl->preview_node;

    if (ctrl->voice_id != -1 && ActiveVoice_IsPresent(ctrl->voice_id) == 1) {
        return;
    }

    ctrl->voice_id = -1;

    target_idx = list_ctrl->scroll_idx + list_ctrl->cursor_idx;
    slot_idx = g_egcombat_render_targets.entries[target_idx].slot_index;
    parity = g_egcore_party_status.parity & 1U;
    cost = (s32)g_eganim_texture_bank[slot_idx].cost_22;
    g_egcore_party_status.scores[parity] -= cost;

    EgEquip_SetSecondaryCrestFlag(slot_idx);
    EgCombat_CollectVisibleRenderTargets();

    cursor_idx = list_ctrl->cursor_idx;
    if (g_egcombat_render_targets.count < cursor_idx + EGMENU_W8_VISIBLE_ROWS && cursor_idx > 0) {
        list_ctrl->cursor_idx = cursor_idx - 1;
    }

    list_ctrl->refresh_needed = 1;
    preview_node->trigger_flag = 1;
    ctrl->callback = EgMenu_DismissTargetPreviewArrows;
}

void EgMenu_InitTargetPreviewArrows(EgMenuW8TargetPreviewCtrl *ctrl) {
    if (ctrl->list_ctrl->layout->closed_flag == 1) {
        return;
    }

    ctrl->nodes[0] = EgMenu_CreateSpriteNode(
        &g_egmenu_w8_cursor_sprite_styles[0].header,
        g_egmenu_w8_cursor_sprite_styles[0].uv_data,
        0x17C0,
        0x1900,
        0x7F,
        0x00808080U,
        0x00F42C00);

    ctrl->nodes[1] = EgMenu_CreateSpriteNode(
        &g_egmenu_w8_cursor_sprite_styles[3].header,
        g_egmenu_w8_cursor_sprite_styles[3].uv_data,
        0x1960,
        0x1920,
        0x7F,
        0x00808080U,
        0x00F42C00);

    ctrl->nodes[2] = EgMenu_CreateSpriteNode(
        &g_egmenu_w8_cursor_sprite_styles[1].header,
        g_egmenu_w8_cursor_sprite_styles[1].uv_data,
        0x1E00,
        0x1900,
        0x7F,
        0x00808080U,
        0x00F42C00);

    ctrl->nodes[3] = EgMenu_CreateSpriteNode(
        &g_egmenu_w8_cursor_sprite_styles[4].header,
        g_egmenu_w8_cursor_sprite_styles[4].uv_data,
        0x1FA0,
        0x1920,
        0x7F,
        0x00808080U,
        0x00F42C00);

    ctrl->callback = EgCombat_UpdateTargetPreviewInput;
}
