#ifndef EG_ANIM_DRAW_FADE_HUD_H
#define EG_ANIM_DRAW_FADE_HUD_H

#include "common.h"

typedef union EgAnimW7SpriteQword {
    u64 u64x2[2];
    u32 u32x4[4];
} EgAnimW7SpriteQword;

typedef struct EgAnimW7Rgba {
    u32 r;
    u32 g;
    u32 b;
    u32 a;
} EgAnimW7Rgba;

typedef struct EgAnimW7SpriteDesc {
    u8 header[8];
    s32 width_08;
    s32 height_0c;
    u8 payload[16];
} EgAnimW7SpriteDesc;

typedef struct EgAnimW7BoxRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgAnimW7BoxRect;

typedef struct EgAnimW7Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgAnimW7Vec4;

typedef struct EgAnimW7RenderDesc {
    u8 reserved_00[0xF0];
    u8 resist_f0[4];
} EgAnimW7RenderDesc;

typedef struct EgAnimW7RenderRig {
    u8 reserved_00[0x24];
    EgAnimW7RenderDesc *properties;
} EgAnimW7RenderRig;

typedef struct EgAnimW7RenderActor {
    u8 reserved_000[0x110];
    EgAnimW7RenderRig *rig;
    u8 reserved_114[0x2D];
    u8 state_141;
} EgAnimW7RenderActor;

typedef struct EgAnimW7RenderPacket {
    u16 tag_bits;
    u16 tag_pad_02;
    s16 result_half;
    u16 tag_pad_06;
    EgAnimW7RenderActor *actor;
    f32 depth;
    EgAnimW7Vec4 vec_primary;
    EgAnimW7Vec4 vec_secondary;
    void *callback;
    u8 pad_alpha;
    u8 mode_attr;
    u8 skip_stage1;
    u8 pad_tail[0x09];
} EgAnimW7RenderPacket;

typedef struct EgAnimW7PartyStatus {
    u32 flags_00;
    u16 base_04[2];
    u16 base_08[2];
    u16 base_0c[2];
    u16 base_10[2];
    u16 base_14[2];
    s16 stat_18;
    s16 stat_1a;
    s16 stat_1c;
    s16 stat_1e;
    s16 stat_20;
    s16 stat_22;
    s16 stat_24;
    s16 stat_26;
    u8 pad_28[4];
    s16 elem_2c;
    s16 elem_2e;
    s16 elem_30;
    s16 elem_32;
    s16 elem_34;
    s16 attr_36;
    s16 attr_38;
    s16 attr_3a;
    s16 res_3c;
    s16 res_3e;
    s16 res_40;
    s16 res_42;
    s16 def_44;
    s16 def_46;
    s16 def_48;
    s16 def_4a;
    s16 def_4c;
    s16 def_4e;
    s16 def_50;
    s16 def_52;
    s16 def_54;
    u16 equip_flags_56;
    s8 elem_dir_x_58;
    s8 elem_dir_y_59;
    s16 elem_bias_5a;
    u8 pad_5c[4];
    u16 timer_60[2];
    u16 timer_64[2];
    u16 timer_68[2];
    u16 timer_6c[2];
    u8 rate_70;
    u8 rate_71;
    u8 rate_72;
    u8 pad_73[9];
} EgAnimW7PartyStatus;

typedef struct EgAnimW7ItemParam {
    u8 pad_00[0x0E];
    u16 stat_0e;
    u16 stat_10;
    u16 stat_12;
    u16 stat_14;
    u16 stat_16;
    u8 pad_18[8];
    u8 rate_20;
    u8 rate_21;
    u8 rate_22;
    u8 pad_23[0x1D];
    u16 bonus_40;
    u16 bonus_42;
    u16 flags_44;
    u16 bonus_46;
    u16 bonus_48;
    u16 bonus_4a;
    u16 bonus_4c;
    u16 bonus_4e;
    u16 bonus_50;
} EgAnimW7ItemParam;

typedef struct EgAnimW7PlayerStatus {
    u8 pad_00[0x24];
    s16 stat_24;
    u8 pad_26[0x1A];
    u8 action_mode_40;
    u8 pad_41[0x2F];
    s8 state_70;
    u8 pad_71[2];
    s8 state_73;
    u8 pad_74[0x20];
    f32 float_94;
    u8 pad_98[2];
    s16 short_9a;
} EgAnimW7PlayerStatus;

typedef struct EgAnimW7HudOverlay {
    u8 pad_00[0x1A];
    s16 timer_targets[5];
    u8 pad_24[4];
    u8 counter_28;
} EgAnimW7HudOverlay;

typedef struct EgAnimW7SpawnSubNode {
    u8 pad_00[6];
    u16 mode_06;
} EgAnimW7SpawnSubNode;

