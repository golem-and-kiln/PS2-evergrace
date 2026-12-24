#ifndef EG_COMBAT_SLOT_RANK_PROMPT_H
#define EG_COMBAT_SLOT_RANK_PROMPT_H

#include <string.h>
#include "common.h"

#define EGCOMBAT_W6_PAD_REPEAT_MIN_1F 0x1FU
#define EGCOMBAT_W6_PAD_REPEAT_MIN_18 0x18U
#define EGCOMBAT_W6_PROMPT_SLOT_COUNT 20
#define EGCOMBAT_W6_TARGET_LIST_ROWS 10
#define EGCOMBAT_W6_HUD_GLYPH_BASE_IDX 51

struct SlotRankPromptEgCombatRenderNode;

typedef struct SlotRankPromptEgCombatVec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} SlotRankPromptEgCombatVec4f;

typedef struct SlotRankPromptEgCombatWindowSpriteStyle {
    u8 header[8];
    u8 uv_data[24];
} SlotRankPromptEgCombatWindowSpriteStyle;

typedef struct EgCombatBadgeStylePair {
    SlotRankPromptEgCombatWindowSpriteStyle primary;
    u8 reserved_20[0x40];
    SlotRankPromptEgCombatWindowSpriteStyle secondary;
} EgCombatBadgeStylePair;

