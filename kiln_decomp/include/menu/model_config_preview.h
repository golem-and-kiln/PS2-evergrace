#ifndef EG_MENU_MODEL_CONFIG_PREVIEW_H
#define EG_MENU_MODEL_CONFIG_PREVIEW_H

#include "common.h"
#include <string.h>

#define EGMENU_W9_GIF_D2_CHCR ((volatile u32 *)(uintptr_t)0x1000A000U)
#define EGMENU_W9_GIF_D2_MADR ((volatile u32 *)(uintptr_t)0x1000A010U)
#define EGMENU_W9_GIF_D2_QWC  ((volatile u32 *)(uintptr_t)0x1000A020U)
#define EGMENU_W9_DMAC_CHCR_ACTIVE 0x100U

#define EGMENU_W9_PKT_SCISSOR_PHYS 0x01B173F0U
#define EGMENU_W9_PKT_SCISSOR_UNCACHED ((volatile EgMenuW9ScissorPacket *)(uintptr_t)0x21B173F0U)

#define EGMENU_W9_CONFIG_ROW_COUNT 5
#define EGMENU_W9_KEY_CONFIG_SLOT_MIN 4
#define EGMENU_W9_KEY_CONFIG_SLOT_MAX 12
#define EGMENU_W9_SLOT_CACHE_LEN 128

typedef struct EgMenuW9Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgMenuW9Vec4;

typedef struct EgMenuW9EnvMatrices {
    EgMenuW9Vec4 rows[16];
} EgMenuW9EnvMatrices;

typedef struct EgMenuW9ViewportRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgMenuW9ViewportRect;

typedef struct EgMenuW9BoundsPair {
    EgMenuW9Vec4 min_vec;
    EgMenuW9Vec4 max_vec;
} EgMenuW9BoundsPair;

typedef struct EgMenuW9MeshCtx {
    EgMenuW9Vec4 pos_offset;
    EgMenuW9Vec4 reserved_10;
    EgMenuW9Vec4 rot_vec;
    u8 reserved_30[0xE0];
} EgMenuW9MeshCtx;

typedef struct EgMenuW9ScissorPacket {
    u32 gif_lo;
    u32 gif_hi;
    u32 reg_lo;
    u32 reg_hi;
    u64 xyoffset;
    u64 xyoffset_addr;
    u64 scissor;
    u64 scissor_addr;
} EgMenuW9ScissorPacket;

typedef struct EgMenuW9DisplayEnv {
    u8 pad_00[0x80];
    u64 regs_a[4];
    u8 pad_a0[0x150];
    u64 regs_b[4];
    u8 pad_210[0xF0];
} EgMenuW9DisplayEnv;

