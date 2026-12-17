#ifndef EG_MENU_CREATE_NODE_DRAW_H
#define EG_MENU_CREATE_NODE_DRAW_H

#include "common.h"
#include <string.h>

#define EGMENU_W11_HUD_GLYPH_COUNT 64
#define EGMENU_W11_QUEUE_ROW_CAP 0x28
#define EGMENU_W11_QUEUE_BANK_ROWS 10

typedef struct EgMenuW11HudGlyphSpec {
    s16 dx;
    s16 dy;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgMenuW11HudGlyphSpec;

_Static_assert(sizeof(EgMenuW11HudGlyphSpec) == 0x14U, "EgMenuW11HudGlyphSpec size");

typedef struct EgMenuW11BoxOutlineSpec {
    s16 width;
    s16 height;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgMenuW11BoxOutlineSpec;

_Static_assert(sizeof(EgMenuW11BoxOutlineSpec) == 0x14U, "EgMenuW11BoxOutlineSpec size");

typedef struct EgMenuW11Vec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgMenuW11Vec4f;

_Static_assert(sizeof(EgMenuW11Vec4f) == 0x10U, "EgMenuW11Vec4f size");

typedef struct EgMenuW11PadInput {
    u8 dir[4];
    u8 btn_confirm;
    u8 btn_cross;
    u8 btn_square;
    u8 btn_cancel;
    u8 btn_l1;
    u8 btn_r1;
    u8 btn_l2;
    u8 btn_r2;
    u8 reserved_0c[4];
} EgMenuW11PadInput;

_Static_assert(sizeof(EgMenuW11PadInput) == 0x10U, "EgMenuW11PadInput size");

typedef struct EgMenuW11PartyEquipSlots {
    u8 category_slots[7];
    u8 equipped_sub_id;
} EgMenuW11PartyEquipSlots;

_Static_assert(sizeof(EgMenuW11PartyEquipSlots) == 8U, "EgMenuW11PartyEquipSlots size");

typedef struct EgMenuW11PartyStatus {
    u32 flags_00;
    u8 reserved_04[0x70];
    s32 scores[2];
    EgMenuW11PartyEquipSlots slots[2];
} EgMenuW11PartyStatus;

_Static_assert(sizeof(EgMenuW11PartyStatus) == 0x8CU, "EgMenuW11PartyStatus size");

typedef struct EgMenuW11InventoryEntry {
    u8 reserved_00[0x58];
    const u8 *label_text;
} EgMenuW11InventoryEntry;

typedef struct EgMenuW11InventoryBlock {
    EgMenuW11InventoryEntry *entries[2];
} EgMenuW11InventoryBlock;

typedef struct EgMenuW11TextBoxState {
    u8 state;
    u8 text_alpha;
    s16 pos_x;
    s16 pos_y;
    s16 target_width;
    s16 cur_width;
    u8 target_height;
    u8 cur_height;
    const u8 *text;
} EgMenuW11TextBoxState;

typedef struct EgMenuW11LoadMenuState {
    u8 reserved_000[0x391];
    u8 menu_state;
    u8 confirm_latch;
    u8 reserved_393[5];
    EgMenuW11TextBoxState primary_box;
    u8 reserved_3a8[0x130];
    EgMenuW11TextBoxState status_box;
    u8 reserved_4e8;
    u8 status_fade_flag;
    u8 confirm_flag;
} EgMenuW11LoadMenuState;

typedef struct EgMenuW11RenderNode {
    void (*callback)(struct EgMenuW11RenderNode *node);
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
            s32 digits;
            s32 zero_pad;
            s32 value;
            s32 alpha;
            u32 color;
            s32 priority;
        } num;
        struct {
            u64 tex0;
            u8 glyph_uv[20];
            s32 pos_x;
            s32 pos_y;
            s32 priority;
            u32 color;
            s32 alpha;
        } sprite;
        struct {
            u8 pad_10[8];
            const char *text_ptr;
            s32 pad_1c;
            s32 value;
        } view;
    } data;
} EgMenuW11RenderNode;

typedef struct EgMenuW11BodyVecNode {
    void (*callback)(struct EgMenuW11BodyVecNode *node);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09[7];
    s32 rect[4];
    EgMenuW11Vec4f vec_a;
    EgMenuW11Vec4f vec_b;
    f32 bounds[8];
    s32 active_state_60;
    s32 type_id;
} EgMenuW11BodyVecNode;

