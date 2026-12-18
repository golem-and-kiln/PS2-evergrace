#ifndef EG_ANIM_HUD_SLOT_OVERLAY_H
#define EG_ANIM_HUD_SLOT_OVERLAY_H

typedef struct {
    u32 r;
    u32 g;
    u32 b;
    u32 a;
} EgAnimHudRgba;

typedef union {
    u64 u64x2[2];
    u32 u32x4[4];
} EgAnimHudGifQuad;

typedef struct {
    u8 raw[32];
} EgAnimHudSpriteDesc;

typedef struct {
    u8 raw[0x20060];
} EgAnimHudTexPage;

typedef struct {
    u8 pad_00[0x101080];
    EgAnimHudTexPage pages[8];
} EgAnimHudTexArena;

typedef struct {
    u8 pad_00[0x40002];
    s8 slot_num;
    u8 pad_40003;
    s8 sub_num;
    u8 pad_40005[15];
    u32 mode_word;
    u8 pad_40018[8];
    u32 alpha_table[256];
} EgAnimHudTexWork;

typedef struct {
    u8 slots[8];
} EgAnimEquipSet;

typedef struct {
    u32 mode_flags;
    s16 base_stats[10];
    u8 pad_18[12];
    u16 power_bonus;
    u8 pad_26[54];
    s16 equip_bonus[10];
    u8 pad_70[4];
    s32 total_weight;
    s32 total_value;
    EgAnimEquipSet sets[2];
} EgAnimEquipPreviewState;

typedef struct {
    u8 pad_00[14];
    u16 stat_0e;
    u16 stat_10;
    u16 pad_12;
    u16 stat_14;
} EgAnimEquipItemData;

typedef struct {
    u8 pad_00[4];
    u32 tint_word;
    u8 pad_08[9];
    u8 left_arrow_state_11;
    u8 right_arrow_state_12;
    u8 hud_flag_13;
    u8 hud_alert_flag_14;
    u8 pad_15[31];
    s16 state_34;
    s16 state_36;
    s16 state_38;
    s16 state_3a;
    s16 state_3c;
    s16 state_3e;
    s16 stat_40[2];
} EgAnimEquipWindowState;

typedef struct {
    u8 pad_00[0x40004];
    s8 layer_slot;
    u8 pad_40005[47];
    u32 alpha_a;
    u32 alpha_b;
} EgAnimBgTexState;

typedef struct {
    u8 pad_00[0xA0540];
    EgAnimHudTexPage primary_page;
    u8 pad_c05a0[0x360];
    EgAnimHudTexPage layer_pages[8];
} EgAnimBgTexArena;

extern EgAnimHudTexWork *g_eganim_tex_work_buf;
extern EgAnimHudTexArena *g_eganim_tex_slots;
extern EgAnimHudGifQuad *g_egcore_gif_buffers[2];
extern EgAnimHudSpriteDesc g_eganim_fullscreen_sprite_desc;
extern const char g_eganim_slot_fmt[];
extern u32 g_egcore_gif_buffer_index;
extern EgAnimEquipPreviewState g_egcore_party_status;
extern EgAnimEquipItemData *g_egscript_inventory_blocks[500][2];
extern EgAnimEquipWindowState g_egcore_hud_overlay;
extern u16 g_egcore_overlay_timer;
extern u32 g_eganim_window_tint_word;
extern EgAnimHudGifQuad g_egcore_zbuf_base_page;
extern EgAnimHudSpriteDesc g_eganim_window_slices[9];
extern s32 g_egcore_display_env_flag;
extern EgAnimHudGifQuad g_eganim_zbuf_restore_b;
extern EgAnimBgTexState *g_eganim_hud_menu_layout;
extern EgAnimBgTexArena *g_eganim_bg_tex_arena;
extern EgAnimHudSpriteDesc g_eganim_bg_sprite_descs[2];

extern void EgField_UploadTexAndClut(EgAnimHudTexPage *page);
extern EgAnimHudGifQuad *EgBoot_AppendSpriteGifQuad(EgAnimHudGifQuad *packet, EgAnimHudSpriteDesc *desc, EgAnimHudRgba *color, s32 x, s32 y, s32 w, s32 h);
extern void GifDma_SendScratchpadChain(EgAnimHudGifQuad *packet, s32 qwc);
extern s32 sprintf(char *out_buf, const char *fmt, ...);
extern const char *Font_DecodeNextGlyph(const char *text, u16 *out_glyph);
extern void EgBoot_DrawGlyphGrid(u16 *glyphs, EgAnimHudRgba *color, s32 x, s32 y, s32 scale_x, s32 scale_y, s32 space, s32 flag, s32 count);
extern void EgAi_RebuildInventorySlotEntries(void);
extern void EgAnim_RecalcPartyEquipStats(void);

void EgAnim_RenderHudSlotOverlay(void);
void EgAnim_InitEquipmentPreviewStats(void);
void EgAnim_DrawMenuWindowFrame(s32 x, s32 y, s32 w, s32 h);
void EgAnim_RenderDualBgLayerPass(void);

#endif /* EG_ANIM_HUD_SLOT_OVERLAY_H */
