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
    u8 flag_11;
    u8 flag_12;
    u8 flag_13;
    u8 flag_14;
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

extern EgAnimHudTexWork *g_eganim_hud_tex_work;
extern EgAnimHudTexArena *g_eganim_hud_tex_arena;
extern EgAnimHudGifQuad *g_eganim_hud_dma_buffers[2];
extern EgAnimHudSpriteDesc g_eganim_hud_sprite_desc;
extern const char g_eganim_slot_fmt[];
extern s32 g_eganim_active_buffer;
extern EgAnimEquipPreviewState g_eganim_equip_preview;
extern EgAnimEquipItemData *g_eganim_item_param_table[500][2];
extern EgAnimEquipWindowState g_eganim_equip_window_state;
extern u16 g_eganim_cached_power_bonus;
extern u32 g_eganim_window_tint_word;
extern EgAnimHudGifQuad g_eganim_zbuf_restore_a;
extern EgAnimHudSpriteDesc g_eganim_window_slices[9];
extern s32 g_eganim_alt_zbuf_flag;
extern EgAnimHudGifQuad g_eganim_zbuf_restore_b;
extern EgAnimBgTexState *g_eganim_bg_tex_state;
extern EgAnimBgTexArena *g_eganim_bg_tex_arena;
extern EgAnimHudSpriteDesc g_eganim_bg_sprite_descs[2];

extern void EgAnim_PrepareHudTexture(EgAnimHudTexPage *page);
extern EgAnimHudGifQuad *EgAnim_AppendHudSprite(EgAnimHudGifQuad *packet, EgAnimHudSpriteDesc *desc, EgAnimHudRgba *color, s32 x, s32 y, s32 w, s32 h);
extern void EgAnim_SubmitHudGif(EgAnimHudGifQuad *packet, s32 qwc);
extern s32 sprintf(char *out_buf, const char *fmt, ...);
extern const char *EgAnim_DecodeGlyphEx(const char *text, u16 *out_glyph);
extern void EgAnim_DrawHudGlyphList(u16 *glyphs, EgAnimHudRgba *color, s32 x, s32 y, s32 scale_x, s32 scale_y, s32 space, s32 flag, s32 count);
extern void EgAnim_RefreshEquipLoadout(void);
extern void EgAnim_ComputeEquipModifiers(void);

void EgAnim_RenderHudSlotOverlay(void);
void EgAnim_InitEquipmentPreviewStats(void);
void EgAnim_DrawMenuWindowFrame(s32 x, s32 y, s32 w, s32 h);
void EgAnim_RenderDualBgLayerPass(void);

#endif /* EG_ANIM_HUD_SLOT_OVERLAY_H */
