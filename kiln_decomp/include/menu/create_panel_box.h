#ifndef EG_MENU_CREATE_PANEL_BOX_H
#define EG_MENU_CREATE_PANEL_BOX_H

#include "common.h"
#include <string.h>

typedef struct EgMenuW12BoxRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgMenuW12BoxRect;

_Static_assert(sizeof(EgMenuW12BoxRect) == 0x10U, "EgMenuW12BoxRect size");

typedef struct EgMenuW12BoxSpec {
    EgMenuW12BoxRect rect;
    u32 color_a;
    u32 color_b;
    u32 color_c;
    s32 priority;
} EgMenuW12BoxSpec;

_Static_assert(sizeof(EgMenuW12BoxSpec) == 0x20U, "EgMenuW12BoxSpec size");

typedef struct EgMenuW12PanelLayout {
    void (*callback)(struct EgMenuW12PanelLayout *layout);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09[2];
    u8 tint_alpha;
    u8 reserved_0c[4];
    EgMenuW12BoxRect cur_rect;
    EgMenuW12BoxRect target_rect;
    u32 color_a;
    u32 color_b;
    u32 color_c;
    s32 priority;
    s32 state;
} EgMenuW12PanelLayout;

typedef struct EgMenuW12RenderNode {
    void (*callback)(struct EgMenuW12RenderNode *node);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09;
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[4];
    union {
        struct {
            s32 x;
            s32 y;
            const char *text;
            s32 priority;
            s32 alpha;
            s32 flags;
        } text;
        struct {
            s32 x;
            s32 y;
            s32 digits;
            s32 zero_pad;
            s32 value;
            s32 alpha;
            u32 color;
            s32 priority;
        } num;
    } data;
} EgMenuW12RenderNode;

typedef struct EgMenuW12BatchSubNode {
    u8 reserved_00[0x0B];
    u8 tint_alpha;
    u8 reserved_0c[0x2C];
    s32 selected;
    u8 reserved_3c[0x10];
    s32 close_flag;
} EgMenuW12BatchSubNode;

typedef struct EgMenuW12BatchPassNode {
    void (*callback)(struct EgMenuW12BatchPassNode *node);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09[2];
    u8 tint_alpha;
    u8 reserved_0c[4];
    EgMenuW12PanelLayout *layout;
    u8 reserved_14[8];
    EgMenuW12BatchSubNode *sub_nodes[32];
    s32 reserved_9c;
    s32 col_idx;
    s32 row_idx;
    s32 close_flag;
} EgMenuW12BatchPassNode;

typedef struct EgMenuW12CurrencyPanel {
    void (*callback)(struct EgMenuW12CurrencyPanel *panel);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09[7];
    EgMenuW12PanelLayout *layout;
    EgMenuW12RenderNode *category_node;
    EgMenuW12RenderNode *label_node;
    EgMenuW12RenderNode *value_node;
    s32 category_idx;
    s32 close_flag;
} EgMenuW12CurrencyPanel;

typedef struct EgMenuW12DetailPanel {
    void (*callback)(struct EgMenuW12DetailPanel *panel);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09[7];
    EgMenuW12PanelLayout *layout;
    u8 reserved_14[0x2C];
    s32 item_id;
    s32 reserved_44;
    s32 refresh_flag;
} EgMenuW12DetailPanel;

typedef struct EgMenuW12AuxPanel {
    void (*callback)(struct EgMenuW12AuxPanel *panel);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09[7];
    EgMenuW12PanelLayout *layout;
    u8 reserved_14[0x84];
    s32 item_a_id;
    s32 item_b_id;
    s32 refresh_flag;
} EgMenuW12AuxPanel;

typedef struct EgMenuW12TargetListCtrl {
    void (*callback)(struct EgMenuW12TargetListCtrl *ctrl);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09[7];
    EgMenuW12PanelLayout *layout;
    u8 reserved_14[0x5C];
    s32 list_mode_70;
    s32 scroll_idx;
    s32 list_offset_78;
    s32 cursor_idx;
    s32 list_count_80;
    s32 refresh_needed;
    s32 list_state_88;
} EgMenuW12TargetListCtrl;

typedef struct EgMenuW12EffectPanel {
    void (*callback)(struct EgMenuW12EffectPanel *panel);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09[7];
    EgMenuW12PanelLayout *layout;
    EgMenuW12RenderNode *child_node;
    s32 close_flag;
} EgMenuW12EffectPanel;

typedef struct EgMenuW12StatusPanel {
    u8 reserved_00[0x30];
    s32 slot_mode;
} EgMenuW12StatusPanel;