typedef struct EgMenuW11SlideTask {
    void (*callback)(struct EgMenuW11SlideTask *task);
    u8 reserved_04[6];
    u8 close_flag;
    u8 reserved_0b[5];
    EgMenuW11RenderNode *child_node;
    s32 base_x;
    s32 slide_dir;
    s32 base_y;
    s32 row_stride;
    s32 *row_idx_ptr;
    s32 anim_step;
    s32 close_request;
} EgMenuW11SlideTask;

typedef struct EgMenuW11PanelLayout {
    u8 reserved_00[0x0A];
    u8 closed_flag;
    u8 reserved_0b[0x15];
    s32 base_x;
    s32 base_y;
    s32 width;
    u8 reserved_2c[0x10];
    s32 priority;
    s32 state_flag;
} EgMenuW11PanelLayout;

typedef struct EgMenuW11TextBoxNode {
    u8 reserved_00[0x40];
    s32 close_flag_40;
} EgMenuW11TextBoxNode;

typedef struct EgMenuW11StatusPanel {
    u8 reserved_00[0x0B];
    u8 tint_alpha;
    u8 reserved_0c[0x24];
    s32 slot_mode;
} EgMenuW11StatusPanel;

typedef struct EgMenuW11PreviewSummary {
    u8 reserved_00[0x24];
    s32 item_id;
    s32 reserved_28;
    s32 item_param;
    s32 stat_val;
    s32 reserved_34;
    s32 active;
} EgMenuW11PreviewSummary;

typedef struct EgMenuW11GridSlotEntry {
    u8 reserved_00[0x30];
    s32 item_id;
    s32 item_param;
    s32 selected;
} EgMenuW11GridSlotEntry;

typedef struct EgMenuW11ItemGridPanel {
    u8 reserved_00[0x0B];
    u8 tint_alpha;
    u8 reserved_0c[0x10];
    EgMenuW11GridSlotEntry *slots[32];
    u32 reserved_9c;
    s32 col_idx;
    s32 row_idx;
} EgMenuW11ItemGridPanel;

typedef struct EgMenuW11DetailPanel {
    u8 reserved_00[0x10];
    EgMenuW11PanelLayout *layout;
} EgMenuW11DetailPanel;

typedef struct EgMenuW11AuxPanel {
    void (*callback)(struct EgMenuW11AuxPanel *panel);
    u8 reserved_04[0x0C];
    EgMenuW11PanelLayout *layout;
    EgMenuW11RenderNode *label_nodes[5];
    EgMenuW11RenderNode *extra_node_28;
    EgMenuW11RenderNode *extra_node_2c;
    EgMenuW11RenderNode *bar_nodes[7];
    EgMenuW11TextBoxNode *compare_nodes_a[5];
    EgMenuW11TextBoxNode *value_nodes_a[7];
    EgMenuW11TextBoxNode *value_nodes_b[7];
    u8 reserved_98[8];
    s32 refresh_flag;
} EgMenuW11AuxPanel;

typedef struct EgMenuW11EquipMenuState {
    void (*callback)(struct EgMenuW11EquipMenuState *menu);
    u8 reserved_04[0x10];
    EgMenuW11StatusPanel *status_panel;
    EgMenuW11PreviewSummary *preview_summary;
    EgMenuW11ItemGridPanel *item_grid;
    EgMenuW11DetailPanel *detail_panel;
    EgMenuW11AuxPanel *aux_panel;
    u8 reserved_28[8];
    EgMenuW11RenderNode *arrow_nodes[4];
    s32 slot_category;
    s32 menu_kind;
    s32 reserved_48;
    s32 voice_id;
    s32 selected_entry_idx;
} EgMenuW11EquipMenuState;

typedef struct EgMenuW11DetailValuePanel {
    void (*callback)(struct EgMenuW11DetailValuePanel *panel);
    u8 reserved_04[0x0C];
    EgMenuW11PanelLayout *layout;
    EgMenuW11RenderNode *title_node;
    EgMenuW11RenderNode *val_a_node;
    EgMenuW11RenderNode *unit_node;
    EgMenuW11RenderNode *val_b_node;
    s32 category_idx;
    const char *title_text;
    s32 value_a;
    s32 value_b;
    s32 reserved_34;
    s32 refresh_flag;
    s32 close_flag;
} EgMenuW11DetailValuePanel;

