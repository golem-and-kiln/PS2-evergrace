#ifndef EG_STAGE_PAUSE_LOOP_DRAW_H
#define EG_STAGE_PAUSE_LOOP_DRAW_H

#include <stdint.h>
#include <string.h>
#include <math.h>
#include "common.h"

#define EGSTAGE_W8_DMAC_D2_CHCR (*(volatile u32 *)0x1000A000U)
#define EGSTAGE_W8_DMAC_CHCR_ACTIVE 0x100U
#define EGSTAGE_W8_PREVIEW_PHASE_MOD 0x14DU
#define EGSTAGE_W8_GLOW_PHASE_MOD 0x58U
#define EGSTAGE_W8_PAD_REPEAT_MIN 0x1FU

typedef struct EgStageW8Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgStageW8Vec4;

typedef struct EgStageW8Matrix4 {
    EgStageW8Vec4 rows[4];
} EgStageW8Matrix4;

typedef struct EgStageW8RenderData {
    EgStageW8Matrix4 mat_a;
    EgStageW8Matrix4 mat_b;
} EgStageW8RenderData;

typedef struct EgStageW8HighlightCtrl {
    u32 pad_00[4];
    f32 intensity;
} EgStageW8HighlightCtrl;

typedef struct EgStageW8AnimState {
    u8 pad_00[4];
    u8 state_04;
    u8 pad_05;
    u16 frame_06;
    u16 duration_08;
} EgStageW8AnimState;

typedef struct EgStageW8EntityNode {
    EgStageW8Vec4 pos;
    EgStageW8Vec4 prev_pos;
    EgStageW8Vec4 rot;
    EgStageW8Vec4 scale;
    u8 pad_40[0xC0];
    EgStageW8Vec4 color_100;
    void *model_data_110;
    u32 pad_114;
    EgStageW8AnimState *anim_state_118;
    EgStageW8HighlightCtrl *highlight_ctrl;
    EgStageW8RenderData *render_data;
    u8 pad_124[0x17C];
    u16 saved_hp_timer_2a0;
    u16 pad_2a2;
} EgStageW8EntityNode;

typedef struct EgStageW8TextBoxState {
    u8 state;
    u8 text_alpha;
    s16 pos_x;
    s16 pos_y;
    s16 target_width;
    s16 cur_width;
    u8 target_height;
    u8 cur_height;
    const u8 *text;
} EgStageW8TextBoxState;

typedef struct EgStageW8MainPanel {
    u8 pad_00[8];
    EgStageW8TextBoxState text_box;
    u8 alpha;
    u8 tab_mode;
    u8 cursor;
    u8 sub_cursor;
    u8 timer_c;
    u8 timer_d;
    u8 timer_e;
    u8 timer_f;
} EgStageW8MainPanel;

typedef struct EgStageW8Panel400 {
    u8 pad_00[8];
    u8 state;
    u8 pad_09[0x0F];
    u8 alpha;
    u8 pad_19[3];
} EgStageW8Panel400;

typedef struct EgStageW8EquipSlotPos {
    s16 x;
    s16 y;
} EgStageW8EquipSlotPos;

/* Embedded sub-struct inside EgStageW8PauseMenu starting at parent +0x41C (pending_431 == parent +0x431). */
typedef struct EgStageW8EquipState {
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
    u8 pending_431;
    u8 scroll_offset;
    u8 scroll_dir;
    EgStageW8EquipSlotPos slot_pos[5];
} EgStageW8EquipState;

typedef struct EgStageW8StatusState {
    u8 pad_00[8];
    EgStageW8TextBoxState text_box;
    u8 alpha;
    u8 selected_slot;
    u8 tab_1a;
    u8 count_1b;
    u8 scroll_1c;
    u8 pad_1d[0x0B];
} EgStageW8StatusState;

/* Embedded sub-struct inside EgStageW8PauseMenu starting at parent +0x470 (fade_wait_a8/a9 == parent +0x4A8/+0x4A9). */
typedef struct EgStageW8ItemState {
    u8 pad_00[8];
    u8 max_count;
    u8 pad_09[0x2F];
    u8 fade_wait_a8;
    u8 fade_wait_a9;
    u8 pad_3a[6];
} EgStageW8ItemState;