typedef struct EgAnimW7SpawnPos {
    u8 pad_00[0x118];
    EgAnimW7SpawnSubNode *node_118;
    u8 pad_11c[0x184];
    s16 stat_2a0;
    u8 pad_2a2[4];
    s16 stat_2a6;
} EgAnimW7SpawnPos;

typedef struct EgAnimW7StreamMonitor {
    u32 flags_00;
    u8 window_hidden_04;
    u8 pad_05[7];
    u8 bob_period_0c;
    u8 pad_0d;
    u8 bob_phase_0e;
    u8 skip_gif_flush_0f;
    u8 pad_10[0x14];
    u8 cursor_layout_mode_24;
    u8 cursor_base_row_25;
    u8 cursor_row_offset_26;
    u8 pad_27[9];
    s16 x_30;
    s16 y_32;
    s16 w_34;
    s16 w_36;
    s16 pad_38;
    s16 h_3a;
    u8 pad_3c[0x8C];
    u8 glyph_buf_c8[0x3C0];
    u8 attr_buf_488[0x100];
} EgAnimW7StreamMonitor;

typedef struct EgAnimW7DrawQueueEntry {
    u8 mode_00;
    u8 pad_01[3];
    s16 tbp_04;
    s16 val_06;
    s16 w_08;
    s16 h_0a;
    s16 stride_0c;
    s16 lines_0e;
    union {
        struct {
            s16 val_10;
            s16 val_12;
        } s16_pair;
        void *src_10;
    };
    void *src_14;
} EgAnimW7DrawQueueEntry;

typedef struct EgAnimW7TexWorkBuf {
    u8 pad_00[0x40001];
    u8 state_01;
    s8 target_idx_02;
    s8 next_idx_03;
    s8 max_idx_04;
    u8 pad_05[11];
    u32 frame_counter_10;
    s32 fade_alpha_14;
    u8 pad_18[8];
    s32 slot_alphas_20[8];
} EgAnimW7TexWorkBuf;

typedef struct EgAnimW7HudMenuLayout {
    u8 pad_00[0x40003];
    u8 flags_03;
    u8 pad_04[0x10];
    u32 val_14;
    u8 pad_18[8];
    u32 alpha_20;
} EgAnimW7HudMenuLayout;

typedef struct EgAnimW7PanelStatus {
    u8 pad_00[0x40];
    s32 state_40;
} EgAnimW7PanelStatus;

typedef struct EgAnimW7SpriteSlot {
    u8 pad_00[6];
    u8 dismiss_06;
    u8 alpha_07;
} EgAnimW7SpriteSlot;

typedef struct EgAnimW7DetailSpriteWidget {
    void (*update_fn)(struct EgAnimW7DetailSpriteWidget *widget);
    u8 active;
    u8 pad_05[11];
    EgAnimW7PanelStatus *panel;
    EgAnimW7SpriteSlot *sprite_a;
    EgAnimW7SpriteSlot *sprite_b;
    EgAnimW7SpriteSlot *sprite_c;
    u64 tex0_20;
    s32 item_id_28;
    s32 pos_x_2c;
    s32 pos_y_30;
    s32 layer_z_34;
    u8 alpha_38;
    u8 draw_pending_39;
    u8 pad_3a[2];
} EgAnimW7DetailSpriteWidget;

typedef struct EgAnimW7FadeChild {
    u8 pad_00[0x20];
    u8 dismiss_20;
} EgAnimW7FadeChild;

typedef struct EgAnimW7CameraScrollVel {
    u8 pad_00[0x14];
    f32 pos_14;
    u8 pad_18[0x0C];
    f32 step_24;
    u8 pad_28[8];
    f32 vel_30;
    f32 vel_34;
    f32 vel_38;
    u8 pad_3c[0x34];
    f32 max_z_70;
} EgAnimW7CameraScrollVel;

typedef struct EgAnimW7CameraNode {
    u8 pad_00[0x14];
    EgAnimW7CameraScrollVel *vel_ptr_14;
    u8 dismiss_18;
    u8 pad_19[3];
} EgAnimW7CameraNode;

typedef struct EgAnimW7PanelRef {
    u8 pad_00[0x40];
    s32 state_40;
} EgAnimW7PanelRef;

typedef struct EgAnimW7DualFadeSubObj {
    EgAnimW7SpriteSlot *ptrs_00[8];
    EgAnimW7SpriteSlot *ptrs_20[8];
    EgAnimW7SpriteSlot *extra_40[7];
    EgAnimW7PanelRef *panel_5c[7];
    EgAnimW7PanelRef *panels_78[4];
} EgAnimW7DualFadeSubObj;

typedef struct EgAnimW7DualFadeSubContainer {
    u8 pad_00[0x06];
    u8 dismiss_06;
    u8 pad_07[0x09];
    EgAnimW7DualFadeSubObj obj;
} EgAnimW7DualFadeSubContainer;

