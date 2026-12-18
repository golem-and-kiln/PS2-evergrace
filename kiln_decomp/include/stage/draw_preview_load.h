#ifndef EG_STAGE_DRAW_PREVIEW_LOAD_H
#define EG_STAGE_DRAW_PREVIEW_LOAD_H

#include <stdint.h>
#include <string.h>
#include "common.h"

#define EGSTAGE_W10_HELP_TOPIC_COUNT 9
#define EGSTAGE_W10_ITEM_VISIBLE_ROWS 10

typedef void (*EgStageW10DrawCb)(void);

typedef struct EgStageW10Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgStageW10Vec4;

typedef struct EgStageW10RigSlot {
    u8 pad_00[2];
    s16 id_02;
    u8 pad_04[0x20];
    void *tex_ptr_24;
    void *extra_ptr_28;
    u8 pad_2c[4];
    void *anim_ptr_30;
    u8 pad_34[0x0C];
} EgStageW10RigSlot;

typedef struct EgStageW10EntityNode {
    EgStageW10Vec4 pos;
    EgStageW10Vec4 prev_pos;
    EgStageW10Vec4 rot;
    EgStageW10Vec4 scale;
    u8 pad_40[0xE4];
    EgStageW10DrawCb cb_124;
    EgStageW10DrawCb cb_128;
    EgStageW10DrawCb cb_12c;
    EgStageW10DrawCb cb_130;
    u8 pad_134[0xEC];
} EgStageW10EntityNode;

typedef struct EgStageW10RenderBufferConfig {
    u8 mode_type;
    u8 slot_mask;
    s16 item_id;
    s8 step;
    u8 pad_05;
    u8 preview_dirty_06;
    u8 pad_07;
    u8 pad_08[8];
    u32 pool_cursor;
    u32 slice_cursor;
    u32 slot_slice_ptrs[5];
    u32 pad_2c;
    u8 slot_tex_flags[5];
    u8 pad_35[0x0B];
    EgStageW10RigSlot rig_slot;
    EgStageW10EntityNode entity;
} EgStageW10RenderBufferConfig;

typedef struct EgStageW10TemplateMeta {
    u8 pad_00[0x131];
    u8 tex_count_131;
    u8 pad_132[2];
} EgStageW10TemplateMeta;

typedef struct EgStageW10InvItem {
    u8 pad_00[0x18];
    u8 tex_count_18;
    u8 tex_shift_19;
    u8 pad_1a[0x3E];
    const char *name_58;
} EgStageW10InvItem;

typedef struct EgStageW10TextBoxState {
    u8 state;
    u8 text_alpha;
    s16 pos_x;
    s16 pos_y;
    s16 target_width;
    s16 cur_width;
    u8 target_height;
    u8 cur_height;
    const u8 *text;
} EgStageW10TextBoxState;

typedef struct EgStageW10MainPanel {
    u8 pad_00[8];
    EgStageW10TextBoxState text_box;
    u8 alpha;
    u8 tab_mode;
    u8 cursor;
    u8 sub_cursor;
    u8 pad_1c[4];
} EgStageW10MainPanel;

typedef struct EgStageW10HelpPanel {
    u8 pad_00[8];
    EgStageW10TextBoxState text_box;
    u8 alpha;
    u8 cursor;
    u8 page;
    u8 pad_1b;
} EgStageW10HelpPanel;

typedef struct EgStageW10EquipState {
    u8 pad_00[8];
    u8 alpha;
    u8 fade_wait;
    u8 slot_category;
    u8 pad_0b[0x21];
} EgStageW10EquipState;

typedef struct EgStageW10ItemState {
    u8 pad_00[8];
    u8 max_count;
    u8 item_types[0x1E];
    u8 item_ids[0x0F];
    u8 cursor;
    u8 scroll_offset;
    u8 alpha;
    u8 refresh_pending;
    u8 pad_3a[6];
} EgStageW10ItemState;

typedef struct EgStageW10SubMenu {
    u8 pad_000[0x391];
    u8 menu_state;
    u8 repeat_state;
    u8 anim_x_393;
    u8 pad_394[4];
    EgStageW10TextBoxState text_box_398;
    EgStageW10TextBoxState text_box_3a8;
    u8 pad_3b8[0x28];
    EgStageW10MainPanel main_panel;
    EgStageW10HelpPanel help_panel;
    EgStageW10EquipState equip;
    u8 pad_448[0x28];
    EgStageW10ItemState item;
} EgStageW10SubMenu;