typedef struct EgCombatHudGlyphSpec {
    s16 dx;
    s16 dy;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgCombatHudGlyphSpec;

typedef struct EgCombatHudTexEntry {
    u64 qword;
} EgCombatHudTexEntry;

typedef struct SlotRankPromptEgCombatTextBoxState {
    u8 state;
    u8 text_alpha;
    s16 pos_x;
    s16 pos_y;
    s16 target_width;
    s16 cur_width;
    u8 target_height;
    u8 cur_height;
    const char *text;
} SlotRankPromptEgCombatTextBoxState;

typedef struct SlotRankPromptEgCombatPadInput {
    u8 dir[4];
    u8 btn_confirm;
    u8 btn_cross;
    u8 btn_square;
    u8 btn_cancel;
    u8 btn_l1;
    u8 btn_r1;
    u8 reserved_0a[6];
} SlotRankPromptEgCombatPadInput;

typedef struct EgCombatPartyEquipSlots {
    u8 category_slots[7];
    u8 equipped_sub_id;
} EgCombatPartyEquipSlots;

typedef struct EgCombatPartyStatus {
    u32 parity;
    u8 reserved_04[0x1C];
    s16 stat_a;
    s16 stat_b;
    u8 reserved_24[0x58];
    EgCombatPartyEquipSlots slots[2];
} EgCombatPartyStatus;

typedef struct EgCombatPartyBgmHeader {
    u8 parity_byte;
    u8 bgm_vol;
    u8 se_vol;
    u8 reserved_03;
} EgCombatPartyBgmHeader;

typedef struct EgCombatHudOverlay {
    u8 reserved_00[0x13];
    u8 active_categories[2];
    u8 reserved_15[0x1F];
    s16 mode_a[2];
    u8 reserved_38[4];
    s16 mode_b[2];
} EgCombatHudOverlay;

typedef struct EgCombatInventoryEntry {
    u8 reserved_00[3];
    u8 flag_byte;
    s16 val_04;
    u8 reserved_06[5];
    u8 bonus_ids[27];
    u8 pad_26;
    u8 lock_flag;
    u8 reserved_28[0x30];
    const char *desc_text;
    const char *label_text;
} EgCombatInventoryEntry;

typedef struct EgCombatInventoryBlock {
    EgCombatInventoryEntry *entries[2];
} EgCombatInventoryBlock;

typedef struct EgCombatMenuCameraBounds {
    f32 x_min;
    f32 y_min;
    f32 z_min;
    f32 x_max;
    f32 y_max;
    f32 z_max;
} EgCombatMenuCameraBounds;

typedef struct EgCombatMenuCameraState {
    u8 reserved_00[8];
    EgCombatMenuCameraBounds *bounds;
} EgCombatMenuCameraState;

typedef struct EgCombatSubsysRequest {
    u8 reserved_00[0x13];
    u8 ready_flag;
} EgCombatSubsysRequest;

typedef struct SlotRankPromptEgCombatStageObject {
    u8 reserved_00[0x12];
    s16 sort_depth;
    u8 reserved_14[0x1C];
} SlotRankPromptEgCombatStageObject;

typedef struct SlotRankPromptEgCombatRenderTargetEntry {
    void *actor;
    const char *name_ptr;
    s32 slot_index;
    s32 sort_depth;
    u32 flags;
} SlotRankPromptEgCombatRenderTargetEntry;

typedef struct SlotRankPromptEgCombatRenderTargetList {
    SlotRankPromptEgCombatRenderTargetEntry entries[128];
    s32 count;
} SlotRankPromptEgCombatRenderTargetList;

typedef struct SlotRankPromptEgCombatFadeTask {
    void *callback;
    u8 reserved_04[0x0C];
    u8 payload[0x30];
    s32 mode;
} SlotRankPromptEgCombatFadeTask;

typedef struct SlotRankPromptEgCombatRenderNode {
    void *callback;
    u8 reserved_04[4];
    u8 node_type;
    u8 reserved_09;
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[4];
    u32 *packet_buf;
    s16 pos_x;
    s16 pos_y;
    s32 value_18;
    s32 value_1c;
    s32 alpha_20;
    s32 alpha_24;
    u8 reserved_28[4];
    s32 coord_x_or_trigger_2c;
    s32 coord_y_30;
    u8 reserved_34;
    u8 fx_mode_35;
    u8 reserved_36[2];
    s32 tint_rgb_38;
    s32 priority;
    u8 reserved_40[8];
    s32 param_48;
} SlotRankPromptEgCombatRenderNode;

typedef struct EgCombatEquipSlotMenu {
    u8 mode;
    u8 reserved_01[0x0F];
    u8 state_10;
    u8 reserved_11[0x0F];
    u8 state_20;
    u8 reserved_21[0x0F];
    u8 slot_count;
    u8 slot_items[0x1E];
    u8 slot_sub_ids[0x0F];
    u8 selected_slot;
    u8 scroll_index;
    u8 reserved_60;
    u8 hold_flag;
    u8 reserved_62;
    u8 close_flag;
} EgCombatEquipSlotMenu;

typedef struct EgCombatRankPromptState {
    void (*callback)(struct EgCombatRankPromptState *prompt);
    u8 reserved_04[0x48];
    s32 voice_id;
} EgCombatRankPromptState;

typedef struct EgCombatDetailLayout {
    u8 reserved_00[0x20];
    s32 base_x;
    s32 base_y;
    s32 width;
    s32 reserved_2c;
    s32 reserved_30;
    s32 reserved_34;
    s32 reserved_38;
    s32 priority;
    s32 closed_flag;
} EgCombatDetailLayout;

typedef struct EgCombatDetailPanel {
    u8 reserved_00[0x10];
    EgCombatDetailLayout *layout;
    SlotRankPromptEgCombatRenderNode *bg_node;
    SlotRankPromptEgCombatRenderNode *title_node;
    SlotRankPromptEgCombatRenderNode *desc_node;
    SlotRankPromptEgCombatRenderNode *sub_node;
    SlotRankPromptEgCombatRenderNode *extra_nodes[3];
    SlotRankPromptEgCombatRenderNode *border_node;
    SlotRankPromptEgCombatRenderNode *header_node_a;
    SlotRankPromptEgCombatRenderNode *header_node_b;
    s32 reserved_3c;
    s32 item_id;
    s32 rect_params[4];
} EgCombatDetailPanel;

typedef struct EgCombatStatusPanel {
    u8 reserved_00[0x10];
    EgCombatDetailLayout *layout;
    u8 reserved_14[0x1C];
    s32 slot_mode;
    u8 reserved_34[0x0C];
} EgCombatStatusPanel;

typedef struct EgCombatGridSlotEntry {
    u8 reserved_00[0x30];
    s32 item_id;
    s32 item_param;
    s32 selected;
    u8 reserved_3c[0x0C];
    s32 param_48;
} EgCombatGridSlotEntry;

typedef struct EgCombatItemGridPanel {
    u8 reserved_00[0x1C];
    EgCombatGridSlotEntry *slots[80];
    u8 reserved_15c[0x24];
    s32 max_rows;
    s32 col_idx;
    s32 row_idx;
    s32 dirty_flag;
} EgCombatItemGridPanel;

typedef struct EgCombatPreviewSummary {
    u8 reserved_00[0x24];
    s32 item_id;
    u8 reserved_28[4];
    s32 item_param;
    s32 stat_val;
    u8 reserved_34[4];
    s32 active;
    s32 dirty;
} EgCombatPreviewSummary;

typedef struct EgCombatEquipMenuState {
    void (*callback)(struct EgCombatEquipMenuState *menu);
    u8 reserved_04[0x10];
    EgCombatStatusPanel *status_panel;
    EgCombatPreviewSummary *preview_summary;
    EgCombatItemGridPanel *item_grid;
    EgCombatDetailPanel *detail_panel;
    EgCombatStatusPanel *aux_panel;
    u8 reserved_28[0x24];
    s32 voice_id;
    s32 render_slot;
} EgCombatEquipMenuState;

typedef struct EgCombatListPanelHeader {
    u8 reserved_00[0x20];
    s32 text_x;
    u8 *label_buf;
    u8 reserved_28[0x14];
    s32 priority;
} EgCombatListPanelHeader;

typedef struct EgCombatTargetListCtrl {
    void (*callback)(struct EgCombatTargetListCtrl *ctrl);
    u8 reserved_04[0x0C];
    EgCombatListPanelHeader *header;
    SlotRankPromptEgCombatRenderNode *name_nodes[EGCOMBAT_W6_TARGET_LIST_ROWS];
    SlotRankPromptEgCombatRenderNode *value_nodes[EGCOMBAT_W6_TARGET_LIST_ROWS];
    SlotRankPromptEgCombatRenderNode *confirm_node;
    SlotRankPromptEgCombatRenderNode *up_arrow_node;
    SlotRankPromptEgCombatRenderNode *down_arrow_node;
    s32 cursor_idx;
    s32 prev_cursor_idx;
    s32 scroll_idx;
    s32 prev_scroll_idx;
    s32 refresh_needed;
    s32 blink_timer;
    s32 close_requested;
} EgCombatTargetListCtrl;

typedef struct EgCombatCursorHighlight {
    u8 reserved_00[0x0A];
    u8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[4];
    SlotRankPromptEgCombatRenderNode *main_node;
    SlotRankPromptEgCombatRenderNode *aux_node_14;
    SlotRankPromptEgCombatRenderNode *aux_node_18;
    SlotRankPromptEgCombatRenderNode *border_a;
    SlotRankPromptEgCombatRenderNode *border_b;
    s32 pos_x;
    s32 pos_y;
    s32 anim_phase;
    s32 reserved_30;
    s32 reserved_34;
    u32 cur_mask;
    u32 prev_mask;
    s32 blink_tick;
    s32 reserved_44;
    s32 hidden_flag;
    s32 active_state;
} EgCombatCursorHighlight;

typedef struct EgCombatActorMeshHeader {
    u8 reserved_00;
    u8 bone_count;
    u8 reserved_02[0x22];
    u8 *attach_data;
    u8 reserved_28[0x0C];
    s32 *sound_banks;
} EgCombatActorMeshHeader;

typedef struct SlotRankPromptEgCombatActorMeshCtx {
    u8 reserved_00[0x24];
    u8 *equip_data;
} SlotRankPromptEgCombatActorMeshCtx;

typedef struct EgCombatActorSubData {
    u8 reserved_00[4];
    u8 mode_byte;
} EgCombatActorSubData;

typedef struct SlotRankPromptEgCombatActionActor {
    u8 reserved_00[0x110];
    SlotRankPromptEgCombatActorMeshCtx *mesh_ctx;
    u8 reserved_114[4];
    EgCombatActorSubData *sub_data;
    u8 reserved_11c[0x20];
    s16 model_id;
    u8 reserved_13e[3];
    u8 actor_kind;
    u8 reserved_142[0x3E];
    s32 voice_active;
    s32 active_voice_id;
} SlotRankPromptEgCombatActionActor;

typedef struct SlotRankPromptEgCombatAnimScriptHeader {
    s16 anim_offsets[80];
    s32 hit_table_word_offset;
} SlotRankPromptEgCombatAnimScriptHeader;

typedef union EgCombatAnimScriptStream {
    SlotRankPromptEgCombatAnimScriptHeader header;
    s32 words[1];
    u8 bytes[1];
} EgCombatAnimScriptStream;

typedef struct SlotRankPromptEgCombatAnimTimeline {
    EgCombatAnimScriptStream *script;
    u8 *cursor;
} SlotRankPromptEgCombatAnimTimeline;

typedef struct EgCombatAnimFrameHeader {
    union {
        s32 end_sentinel;
        u16 frame_num;
    } tag;
    u8 fx_count;
    u8 hit_count;
    u8 snd_count;
    u8 reserved_07;
} EgCombatAnimFrameHeader;

typedef struct SlotRankPromptEgCombatAnimFxCmd {
    u8 bone_id;
    u8 fx_type;
    u16 param_a;
    u16 scale_tenths;
    u16 param_b;
} SlotRankPromptEgCombatAnimFxCmd;

typedef struct SlotRankPromptEgCombatAnimHitCmd {
    u8 arg_c;
    u8 arg_a;
    u8 arg_b;
    u8 reserved_03;
    s32 table_idx;
} SlotRankPromptEgCombatAnimHitCmd;

typedef struct SlotRankPromptEgCombatAnimSndCmd {
    u8 bank_raw;
    u8 sfx_id;
    u8 param;
    s8 pitch_byte;
} SlotRankPromptEgCombatAnimSndCmd;

typedef struct EgCombatLoadMenuState {
    u8 reserved_00[0x391];
    u8 menu_state;
    u8 reserved_392[2];
    u8 sub_mode;
    u8 reserved_395[0x31];
    u8 confirm_clear;
    u8 reserved_3c7[0x32];
    u8 next_menu_state;
    u8 exit_mode;
    u8 alt_state;
    u8 reserved_3fc[0xD4];
    u8 hud_slots[8];
    SlotRankPromptEgCombatTextBoxState text_box;
    u8 slot_alpha;
    u8 reserved_4e9;
    u8 confirm_flag;
    u8 reserved_4eb[5];
} EgCombatLoadMenuState;

typedef struct EgCombatModelSpec {
    u8 reserved_00[0x7C];
    f32 fx_scale;
    u8 reserved_80[0x70];
} EgCombatModelSpec;

extern SlotRankPromptEgCombatPadInput g_egcombat_color_slots;
extern s32 g_egfield_warp_sound_handle;
extern EgCombatPartyStatus g_egcore_party_status;
extern EgCombatInventoryBlock g_egscript_inventory_blocks[460];
extern EgCombatHudOverlay g_egcore_hud_overlay;
extern u32 g_egcombat_w6_prompt_slot_table[EGCOMBAT_W6_PROMPT_SLOT_COUNT];
extern SlotRankPromptEgCombatVec4f g_egcombat_w6_default_rect_vec;
extern EgCombatMenuCameraState *g_egcombat_w6_menu_camera_ptr;
extern u8 g_egcombat_w6_str_equip_hint[24];
extern u8 g_egcombat_w6_str_item_prefix[16];
extern u8 g_egcombat_w6_str_category_names[16][8];
extern SlotRankPromptEgCombatWindowSpriteStyle g_egcombat_dialog_title[2];
extern EgCombatBadgeStylePair g_egcombat_w6_badge_style_pair;
extern SlotRankPromptEgCombatRenderTargetList g_egcombat_render_targets;
extern EgCombatHudTexEntry g_egcombat_w6_hud_slot_tex_pair[2];
extern EgCombatHudGlyphSpec g_egcombat_w6_hud_glyph_table[56];
extern EgCombatModelSpec g_egcore_model_specs[1];
extern u32 g_egscript_gs_packet_table[16];
extern s32 g_egrender_command_pending;
extern u32 g_egcore_gif_buffer_index;
extern u32 g_egcore_gif_buffers[4];
extern u32 g_egcore_gif_cursor;
extern EgCombatSubsysRequest g_eganim_subsys_request;
extern s32 g_eganim_scene_slot;
extern s32 g_egequip_locked_target_id;
extern s32 g_egcombat_prev_menu_state;
extern u8 g_egcombat_w6_bgm_base_volume;

extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 sfx_id, s32 param_a, s32 param_b, s32 volume, s32 pan);
extern void EgCombat_InitTextBox(u8 *slot, s32 x, s32 y, s32 flags, const char *text);
extern void EgMenu_ResetPlayerRigEffects(void);
extern s32 FadeSlot_Allocate(u32 channel_id, u32 fade_mode, u32 duration);
extern s32 EgScript_GetOrSetSlotBrokenFlag(s32 slot_group, s32 item_id, s32 mode);
extern s32 EgScript_GetOrSetSlotByte04(s32 slot_group, s32 item_id, s32 mode);
extern s32 EgAi_UpdateSlotEntryCount(s32 encoded_id, s32 delta, s32 mode);
extern s32 ActiveVoice_IsPresent(s32 target_id);
extern s32 rand(void);
extern s32 FlagTable_GetBit(s32 group_index, s32 bit_index);
extern void FlagTable_SetBit(s32 group_index, s32 bit_index, s32 enabled);
extern void atof(s32 sound_id);
extern s32 EgStage_StepEquipPreviewLoad(s32 mode);
extern SlotRankPromptEgCombatRenderNode *EgMenu_CreateBodyVecNode(s32 type_id, const s32 *rect, const f32 *bounds, const SlotRankPromptEgCombatVec4f *vec_a, const SlotRankPromptEgCombatVec4f *vec_b);
extern void EgScript_SelectRenderSlot(s32 slot_index);
extern SlotRankPromptEgCombatRenderNode *EgMenu_CreateTextNode(s32 x, s32 y, const char *text, s32 alpha, s32 priority, s32 flags);
extern SlotRankPromptEgCombatRenderNode *EgMenu_CreateNumberNode(s32 x, s32 y, s32 value, s32 digits, s32 zero_pad, s32 alpha, u32 color, s32 priority);
extern SlotRankPromptEgCombatRenderNode *EgMenu_CreateSpriteNode(const void *tex_a, const void *tex_b, s32 x, s32 y, s32 priority, u32 color, s32 alpha);
extern SlotRankPromptEgCombatRenderNode *EgMenu_CreateSlideTask(
    const void *style_a,
    const void *style_b,
    s32 x,
    s32 mode,
    s32 y,
    s32 step,
    s32 *rect_params,
    s32 alpha,
    u32 color_a,
    u32 color_b);