typedef struct EgAnimW7DualFadeBody {
    f32 delta_00;
    f32 delta_04;
    f32 delta_08;
    u8 pad_0c[0x24];
    EgAnimW7FadeChild *child_30;
    EgAnimW7CameraNode *cam_node_34;
    void *fade_38;
    void *fade_3c;
    EgAnimW7SpriteSlot *slots_40[12];
    EgAnimW7DualFadeSubContainer *sub_70;
    u8 pad_74[0x10];
    s8 paused_84;
    u8 pad_85[3];
} EgAnimW7DualFadeBody;

typedef struct EgAnimW7DualFadeTask {
    void (*callback)(struct EgAnimW7DualFadeTask *task);
    u8 pad_04[0x0C];
    EgAnimW7DualFadeBody body;
    f32 limit_x_98;
    f32 limit_y_9c;
    f32 limit_z_a0;
} EgAnimW7DualFadeTask;

typedef struct EgAnimW7TextureBank {
    u8 pad_00[0x0C];
    u32 fallback_off_0c;
    u8 pad_10[0x20];
    u32 entry_offsets_30[256];
} EgAnimW7TextureBank;

/* Existing canonical globals */
extern EgAnimW7PartyStatus g_egcore_party_status;
extern u8 g_eganim_overlay_bank_slots[2][8];
extern EgAnimW7ItemParam *g_egscript_inventory_blocks[500][2];
extern EgAnimW7SpawnPos g_egfield_spawn_pos;
extern s32 g_egcore_overlay_locked;
extern EgAnimW7PlayerStatus g_egfield_player_status;
extern EgAnimW7HudOverlay g_egcore_hud_overlay;
extern u32 g_egequip_default_state_id;
extern EgAnimW7StreamMonitor g_eganim_stream_monitor;
extern s32 g_eganim_stream_box_x;
extern s32 g_eganim_stream_box_y;
extern s32 g_eganim_stream_pos_x;
extern s32 g_eganim_stream_pos_y;
extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern s32 g_egcore_display_env_flag;
extern EgAnimW7SpriteQword g_eganim_zbuf_restore_b;
extern EgAnimW7SpriteQword g_egcore_zbuf_base_page;
extern s32 g_eganim_draw_queue_count;
extern EgAnimW7TexWorkBuf *g_eganim_tex_work_buf;
extern u8 g_egcombat_color_slots[16];
extern s32 g_egfield_warp_sound_handle;
extern EgAnimW7HudMenuLayout *g_eganim_hud_menu_layout;
extern EgAnimW7TextureBank *g_eganim_texture_bank;
extern u8 g_eganim_icon_lookup[256];

/* New globals in Band 0x19 Wave 7 */
extern f32 g_eganim_w7_stream_bob_phase_a;
extern f32 g_eganim_w7_stream_bob_phase_b;
extern f32 g_eganim_w7_two_pi;
extern f32 g_eganim_w7_scroll_reset_pos;
extern f32 g_eganim_w7_scroll_rate_fast;
extern f32 g_eganim_w7_scroll_rate_slow;
extern EgAnimW7SpriteQword g_eganim_w7_stream_cursor_uvs[4];
extern EgAnimW7SpriteDesc g_eganim_w7_hud_panel_descs[3];
extern EgAnimW7SpriteDesc g_eganim_w7_hud_gauge_desc;
extern EgAnimW7SpriteDesc g_eganim_w7_equip_frame_descs[2];
extern EgAnimW7SpriteDesc g_eganim_w7_equip_slot_descs[4];
extern f32 g_eganim_w7_preview_x_coords[3];
extern f32 g_eganim_w7_preview_y_coords[3];
extern u64 g_eganim_w7_preview_tex0_qwords[3];
extern EgAnimW7SpriteQword g_eganim_w7_equip_rgba_qword;
extern EgAnimW7DrawQueueEntry g_eganim_w7_draw_queue[];

/* Callees */
extern s32 EgScript_GetOrSetSlotBrokenFlag(s32 slot_group, s32 target_value, s32 mode);
extern void EgScript_UpdateEquipDurability(s32 slot_group, s32 mode, s32 param);
extern s32 rand(void);
extern void EgAnim_DrawMenuWindowFrame(s32 x, s32 y, s32 w, s32 h);
extern void EgAnim_DrawTextGrid(void *glyph_buf, void *attr_buf, s32 box_x, s32 box_y, s32 pos_x, s32 pos_y, u32 flags);
extern f32 EgUtil_WrapAngle(f32 angle);
extern f32 sinf(f32 angle);
extern EgAnimW7SpriteQword *EgBoot_AppendSpriteGifQuad(
    EgAnimW7SpriteQword *out_pkt,
    const EgAnimW7SpriteQword *uv_pair,
    const EgAnimW7SpriteQword *rgba_qword,
    s32 x0,
    s32 y0,
    s32 width,
    s32 height);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern void EgBoot_UploadGsTexture(void *src, s32 tbp, s32 dsax, s32 dsay, s32 width, s32 height, s32 psm);
