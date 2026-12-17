#ifndef EG_MENU_BOX_CONFIRM_ARROWS_H
#define EG_MENU_BOX_CONFIRM_ARROWS_H

#include "common.h"

#define EGMENU_W8_VISIBLE_ROWS 10

typedef struct EgMenuW8SpriteStyle {
    u64 header;
    u8 uv_data[24];
} EgMenuW8SpriteStyle;

typedef struct EgMenuW8CategoryLabel {
    char text[20];
    s8 char_count;
} EgMenuW8CategoryLabel;

_Static_assert(sizeof(EgMenuW8SpriteStyle) == 0x20U, "sprite style size");
_Static_assert(sizeof(EgMenuW8CategoryLabel) == 21U, "category label size");

typedef struct EgMenuW8RenderNode {
    void *callback;
    u8 reserved_04[6];
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[0x20];
    s32 header_trigger_2c;
} EgMenuW8RenderNode;

typedef struct EgMenuW8PreviewNode {
    u8 reserved_00[0x18];
    s32 trigger_flag;
} EgMenuW8PreviewNode;

typedef struct EgMenuW8PanelLayout {
    u8 reserved_00[0x20];
    s32 base_x;
    s32 base_y;
    s32 width;
    u8 reserved_2c[0x10];
    s32 priority;
    s32 closed_flag;
} EgMenuW8PanelLayout;

typedef struct EgMenuW8PanelHolder {
    u8 reserved_00[0x10];
    EgMenuW8PanelLayout *layout;
} EgMenuW8PanelHolder;

typedef struct EgMenuW8CurrencyPanel {
    void (*callback)(struct EgMenuW8CurrencyPanel *panel);
    u8 reserved_04[0x0C];
    EgMenuW8PanelLayout *layout;
    EgMenuW8RenderNode *category_node;
    EgMenuW8RenderNode *label_node;
    EgMenuW8RenderNode *value_node;
    s32 category_idx;
    s32 close_flag;
} EgMenuW8CurrencyPanel;

typedef struct EgMenuW8DetailValuePanel {
    void (*callback)(struct EgMenuW8DetailValuePanel *panel);
    u8 reserved_04[0x0C];
    EgMenuW8PanelLayout *layout;
    EgMenuW8RenderNode *title_node;
    EgMenuW8RenderNode *val_a_node;
    EgMenuW8RenderNode *unit_node;
    EgMenuW8RenderNode *val_b_node;
    s32 reserved_24;
    const char *title_text;
    s32 value_a;
    s32 value_b;
    u8 reserved_34[0x0C];
} EgMenuW8DetailValuePanel;

typedef struct EgMenuW8StatusPanel {
    u8 reserved_00[0x30];
    s32 slot_mode;
} EgMenuW8StatusPanel;

typedef struct EgMenuW8AuxPanel {
    u8 reserved_00[0xA0];
    s32 refresh_flag;
} EgMenuW8AuxPanel;

typedef struct EgMenuW8DetailPanel {
    u8 reserved_00[0x10];
    EgMenuW8PanelLayout *layout;
    EgMenuW8RenderNode *bg_node;
    EgMenuW8RenderNode *title_node;
    EgMenuW8RenderNode *desc_node;
    EgMenuW8RenderNode *sub_node;
    EgMenuW8RenderNode *extra_nodes[3];
    EgMenuW8RenderNode *border_node;
    EgMenuW8RenderNode *header_node_a;
    EgMenuW8RenderNode *header_node_b;
    u8 reserved_3c[0x0C];
    s32 refresh_flag;
} EgMenuW8DetailPanel;

typedef struct EgMenuW8EquipMenuState {
    void (*callback)(struct EgMenuW8EquipMenuState *menu);
    u8 reserved_04[0x10];
    EgMenuW8StatusPanel *status_panel;
    void *preview_summary;
    void *item_grid;
    EgMenuW8DetailPanel *detail_panel;
    EgMenuW8AuxPanel *aux_panel;
    u8 reserved_28[0x24];
    s32 voice_id;
    s32 render_slot;
} EgMenuW8EquipMenuState;

typedef struct EgMenuW8DialogCtrl {
    void (*callback)(struct EgMenuW8DialogCtrl *ctrl);
    u8 reserved_04[0x0C];
    EgMenuW8PanelHolder *panel_a;
    EgMenuW8PanelHolder *panel_b;
    u8 reserved_18[0x18];
    EgMenuW8RenderNode *arrow_nodes[4];
    u8 reserved_40[0x0C];
    s32 voice_id;
} EgMenuW8DialogCtrl;