extern void EgCombat_InitFadeTask(SlotRankPromptEgCombatFadeTask *task);
extern void EgCore_EmitDmaTexSprite(const void *tex_spec, const void *glyph_uv, s32 x, s32 y, u8 alpha, u32 color, s32 mode);
extern void EgCore_EvalEntityPartTransformA(SlotRankPromptEgCombatActionActor *actor, void *mesh_ctx, u8 bone_id, SlotRankPromptEgCombatVec4f *out_pos, SlotRankPromptEgCombatVec4f *out_rot);
extern SlotRankPromptEgCombatRenderNode *EgActor_AllocDrawPacket(
    SlotRankPromptEgCombatActionActor *actor,
    s32 fx_type,
    s32 param_a,
    s32 param_b,
    const SlotRankPromptEgCombatVec4f *pos,
    const SlotRankPromptEgCombatVec4f *vel,
    void (*cb)(void *, void *),
    f32 scale);
extern void EgRender_DispatchEffectSlot(s32 arg_a, s32 arg_b, s32 arg_c, const s32 *table_entry, SlotRankPromptEgCombatActionActor *actor);
extern s32 RangeRule_CheckValue(u32 category_id, s32 group_id, s32 test_value);
extern s32 EgWorld_PlaySoundEffectAtTarget(SlotRankPromptEgCombatActionActor *actor, u32 bank_val, s32 sfx_id, s32 param, s32 pitch, s32 vol, s32 pan, s32 aux, s32 flags);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void EgWorld_RunSelectMenuLoop(s32 mode);
extern void EgBoot_SetGsTex1(s32 reg, s32 lcm, s32 mxl, s32 mmag, s32 mmin, s32 mtba, s32 mip_l, s32 mip_k);
extern void EgCombat_UpdateAndDrawTextBox(SlotRankPromptEgCombatTextBoxState *box, s32 draw_mode);
extern s32 EgWorld_UpdateMemCardMenu(EgCombatSubsysRequest *req, SlotRankPromptEgCombatTextBoxState *box, u32 flag);
extern void EgScript_InitOverlayState(s32 show_alpha);
extern void EgWorld_StartStageBgm(s32 bgm_id);
extern void EgWorld_SetBgmMasterVolume(s32 se_vol);