extern void EgBoot_CopyGsVramImage(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 sp0);
extern void Memory_CopyBytes(u8 *dst, const u8 *src, u32 byte_count);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern s32 Math_StepTowardS32(s32 target, s32 *current, s32 step);
extern void EgWorld_StartFadeOut(void *task);
extern void EgWorld_FinishDualFadeTask(EgAnimW7DualFadeTask *task);
extern EgAnimW7DetailSpriteWidget *PoolAlpha_AllocSlot(void);
extern EgAnimW7PanelStatus *EgWorld_CreateWindowRectTask(const EgAnimW7BoxRect *rect, u32 color_a, u32 color_b, u32 color_c, s32 layer_z);
extern u32 GlobalFlag_TestBitMask(s32 bit_index);
extern void EgField_UploadTexAndClut(void *tex_entry);
extern void TaskNode_ResetTransform(void *task);
extern void EgAnim_InitListMenuSprites(EgAnimW7DetailSpriteWidget *widget);

/* Inline helpers (keep raw casts / 0x7000* out of .c) */
static inline EgAnimW7SpriteQword *eganim_w7_gif_qword_buf(u32 idx) {
    return (EgAnimW7SpriteQword *)(void *)g_egcore_gif_buffers[idx];
}

static inline void eganim_w7_write_qword_u64(EgAnimW7SpriteQword *qword, u64 lo, u64 hi) {
    qword->u64x2[0] = lo;
    qword->u64x2[1] = hi;
}

static inline void eganim_w7_write_qword_u32(EgAnimW7SpriteQword *qword, u32 w0, u32 w1, u32 w2, u32 w3) {
    qword->u32x4[0] = w0;
    qword->u32x4[1] = w1;
    qword->u32x4[2] = w2;
    qword->u32x4[3] = w3;
}

static inline const EgAnimW7SpriteQword *eganim_w7_desc_as_qwords(const EgAnimW7SpriteDesc *desc) {
    return (const EgAnimW7SpriteQword *)(const void *)desc;
}

static inline const EgAnimW7SpriteQword *eganim_w7_rgba_as_qword(const EgAnimW7Rgba *rgba) {
    return (const EgAnimW7SpriteQword *)(const void *)rgba;
}

static inline void eganim_w7_send_scratchpad(const EgAnimW7SpriteQword *base, const EgAnimW7SpriteQword *end) {
    u32 qwc = (u32)(((uintptr_t)end - (uintptr_t)base) >> 4);
    GifDma_SendScratchpadChain((u32)(uintptr_t)base, qwc);
}

static inline void eganim_w7_toggle_gif_buffer(void) {
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
}

static inline u8 *eganim_w7_scratchpad_base(void) {
    return (u8 *)(uintptr_t)0x70000000U;
}

static inline void eganim_w7_copy_128(u8 *dst, const u8 *src) {
    u32 i;
    for (i = 0U; i < 0x80U; i++) {
        dst[i] = src[i];
    }
}

static inline const u8 *eganim_w7_void_as_u8(const void *ptr) {
    return (const u8 *)ptr;
}

static inline void *eganim_w7_tex_bank_entry(EgAnimW7TextureBank *bank, u32 byte_offset) {
    return (void *)((u8 *)bank + byte_offset);
}

static inline void eganim_w7_write_tex0_at(void *entry, u64 tex0) {
    *(u64 *)(void *)((u8 *)entry + 0x10U) = tex0;
}

/* Lifted functions */
void EgAnim_RenderStreamOverlay(void);
void EgAnim_ProcessDrawQueue(void);
void EgAnim_RecalcPartyEquipStats(void);
void EgAnim_EnqueueRenderPacket(EgAnimW7RenderPacket *packet);
void EgAnim_UpdateStatusTimersAndRegen(void);
u32 EgAnim_UpdateTexWorkFadeState(void);
void EgAnim_DrawHudPanels(u32 alpha);
void EgAnim_DrawHudGaugeBar(void);
void EgAnim_DrawEquipSlotIcons(s32 slot_a, s32 slot_b);
EgAnimW7DetailSpriteWidget *EgAnim_CreateDetailSpriteWidget(
    s32 item_id,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    s32 init_now,
    s32 layer_z);
void EgAnim_UpdateDualFadeTask(EgAnimW7DualFadeTask *task);

#endif /* EG_ANIM_DRAW_FADE_HUD_H */