typedef struct EgMenuW8TargetListCtrl {
    u8 reserved_00[0x10];
    EgMenuW8PanelLayout *layout;
    u8 reserved_14[0x5C];
    s32 scroll_idx;
    s32 reserved_74;
    s32 cursor_idx;
    s32 reserved_7c;
    s32 refresh_needed;
} EgMenuW8TargetListCtrl;

typedef struct EgMenuW8TargetPreviewCtrl {
    void (*callback)(struct EgMenuW8TargetPreviewCtrl *ctrl);
    u8 reserved_04[0x24];
    EgMenuW8TargetListCtrl *list_ctrl;
    EgMenuW8PreviewNode *preview_node;
    EgMenuW8RenderNode *nodes[4];
    u8 reserved_40[0x0C];
    s32 voice_id;
} EgMenuW8TargetPreviewCtrl;

typedef struct EgMenuW8PartyStatus {
    u32 parity;
    u8 reserved_04[0x70];
    s32 scores[2];
} EgMenuW8PartyStatus;

typedef struct EgMenuW8RenderTargetEntry {
    s16 *actor_id_ptr;
    const char *name_ptr;
    s32 slot_index;
    s32 sort_depth;
    u32 flags;
} EgMenuW8RenderTargetEntry;

typedef struct EgMenuW8RenderTargetList {
    EgMenuW8RenderTargetEntry entries[128];
    s32 count;
} EgMenuW8RenderTargetList;

typedef struct EgMenuW8ItemDesc {
    u8 reserved_00[0x22];
    s16 cost_22;
    u8 reserved_24[0x0C];
} EgMenuW8ItemDesc;

_Static_assert(sizeof(EgMenuW8ItemDesc) == 0x30U, "item desc size");

extern s32 g_egcombat_font_char_width;
extern EgMenuW8PartyStatus g_egcore_party_status;
extern EgMenuW8RenderTargetList g_egcombat_render_targets;
extern EgMenuW8ItemDesc *g_eganim_texture_bank;

extern EgMenuW8SpriteStyle g_egmenu_w8_cursor_sprite_styles[5];
extern EgMenuW8CategoryLabel g_egmenu_w8_status_category_labels[7];
extern const char g_egmenu_w8_currency_label[16];
extern const char g_egmenu_w8_unit_label[8];

extern EgMenuW8RenderNode *EgMenu_CreateTextNode(s32 x, s32 y, const char *text, s32 alpha, s32 priority, s32 flags);
extern EgMenuW8RenderNode *EgMenu_CreateNumberNode(s32 x, s32 y, s32 value, s32 digits, s32 zero_pad, s32 alpha, u32 color, s32 priority);
extern EgMenuW8RenderNode *EgMenu_CreateSpriteNode(const void *tex_a, const void *tex_b, s32 x, s32 y, s32 priority, u32 color, s32 alpha);
extern s32 ActiveVoice_IsPresent(s32 target_id);
extern void EgEquip_SetSecondaryCrestFlag(s32 flag_index);
extern void EgCombat_CollectVisibleRenderTargets(void);

extern void EgMenu_StepCurrencyBox(EgMenuW8CurrencyPanel *panel);
extern void EgMenu_StepDetailValueBox(EgMenuW8DetailValuePanel *panel);
extern void EgMenu_CommitEquipSelection(EgMenuW8EquipMenuState *menu);
extern void EgCombat_HandleDialogInput(EgMenuW8DialogCtrl *ctrl);
extern void EgMenu_DismissTargetPreviewArrows(EgMenuW8TargetPreviewCtrl *ctrl);
extern void EgCombat_UpdateTargetPreviewInput(EgMenuW8TargetPreviewCtrl *ctrl);

void EgMenu_InitCurrencyBox(EgMenuW8CurrencyPanel *panel);
void EgMenu_InitDetailValueBox(EgMenuW8DetailValuePanel *panel);
void EgMenu_ConfirmEquipMenuClose(EgMenuW8EquipMenuState *menu);
void EgMenu_InitDialogArrows(EgMenuW8DialogCtrl *ctrl);
void EgMenu_ConfirmTargetConsume(EgMenuW8TargetPreviewCtrl *ctrl);
void EgMenu_InitTargetPreviewArrows(EgMenuW8TargetPreviewCtrl *ctrl);

#endif /* EG_MENU_BOX_CONFIRM_ARROWS_H */
