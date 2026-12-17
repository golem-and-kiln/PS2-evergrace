#ifndef EG_MENU_STATUS_EQUIPMENT_INPUT_H
#define EG_MENU_STATUS_EQUIPMENT_INPUT_H

#include <string.h>
#include <math.h>
#include "common.h"

#define EGMENU_W7_MAX_STAT_VALUE 0x3E7
#define EGMENU_W7_EQUIP_LIST_MAX_WAIT 0x5AU
#define EGMENU_W7_GLOW_PHASE_MOD 0x58U

typedef struct EgMenuW7TextBoxState {
    u8 state;
    u8 text_alpha;
    s16 pos_x;
    s16 pos_y;
    s16 target_width;
    s16 cur_width;
    u8 target_height;
    u8 cur_height;
    const char *text;
} EgMenuW7TextBoxState;

typedef struct EgMenuW7HudGlyphSpec {
    s16 dx;
    s16 dy;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgMenuW7HudGlyphSpec;

typedef struct EgMenuW7BoxOutlineSpec {
    s16 width;
    s16 height;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgMenuW7BoxOutlineSpec;

typedef struct EgMenuW7EquipSlotPos {
    s16 x;
    s16 y;
} EgMenuW7EquipSlotPos;

typedef struct EgMenuW7EquipState {
    u8 pad_00[8];
    u8 alpha;
    u8 pad_09;
    u8 slot_category;
    u8 slot_anim_timers[5];
    u8 step;
    u8 item_index;
    u8 cursor_row;
    u8 side_sel;
    u8 fade_wait;
    u8 pad_15;
    u8 scroll_offset;
    u8 scroll_dir;
    EgMenuW7EquipSlotPos slot_pos[5];
} EgMenuW7EquipState;

typedef struct EgMenuW7StatusState {
    u8 pad_00[8];
    EgMenuW7TextBoxState text_box;
    u8 alpha;
    u8 selected_slot;
    u8 tab_1a;
    u8 count_1b;
    u8 scroll_1c;
    u8 diff_1d;
    s16 stats_1e[5];
} EgMenuW7StatusState;

typedef struct EgMenuW7SubMenu {
    u8 pad_00[0x390];
    u8 panel_lit_flag_390;
    u8 menu_state;
    u8 repeat_state;
    u8 anim_x_393;
    u8 equip_394;
    u8 pad_395[3];
    u8 text_box_398[0x10];
    u8 text_box_3a8[0x10];
    u8 pad_3b8[0x43];
    u8 active_tab_kind_3fb;
    u8 pad_3fc[0x20];
    EgMenuW7EquipState equip;
    EgMenuW7StatusState status;
} EgMenuW7SubMenu;

typedef struct EgMenuW7PadInput {
    u8 dir_up;
    u8 dir_down;
    u8 dir_left;
    u8 dir_right;
    u8 btn_confirm;
    u8 btn_cross;
    u8 btn_square;
    u8 btn_cancel;
} EgMenuW7PadInput;

typedef struct EgMenuW7HudOverlay {
    u32 pad_00;
    u32 window_tint_04;
    u8 pad_08[9];
    u8 active_slot_11[2];
    u8 active_categories_13[2];
    u8 category_15;
    s16 rank_16;
    s16 stat_sum_18;
    u8 pad_1a[0x0F];
    u8 lock_byte_29;
    u16 lock_id_2a;
    u32 flags_2c;
} EgMenuW7HudOverlay;

typedef struct EgMenuW7PartyStatus {
    u32 flags_00;
    u16 base_stats[5][2];
    s16 stat_18[5];
    u16 pad_22;
    u16 hp_24;
    u8 pad_26[0x10];
    s16 elem_36[7];
    u8 pad_44[4];
    s16 def_48[7];
    u8 pad_56[4];
    s16 elem_bias_5a;
    u8 pad_5c[0x20];
    u8 equip_slots_7c[2][8];
} EgMenuW7PartyStatus;

typedef struct EgMenuW7InventoryItem {
    u8 pad_00[0x0E];
    u16 stat_0e[5];
    u8 pad_18[3];
    u8 tex_idx_1b;
    u16 rank_1c;
    u8 pad_1e[7];
    u8 lock_flag_25;
    u8 pad_26[0x1A];
    u16 bonus_40;
    u16 bonus_42;
    u16 elem_flags_44;
    u16 def_46[6];
    u8 pad_52[6];
    const char *name_58;
    const char *desc_5c;
} EgMenuW7InventoryItem;

_Static_assert(sizeof(EgMenuW7HudGlyphSpec) == 0x14, "EgMenuW7HudGlyphSpec size");
_Static_assert(sizeof(EgMenuW7BoxOutlineSpec) == 0x14, "EgMenuW7BoxOutlineSpec size");
_Static_assert(sizeof(EgMenuW7EquipState) == 0x2C, "EgMenuW7EquipState size");
_Static_assert(sizeof(EgMenuW7PadInput) == 8, "EgMenuW7PadInput size");
_Static_assert(sizeof(EgMenuW7HudOverlay) == 0x30, "EgMenuW7HudOverlay size");
_Static_assert(sizeof(EgMenuW7PartyStatus) == 0x8C, "EgMenuW7PartyStatus size");

/* Existing canonical globals */
extern EgMenuW7HudOverlay g_egcore_hud_overlay;
extern EgMenuW7InventoryItem *g_egscript_inventory_blocks[10][100][2];
extern u64 g_egcombat_w6_hud_slot_tex_pair[2];
extern EgMenuW7HudGlyphSpec g_egcombat_w6_hud_glyph_table[64];
extern EgMenuW7PartyStatus g_egcore_party_status;
extern s32 g_egfield_warp_sound_handle;
extern EgMenuW7PadInput g_egcombat_color_slots[];
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egequip_default_state_id;
extern u16 g_egequip_locked_target_id;
extern u32 g_egcore_gif_cursor;
extern u8 g_egequip_reward_table;
extern s32 g_egcombat_prev_menu_state;

/* New globals in Band 0x15 Wave 7 */
extern u64 g_egmenu_w7_hud_tex0_base;
extern u64 g_egmenu_w7_hud_tex0_bars;
extern u64 g_egmenu_w7_hud_tex0_digits;
extern u64 g_egmenu_w7_hud_tex0_item;
extern const char g_egmenu_w7_str_status_title[];
extern const char g_egmenu_w7_str_fmt_equip_val[];
extern const char g_egmenu_w7_str_yes_active[];
extern const char g_egmenu_w7_str_no_inactive[];
extern const char g_egmenu_w7_str_yes_inactive[];
extern const char g_egmenu_w7_str_no_active[];
extern const char g_egmenu_w7_str_stat_0[];
extern const char g_egmenu_w7_str_stat_1[];
extern const char g_egmenu_w7_str_stat_2[];
extern const char g_egmenu_w7_str_stat_3[];
extern const char g_egmenu_w7_str_stat_4[];
extern const char g_egmenu_w7_str_stat_confirm[];

/* External callees */
extern void EgBoot_SetGsTest(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void EgCore_EmitDmaShadedColorRect(s32 x, s32 y, s32 w, s32 h, s32 mode, s32 c0, s32 c1, s32 c2, s32 c3, s32 z_val);
extern void *EgCore_BeginGifTexPacket(const u64 *tex0_data);
extern void EgCore_EmitDmaBoxOutline(const EgMenuW7BoxOutlineSpec *box, s32 x, s32 y, s32 alpha, s32 color, s32 z_val);
extern void EgCore_EmitDmaTexSprite(const void *tex_spec, const void *glyph_uv, s32 x, s32 y, s32 alpha, u32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void EgCore_DrawDigitString(s32 value, s32 flags, s32 x, s32 y, s32 color, s32 z_val);
extern void EgCore_DrawFormattedText(const char *text, s32 x, s32 y, s32 alpha, s32 z_val, s32 color, s32 glow);
extern s32 PackedLookup_FindFirstActive(s32 slot_group, s32 slot_number);
extern s32 EgScript_StepActiveSlotItemId(s32 side_flag, s32 limit, s32 current_index, s32 direction);
extern s32 EgAi_UpdateSlotEntryCount(s32 encoded_id, s32 delta, s32 mode);
extern s32 EgScript_UpdateEquipDurability(s32 slot_group, s32 mode, s32 param);
extern s32 EgScript_GetOrResetSlotDurability(s32 slot_group, s32 item_id, s32 mode);
extern s32 EgScript_GetOrSetSlotBrokenFlag(s32 slot_group, s32 item_id, s32 mode);
extern s32 EgScript_ConsumeSlotActionCharge(s32 side_flag, s32 slot_group, s32 item_slot);
extern void EgScript_DrawSlotItemIcons(u32 slot_id);
extern void EgMenu_UploadVramTextures(u32 mask);
extern void EgScript_InitOverlayState(s32 show_alpha);
extern void EgMenu_StepEquipmentMenu(EgMenuW7SubMenu *submenu);
extern void EgCombat_InitTextBox(EgMenuW7TextBoxState *box, s32 pos_x, s32 pos_y, s32 text_alpha, const char *text);
extern void EgCombat_UpdateAndDrawTextBox(EgMenuW7TextBoxState *box, s32 draw_mode);
extern void EgCombat_DrawEquipHudSlots(s32 slot_a, s32 slot_b, s32 slot_c, s32 slot_d, u8 *slot_states);
extern const char *StringTable_GetEntry(s32 category, s32 string_index);
extern void EgAnim_RecalcPartyEquipStats(void);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern s32 Math_StepTowardS16(s32 target, s16 *current, s32 step);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern f32 sinf(f32 angle);
extern s32 sprintf(char *buf, const char *fmt, ...);

static inline void egmenu_w7_reset_gif_cursor(void) {
    g_egcore_gif_cursor = (u32)(uintptr_t)g_egcore_gif_buffers[g_egcore_gif_buffer_index];
}

static inline u64 egmenu_w7_build_item_tex0(u8 tex_idx) {
    u64 lo = (u64)0x19408000U | (u64)(((u32)tex_idx << 3) + 0x1A40U);
    u64 hi = ((u64)0x8000U << 48) | (((u64)tex_idx + 0x21C0ULL) << 37) | ((u64)0xB000U << 19);
    return lo | hi;
}

static inline const EgMenuW7BoxOutlineSpec *egmenu_w7_glyph_as_box(const EgMenuW7HudGlyphSpec *glyph) {
    return (const EgMenuW7BoxOutlineSpec *)(const void *)glyph;
}

static inline EgMenuW7TextBoxState *egmenu_w7_textbox_ptr(u8 *bytes) {
    return (EgMenuW7TextBoxState *)(void *)bytes;
}

static inline u32 *egmenu_w7_textbox_words(EgMenuW7TextBoxState *box) {
    return (u32 *)(void *)box;
}

static inline u8 *egmenu_w7_equip_as_u8(EgMenuW7EquipState *equip) {
    return (u8 *)(void *)equip;
}

static inline u8 *egmenu_w7_status_as_u8(EgMenuW7StatusState *status) {
    return (u8 *)(void *)status;
}

static inline u32 egmenu_w7_pad_confirm_cross_cancel_mask(const EgMenuW7PadInput *pad) {
    u32 word;
    memcpy(&word, &pad->btn_confirm, sizeof(word));
    return word & 0xFF00FFFFU;
}

static inline s32 egmenu_w7_glow_alpha(void) {
    u32 phase = g_egequip_default_state_id % EGMENU_W7_GLOW_PHASE_MOD;
    f32 angle = (f32)phase / 14.0f;
    return (s32)(sinf(angle) * 56.0f) + 0x70;
}

static inline s32 egmenu_w7_pad_repeat_pressed(u8 val) {
    return (val == 1U) || ((val >= 0x1FU) && ((val & 3U) == 0U));
}

void EgMenu_RenderEquipmentMenu(EgMenuW7SubMenu *menu);
void EgMenu_UpdateStatusMenuInput(EgMenuW7SubMenu *menu);
void EgMenu_RenderStatusMenu(EgMenuW7SubMenu *menu);

#endif /* EG_MENU_STATUS_EQUIPMENT_INPUT_H */