extern void EgCombat_UpdatePromptChannel88(EgCombatRankPromptState *prompt);
extern void EgMenu_CloseTargetPreviewArrows(EgCombatRankPromptState *prompt);
extern void EgCombat_HandleMenuInput(EgCombatEquipMenuState *menu);
extern void EgMenu_ConfirmEquipAction(EgCombatEquipMenuState *menu);
extern void EgMenu_CancelTargetListPanel(EgCombatTargetListCtrl *ctrl);
extern void EgMenu_ConfirmEquipDetailSelect(EgCombatEquipMenuState *menu);
extern void EgMenu_WaitItemGridCloseForDialog(EgCombatEquipMenuState *menu);
extern void EgEquip_HandleAttackHitReaction(void *arg0, void *arg1);

static inline s32 egcombat_w6_pad_repeat_1f(u8 val) {
    return (val == 1U) || ((val >= EGCOMBAT_W6_PAD_REPEAT_MIN_1F) && ((val & 3U) == 0U));
}

static inline s32 egcombat_w6_pad_repeat_18(u8 val) {
    return (val == 1U) || ((val >= EGCOMBAT_W6_PAD_REPEAT_MIN_18) && ((val & 7U) == 0U));
}

static inline u32 egcombat_w6_pad_confirm_group_nonzero(const SlotRankPromptEgCombatPadInput *pad) {
    u32 packed = (u32)pad->btn_confirm | ((u32)pad->btn_cross << 8) | ((u32)pad->btn_cancel << 24);
    return packed;
}