typedef struct EgMenuW12EquipMenuState {
    void (*callback)(struct EgMenuW12EquipMenuState *menu);
    u8 reserved_04[0x10];
    EgMenuW12StatusPanel *status_panel;
    void *preview_summary;
    EgMenuW12BatchPassNode *item_grid;
    EgMenuW12DetailPanel *detail_panel;
    EgMenuW12AuxPanel *aux_panel;
    u8 reserved_28[0x24];
    s32 voice_id;
    s32 render_slot;
    s32 equip_substate_54;
    s32 close_stage;
} EgMenuW12EquipMenuState;

typedef struct EgMenuW12PreviewNode {
    u8 reserved_00[0x09];
    s8 active_flag;
    u8 reserved_0a[0x12];
} EgMenuW12PreviewNode;

typedef struct EgMenuW12TargetPreviewCtrl {
    void (*callback)(struct EgMenuW12TargetPreviewCtrl *ctrl);
    u8 reserved_04[0x0C];
    EgMenuW12CurrencyPanel *currency_panel;
    u8 reserved_14[0x14];
    EgMenuW12TargetListCtrl *list_ctrl;
    EgMenuW12PreviewNode *preview_node;
    EgMenuW12RenderNode *nodes[4];
    s32 reserved_40;
    s32 category_idx;
    s32 close_done;
    s32 voice_id;
} EgMenuW12TargetPreviewCtrl;

typedef struct EgMenuW12TextBoxState {
    u8 state;
    u8 text_alpha;
    s16 pos_x;
    s16 pos_y;
    s16 target_width;
    s16 cur_width;
    u8 target_height;
    u8 cur_height;
    const char *text;
} EgMenuW12TextBoxState;

typedef struct EgMenuW12PartyStatus {
    u32 parity;
    u8 reserved_04[0x70];
    s32 scores[2];
} EgMenuW12PartyStatus;

_Static_assert(sizeof(EgMenuW12PartyStatus) == 0x7CU, "EgMenuW12PartyStatus size");

typedef struct EgMenuW12SpawnPos {
    u8 reserved_00[0x10C];
    f32 fade_val;
    u8 reserved_110[0x2F];
    u8 active_flag;
} EgMenuW12SpawnPos;

_Static_assert(sizeof(EgMenuW12SpawnPos) == 0x140U, "EgMenuW12SpawnPos size");

typedef struct EgMenuW12OverlayConfig {
    u32 active_mask;
} EgMenuW12OverlayConfig;

_Static_assert(sizeof(EgMenuW12OverlayConfig) == 0x04U, "EgMenuW12OverlayConfig size");

struct EgPoolSlotBeta;

/* Existing canonical globals */
extern EgMenuW12PartyStatus g_egcore_party_status;
extern u32 g_egcore_gif_buffers[4];
extern u32 g_egcore_gif_buffer_index;
extern u32 g_egcore_gif_cursor;
extern EgMenuW12SpawnPos g_egfield_spawn_pos;
extern EgMenuW12OverlayConfig g_egscript_overlay_config;
extern s32 g_egfield_warp_sound_handle;

/* New Wave 12 globals */
extern const EgMenuW12BoxSpec g_egmenu_w12_currency_box_spec;
extern const EgMenuW12BoxSpec g_egmenu_w12_detail_panel_box_spec;
extern const EgMenuW12BoxSpec g_egmenu_w12_aux_panel_box_spec;
extern const EgMenuW12BoxSpec g_egmenu_w12_target_list_box_spec;
extern const EgMenuW12BoxSpec g_egmenu_w12_effect_panel_box_spec;

/* External callees and callback targets */
extern void EgCombat_InitFadeTask(EgMenuW12PanelLayout *layout);
extern struct EgPoolSlotBeta *PoolBeta_AllocSlot(void);
extern s32 ActiveVoice_IsPresent(s32 target_id);
extern void *EgCombat_AllocTargetHudNode(s32 owner_id);
extern EgMenuW12BatchPassNode *EgCombat_AllocBatchPassNode(void);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void EgRender_AssignObjectSlots(void *render_host);
extern void EgCombat_PopulateBatchPassHandles(EgMenuW12BatchPassNode *node);
extern s32 EgCombat_UpdateAllRenderSlots(s32 param);
extern void EgMenu_RebuildPlayer0FullEquipSlots(void);
extern void EgAnim_RecalcPartyEquipStats(void);
extern void EgScript_TriggerSideCompletion(void);
extern const char *StringTable_GetEntry(s32 category, s32 string_index);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 sfx_id, s32 param_a, s32 param_b, s32 volume, s32 pan);