typedef struct EgStageW10HudOverlay {
    u32 pad_00;
    u32 window_tint_04;
    u8 pad_08[0x0B];
    u8 slot_cat_13[2];
    u8 pad_15[0x17];
    u32 flags_2c;
    u8 pad_30[0x14];
} EgStageW10HudOverlay;

typedef struct EgStageW10PartyStatus {
    u32 flags_00;
    u8 pad_04[0x78];
    u8 side_equip_slots[2][8];
    u8 pad_8c[4];
} EgStageW10PartyStatus;

typedef struct EgStageW10HudGlyphSpec {
    s16 dx;
    s16 dy;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgStageW10HudGlyphSpec;

_Static_assert(sizeof(EgStageW10Vec4) == 0x10, "EgStageW10Vec4 size");
_Static_assert(sizeof(EgStageW10EquipState) == 0x2C, "EgStageW10EquipState size");
_Static_assert(sizeof(EgStageW10ItemState) == 0x40, "EgStageW10ItemState size");
_Static_assert(sizeof(EgStageW10HudOverlay) == 0x44, "EgStageW10HudOverlay size");
_Static_assert(sizeof(EgStageW10PartyStatus) == 0x90, "EgStageW10PartyStatus size");
_Static_assert(sizeof(EgStageW10HudGlyphSpec) == 0x14, "EgStageW10HudGlyphSpec size");

/* Existing canonical globals */
extern EgStageW10RenderBufferConfig g_egscript_render_buffer_config;
extern u32 g_egcore_draw_pool_cursor;
extern u32 g_egcore_draw_slice_cursor;
extern u32 g_eganim_w8_state_flag_a;
extern u32 g_eganim_w8_state_flag_b;
extern u8 *g_egfield_w7_equip_mesh_table_ptr;
extern EgStageW10TemplateMeta *g_eganim_slot_list[];
extern EgStageW10InvItem *g_egscript_inventory_blocks[10][100][2];
extern EgStageW10HudOverlay g_egcore_hud_overlay;
extern EgStageW10PartyStatus g_egcore_party_status;
extern s32 g_egfield_warp_sound_handle;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_cursor;
extern u64 g_egmenu_w7_hud_tex0_base;
extern EgStageW10HudGlyphSpec g_egcombat_w6_hud_glyph_table[56];
extern const char g_egmenu_w9_str_empty[];

/* New globals in Band 0x15 Wave 10 */
extern const EgStageW10Vec4 g_egstage_w10_unit_scale_vec;
extern const char g_egstage_w10_str_topic_palmira_armaments[];
extern const char g_egstage_w10_str_topic_quick_change[];
extern const char g_egstage_w10_str_topic_palmira_action[];
extern const char g_egstage_w10_str_topic_item[];
extern const char g_egstage_w10_str_topic_palmira_piece[];
extern const char g_egstage_w10_str_topic_power_gauge[];
extern const char g_egstage_w10_str_topic_update_armaments[];
extern const char g_egstage_w10_str_topic_repair_armaments[];
extern const char g_egstage_w10_str_topic_attributes[];
extern const char g_egstage_w10_str_help_palmira_armaments[];
extern const char g_egstage_w10_str_help_quick_change[];
extern const char g_egstage_w10_str_help_palmira_action[];
extern const char g_egstage_w10_str_help_item[];
extern const char g_egstage_w10_str_help_palmira_piece[];
extern const char g_egstage_w10_str_help_power_gauge[];
extern const char g_egstage_w10_str_help_update_armaments[];
extern const char g_egstage_w10_str_help_repair_armaments[];
extern const char g_egstage_w10_str_help_attributes[];
extern const char g_egstage_w10_str_item_registered[];
extern const char g_egstage_w10_str_cat_weapon[];
extern const char g_egstage_w10_str_cat_head[];
extern const char g_egstage_w10_str_cat_body[];
extern const char g_egstage_w10_str_cat_foot[];
extern const char g_egstage_w10_str_cat_acc[];

/* External callees */
extern void EgUtil_StartCdRead(s32 channel, u32 buf_addr, u32 offset, u32 size);
extern s32 EgUtil_PollCdStream(s32 channel);
extern void *EgField_OffsetTexPacketChain(void *head, u32 tbp_offset, u32 cbp_offset, u32 count);
extern void *EgField_AdvancePacketChainA(void *packet, u32 count);
extern u32 Memory_AlignUp(u32 value, u32 alignment);
extern s32 EgBoot_DownloadGsTexture(void *dst, s32 sbp, s32 ssax, s32 ssay, s32 width, s32 height, s32 psm);
extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void EgCore_InitDrawSlot(void *rig, s32 kind, s32 item_id, s32 slot_idx);
extern void EgCore_ScrollModelUvCoords(void *rig, s32 delta_u, s32 delta_v);
extern s32 EgCore_InitEntitySlot(
    void *node,
    void *rig,
    s32 kind,
    const EgStageW10Vec4 *pos,
    const EgStageW10Vec4 *rot,
    const EgStageW10Vec4 *scale
);
extern void EgBoot_TransformProjectClipVerts(void);
extern void EgBoot_LightClampVerts(void);
extern void EgBoot_SubmitMeshGifTextured(void);

extern void EgMenu_UpdateConfigPanelInput(EgStageW10SubMenu *submenu);
extern const u8 *StringTable_GetEntry(s32 category, s32 string_index);
extern void EgCombat_InitTextBox(
    EgStageW10TextBoxState *box,
    s32 pos_x,
    s32 pos_y,
    s32 text_alpha,
    const u8 *text
);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void EgCombat_DrawEquipHudSlots(s32 slot_a, s32 slot_b, s32 slot_c, s32 slot_d, u8 *slot_states);
extern void EgCore_DrawFormattedText(
    const char *text,
    s32 x,
    s32 y,
    s32 z,
    s32 flags,
    s32 skip_lines,
    s32 pulse_enable
);
extern void EgCombat_UpdateAndDrawTextBox(EgStageW10TextBoxState *box, s32 draw_mode);
extern void EgCore_EmitDmaTexSprite(
    const void *tex_spec,
    const void *glyph_uv,
    s32 x,
    s32 y,
    s32 alpha,
    u32 color,
    s32 z_val
);

extern s32 EgCombat_UpdateAllRenderSlots(s32 param);
extern void EgMenu_RebuildPlayer0FullEquipSlots(void);
extern void EgAnim_RecalcPartyEquipStats(void);
extern void EgMenu_UpdateItemMenuInput(EgStageW10SubMenu *submenu);
extern void EgCore_EmitDmaShadedAlphaQuad(
    s32 x0,
    s32 y0,
    s32 x1,
    s32 y1,
    s32 x2,
    s32 y2,
    s32 x3,
    s32 y3,
    s32 alpha0,
    s32 alpha1,
    s32 alpha2,
    s32 alpha3,
    u32 color,
    s32 z_val
);
extern s32 EgScript_GetOrSetSlotBrokenFlag(s32 slot_idx, s32 item_id, s32 op);
extern void EgMenu_ResetPlayerRigEffects(void);
extern void FadeSlot_Allocate(s32 event_type, s32 status_code, s32 side_flag);

/* Pure inline helpers */
static inline void *egstage_w10_ptr_from_addr(u32 addr) {
    return (void *)(uintptr_t)addr;
}

static inline u8 *egstage_w10_u8_ptr_from_addr(u32 addr) {
    return (u8 *)(uintptr_t)addr;
}

static inline u32 egstage_w10_read_u32_at(const u8 *base, u32 offset) {
    u32 val;
    memcpy(&val, base + offset, sizeof(val));
    return val;
}

static inline void egstage_w10_reset_gif_cursor(void) {
    g_egcore_gif_cursor = (u32)(uintptr_t)g_egcore_gif_buffers[g_egcore_gif_buffer_index];
}

static inline u8 *egstage_w10_help_slot_bytes(EgStageW10HelpPanel *panel) {
    return &panel->text_box.state;
}

static inline u8 *egstage_w10_item_slot_bytes(EgStageW10ItemState *item) {
    return &item->pad_00[0];
}

s32 EgStage_StepEquipPreviewLoad(s32 wait_mode);
void EgStage_UpdateAndDrawHelpMenu(EgStageW10SubMenu *submenu);
void EgStage_UpdateAndDrawItemMenu(EgStageW10SubMenu *submenu);

#endif /* EG_STAGE_DRAW_PREVIEW_LOAD_H */