static inline const char *egcombat_w6_u8_to_str(const u8 *ptr) {
    return (const char *)ptr;
}

static inline const void *egcombat_w6_void_ptr(const void *ptr) {
    return ptr;
}

static inline u8 *egcombat_w6_bytes_add(u8 *ptr, s32 offset) {
    return ptr + offset;
}

static inline const u8 *egcombat_w6_cbytes_add(const u8 *ptr, s32 offset) {
    return ptr + offset;
}

static inline u32 egcombat_w6_node_low24(const SlotRankPromptEgCombatRenderNode *node) {
    u32 val = (u32)node->pos_x | ((u32)(u16)node->pos_y << 16);
    return val & 0xFF00FFFFU;
}

static inline const EgCombatAnimFrameHeader *egcombat_w6_frame_header(const u8 *ptr) {
    return (const EgCombatAnimFrameHeader *)(const void *)ptr;
}

static inline const SlotRankPromptEgCombatAnimFxCmd *egcombat_w6_fx_cmd(const u8 *ptr) {
    return (const SlotRankPromptEgCombatAnimFxCmd *)(const void *)ptr;
}

static inline const SlotRankPromptEgCombatAnimHitCmd *egcombat_w6_hit_cmd(const u8 *ptr) {
    return (const SlotRankPromptEgCombatAnimHitCmd *)(const void *)ptr;
}

