#ifndef EG_CORE_DRAW_SLICE_ENV_H
#define EG_CORE_DRAW_SLICE_ENV_H

#include "common.h"
#include <math.h>

typedef struct EgCoreDisplayEnv {
    u64 lead_qwords[0x0C];
    u64 primary_regs[8];
    u64 mid_qwords_a[8];
    u64 tex_env_a[8];
    u64 mid_qwords_b[0x16];
    u64 alt_regs[8];
    u64 mid_qwords_c[8];
    u64 tex_env_b[8];
} EgCoreDisplayEnv;

typedef struct EgCoreBoxOutlineSpec {
    s16 w;
    s16 h;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgCoreBoxOutlineSpec;

typedef struct EgCoreHudOverlay {
    f32 pulse_value;
    u8 pad_04[5];
    s8 wave_alpha;
    s16 pos_x;
    s16 pos_y;
    u8 primary_timer;
    u8 secondary_timer;
    u8 alpha;
    u8 pad_11[0x17];
    u8 active_flag;
    u8 tail_pad[3];
} EgCoreHudOverlay;

typedef struct EgCorePartyStatus {
    u32 active_side;
    u32 pad_04[8];
    s16 max_gauge;
    s16 pad_26;
    u32 pad_28[0x13];
    s32 scores[2];
} EgCorePartyStatus;

typedef struct EgFieldRenderSettings {
    u32 strip_quad_qwords;
    u32 mode_flags;
    f32 draw_dist;
    f32 fog_scale;
} EgFieldRenderSettings;

typedef struct EgCoreHudStripHeader {
    u32 words[4];
} EgCoreHudStripHeader;

typedef struct EgCoreHudStripVertex {
    u32 r;
    u32 g;
    u32 b;
    u32 a;
    u32 flags_x;
    u32 y_coord;
    u32 z_depth;
    u32 pad_1c;
} EgCoreHudStripVertex;

typedef struct EgCoreHudStripQuad {
    EgCoreHudStripHeader header;
    EgCoreHudStripVertex verts[4];
} EgCoreHudStripQuad;

extern void *g_egcore_draw_slice_cursor;
extern EgCoreDisplayEnv g_egcore_display_env;
extern void *g_egboot_gs_offset_target_b;
extern void *g_egboot_gs_offset_target_a;
extern u32 g_eganim_window_tint_word;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u32 *g_egcore_gif_cursor;
extern s32 g_egcore_overlay_locked;
extern u32 g_egequip_default_state_id;
extern s16 g_egcore_overlay_timer;
extern EgCoreHudOverlay g_egcore_hud_overlay;
extern EgCorePartyStatus g_egcore_party_status;
extern void *g_egcore_hud_strip_quads;
extern EgFieldRenderSettings g_egfield_render_settings;

extern void *g_egcore_w7_env_pkt_head;
extern void *g_egcore_w7_tex_env_targets_a[2];
extern void *g_egcore_w7_tex_env_targets_b[2];
extern const u64 g_egcore_w7_window_tex0;
extern EgCoreBoxOutlineSpec g_egcore_w7_border_boxes[9];
extern const u8 g_egcore_w7_fmt_zero[];
extern const u8 g_egcore_w7_fmt_plain[];
extern const u32 g_egcore_w7_hud_strip_indices[11];
extern const u8 g_egcore_w7_hud_strip_palette[];

extern u32 Memory_AlignUp(u32 value, u32 alignment);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern void EgCore_EmitDmaAaLine(s32 x0, s32 y0, s32 dx, s32 dy, s32 mode, s32 color, s32 z_val);
extern void *EgCore_BeginGifTexPacket(const u64 *tex0_data);
extern void EgCore_EmitDmaBoxOutline(const EgCoreBoxOutlineSpec *box, s32 x, s32 y, s32 alpha, s32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern s32 sprintf(char *buf, const char *fmt, ...);

extern void EgBoot_SetGsTest(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void EgCore_EmitDmaShadedColorRect(s32 x, s32 y, s32 w, s32 h, s32 mode, s32 c0, s32 c1, s32 c2, s32 c3, s32 z_val);
extern void EgCore_InitHudStripPalette(void);

static inline u8 *eg_align_draw_slice_cursor(void) {
    u32 aligned = Memory_AlignUp((u32)(uintptr_t)g_egcore_draw_slice_cursor, 0x10U);
    return (u8 *)(uintptr_t)aligned;
}

static inline void eg_set_draw_slice_cursor(void *ptr) {
    g_egcore_draw_slice_cursor = ptr;
}

static inline void eg_write_u64_at(u8 *base, u32 offset, u64 value) {
    *(u64 *)(base + offset) = value;
}

static inline void eg_write_quad4_u32(u8 *base, u32 offset, u32 w0, u32 w1, u32 w2, u32 w3) {
    u32 *dst = (u32 *)(base + offset);
    dst[0] = w0;
    dst[1] = w1;
    dst[2] = w2;
    dst[3] = w3;
}

static inline void eg_write_strip_quad(u8 *base, u32 offset, const EgCoreHudStripQuad *quad) {
    *(EgCoreHudStripQuad *)(base + offset) = *quad;
}

static inline void eg_format_s32(u8 *dst, const u8 *fmt, s32 value) {
    (void)sprintf((char *)dst, (const char *)fmt, value);
}

void EgCore_InitDrawSliceDisplayEnv(void);
void EgCore_InitDrawSliceTexEnv(void);
void EgCore_UpdateHudOverlay(s32 mode);
void EgCore_DrawWindowTintFrame(s32 x, s32 y, s32 width, s32 height, s32 z_val);
void EgCore_DrawWindowBorderBox(s32 x, s32 y, s32 width, s32 height, s32 z_val);
void EgCore_DrawDigitString(s32 value, s32 flags, s32 x, s32 y, s32 color, s32 z_val);
void EgCore_BuildHudStripQuads(void);

#endif /* EG_CORE_DRAW_SLICE_ENV_H */