typedef struct EgMenuW11PreviewLayout {
    u8 reserved_00[0x34];
    f32 rot_step;
} EgMenuW11PreviewLayout;

typedef struct EgMenuW11PreviewNode {
    u8 reserved_00[0x14];
    EgMenuW11PreviewLayout *layout;
    s32 trigger_flag;
} EgMenuW11PreviewNode;

typedef struct EgMenuW11TargetPreviewCtrl {
    void (*callback)(struct EgMenuW11TargetPreviewCtrl *ctrl);
    u8 reserved_04[0x24];
    void *list_ctrl;
    EgMenuW11PreviewNode *preview_node;
    EgMenuW11RenderNode *nodes[4];
    u8 reserved_40[0x0C];
    s32 voice_id;
} EgMenuW11TargetPreviewCtrl;

typedef struct EgMenuW11RigPart {
    u8 raw[0x40];
} EgMenuW11RigPart;

_Static_assert(sizeof(EgMenuW11RigPart) == 0x40U, "EgMenuW11RigPart size");

typedef struct EgMenuW11QueueRow {
    u8 tags[EGMENU_W11_QUEUE_ROW_CAP];
    u8 entry_ids[EGMENU_W11_QUEUE_ROW_CAP];
    u32 buf_addrs[EGMENU_W11_QUEUE_ROW_CAP];
} EgMenuW11QueueRow;

_Static_assert(sizeof(EgMenuW11QueueRow) == 0xF0U, "EgMenuW11QueueRow size");

typedef struct EgMenuW11QueueBank {
    EgMenuW11QueueRow rows[EGMENU_W11_QUEUE_BANK_ROWS];
} EgMenuW11QueueBank;

_Static_assert(sizeof(EgMenuW11QueueBank) == 0x960U, "EgMenuW11QueueBank size");

struct EgPoolSlotBeta;
struct EgMenuFxEntity;
struct EgMenuFxEntityData;

/* Existing canonical globals */
extern u32 g_eganim_window_tint_word;
extern u64 g_egmenu_w7_hud_tex0_base;
extern EgMenuW11HudGlyphSpec g_egcombat_w6_hud_glyph_table[EGMENU_W11_HUD_GLYPH_COUNT];
extern EgMenuW11PartyStatus g_egcore_party_status;
extern EgMenuW11InventoryBlock g_egscript_inventory_blocks[1000];
extern EgMenuW11PadInput g_egcombat_color_slots;
extern s32 g_egfield_warp_sound_handle;
extern EgMenuW11RigPart g_egfield_player_rigs[10];
extern u8 g_egfield_spawn_pos[0x300];
extern EgMenuW11QueueBank g_egcombat_queue_banks[2];