static inline const SlotRankPromptEgCombatAnimSndCmd *egcombat_w6_snd_cmd(const u8 *ptr) {
    return (const SlotRankPromptEgCombatAnimSndCmd *)(const void *)ptr;
}

static inline const EgCombatActorMeshHeader *egcombat_w6_mesh_header(const SlotRankPromptEgCombatAnimTimeline *timeline) {
    return (const EgCombatActorMeshHeader *)(const void *)timeline->script;
}

static inline u8 *egcombat_w6_timeline_offset(SlotRankPromptEgCombatAnimTimeline *timeline, s32 word_offset) {
    return timeline->script->bytes + (word_offset << 2);
}

static inline const s32 *egcombat_w6_timeline_words_at(const SlotRankPromptEgCombatAnimTimeline *timeline, s32 word_offset) {
    return &timeline->script->words[word_offset];
}

static inline u32 egcombat_w6_actor_sound_bank(const SlotRankPromptEgCombatActionActor *actor, s32 bank_idx) {
    const EgCombatActorMeshHeader *hdr = (const EgCombatActorMeshHeader *)(const void *)actor->mesh_ctx;
    return (u32)hdr->sound_banks[bank_idx];
}

static inline void egcombat_w6_set_render_node_tint(SlotRankPromptEgCombatRenderNode *node, u32 rgb) {
    node->tint_rgb_38 = (s32)rgb;
}