typedef void (*EgStageW8DrawCb)(void);
typedef void (*EgStageW8NodeCallback)(void *node);

typedef struct EgStageW8SubMenu {
    u8 pad_00[0x0C];
    f32 scale_w_0c;
    u8 pad_10[0x110];
    EgStageW8RenderData *render_data_120;
    EgStageW8DrawCb cb_124;
    EgStageW8DrawCb cb_128;
    EgStageW8DrawCb cb_12c;
    EgStageW8DrawCb cb_130;
    u8 pad_134[0x1C];
    EgStageW8Vec4 saved_pos_150;
    EgStageW8Vec4 saved_rot_160;
    EgStageW8Vec4 saved_cam_pos_170;
    EgStageW8Vec4 saved_cam_target_180;
    EgStageW8Matrix4 saved_mat_190;
    EgStageW8Matrix4 saved_mat_1d0;
    EgStageW8Matrix4 preview_light_a_210;
    EgStageW8Matrix4 preview_light_b_250;
    u8 pad_290[0x100];
    u8 panel_lit_flag_390;
    u8 menu_state;
    u8 repeat_state;
    u8 anim_x_393;
    u8 equip_394;
    u8 lock_timer;
    s16 preview_angle;
    EgStageW8TextBoxState text_box_398;
    EgStageW8TextBoxState text_box_3a8;
    u32 saved_pool_cursor_3b8;
    u32 saved_slice_cursor_3bc;
    u8 slot_valid[5];
    u8 active_side_3c5;
    u8 slot_active_3c6;
    u8 pad_3c7[5];
    f32 saved_intensity_3cc;
    u32 saved_frame_id_3d0;
    u8 pad_3d4[0x0A];
    u8 active_side_3de;
    u8 equip_changed;
    EgStageW8MainPanel main_panel;
    EgStageW8Panel400 panel;
    EgStageW8EquipState equip;
    EgStageW8StatusState status;
    EgStageW8ItemState item;
    u8 pad_4b0[4];
    u8 text_box_state_4b4;
    u8 pad_4b5[0x0F];
    u8 sub_overlay_4c4;
    u8 sub_mode_4c5;
    u8 cursor_4c6;
    u8 sub_val_4c7;
    u8 sub_state_4c8;
    u8 pad_4c9[0x1F];
    u8 submenu_lock_4e8;
    u8 pad_4e9;
    u8 confirm_lock_4ea;
    u8 pad_4eb[5];
} EgStageW8SubMenu;

typedef struct EgStageW8OverlayConfig {
    u8 pad_00[0x10];
    u8 active;
    u8 mode_flag;
    u8 pad_12[0x1A];
    f32 primary_alpha;
    u8 pad_30[0x0C];
    f32 scale_w;
    u8 pad_40[0x0C];
    f32 secondary_alpha;
} EgStageW8OverlayConfig;

typedef struct EgStageW8ScriptFlags {
    u8 active;
    u8 sub_flag;
    s16 timer;
} EgStageW8ScriptFlags;

typedef struct EgStageW8PartyStatus {
    u32 flags_00;
    u8 pad_04[0x20];
    u16 hp_24;
    u8 pad_26[0x66];
} EgStageW8PartyStatus;

typedef struct EgStageW8HudOverlay {
    u32 pad_00;
    u32 window_tint_04;
    u8 pad_08[0x0D];
    u8 category_15;
    s16 rank_16;
    s16 stat_sum_18;
    u8 pad_1a[0x12];
    u32 flags_2c;
    u32 pad_30;
    s16 save_slot_34[2];
    s16 save_area_38[2];
    s16 save_target_3c[2];
    s16 saved_hp_40[2];
} EgStageW8HudOverlay;

typedef struct EgStageW8PlayerStatus {
    u8 pad_00[0x18];
    s32 timer_18;
    s32 timer_1c;
    u8 pad_20[0x20];
    u8 move_mode;
    u8 pad_41[3];
} EgStageW8PlayerStatus;

typedef struct EgStageW8PlayerRig {
    u8 pad_00[2];
    u8 rig_valid_02;
    u8 pad_03[0x3D];
} EgStageW8PlayerRig;