/* External callees */
extern void EgBoot_SetGsTest(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void *EgCore_BeginGifTexPacket(const u64 *tex0_data);
extern void EgCore_EmitDmaBoxOutline(const EgMenuW11BoxOutlineSpec *box, s32 x, s32 y, s32 alpha, s32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern s32 ActiveVoice_IsPresent(s32 target_id);
extern void EgStage_ConfigureRenderBuffer(s32 mode_type, s32 item_id, s32 slot_mask);
extern s32 EgScript_GetOrSetSlotByte04(s32 slot_group, s32 item_id, s32 mode);
extern EgMenuW11DetailPanel *EgMenu_CreateDetailPanel(s32 item_id);
extern EgMenuW11AuxPanel *EgMenu_CreateAuxPanel(s32 item_id, s32 equip_item_id);
extern void EgCombat_InitEquipDetailPanel(EgMenuW11EquipMenuState *menu);
extern void EgMenu_CollectEquipInventory(s32 slot_category, s32 list_mode);
extern void EgMenu_ResetBatchPassSubNodes(EgMenuW11ItemGridPanel *grid);
extern s32 EgAi_UpdateSlotEntryCount(s32 encoded_id, s32 delta, s32 mode);
extern void EgCombat_HandleItemGridInput(EgMenuW11EquipMenuState *menu);
extern void EgCombat_InitFadeTask(EgMenuW11PanelLayout *layout);
extern void EgCombat_CancelEffectTaskC(EgMenuW11DetailValuePanel *panel);
extern void atof(s32 sound_id);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 sfx_id, s32 param_a, s32 param_b, s32 volume, s32 pan);
extern void EgCombat_UpdatePromptChannel6B(EgMenuW11TargetPreviewCtrl *ctrl);
extern void EgMenu_DismissTargetPreviewArrows(EgMenuW11TargetPreviewCtrl *ctrl);
extern struct EgPoolSlotBeta *PoolBeta_AllocSlot(void);
extern void EgCombat_StepAndWrapBodyVec(EgMenuW11BodyVecNode *node);
extern void EgCombat_CancelEffectTaskF(EgMenuW11AuxPanel *panel);
extern void EgMenu_CleanupTasksByActiveId(s32 target_active);
extern void EgMenu_ClearOwnerEffects(struct EgMenuFxEntity *query_entity, struct EgMenuFxEntityData *target_data);

static inline const EgMenuW11BoxOutlineSpec *egmenu_w11_glyph_as_box(const EgMenuW11HudGlyphSpec *glyph) {
    return (const EgMenuW11BoxOutlineSpec *)(const void *)glyph;
}

static inline EgMenuW11RenderNode *egmenu_w11_alloc_render_node(void) {
    return (EgMenuW11RenderNode *)(void *)PoolBeta_AllocSlot();
}

static inline EgMenuW11BodyVecNode *egmenu_w11_alloc_body_vec_node(void) {
    return (EgMenuW11BodyVecNode *)(void *)PoolBeta_AllocSlot();
}

static inline void egmenu_w11_copy_u64(u64 *dst, const void *src) {
    memcpy(dst, src, sizeof(u64));
}

static inline void egmenu_w11_copy_glyph_uv(u8 *dst, const void *src) {
    memcpy(dst, src, 20U);
}

static inline void egmenu_w11_copy_rect(s32 *dst, const s32 *src) {
    memcpy(dst, src, 16U);
}

static inline void egmenu_w11_copy_bounds(f32 *dst, const f32 *src) {
    memcpy(dst, src, 32U);
}

static inline void egmenu_w11_cleanup_rig_tasks(EgMenuW11RigPart *rig) {
    EgMenu_CleanupTasksByActiveId((s32)(uintptr_t)rig);
}

static inline void egmenu_w11_clear_rig_effects(EgMenuW11RigPart *rig) {
    EgMenu_ClearOwnerEffects((struct EgMenuFxEntity *)(void *)g_egfield_spawn_pos, (struct EgMenuFxEntityData *)(void *)rig);
}

static inline const char *egmenu_w11_entry_label(const EgMenuW11InventoryEntry *entry) {
    return (const char *)(const void *)entry->label_text;
}

/* Lifted Wave 11 functions */
void EgMenu_DrawWindowFrame(s32 x, s32 y, s32 width, s32 height);
void EgMenu_ConfirmEquipDetailSelect(EgMenuW11EquipMenuState *menu);
void EgMenu_StepAndDrawTextBox(EgMenuW11TextBoxState *box);
void EgMenu_FormatSignedInt(char *buf, s32 value, s32 width, s32 show_plus);
void EgMenu_CommitEquipSelection(EgMenuW11EquipMenuState *menu);
void EgMenu_StepDetailValueBox(EgMenuW11DetailValuePanel *panel);
void EgMenu_UpdateTargetPreviewActions(EgMenuW11TargetPreviewCtrl *ctrl);
EgMenuW11BodyVecNode *EgMenu_CreateBodyVecNode(s32 type_id, const s32 *rect, const f32 *bounds, const EgMenuW11Vec4f *vec_a, const EgMenuW11Vec4f *vec_b);
void EgMenu_CloseAuxPanel(EgMenuW11AuxPanel *panel);
void EgMenu_ResetPlayerRigEffects(void);
void EgMenu_StepSlideTask(EgMenuW11SlideTask *task);
EgMenuW11RenderNode *EgMenu_CreateSpriteNode(const void *tex_a, const void *tex_b, s32 x, s32 y, s32 priority, u32 color, s32 alpha);
EgMenuW11RenderNode *EgMenu_CreateNumberNode(s32 x, s32 y, s32 value, s32 digits, s32 zero_pad, s32 alpha, u32 color, s32 priority);
void EgMenu_StepLoadConfirmFade(EgMenuW11LoadMenuState *menu);
void EgMenu_RegisterQueueSlot(s32 player_idx, s32 slot_idx, s32 tag, s32 entry_id, u32 buf_addr);

#endif /* EG_MENU_CREATE_NODE_DRAW_H */