static inline const EgCombatPartyBgmHeader *egcombat_w6_party_bgm(const EgCombatPartyStatus *status) {
    return (const EgCombatPartyBgmHeader *)(const void *)status;
}

static inline SlotRankPromptEgCombatFadeTask *egcombat_w6_panel_as_fade_task(EgCombatListPanelHeader *hdr) {
    return (SlotRankPromptEgCombatFadeTask *)(void *)hdr;
}

static inline u8 *egcombat_w6_gif_buf_ptr(u32 addr) {
    return (u8 *)(uintptr_t)addr;
}

static inline s32 egcombat_w6_cbytes_add_s32(const u8 *ptr, s32 offset) {
    return (s32)(uintptr_t)(ptr + offset);
}

void EgCombat_UpdateEquipSlotMenu(EgCombatEquipSlotMenu *menu);
void EgCombat_InitEquipRankPrompt(EgCombatRankPromptState *prompt);
void EgCombat_InitEquipDetailPanel(EgCombatEquipMenuState *menu);
void EgCombat_UpdateRenderTargetList(EgCombatTargetListCtrl *ctrl);
void EgCombat_HandleItemGridInput(EgCombatEquipMenuState *menu);
void EgCombat_DrawEquipHudSlots(s32 slot_a, s32 slot_b, s32 slot_c, s32 slot_d, u8 *slot_states);
void EgCombat_UpdateCursorHighlight(EgCombatCursorHighlight *ctrl);
void EgCombat_StepWeaponActionTimeline(SlotRankPromptEgCombatActionActor *actor, s32 anim_id, s32 target_frame, SlotRankPromptEgCombatAnimTimeline *timeline);
void EgCombat_UpdateLoadMenuOverlay(EgCombatLoadMenuState *menu_state);

#endif /* EG_COMBAT_SLOT_RANK_PROMPT_H */
