#ifndef EG_MENU_PANEL_CLOSE_WAIT_H
#define EG_MENU_PANEL_CLOSE_WAIT_H

#include "common.h"

typedef struct EgMenuW13BoxRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgMenuW13BoxRect;

_Static_assert(sizeof(EgMenuW13BoxRect) == 0x10U, "EgMenuW13BoxRect size");

typedef struct EgMenuW13PanelLayout {
    void (*callback)(struct EgMenuW13PanelLayout *layout);
    u8 reserved_04[4];
    u8 slot_kind;
    s8 active_flag;
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[4];
    EgMenuW13BoxRect cur_rect;
    EgMenuW13BoxRect target_rect;
    u32 color_a;
    u32 color_b;
    u32 color_c;
    s32 priority;
    s32 state;
} EgMenuW13PanelLayout;

typedef struct EgMenuW13DetailPanel {
    void (*callback)(struct EgMenuW13DetailPanel *panel);
    u8 reserved_04[4];
    u8 slot_kind;
    s8 active_flag;
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[4];
    EgMenuW13PanelLayout *layout;
    u8 reserved_14[0x2C];
    s32 item_id;
    s32 reserved_44;
    s32 refresh_flag;
} EgMenuW13DetailPanel;

typedef struct EgMenuW13BatchSubNode {
    u8 reserved_00[0x4C];
    s32 close_flag;
} EgMenuW13BatchSubNode;

_Static_assert(sizeof(EgMenuW13BatchSubNode) == 0x50U, "EgMenuW13BatchSubNode size");

typedef struct EgMenuW13BatchPassNode {
    void (*callback)(struct EgMenuW13BatchPassNode *node);
    u8 reserved_04[4];
    u8 slot_kind;
    s8 active_flag;
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[4];
    EgMenuW13PanelLayout *layout;
    u8 reserved_14[8];
    EgMenuW13BatchSubNode *sub_nodes[32];
    s32 reserved_9c;
    s32 col_idx;
    s32 row_idx;
    s32 close_flag_a8;
} EgMenuW13BatchPassNode;

typedef struct EgMenuW13StatusPanel {
    u8 reserved_00[0x09];
    s8 active_flag;
    u8 reserved_0a[0x26];
    s32 slot_mode;
} EgMenuW13StatusPanel;

_Static_assert(sizeof(EgMenuW13StatusPanel) == 0x34U, "EgMenuW13StatusPanel size");

typedef struct EgMenuW13PreviewSummary {
    u8 reserved_00[0x09];
    s8 active_flag;
    u8 reserved_0a[0x32];
    s32 refresh_flag;
} EgMenuW13PreviewSummary;

_Static_assert(sizeof(EgMenuW13PreviewSummary) == 0x40U, "EgMenuW13PreviewSummary size");

typedef struct EgMenuW13EquipMenuState {
    void (*callback)(struct EgMenuW13EquipMenuState *menu);
    u8 reserved_04[0x0C];
    EgMenuW13StatusPanel *status_panel;
    EgMenuW13PreviewSummary *preview_summary;
    EgMenuW13BatchPassNode *item_grid;
    EgMenuW13DetailPanel *detail_panel;
    u8 reserved_20[0x28];
    s32 close_done;
} EgMenuW13EquipMenuState;

typedef struct EgMenuW13TargetListCtrl {
    void (*callback)(struct EgMenuW13TargetListCtrl *ctrl);
    u8 reserved_04[4];
    u8 slot_kind;
    s8 active_flag;
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[4];
    EgMenuW13PanelLayout *layout;
} EgMenuW13TargetListCtrl;

typedef struct EgMenuW13EffectPanel {
    void (*callback)(struct EgMenuW13EffectPanel *panel);
    u8 reserved_04[4];
    u8 slot_kind;
    s8 active_flag;
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[4];
    EgMenuW13PanelLayout *layout;
} EgMenuW13EffectPanel;

