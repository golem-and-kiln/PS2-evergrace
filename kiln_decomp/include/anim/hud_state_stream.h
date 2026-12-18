#ifndef EG_ANIM_HUD_STATE_STREAM_H
#define EG_ANIM_HUD_STATE_STREAM_H

#include "common.h"

typedef struct EgAnimW11CoordPair {
    f32 coords[2];
} EgAnimW11CoordPair;

typedef struct EgAnimW11HudMenuLayout {
    u8 pad_00000[0x40001];
    u8 state_40001;
    u8 prev_state_40002;
    s8 selected_slot_40003;
    s8 confirm_cursor_40004;
    s8 confirm_target_40005;
    s8 max_confirm_idx_40006;
    u8 input_ready_40007;
    u8 pad_40008[0x0C];
    s32 frame_counter_40014;
    f32 pos_x_40018;
    f32 pos_y_4001c;
    s32 cursor_alpha_40020;
    s32 pad_hold_frames_40024[4];
    s32 confirm_alpha_a_40034;
    s32 confirm_alpha_b_40038;
    u8 pad_4003c[0x08];
    EgAnimW11CoordPair x_coords_40044[12];
} EgAnimW11HudMenuLayout;

typedef struct EgAnimW11BgTexPage {
    u8 page_loaded_00;
    u8 pad_01[0x2005F];
} EgAnimW11BgTexPage;

typedef struct EgAnimW11BgTexArena {
    u8 pad_00[0xC0900];
    EgAnimW11BgTexPage layer_pages[8];
} EgAnimW11BgTexArena;

typedef union EgAnimW11StreamHeader {
    u32 flags;
    struct {
        u8 flags_byte;
        u8 line_limit;
        u8 line_count;
        u8 cursor_idx;
    } bytes;
} EgAnimW11StreamHeader;

typedef struct EgAnimW11StreamMonitor {
    EgAnimW11StreamHeader hdr_00;
    u8 delay_04;
    s8 page_step_05;
    u8 wait_frames_06;
    u8 total_chars_07;
    u8 pad_08;
    u8 current_attr_09;
    u16 blank_glyph_0a;
    u8 action_code_0c;
    u8 auto_advance_0d;
    u8 pad_0e[2];
    const u8 *text_ptr_10;
    const u8 *next_text_ptr_14;
    u8 pad_18[8];
    s16 active_slot_20;
    s16 pending_slot_22;
    u8 choice_count_24;
    u8 choice_index_25;
    u8 saved_chars_26;
    u8 pad_27;
    s16 choice_slots_28[4];
    u8 pad_30[6];
    s16 target_h_36;
    s16 pad_38;
    s16 cur_h_3a;
    u8 pad_3c[6];
    s16 target_w_42;
    s16 pad_44;
    s16 cur_w_46;
    u8 pad_48[0x80];
    u16 glyph_buf_c8[0x1E0];
    u8 attr_buf_488[0x100];
} EgAnimW11StreamMonitor;

STATIC_ASSERT(offsetof(EgAnimW11HudMenuLayout, x_coords_40044) == 0x40044, "EgAnimW11HudMenuLayout x_coords offset");
STATIC_ASSERT(offsetof(EgAnimW11BgTexArena, layer_pages) == 0xC0900, "EgAnimW11BgTexArena layer_pages offset");
STATIC_ASSERT(sizeof(EgAnimW11BgTexPage) == 0x20060, "EgAnimW11BgTexPage size");

/* Existing canonical globals */
extern EgAnimW11HudMenuLayout *g_eganim_hud_menu_layout;
extern EgAnimW11BgTexArena *g_eganim_bg_tex_arena;
extern u8 g_egcombat_color_slots[16];
extern s32 g_egfield_warp_sound_handle;
extern EgAnimW11StreamMonitor g_eganim_stream_monitor;
extern s32 g_egrender_command_pending;
extern s32 g_egworld_w6_bgm_active_flag;
extern s32 g_egfield_w10_action_idle_flag;
extern s32 g_eganim_stream_pos_x;
extern s32 g_eganim_stream_pos_y;

/* New wave 11 globals */
extern const s32 g_eganim_w11_slot_mode_table[12];

/* Existing canonical and unnamed callees */
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern s32 Math_StepTowardS32(s32 target, s32 *current, s32 step);
extern s32 Math_StepTowardS16(s32 target, s16 *current, s32 step);
extern void EgAnim_LayoutHudMenuGrid(void);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern void Memory_CopyBytes(u8 *dst, const u8 *src, u32 byte_count);
extern const u8 *EgAnim_DecodeNextGlyph(const u8 *text, u16 *out_glyph);
extern const u8 *Font_DecodeNextGlyph(const u8 *text, u16 *out_glyph);
extern void EgAnim_StartBgTexStreamLoad(s32 mode);
extern u32 EgAnim_PollBgTexStream(void);
extern s32 EgWorld_StopBgmStream(void);

/* Wave 11 lifted functions */
extern s32 EgAnim_UpdateHudMenuState(void);
extern void EgAnim_UpdateStreamMonitor(void);

/* Pure inline helpers (pointer casts kept out of .c) */
static inline u8 *eganim_w11_u16_as_u8(u16 *ptr) {
    return (u8 *)ptr;
}

static inline const u8 *eganim_w11_const_u16_as_u8(const u16 *ptr) {
    return (const u8 *)ptr;
}

#endif /* EG_ANIM_HUD_STATE_STREAM_H */