typedef struct EgMenuW9HudGlyphSpec {
    s16 dx;
    s16 dy;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgMenuW9HudGlyphSpec;

typedef struct EgMenuW9TextBoxState {
    u8 state;
    u8 text_alpha;
    s16 pos_x;
    s16 pos_y;
    s16 target_width;
    s16 cur_width;
    u8 target_height;
    u8 cur_height;
    const char *text;
} EgMenuW9TextBoxState;

typedef struct EgMenuW9OptionsState {
    u8 pad_00[8];
    EgMenuW9TextBoxState text_box;
    u8 alpha;
    u8 cursor_row;
    u8 sub_cursor;
    u8 sub_value;
    u8 pad_1c[4];
    u8 key_bind_bytes[4];
} EgMenuW9OptionsState;

typedef struct EgMenuW9SubMenu {
    u8 pad_00[0x391];
    u8 menu_state;
    u8 pad_392;
    u8 anim_x_393;
    u8 pad_394[0x14];
    u8 text_box_3a8[0x10];
    u8 pad_3b8[0x43];
    u8 active_tab_kind_3fb;
    u8 pad_3fc[0xB0];
    EgMenuW9OptionsState options;
} EgMenuW9SubMenu;

typedef struct EgMenuW9HudOverlay {
    u32 pad_00;
    u32 window_tint_04;
    u8 pad_08[0x24];
    u32 flags_2c;
    u8 pad_30[0x14];
    u8 raw_44[16];
} EgMenuW9HudOverlay;

typedef struct EgMenuW9PartyStatus {
    u32 flags_00;
    u8 bgm_vol;
    u8 se_vol;
    u8 pad_06[0x86];
    u8 window_rgb[3];
    u8 pad_8f;
} EgMenuW9PartyStatus;

typedef struct EgMenuW9LoadReq {
    u8 slot_index;
    u8 item_id;
    u8 category_id;
    u8 pad_03[2];
    u8 player_idx;
    u8 sound_enable;
    u8 pad_07[0x11];
    u32 pool_end_addr;
    u32 slice_end_addr;
} EgMenuW9LoadReq;

typedef struct EgMenuW9EquipMeshEntry {
    u32 sector_a;
    u32 size_a;
    u32 sector_b;
    u32 sector_c;
    u32 size_b;
    u32 size_c;
    u32 sector_d;
    u32 size_d;
} EgMenuW9EquipMeshEntry;

typedef struct EgMenuW9RigPart {
    u16 pad_00;
    s16 item_id_02;
    u8 pad_04[0x20];
    void *inv_entry_24;
    u32 *attach_data_28;
    u8 pad_2c[4];
    u32 *tex_bank_30;
    u8 pad_34[0x0C];
} EgMenuW9RigPart;

typedef struct EgMenuW9EquipSlot {
    u8 pad_00[0x110];
    EgMenuW9RigPart *rig_110;
    u8 pad_114[4];
    u32 anim_state_118;
    u32 fade_ctrl_11c;
    u32 render_data_120;
    void (*cb_124)(void);
    u32 cb_128;
    void (*cb_12c)(void);
    void (*cb_130)(void);
    u8 pad_134[0x1C];
} EgMenuW9EquipSlot;

typedef struct EgMenuW9RenderSlot {
    u8 pad_00[0x24];
    u32 *pool_ptr_24;
    u8 pad_28[8];
    u32 tex_buf_30;
    u8 pad_34[0x0C];
} EgMenuW9RenderSlot;

_Static_assert(sizeof(EgMenuW9EnvMatrices) == 0x100, "EgMenuW9EnvMatrices size");
_Static_assert(sizeof(EgMenuW9ScissorPacket) == 0x30, "EgMenuW9ScissorPacket size");
_Static_assert(sizeof(EgMenuW9EquipMeshEntry) == 0x20, "EgMenuW9EquipMeshEntry size");

/* Existing canonical globals */
extern EgMenuW9DisplayEnv g_egcore_display_env;
extern EgMenuW9HudOverlay g_egcore_hud_overlay;
extern EgMenuW9EnvMatrices g_egfield_env_matrices;
extern void *g_egscript_inventory_blocks[10][100][2];
extern s32 g_egfield_w7_equip_slot_id_remaps[22];
extern EgMenuW9MeshCtx g_egworld_w7_mesh_ctx;
extern u64 g_egmenu_w7_hud_tex0_base;
extern u64 g_egmenu_w7_hud_tex0_digits;
extern EgMenuW9HudGlyphSpec g_egcombat_w6_hud_glyph_table[64];
extern EgMenuW9PartyStatus g_egcore_party_status;
extern u8 g_egfield_spawn_pos[0x300];
extern u8 g_egboot_root_scene_node[0x300];
extern EgMenuW9RigPart g_egfield_player_rigs[10];
extern EgMenuW9EquipSlot g_egfield_equip_slots[15];
extern EgMenuW9RigPart g_egrender_secondary_templates[10];
extern EgMenuW9EquipSlot g_egmenu_alt_sub_entities[15];
extern s32 g_egfield_upper_bone_indices[2];
extern s32 g_egfield_w7_upper_bone_indices_p1[2];
extern u8 g_egactor_lookup_table_a[256];
extern s32 g_egscript_gs_packet_table[16];
extern s32 g_egfield_warp_sound_handle;
extern u8 g_egfield_pad_mode;
extern f32 g_eganim_shared_scalar;
extern s32 g_egcore_display_env_flag;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[4];
extern s32 g_eganim_active_buffer;
extern u32 *g_egcore_draw_pool_cursor;
extern void *g_egcore_draw_slice_cursor;
extern u32 g_egcore_gif_cursor;
extern EgMenuW9EquipMeshEntry *g_egfield_w7_equip_mesh_table_ptr;
extern u32 *g_egmenu_w6_equip_bg_tex;
extern u32 *g_egfield_w7_equip_tex_bank_a0;
extern u32 *g_egfield_w7_equip_tex_bank_a1;
extern u32 *g_egfield_w7_equip_tex_bank_b0;
extern u32 *g_egfield_w7_equip_tex_bank_c0;
extern u32 *g_egfield_w7_equip_tex_bank_c1;
extern EgMenuW9RenderSlot *g_egscript_render_slot_pool;
extern s32 g_egcombat_active_render_slot;
extern u32 g_egcombat_slot_counters[16];

/* New Wave 9 globals */
extern const char g_egmenu_w9_str_sound_volume[];
extern const char g_egmenu_w9_str_vibration_ctrl[];
extern const char g_egmenu_w9_str_button_analog[];
extern const char g_egmenu_w9_str_window_colors[];
extern const char g_egmenu_w9_str_key_config[];
extern const char g_egmenu_w9_str_stereo[];
extern const char g_egmenu_w9_str_mono[];
extern const char g_egmenu_w9_str_analog[];
extern const char g_egmenu_w9_str_key_action_camera_view[];
extern const char g_egmenu_w9_str_key_action_event[];
extern const char g_egmenu_w9_str_key_action_dash[];
extern const char g_egmenu_w9_str_key_action_palmira[];
extern const char g_egmenu_w9_str_key_action_use_item[];
extern const char g_egmenu_w9_str_key_action_easy_change[];
extern const char g_egmenu_w9_str_key_action_move_cam[];
extern const char g_egmenu_w9_str_key_action_cam_dist[];
extern const EgMenuW9Vec4 g_egmenu_w9_unit_scale_vec;
extern const char g_egmenu_w9_str_empty[];
extern const char g_egmenu_w9_str_bgm[];
extern const char g_egmenu_w9_str_se[];
extern const char g_egmenu_w9_str_on[];
extern const char g_egmenu_w9_str_off[];
extern const char g_egmenu_w9_str_set[];
extern const char g_egmenu_w9_str_test[];
extern const char g_egmenu_w9_str_end[];
extern const char g_egmenu_w9_str_color_r[];
extern const char g_egmenu_w9_str_color_g[];
extern const char g_egmenu_w9_str_color_b[];
extern const char g_egmenu_w9_str_btn_circle_or_f[];
extern const char g_egmenu_w9_str_btn_cross_or_c[];
extern const char g_egmenu_w9_str_btn_tri_or_t[];
extern const char g_egmenu_w9_str_btn_sq_or_s[];
extern const char g_egmenu_w9_str_btn_l1[];
extern const char g_egmenu_w9_str_btn_l2[];
extern const char g_egmenu_w9_str_btn_r1[];
extern const char g_egmenu_w9_str_btn_r2[];
extern const char g_egmenu_w9_str_key_y[];
extern const char g_egmenu_w9_str_key_b[];
extern const char g_egmenu_w9_str_key_action_fwd[];
extern const char g_egmenu_w9_str_key_action_left[];
extern const char g_egmenu_w9_str_key_action_right[];
extern const char g_egmenu_w9_str_key_action_attack[];
extern s32 g_egmenu_w9_slot_tags[EGMENU_W9_SLOT_CACHE_LEN];
extern u32 g_egmenu_w9_slot_buffers[EGMENU_W9_SLOT_CACHE_LEN];

/* External callees */
extern void EgBoot_SetGsTest(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern s32 EgBoot_DownloadGsTexture(void *dst, s32 sbp, s32 ssax, s32 ssay, s32 width, s32 height, s32 psm);
extern void EgBoot_UploadNodeEquipTexture(EgMenuW9MeshCtx *ctx);
extern void EgBoot_DispatchNodeRender(EgMenuW9MeshCtx *ctx, s32 mode, void (*callback)(void));
extern void EgBoot_LightClampVerts(void);
extern void EgBoot_UpdateNodeTransformFlip(void);
extern void EgBoot_UpdateNodeTransformModeB(void);
extern void EgBoot_SubmitMeshGifTextured(void);
extern void EgBoot_TransformProjectClipVerts(void);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void EgCore_EmitDmaShadedColorRect(s32 x, s32 y, s32 w, s32 h, s32 mode, s32 c0, s32 c1, s32 c2, s32 c3, s32 z_val);
extern void *EgCore_BeginGifTexPacket(const u64 *tex0_data);
extern void EgCore_EmitDmaTexSprite(const void *tex_spec, const void *glyph_uv, s32 x, s32 y, s32 alpha, u32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void EgCore_DrawDigitString(s32 value, s32 flags, s32 x, s32 y, s32 color, s32 z_val);
extern void EgCore_DrawFormattedText(const char *text, s32 x, s32 y, s32 alpha, s32 z_val, s32 color, s32 glow);
extern s32 EgCore_InitDrawSlot(void *rig, s32 kind, s32 item_id, s32 slot_idx);
extern s32 EgCore_InitEntitySlot(EgMenuW9EquipSlot *slot, EgMenuW9RigPart *rig, s32 kind, const EgMenuW9Vec4 *p0, const EgMenuW9Vec4 *p1, const EgMenuW9Vec4 *scale);
extern void EgCore_ScrollModelUvCoords(void *rig, s32 delta_u, s32 delta_v);
extern s32 EgField_CancelActiveEntityAction(EgMenuW9MeshCtx *ctx, s32 mode);
extern s32 EgField_AllocTrackLink(EgMenuW9RigPart *rig, s32 target_id);
extern void *EgField_AdvancePacketChainA(void *packet, u32 count);
extern void *EgField_AdvancePacketChainB(void *packet, u32 count);
extern void *EgField_OffsetTexPacketChain(void *head, u32 tbp_offset, u32 cbp_offset, u32 count);
extern void EgField_UpdateSkyMatrices(void);
extern s32 EgScript_GetGroupSlotByte04(s32 cat_a, s32 cat_b, s32 item_idx);
extern void EgScript_FreeSlotTag(s32 tag);
extern s32 EgScript_AllocSlotTag(s32 tag);
struct EgStageW9SubMenu;
extern void EgStage_UpdateOptionsMenuInput(struct EgStageW9SubMenu *submenu);

static inline void egmenu_w9_update_options_menu_input(EgMenuW9SubMenu *menu) {
    EgStage_UpdateOptionsMenuInput((struct EgStageW9SubMenu *)(void *)menu);
}
extern void EgCombat_InitTextBox(u8 *slot, s32 x, s32 y, s32 flags, const char *text);
extern void EgCombat_UpdateAndDrawTextBox(EgMenuW9TextBoxState *box, s32 draw_mode);
extern void EgCombat_DrawEquipHudSlots(s32 slot_a, s32 slot_b, s32 slot_c, s32 slot_d, EgMenuW9OptionsState *opt);
extern const char *StringTable_GetEntry(s32 category, s32 string_index);
extern void EgMenu_RegisterQueueSlot(s32 player_idx, s32 slot_idx, s32 tag, s32 entry_id, u32 buf_addr);
extern void EgCombat_ResetQueueRow(s32 bank_index, s32 row_index);
extern void EgMenu_InitActionTimeline(void *attach_slot, u32 *cursor_ptr);
extern s32 EgWorld_ReloadSoundHandleBank(s32 *handle_out, u32 *buf, u32 bank_id);
extern s32 EgWorld_StopAndReleaseSoundHandle(s32 *handle);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 sfx_id, s32 param_a, s32 param_b, s32 volume, s32 pan);
extern s32 EgWorld_PollAndReleaseActiveVoice(s32 wait_flag);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern u32 Memory_AlignUp(u32 address, s32 alignment);
extern void EgUtil_StartCdRead(s32 channel, void *dst_buf, s32 mode, s32 transfer_size);
extern s32 EgUtil_PollCdStream(s32 channel);
extern s32 sceGsSyncPath(s32 mode, s32 timeout);
extern char *strcat(char *dst, const char *src);

static inline void egmenu_w9_reset_gif_cursor(void) {
    g_egcore_gif_cursor = (u32)(uintptr_t)g_egcore_gif_buffers[g_egcore_gif_buffer_index];
}

static inline u8 egmenu_w9_party_vib_byte(const EgMenuW9PartyStatus *ps) {
    return ps->pad_06[0];
}

static inline u32 egmenu_w9_key_bind_word(const EgMenuW9OptionsState *opt) {
    u32 val;
    memcpy(&val, opt->key_bind_bytes, sizeof(val));
    return val;
}

static inline void egmenu_w9_wait_dmac_d2(void) {
    while ((*EGMENU_W9_GIF_D2_CHCR & EGMENU_W9_DMAC_CHCR_ACTIVE) != 0U) {
    }
}

static inline void egmenu_w9_kick_dmac_d2(u32 madr_phys, u32 qwc) {
    *EGMENU_W9_GIF_D2_QWC = qwc;
    *EGMENU_W9_GIF_D2_MADR = madr_phys;
    *EGMENU_W9_GIF_D2_CHCR = EGMENU_W9_DMAC_CHCR_ACTIVE;
}

static inline u32 egmenu_w9_ptr_word_diff(u32 end_addr, const void *start) {
    return (end_addr - (u32)(uintptr_t)start) >> 2;
}

static inline void egmenu_w9_zero_rig(EgMenuW9RigPart *rig) {
    Memory_ZeroWords((u32 *)(void *)rig, 0x10U);
}

static inline void egmenu_w9_zero_slot(EgMenuW9EquipSlot *slot) {
    Memory_ZeroWords((u32 *)(void *)slot, 0x54U);
}

static inline void *egmenu_w9_actor_attach_slot(u8 *actor_base, s32 slot_idx) {
    return (void *)(actor_base + 0x1E0 + (slot_idx << 4));
}

static inline void egmenu_w9_advance_pool_qwords(u32 byte_offset) {
    u8 *base = (u8 *)(void *)g_egcore_draw_pool_cursor;
    g_egcore_draw_pool_cursor = (u32 *)(void *)(base + byte_offset);
}

static inline void egmenu_w9_advance_slice_bytes(s32 byte_offset) {
    u8 *base = (u8 *)g_egcore_draw_slice_cursor;
    g_egcore_draw_slice_cursor = (void *)(base + byte_offset);
}

static inline void *egmenu_w9_packet_after_header(u32 *packet_cursor) {
    return (void *)(packet_cursor + 4);
}

static inline void egmenu_w9_set_slot_callbacks(EgMenuW9EquipSlot *slot) {
    slot->cb_124 = EgBoot_TransformProjectClipVerts;
    slot->cb_12c = EgBoot_LightClampVerts;
    slot->cb_130 = EgBoot_SubmitMeshGifTextured;
    slot->cb_128 = 0U;
}

static inline EgMenuW9EquipSlot *egmenu_w9_spawn_body_slot(void) {
    return (EgMenuW9EquipSlot *)(void *)g_egfield_spawn_pos;
}

static inline EgMenuW9EquipSlot *egmenu_w9_root_body_slot(void) {
    return (EgMenuW9EquipSlot *)(void *)g_egboot_root_scene_node;
}

static inline void egmenu_w9_zero_slice_words(u32 end_addr) {
    u32 count = egmenu_w9_ptr_word_diff(end_addr, g_egcore_draw_slice_cursor);
    Memory_ZeroWords((u32 *)g_egcore_draw_slice_cursor, count);
}

static inline u32 *egmenu_w9_advance_packet_chain(s32 tag, void *packet_data, u32 packet_count) {
    if (tag < 0x38) {
        return (u32 *)EgField_AdvancePacketChainA(packet_data, packet_count);
    }
    return (u32 *)EgField_AdvancePacketChainB(packet_data, packet_count);
}

/* Lifted functions */
void EgMenu_RenderConfigMenu(EgMenuW9SubMenu *menu);
void EgMenu_RenderModelPreview(s32 mode, const EgMenuW9ViewportRect *rect, const EgMenuW9Vec4 *rot_vec, const EgMenuW9BoundsPair *bounds);
s32 EgMenu_LoadEquipSlotModel(const EgMenuW9LoadReq *req, s32 sync_mode);

#endif /* EG_MENU_MODEL_CONFIG_PREVIEW_H */
