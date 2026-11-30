#include "menu/panel_close_wait.h"

void EgMenu_StepOpenBoxPanel(EgMenuW13PanelLayout *layout) {
    s32 cur_h = layout->cur_rect.h;
    s32 target_h = layout->target_rect.h;

    if (cur_h < target_h) {
        if ((s32)((u32)target_h - (u32)cur_h) < 0x14) {
            layout->cur_rect.h = target_h;
        } else {
            layout->cur_rect.h = cur_h + 0x14;
        }
        return;
    }

    layout->callback = NULL;
    layout->state = 2;
}

void EgMenu_StepDetailPanelClose(EgMenuW13DetailPanel *panel) {
    if (panel->refresh_flag == 0) {
        return;
    }

    EgCombat_InitFadeTask(panel->layout);
    panel->callback = EgCombat_CancelEffectTaskE;
}

void EgMenu_WaitItemGridCloseForDialog(EgMenuW13EquipMenuState *menu) {
    if (menu->item_grid->active_flag == 1) {
        return;
    }
    if (menu->detail_panel->active_flag == 1) {
        return;
    }

    menu->preview_summary->refresh_flag = 0;
    menu->callback = EgCombat_HandleDialogInput;
}

void EgMenu_WaitItemGridOpen(EgMenuW13EquipMenuState *menu) {
    if (menu->item_grid->layout->state == 1) {
        return;
    }
    if (menu->detail_panel->layout->state == 1) {
        return;
    }

    menu->callback = EgCombat_HandleItemGridInput;
}

void EgMenu_StartPromptChannel79(EgMenuW13PromptTask *prompt) {
    prompt->voice_id = 0x79;
    atof(0x79);
    prompt->callback = EgCombat_UpdatePromptChannel7A;
}

void EgMenu_InitActionTimeline(EgMenuW13ScriptStream *stream, void *script_data) {
    Memory_ZeroWords(stream->words, 4U);
    stream->ptrs.script_data = script_data;
    stream->ptrs.cursor = script_data;
}

void EgMenu_ResetBatchPassSubNodes(EgMenuW13BatchPassNode *node) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (node->sub_nodes[i] != NULL) {
            node->sub_nodes[i]->close_flag = 1;
            node->sub_nodes[i] = NULL;
        }
    }

    EgCombat_PopulateBatchPassHandles(node);
}

void EgMenu_CancelTargetListPanel(EgMenuW13TargetListCtrl *ctrl) {
    EgMenuW13PanelLayout *layout = ctrl->layout;

    if (layout->state == 3) {
        return;
    }

    if (layout != NULL) {
        layout->close_flag = 1U;
    }
    if (ctrl != NULL) {
        ctrl->close_flag = 1U;
    }
}

void EgMenu_CancelEffectPreviewPanel(EgMenuW13EffectPanel *panel) {
    EgMenuW13PanelLayout *layout = panel->layout;

    if (layout->state == 3) {
        return;
    }

    if (layout != NULL) {
        layout->close_flag = 1U;
    }
    if (panel != NULL) {
        panel->close_flag = 1U;
    }
}

void EgMenu_WaitEquipDialogClose(EgMenuW13EquipMenuState *menu) {
    if (menu->status_panel->active_flag == 1) {
        return;
    }
    if (menu->preview_summary->active_flag == 1) {
        return;
    }

    menu->close_done = 1;
    menu->callback = NULL;
}

void EgMenu_WaitTargetPreviewClose(EgMenuW13TargetPreviewCtrl *ctrl) {
    if (ctrl->list_ctrl->active_flag == 1) {
        return;
    }
    if (ctrl->currency_panel->active_flag == 1) {
        return;
    }

    ctrl->close_done = 1;
    ctrl->callback = NULL;
}

void EgMenu_ClearTitleOverlay(void) {
    Memory_ZeroWords(g_egcombat_title_overlay.words, 0x1BU);
}

void EgMenu_RebuildPlayer0FullEquipSlots(void) {
    EgMenu_RebuildActorEquipSlots(0, 11);
}

void EgMenu_RebuildPlayer1FullEquipSlots(void) {
    EgMenu_RebuildActorEquipSlots(1, 11);
}

void EgMenu_RebuildPlayer0BaseEquipSlots(void) {
    EgMenu_RebuildActorEquipSlots(0, 9);
}

void EgMenu_RebuildPlayer1BaseEquipSlots(void) {
    EgMenu_RebuildActorEquipSlots(1, 9);
}

void EgMenu_NoopTimelineHandlerA(void) {
}

void EgMenu_NoopTimelineHandlerB(void) {
}
