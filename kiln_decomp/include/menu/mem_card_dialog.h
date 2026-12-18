#ifndef EG_MENU_MEM_CARD_DIALOG_H
#define EG_MENU_MEM_CARD_DIALOG_H

#include "common.h"
#include <string.h>

#define EGMENU_W10_FADE_CHANNEL_COUNT 4
#define EGMENU_W10_PAD_REPEAT_MIN 0x1FU
#define EGMENU_W10_OVERLAY_QUEUE_MAX 128
#define EGMENU_W10_VISIBLE_CATEGORY_ROWS 10
#define EGMENU_W10_SLOT_STRIDE_150 0x150
#define EGMENU_W10_BONE_FLAG_MASK 0x03FFFFFFFFFFFFFFULL
#define EGMENU_W10_BONE_FLAG_HIDE 0x0400000000000000ULL

typedef struct EgMenuW10HudGlyphSpec {
    s16 dx;
    s16 dy;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgMenuW10HudGlyphSpec;

_Static_assert(sizeof(EgMenuW10HudGlyphSpec) == 0x14U, "EgMenuW10HudGlyphSpec size");

typedef struct EgMenuW10TextBoxState {
    u8 state;
    u8 text_alpha;
    s16 pos_x;
    s16 pos_y;
    s16 target_width;
    s16 cur_width;
    u8 target_height;
    u8 cur_height;
    const u8 *text;
} EgMenuW10TextBoxState;

typedef struct EgMenuW10OverlayConfig {
    u32 active_mask;
    u32 reserved_04[3];
    u8 active;
    u8 mode_flag;
    u8 reserved_12[14];
    f32 fade_target[EGMENU_W10_FADE_CHANNEL_COUNT];
    f32 fade_step[EGMENU_W10_FADE_CHANNEL_COUNT];
    f32 fade_cur[EGMENU_W10_FADE_CHANNEL_COUNT];
} EgMenuW10OverlayConfig;

_Static_assert(sizeof(EgMenuW10OverlayConfig) == 0x50U, "EgMenuW10OverlayConfig size");

typedef struct EgMenuW10MemCardTask {
    u8 state;
    u8 reserved_01[0x14];
    u8 result_flag;
    u8 reserved_16[0x0A];
} EgMenuW10MemCardTask;

_Static_assert(sizeof(EgMenuW10MemCardTask) == 0x20U, "EgMenuW10MemCardTask size");

typedef struct EgMenuW10PadInput {
    u8 dir[4];
    u8 btn_confirm;
    u8 btn_cross;
    u8 btn_square;
    u8 btn_cancel;
    u8 btn_l1;
    u8 btn_r1;
    u8 reserved_0a[6];
} EgMenuW10PadInput;

_Static_assert(sizeof(EgMenuW10PadInput) == 0x10U, "EgMenuW10PadInput size");

typedef struct EgMenuW10PartyEquipSlots {
    u8 category_slots[7];
    u8 equipped_sub_id;
} EgMenuW10PartyEquipSlots;

_Static_assert(sizeof(EgMenuW10PartyEquipSlots) == 8U, "EgMenuW10PartyEquipSlots size");

typedef struct EgMenuW10PartyStatus {
    u32 flags_00;
    u8 reserved_04[0x70];
    s32 scores[2];
    EgMenuW10PartyEquipSlots slots[2];
} EgMenuW10PartyStatus;

_Static_assert(sizeof(EgMenuW10PartyStatus) == 0x8CU, "EgMenuW10PartyStatus size");

typedef struct EgMenuW10HudOverlay {
    u8 reserved_00[0x13];
    u8 active_categories[2];
    u8 reserved_15[0x17];
    u32 flags_2c;
    u8 reserved_30[4];
    s16 mode_a[2];
    u8 reserved_38[4];
    s16 mode_b[2];
} EgMenuW10HudOverlay;

_Static_assert(sizeof(EgMenuW10HudOverlay) == 0x40U, "EgMenuW10HudOverlay size");

typedef struct EgMenuW10LoadMenuState {
    u8 reserved_000[0x391];
    u8 menu_state;
    u8 confirm_latch;
    u8 reserved_393;
    u8 sub_mode;
    u8 reserved_395[3];
    EgMenuW10TextBoxState primary_box;
    EgMenuW10TextBoxState secondary_box;
    u8 reserved_3b8[0x43];
    u8 choice_flag;
    u8 reserved_3fc[0xDC];
    EgMenuW10TextBoxState status_box;
    u8 reserved_4e8[2];
    u8 confirm_flag;
} EgMenuW10LoadMenuState;

typedef struct EgMenuW10TitleOverlay {
    EgMenuW10TextBoxState main_box;
    u8 reserved_10[0x10];
    EgMenuW10TextBoxState desc_box;
    u8 slot_count;
    u8 slot_categories[0x1E];
    u8 slot_sub_ids[0x0F];
    u8 selected_slot;
    u8 scroll_index;
    u8 active_flag;
    u8 reserved_61;
    u8 cursor_anim;
    u8 dirty_flag;
} EgMenuW10TitleOverlay;

typedef struct EgMenuW10InventoryEntry {
    u8 reserved_00[3];
    u8 tier_byte;
    s16 val_04;
    u8 reserved_06[0x16];
    u16 val_1c;
    u8 reserved_1e[7];
    u8 sell_restricted_25;
    u8 reserved_26[0x12];
    u32 area_mask[4];
    u8 reserved_48[0x10];
    const u8 *label_text;
} EgMenuW10InventoryEntry;

typedef struct EgMenuW10InventoryBlock {
    EgMenuW10InventoryEntry *entries[2];
} EgMenuW10InventoryBlock;

typedef struct EgMenuW10LookupGroup {
    u32 entries[10];
} EgMenuW10LookupGroup;

_Static_assert(sizeof(EgMenuW10LookupGroup) == 0x28U, "EgMenuW10LookupGroup size");

typedef union EgMenuW10ActorGroupBlob {
    EgMenuW10LookupGroup groups[2];
    u8 bytes[0x100];
} EgMenuW10ActorGroupBlob;

typedef struct EgMenuW10OverlayQueueEntry {
    u16 target_id;
    s16 kind;
    s32 cost_or_val;
    u32 flags;
} EgMenuW10OverlayQueueEntry;

_Static_assert(sizeof(EgMenuW10OverlayQueueEntry) == 0x0CU, "EgMenuW10OverlayQueueEntry size");

typedef struct EgMenuW10OverlayQueue {
    EgMenuW10OverlayQueueEntry entries[EGMENU_W10_OVERLAY_QUEUE_MAX];
    s32 count;
} EgMenuW10OverlayQueue;

_Static_assert(sizeof(EgMenuW10OverlayQueue) == 0x604U, "EgMenuW10OverlayQueue size");

typedef struct EgMenuW10RenderNode {
    void *callback;
    u8 reserved_04[6];
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[0x20];
    s32 header_trigger_2c;
} EgMenuW10RenderNode;

typedef struct EgMenuW10StatusPanel {
    u8 reserved_00[0x30];
    s32 slot_mode;
} EgMenuW10StatusPanel;

typedef struct EgMenuW10AuxPanel {
    u8 reserved_00[0xA0];
    s32 refresh_flag;
} EgMenuW10AuxPanel;

typedef struct EgMenuW10DetailPanel {
    u8 reserved_00[0x14];
    EgMenuW10RenderNode *bg_node;
    EgMenuW10RenderNode *title_node;
    EgMenuW10RenderNode *desc_node;
    EgMenuW10RenderNode *sub_node;
    EgMenuW10RenderNode *extra_nodes[3];
    EgMenuW10RenderNode *border_node;
    EgMenuW10RenderNode *header_node_a;
    EgMenuW10RenderNode *header_node_b;
    s32 reserved_3c;
    s32 item_id;
    s32 reserved_44;
    s32 refresh_flag;
} EgMenuW10DetailPanel;

typedef struct EgMenuW10GridSlotEntry {
    u8 reserved_00[0x34];
    s32 item_param;
} EgMenuW10GridSlotEntry;

typedef struct EgMenuW10ItemGridPanel {
    u8 reserved_00[0x1C];
    EgMenuW10GridSlotEntry *slots[32];
    u32 reserved_9c;
    s32 col_idx;
    s32 row_idx;
} EgMenuW10ItemGridPanel;

typedef struct EgMenuW10EquipMenuState {
    void (*callback)(struct EgMenuW10EquipMenuState *menu);
    u8 reserved_04[0x10];
    EgMenuW10StatusPanel *status_panel;
    void *preview_summary;
    EgMenuW10ItemGridPanel *item_grid;
    EgMenuW10DetailPanel *detail_panel;
    EgMenuW10AuxPanel *aux_panel;
    u8 reserved_28[0x1C];
    s32 menu_kind;
    s32 reserved_48;
    s32 voice_id;
    s32 render_slot;
    s32 reserved_54;
    s32 close_stage;
} EgMenuW10EquipMenuState;

typedef struct EgMenuW10PartRecord {
    u8 raw[0x18];
} EgMenuW10PartRecord;

_Static_assert(sizeof(EgMenuW10PartRecord) == 0x18U, "EgMenuW10PartRecord size");

typedef struct EgMenuW10PartHeader {
    u8 part_count;
    u8 bone_count;
    u8 reserved_02[2];
    EgMenuW10PartRecord *records;
} EgMenuW10PartHeader;

typedef struct EgMenuW10GeomPart {
    u8 reserved_00[0x38];
    u16 vert_count;
    u8 reserved_3a[0x16];
} EgMenuW10GeomPart;

_Static_assert(sizeof(EgMenuW10GeomPart) == 0x50U, "EgMenuW10GeomPart size");

typedef struct EgMenuW10GeomTable {
    EgMenuW10GeomPart *entries;
} EgMenuW10GeomTable;

typedef struct EgMenuW10ActorModel {
    u8 reserved_00[8];
    EgMenuW10GeomTable *geom_table;
    u8 reserved_0c[0x14];
    EgMenuW10PartHeader *part_hdr;
} EgMenuW10ActorModel;

typedef struct EgMenuW10BoneRecord {
    u8 reserved_00[0xA8];
    union {
        u64 flags_qword;
        struct {
            u8 pad_a8[6];
            u8 geom_idx;
            u8 pad_af;
        } parts;
    } slot_a8;
    u8 reserved_b0[0x10];
} EgMenuW10BoneRecord;

_Static_assert(sizeof(EgMenuW10BoneRecord) == 0xC0U, "EgMenuW10BoneRecord size");

typedef struct EgMenuW10ActorAnimData {
    EgMenuW10BoneRecord *records;
    u8 slot_idx;
    u8 reserved_05;
    u16 step_count;
} EgMenuW10ActorAnimData;

typedef struct EgMenuW10ActorEntity {
    u8 reserved_000[0x110];
    EgMenuW10ActorModel *model_110;
    u32 reserved_114;
    EgMenuW10ActorAnimData *anim_118;
    u8 reserved_11c[0xC4];
    u8 script_streams[18][16];
} EgMenuW10ActorEntity;

typedef struct EgMenuW10EquipSlot {
    u8 reserved_000[0x110];
    EgMenuW10ActorModel *model_110;
    u32 reserved_114;
    EgMenuW10ActorAnimData *anim_118;
    u8 reserved_11c[0x34];
} EgMenuW10EquipSlot;

/* Existing canonical globals */
extern u32 g_egcore_gif_buffers[4];
extern u32 g_egcore_gif_buffer_index;
extern u32 g_egcore_gif_cursor;
extern u64 g_egstage_w8_hud_tex0_dim_tbl[3];
extern EgMenuW10HudGlyphSpec g_egstage_w8_hud_glyph_a[18];
extern EgMenuW10OverlayConfig g_egscript_overlay_config;
extern s32 g_egcombat_prev_menu_state;
extern EgMenuW10PartyStatus g_egcore_party_status;
extern EgMenuW10PadInput g_egcombat_color_slots;
extern u32 g_egworld_save_chunk_b[0x140];
extern u32 *g_egworld_save_chunk_a_target;
extern s32 g_egequip_reward_table;
extern u32 g_egscript_gs_packet_table[16];
extern s32 g_egfield_warp_sound_handle;
extern EgMenuW10MemCardTask g_eganim_subsys_request;
extern u32 g_eganim_window_tint_word;
extern EgMenuW10HudOverlay g_egcore_hud_overlay;
extern s32 g_egequip_locked_target_id;
extern s32 g_eganim_scene_slot;
extern const EgMenuW10ActorGroupBlob *g_egactor_group_table;
extern EgMenuW10InventoryBlock g_egscript_inventory_blocks[1000];
extern EgMenuW10OverlayQueue g_egcombat_overlay_queue;
extern s32 g_eganim_default_area;
extern EgMenuW10TitleOverlay g_egcombat_title_overlay;
extern u32 g_egequip_default_state_id;
extern u8 g_egcombat_sound_gate_flag;
extern u8 g_egfield_spawn_pos[0x300];
extern u8 g_egboot_root_scene_node[0x300];
extern EgMenuW10EquipSlot g_egfield_equip_slots[15];
extern EgMenuW10EquipSlot g_egmenu_alt_sub_entities[15];

/* New Wave 10 globals */
extern const u8 g_egmenu_w10_str_choose_category[];
extern const EgMenuW10HudGlyphSpec g_egmenu_w10_cat_cursor_glyph;
extern u8 g_egmenu_w10_p0_part_slot_map[0x50];
extern u8 g_egmenu_w10_p1_part_slot_map[0x50];
extern const u8 g_egmenu_w10_str_save_data_q[];
extern const u8 g_egmenu_w10_str_save_sharline_q[];
extern const u8 g_egmenu_w10_str_save_darius_q[];
extern const u8 g_egmenu_w10_str_dim_yes[];
extern const u8 g_egmenu_w10_str_lit_yes[];
extern const u8 g_egmenu_w10_str_dim_start_final[];
extern const u8 g_egmenu_w10_str_dim_start_darius[];
extern const u8 g_egmenu_w10_str_dim_start_sharline[];
extern const u8 g_egmenu_w10_str_lit_back_to_title[];
extern const u8 g_egmenu_w10_str_lit_start_final[];
extern const u8 g_egmenu_w10_str_lit_start_darius[];
extern const u8 g_egmenu_w10_str_lit_start_sharline[];
extern const u8 g_egmenu_w10_str_dim_back_to_title[];
extern const u8 g_egmenu_w10_str_lit_no[];
extern const u8 g_egmenu_w10_str_dim_no[];
extern const u64 g_egmenu_w10_hud_tex0_cursor;
extern const u8 g_egmenu_w10_str_empty_prefix[];
extern const u8 g_egmenu_w10_str_lit_prefix[];
extern const u8 g_egmenu_w10_str_cat_weapon[];
extern const u8 g_egmenu_w10_str_cat_helm[];
extern const u8 g_egmenu_w10_str_cat_armor[];
extern const u8 g_egmenu_w10_str_cat_boots[];
extern const u8 g_egmenu_w10_str_cat_acc[];

/* External callees */
extern void EgBoot_SubmitGifTriplet(u32 reg0, u32 reg1, u32 shifted_val);
extern void EgBoot_SetGsTest(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void GifDma_SendDefaultChain(void);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void EgCore_EmitDmaShadedAlphaQuad(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, s32 a0, s32 a1, s32 a2, s32 a3, u32 color, s32 z_val);
extern void EgCore_EmitDmaTexSprite(const void *tex_spec, const void *glyph_uv, s32 x, s32 y, s32 alpha, u32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void EgCore_DrawWindowBorderBox(s32 x, s32 y, s32 width, s32 height, s32 z_val);
extern void EgCore_DrawFormattedText(const u8 *text, s32 x, s32 y, s32 alpha, s32 z_val, s32 color, s32 pulse_enable);
extern void EgCore_UpdateModelMatrixAndQuad(EgMenuW10ActorEntity *model_unit);
extern s32 ActorModel_HasPartTag(const EgMenuW10ActorEntity *actor, s32 target_tag);
extern void EgField_TagNodeChains(EgMenuW10ActorEntity *entity);
extern s32 EgAi_UpdateSlotEntryCount(s32 encoded_id, s32 delta, s32 mode);
extern s32 EgScript_GetOrResetSlotDurability(s32 slot_group, s32 item_id, s32 mode);
extern s32 EgScript_GetOrSetSlotBrokenFlag(s32 slot_group, s32 item_id, s32 mode);
extern s32 EgScript_GetOrSetSlotByte04(s32 slot_group, s32 item_id, s32 mode);
extern s32 FlagTable_GetBit(s32 group_index, s32 bit_index);
extern void FlagTable_SetBit(s32 group_index, s32 bit_index, s32 enabled);
extern void EgScript_InitOverlayState(s32 show_alpha);
extern void EgCombat_InitTextBox(EgMenuW10TextBoxState *box, s32 pos_x, s32 pos_y, s32 text_alpha, const u8 *text);
extern void EgMenu_InitEmptyTextBox(EgMenuW10TextBoxState *box);
extern void EgCombat_UpdateAndDrawTextBox(EgMenuW10TextBoxState *box, s32 draw_mode);
extern void EgMenu_StepAndDrawTextBox(EgMenuW10TextBoxState *box);
extern void EgMenu_CommitEquipSelection(EgMenuW10EquipMenuState *menu);
extern void EgCombat_UpdateEquipPreviewFade(EgMenuW10EquipMenuState *menu);
extern void EgCombat_HandleMenuInput(EgMenuW10EquipMenuState *menu);
extern s32 EgCombat_UpdateAllRenderSlots(s32 param);
extern void EgMenu_RebuildPlayer0FullEquipSlots(void);
extern void EgCombat_AdvanceUnitScript(EgMenuW10ActorEntity *unit, s32 slot_index, s32 step_count, u8 *stream);
extern void EgRender_ClearObjectSlots(EgMenuW10ActorEntity *render_obj);
extern void atof(s32 sound_id);
extern s32 ActiveVoice_IsPresent(s32 target_id);
extern void EgAnim_RecalcPartyEquipStats(void);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 sfx_id, s32 param_a, s32 param_b, s32 volume, s32 pan);
extern s32 EgWorld_UpdateMemCardMenu(EgMenuW10MemCardTask *task, EgMenuW10TextBoxState *overlay, u8 mode);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern char *strcat(char *dst, const char *src);

static inline s32 egmenu_w10_dir_repeat(u8 val) {
    return (val == 1U) || ((val >= EGMENU_W10_PAD_REPEAT_MIN) && ((val & 3U) == 0U));
}

static inline void egmenu_w10_strcat_u8(u8 *dst, const u8 *src) {
    (void)strcat((char *)(void *)dst, (const char *)(const void *)src);
}

static inline EgMenuW10ActorEntity *egmenu_w10_spawn_actor(void) {
    return (EgMenuW10ActorEntity *)(void *)g_egfield_spawn_pos;
}

static inline EgMenuW10ActorEntity *egmenu_w10_root_actor(void) {
    return (EgMenuW10ActorEntity *)(void *)g_egboot_root_scene_node;
}

static inline EgMenuW10ActorEntity *egmenu_w10_slot_as_actor(EgMenuW10EquipSlot *slot) {
    return (EgMenuW10ActorEntity *)(void *)slot;
}

static inline void egmenu_w10_copy_part_record(EgMenuW10PartRecord *dst, const EgMenuW10PartRecord *src) {
    memcpy(dst, src, sizeof(EgMenuW10PartRecord));
}

static inline void egmenu_w10_clear_save_chunk_a_entries(void) {
    u32 *entry = g_egworld_save_chunk_a_target;
    s32 i;
    for (i = 0x1FF; i >= 0; i--) {
        u32 word = entry[0];
        if (((word >> 3U) & 0xFU) == 8U) {
            if (((word >> 11U) & 3U) != 0U) {
                entry[0] = (word & 0xFFFFFFFCU) & 0xFFFFF87FU;
            }
        }
        entry += 2;
    }
}

static inline s32 egmenu_w10_actor_group_offset(u32 parity, s32 slot_category) {
    return (s32)(g_egactor_group_table->groups[parity].entries[slot_category] & 0xFFFFU);
}

static inline const u8 *egmenu_w10_actor_group_bytes(s32 offset) {
    return &g_egactor_group_table->bytes[offset];
}

/* Lifted Wave 10 functions */
void EgMenu_UpdateMemCardDialog(EgMenuW10LoadMenuState *menu, s32 allow_final, s32 final_ready);
void EgMenu_UpdateTitleEquipOverlay(void);
void EgMenu_CollectEquipInventory(s32 slot_category, s32 list_mode);
void EgMenu_ConfirmEquipAction(EgMenuW10EquipMenuState *menu);
void EgMenu_RebuildActorEquipSlots(s32 player_idx, s32 slot_count);

#endif /* EG_MENU_MEM_CARD_DIALOG_H */