extern void EgCombat_CancelEffectTaskD(EgMenuW12BatchPassNode *node);
extern void EgCombat_CancelEffectTaskB(EgMenuW12CurrencyPanel *panel);
extern void EgMenu_StepOpenBoxPanel(EgMenuW12PanelLayout *layout);
extern void EgCombat_InitEquipStatCompare(EgMenuW12AuxPanel *panel);
extern void EgCombat_InitWindowPanelNodes(EgMenuW12TargetListCtrl *ctrl);
extern void EgMenu_WaitItemGridOpen(EgMenuW12EquipMenuState *menu);
extern void EgCombat_AttachEffectUpdaterA(EgMenuW12DetailPanel *panel);
extern void EgMenu_InitCurrencyBox(EgMenuW12CurrencyPanel *panel);
extern void EgMenu_InitTargetPreviewArrows(EgMenuW12TargetPreviewCtrl *ctrl);
extern void EgMenu_ConfirmEquipMenuClose(EgMenuW12EquipMenuState *menu);
extern void EgCombat_AttachEffectUpdaterB(EgMenuW12EffectPanel *panel);
extern void EgMenu_CancelEffectPreviewPanel(EgMenuW12EffectPanel *panel);
extern void EgCombat_UpdateTargetPreviewInput(EgMenuW12TargetPreviewCtrl *ctrl);

static inline EgMenuW12PanelLayout *egmenu_w12_alloc_panel_layout(void) {
    return (EgMenuW12PanelLayout *)(void *)PoolBeta_AllocSlot();
}

static inline EgMenuW12RenderNode *egmenu_w12_alloc_render_node(void) {
    return (EgMenuW12RenderNode *)(void *)PoolBeta_AllocSlot();
}

static inline EgMenuW12AuxPanel *egmenu_w12_alloc_aux_panel(void) {
    return (EgMenuW12AuxPanel *)(void *)PoolBeta_AllocSlot();
}

static inline EgMenuW12TargetListCtrl *egmenu_w12_alloc_target_list_ctrl(void) {
    return (EgMenuW12TargetListCtrl *)(void *)PoolBeta_AllocSlot();
}

static inline EgMenuW12DetailPanel *egmenu_w12_alloc_detail_panel(void) {
    return (EgMenuW12DetailPanel *)(void *)PoolBeta_AllocSlot();
}

static inline EgMenuW12CurrencyPanel *egmenu_w12_alloc_currency_panel(void) {
    return (EgMenuW12CurrencyPanel *)(void *)PoolBeta_AllocSlot();
}

static inline EgMenuW12EffectPanel *egmenu_w12_alloc_effect_panel(void) {
    return (EgMenuW12EffectPanel *)(void *)PoolBeta_AllocSlot();
}

static inline void egmenu_w12_copy_box_rect(EgMenuW12BoxRect *dst, const EgMenuW12BoxRect *src) {
    memcpy(dst, src, sizeof(EgMenuW12BoxRect));
}

static inline void egmenu_w12_assign_spawn_slots(void) {
    EgRender_AssignObjectSlots((void *)&g_egfield_spawn_pos);
}

/* Lifted Wave 12 functions */
void EgMenu_UpdateBatchPassNodes(EgMenuW12BatchPassNode *node);
void EgMenu_StepCurrencyBox(EgMenuW12CurrencyPanel *panel);
EgMenuW12PanelLayout *EgMenu_CreateBoxAnimNode(const EgMenuW12BoxRect *rect, u32 color_a, u32 color_b, u32 color_c, s32 priority);
void EgMenu_OpenBoxPanel(EgMenuW12PanelLayout *layout);
EgMenuW12RenderNode *EgMenu_CreateTextNode(s32 x, s32 y, const char *text, s32 alpha, s32 priority, s32 flags);
EgMenuW12AuxPanel *EgMenu_CreateAuxPanel(s32 item_id, s32 equip_item_id);
EgMenuW12TargetListCtrl *EgMenu_CreateWindowPanelNode(void);
void EgMenu_StartItemGridAfterVoice(EgMenuW12EquipMenuState *menu);
EgMenuW12DetailPanel *EgMenu_CreateDetailPanel(s32 item_id);
EgMenuW12CurrencyPanel *EgMenu_CreateCurrencyBox(s32 category_idx);
void EgMenu_DrawScreenFadeOverlay(s32 alpha);
void EgMenu_OpenTargetPreviewArrows(EgMenuW12TargetPreviewCtrl *ctrl);
void EgMenu_StepEquipCloseFade(EgMenuW12EquipMenuState *menu);
EgMenuW12EffectPanel *EgMenu_CreateEffectPreviewPanel(void);
void EgMenu_StepBatchPassSetup(EgMenuW12BatchPassNode *node);
void EgMenu_StartEquipCloseFade(EgMenuW12EquipMenuState *menu);
void EgMenu_CloseTargetPreviewArrows(EgMenuW12TargetPreviewCtrl *ctrl);
void EgMenu_InitEmptyTextBox(EgMenuW12TextBoxState *box);
void EgMenu_UpdateEffectPreviewPanel(EgMenuW12EffectPanel *panel);
void EgMenu_DismissTargetPreviewArrows(EgMenuW12TargetPreviewCtrl *ctrl);

#endif /* EG_MENU_CREATE_PANEL_BOX_H */