typedef struct EgStageW8PadInput {
    u8 dir_up;
    u8 dir_down;
    u8 dir_left;
    u8 dir_right;
    u8 btn_confirm;
    u8 btn_cross;
    u8 btn_square;
    u8 btn_cancel;
} EgStageW8PadInput;

typedef struct EgStageW8HudGlyphSpec {
    s16 dx;
    s16 dy;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgStageW8HudGlyphSpec;

typedef struct EgStageW8CamXform {
    EgStageW8Vec4 pos;
    EgStageW8Vec4 rot;
} EgStageW8CamXform;

_Static_assert(sizeof(EgStageW8Vec4) == 0x10, "EgStageW8Vec4 size");
_Static_assert(sizeof(EgStageW8Matrix4) == 0x40, "EgStageW8Matrix4 size");
_Static_assert(sizeof(EgStageW8RenderData) == 0x80, "EgStageW8RenderData size");
_Static_assert(sizeof(EgStageW8OverlayConfig) == 0x50, "EgStageW8OverlayConfig size");
_Static_assert(sizeof(EgStageW8ScriptFlags) == 0x04, "EgStageW8ScriptFlags size");
_Static_assert(sizeof(EgStageW8PartyStatus) == 0x8C, "EgStageW8PartyStatus size");
_Static_assert(sizeof(EgStageW8HudOverlay) == 0x44, "EgStageW8HudOverlay size");
_Static_assert(sizeof(EgStageW8PlayerStatus) == 0x44, "EgStageW8PlayerStatus size");
_Static_assert(sizeof(EgStageW8PlayerRig) == 0x40, "EgStageW8PlayerRig size");
_Static_assert(sizeof(EgStageW8PadInput) == 0x08, "EgStageW8PadInput size");
_Static_assert(sizeof(EgStageW8HudGlyphSpec) == 0x14, "EgStageW8HudGlyphSpec size");
_Static_assert(sizeof(EgStageW8CamXform) == 0x20, "EgStageW8CamXform size");
_Static_assert(sizeof(EgStageW8EquipSlotPos) == 0x04, "EgStageW8EquipSlotPos size");
_Static_assert(sizeof(EgStageW8EquipState) == 0x2C, "EgStageW8EquipState size");

/* Existing canonical globals */
extern s32 g_egfield_dialog_flag;
extern u8 g_egrender_input_trigger;
extern u32 g_egequip_default_state_id;
extern s32 g_egfield_warp_sound_handle;
extern EgStageW8ScriptFlags g_eganim_script_paused;
extern EgStageW8OverlayConfig g_egscript_overlay_config;
extern EgStageW8EntityNode g_egfield_spawn_pos;
extern EgStageW8PlayerRig g_egfield_player_rigs[11];
extern EgStageW8PartyStatus g_egcore_party_status;
extern EgStageW8Vec4 g_egfield_w8_cam_pos[2];
extern EgStageW8PlayerStatus g_egfield_player_status;
extern u32 g_egcore_draw_pool_cursor;
extern u32 g_egcore_draw_slice_cursor;
extern u32 g_egai_w6_render_ctx_base[];
extern EgStageW8Matrix4 g_egboot_vif_init_block_a;
extern EgStageW8Matrix4 g_egboot_vif_init_block_b;
extern EgStageW8HudOverlay g_egcore_hud_overlay;
extern EgStageW8SubMenu g_egcombat_submenu;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_cursor;
extern u64 g_egmenu_w7_hud_tex0_base;
extern u64 g_egcombat_w6_hud_slot_tex_pair[2];
extern EgStageW8HudGlyphSpec g_egcombat_w6_hud_glyph_table[56];
extern EgStageW8AnimState *g_egmenu_fx_player_state;
extern EgStageW8PadInput g_egcombat_color_slots[2];
extern u16 g_egequip_reward_table;
extern u16 g_eganim_default_area;
extern u16 g_egequip_locked_target_id;
extern s32 g_eganim_scene_slot;
extern s32 g_egcombat_prev_menu_state;
extern u8 g_eganim_subsys_request;

/* New globals in Band 0x15 Wave 8 */
extern u64 g_egstage_w8_hud_tex0_dim_tbl[3];
extern u64 g_egstage_w8_hud_tex0_lit_tbl[6];
extern EgStageW8HudGlyphSpec g_egstage_w8_hud_glyph_a[18];
extern EgStageW8HudGlyphSpec g_egstage_w8_swap_box_glyphs[2];
extern EgStageW8CamXform g_egstage_w8_menu_cam_xform;
extern u8 *g_egstage_w8_dialog_state_ptr;
extern const u8 g_egstage_w8_str_d_daruis[];
extern const u8 g_egstage_w8_str_r_sharline[];
extern const u8 g_egstage_w8_str_r_daruis[];
extern const u8 g_egstage_w8_str_d_sharline[];
extern const u8 g_egstage_w8_str_swap_prompt[];

/* External callees */
extern void EgEquip_UpdateLockedTarget(void);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern void EgScript_InitOverlayState(s32 show_alpha);
extern s32 EgBoot_SyncAndSwapDisplayBuffers(s32 frame_cycles);
extern void EgField_UpdatePausedPlayerIdle(void);
extern void EgBoot_UpdateFogMipAndOverlayState(void);
extern void EgBoot_StepAndRenderFrame(s32 mode);
extern void EgAnim_ProcessDrawQueue(void);
extern void EgWorld_UpdateSoundChannels(void);
extern s32 sceGsSyncPath(s32 mode, u16 timeout);
extern void FlushCache(s32 mode);
extern void EgWorld_AdvanceAllActiveChannelFlags(void);
extern void EgRender_ClearObjectSlots(EgStageW8EntityNode *node);
extern void EgField_UpdateUpperBodyAim(s32 mode_param);
extern u32 Memory_AlignUp(u32 value, u32 alignment);
extern s32 EgCore_InitEntitySlot(void *slot, void *rig, s32 kind, const EgStageW8Vec4 *p0, const EgStageW8Vec4 *p1, const EgStageW8Vec4 *scale);
extern void EgCore_InitProbeVolume(const void *unused_ctx, void *probe);
extern void EgMenu_UploadVramTextures(u32 mask);
extern void EgScript_ScanMinimumSlot(EgStageW8SubMenu *submenu);
extern s32 EgScript_RebuildEquipSlotList(u8 *selection);
extern void EgCore_UpdateModelMatrixAndQuad(EgStageW8EntityNode *node);
extern void EgCore_ClearHudTempBuffer(void);
extern void EgBoot_UpdateViewScreenMatrices(s32 use_shake_offset);
extern u32 EgUtil_NextCounter(void);
extern void EgCore_UpdateHudOverlay(s32 mode);
extern void EgCore_DrawHudOverlayAndRadar(s32 mode);
extern void EgStage_UpdateAndDrawHelpMenu(EgStageW8SubMenu *submenu);
extern void EgMenu_RenderEquipmentMenu(EgStageW8SubMenu *submenu);
extern void EgMenu_RenderStatusMenu(EgStageW8SubMenu *submenu);
extern void EgStage_UpdateAndDrawItemMenu(EgStageW8SubMenu *submenu);
extern void EgMenu_RenderConfigMenu(EgStageW8SubMenu *submenu);
extern void EgCombat_UpdateLoadMenuOverlay(EgStageW8SubMenu *submenu);
extern void EgCombat_UpdateAndDrawTextBox(EgStageW8TextBoxState *box, s32 draw_mode);
extern void EgBoot_DispatchOverlayCmd(void);
extern void EgWorld_PollPadInputsAndSyncSlots(void);
extern void EgMenu_ClearDrawPackets(void);
extern void EgRender_AssignObjectSlots(EgStageW8EntityNode *node);
extern void EgWorld_ApplyRemappedTables(s32 mode);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern s32 EgCombat_UpdateAllRenderSlots(s32 param);
extern void EgMenu_RebuildPlayer0FullEquipSlots(void);
extern void EgAnim_RecalcPartyEquipStats(void);
extern const u8 *StringTable_GetEntry(s32 category, s32 string_index);
extern void EgCombat_InitTextBox(EgStageW8TextBoxState *box, s32 pos_x, s32 pos_y, s32 text_alpha, const u8 *text);
extern void EgBoot_SubmitGifTriplet(u32 reg0, u32 reg1, u32 shifted_val);
extern void EgBoot_SetGsTest(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void EgCore_EmitDmaTexSprite(const void *tex_spec, const void *glyph_uv, s32 x, s32 y, s32 alpha, u32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void EgCombat_DrawEquipHudSlots(s32 slot_a, s32 slot_b, s32 slot_c, s32 slot_d, u8 *slot_states);
extern s32 EgField_UpdateEntityAnim(EgStageW8EntityNode *entity, s32 anim_id, s32 step_param);
extern void EgMenu_RenderEquipPreview(EgStageW8SubMenu *submenu);
extern void EgBoot_DispatchNodeRender(void *node, s32 mode, EgStageW8NodeCallback callback);
extern void EgMenu_StepAndDrawTextBox(EgStageW8TextBoxState *box);
extern void EgCore_EmitDmaRotatedTexQuad(const void *tex_spec, const void *glyph_uv, s32 x, s32 y, s32 alpha, u32 color, s32 z_val);
extern void EgCore_DrawFormattedText(const u8 *text, s32 x, s32 y, s32 z, s32 flags, s32 skip_lines, s32 pulse_enable);
extern s32 FlagTable_GetBit(s32 group_index, s32 bit_index);
extern void EgMenu_InitEmptyTextBox(EgStageW8TextBoxState *box);
extern s32 PackedLookup_FindFirstActive(s32 slot_group, s32 slot_number);
extern f32 sinf(f32 angle);

extern void EgBoot_LightClampVerts(void);
extern void EgBoot_TransformProjectClipVerts(void);
extern void EgBoot_SubmitMeshGifTextured(void);
extern void EgBoot_UpdateNodeTransformPiZXY(void *node);

/* Pure inline helpers */
static inline void egstage_w8_wait_gif_dma(void) {
    while ((EGSTAGE_W8_DMAC_D2_CHCR & EGSTAGE_W8_DMAC_CHCR_ACTIVE) != 0U) {
    }
}

static inline void egstage_w8_reset_gif_cursor(void) {
    g_egcore_gif_cursor = (u32)(uintptr_t)g_egcore_gif_buffers[g_egcore_gif_buffer_index];
}

static inline EgStageW8RenderData *egstage_w8_alloc_render_data(void) {
    u32 aligned = Memory_AlignUp(g_egcore_draw_slice_cursor, 0x10U);
    g_egcore_draw_slice_cursor = aligned + 0x80U;
    return (EgStageW8RenderData *)(uintptr_t)aligned;
}

static inline u8 *egstage_w8_main_panel_bytes(EgStageW8MainPanel *panel) {
    return (u8 *)(void *)panel;
}

static inline s32 egstage_w8_pad_repeat(u8 val) {
    return (val == 1U) || ((val >= EGSTAGE_W8_PAD_REPEAT_MIN) && ((val & 3U) == 0U));
}

static inline u32 egstage_w8_pad_confirm_cross_cancel_mask(const EgStageW8PadInput *pad) {
    u32 word;
    memcpy(&word, &pad->btn_confirm, sizeof(word));
    return word & 0xFF00FFFFU;
}

static inline u32 egstage_w8_panel_timers_df_mask(const EgStageW8MainPanel *panel) {
    u32 word;
    memcpy(&word, &panel->timer_c, sizeof(word));
    return word & 0xFF00FF00U;
}

static inline u32 egstage_w8_glow_color(void) {
    u32 phase = g_egequip_default_state_id % EGSTAGE_W8_GLOW_PHASE_MOD;
    f32 angle = (f32)phase / 14.0f;
    return (u32)((s32)(sinf(angle) * 64.0f) + 0x6C);
}

static inline f32 egstage_w8_bits_to_f32(u32 bits) {
    f32 out;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

s32 EgStage_RunPauseMenuLoop(void);
void EgStage_UpdateAndDrawMainMenu(EgStageW8SubMenu *submenu);

#endif /* EG_STAGE_PAUSE_LOOP_DRAW_H */