typedef struct EgMenuW13CurrencyPanel {
    void (*callback)(struct EgMenuW13CurrencyPanel *panel);
    u8 reserved_04[4];
    u8 slot_kind;
    s8 active_flag;
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[4];
    EgMenuW13PanelLayout *layout;
} EgMenuW13CurrencyPanel;

typedef struct EgMenuW13TargetPreviewCtrl {
    void (*callback)(struct EgMenuW13TargetPreviewCtrl *ctrl);
    u8 reserved_04[0x0C];
    EgMenuW13CurrencyPanel *currency_panel;
    u8 reserved_14[0x14];
    EgMenuW13TargetListCtrl *list_ctrl;
    u8 reserved_2c[0x1C];
    s32 close_done;
} EgMenuW13TargetPreviewCtrl;

typedef struct EgMenuW13PromptTask {
    void (*callback)(struct EgMenuW13PromptTask *prompt);
    u8 reserved_04[0x48];
    s32 voice_id;
} EgMenuW13PromptTask;

typedef union EgMenuW13ScriptStream {
    u32 words[4];
    struct {
        void *script_data;
        void *cursor;
    } ptrs;
} EgMenuW13ScriptStream;

typedef struct EgMenuW13TitleOverlay {
    u32 words[0x1B];
} EgMenuW13TitleOverlay;

_Static_assert(sizeof(EgMenuW13TitleOverlay) == 0x6CU, "EgMenuW13TitleOverlay size");

/* Existing canonical globals */
extern EgMenuW13TitleOverlay g_egcombat_title_overlay;

/* External callees and callback targets */
extern void EgCombat_InitFadeTask(EgMenuW13PanelLayout *layout);
extern void EgCombat_CancelEffectTaskE(EgMenuW13DetailPanel *panel);
extern void EgCombat_HandleDialogInput(EgMenuW13EquipMenuState *menu);
extern void EgCombat_HandleItemGridInput(EgMenuW13EquipMenuState *menu);
extern void atof(s32 sound_id);
extern void EgCombat_UpdatePromptChannel7A(EgMenuW13PromptTask *prompt);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern void EgCombat_PopulateBatchPassHandles(EgMenuW13BatchPassNode *node);
extern void EgMenu_RebuildActorEquipSlots(s32 player_idx, s32 slot_count);

/* Lifted Wave 13 functions */
void EgMenu_StepOpenBoxPanel(EgMenuW13PanelLayout *layout);
void EgMenu_StepDetailPanelClose(EgMenuW13DetailPanel *panel);
void EgMenu_WaitItemGridCloseForDialog(EgMenuW13EquipMenuState *menu);
void EgMenu_WaitItemGridOpen(EgMenuW13EquipMenuState *menu);
void EgMenu_StartPromptChannel79(EgMenuW13PromptTask *prompt);
void EgMenu_InitActionTimeline(EgMenuW13ScriptStream *stream, void *script_data);
void EgMenu_ResetBatchPassSubNodes(EgMenuW13BatchPassNode *node);
void EgMenu_CancelTargetListPanel(EgMenuW13TargetListCtrl *ctrl);
void EgMenu_CancelEffectPreviewPanel(EgMenuW13EffectPanel *panel);
void EgMenu_WaitEquipDialogClose(EgMenuW13EquipMenuState *menu);
void EgMenu_WaitTargetPreviewClose(EgMenuW13TargetPreviewCtrl *ctrl);
void EgMenu_ClearTitleOverlay(void);
void EgMenu_RebuildPlayer0FullEquipSlots(void);
void EgMenu_RebuildPlayer1FullEquipSlots(void);
void EgMenu_RebuildPlayer0BaseEquipSlots(void);
void EgMenu_RebuildPlayer1BaseEquipSlots(void);
void EgMenu_NoopTimelineHandlerA(void);
void EgMenu_NoopTimelineHandlerB(void);

#endif /* EG_MENU_PANEL_CLOSE_WAIT_H */
