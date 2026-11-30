#ifndef EG_CORE_DRAW_ATTACHMENT_OVERLAYS_H
#define EG_CORE_DRAW_ATTACHMENT_OVERLAYS_H

#include "common.h"
#include <math.h>

#define EGCORE_W10_ATTACH_SLOT_COUNT 16U
#define EGCORE_W10_SPR_BASE 0x70000000U
#define EGCORE_W10_HUD_PALETTE_SIZE 216U

typedef struct EgCoreW10Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreW10Vec4;

typedef struct EgCoreW10IVec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EgCoreW10IVec4;

typedef struct EgCoreW10Mat44 {
    EgCoreW10Vec4 cols[4];
} EgCoreW10Mat44;

typedef struct EgCoreW10Quadword {
    u64 low;
    u64 high;
} EgCoreW10Quadword;

typedef struct EgCoreW10QuadwordWords {
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
} EgCoreW10QuadwordWords;

typedef struct EgCoreW10EnvMatrices {
    EgCoreW10Mat44 mat_a;
    EgCoreW10Mat44 mat_b;
    EgCoreW10Mat44 mat_c;
    EgCoreW10Vec4 cam_pos;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} EgCoreW10EnvMatrices;

typedef struct EgCoreW10EntityInfo {
    u8 pad_00[0x128];
    f32 y_off_128;
} EgCoreW10EntityInfo;

typedef struct EgCoreW10EntitySub {
    u8 pad_00[0x24];
    EgCoreW10EntityInfo *info;
} EgCoreW10EntitySub;

typedef struct EgCoreW10EntityBody {
    EgCoreW10Vec4 pos;
    u8 pad_10[0x100];
    EgCoreW10EntitySub *sub;
    u8 pad_114[0x28];
    s16 model_id;
    u8 pad_13e[3];
    u8 mode_141;
    u8 pad_142[0xBE];
    s16 stat_200;
    u16 pad_202;
    f32 y_off_204;
    u32 pad_208;
    f32 y_off_20c;
    u8 pad_210[0xA4];
    f32 y_off_2b4;
} EgCoreW10EntityBody;

typedef struct EgCoreW10ModelSpec {
    u8 pad_00[0x64];
    s16 attach_chance;
    u8 pad_66[0x8A];
} EgCoreW10ModelSpec;

typedef struct EgCoreW10AttachSlot {
    EgCoreW10IVec4 screen_pos;
    EgCoreW10EntityBody *owner;
    s16 slot_val_14;
    s16 attach_id;
    u8 status;
    u8 pad_bytes[5];
    s16 timer;
} EgCoreW10AttachSlot;

typedef struct EgCoreW10DrawUnit {
    u8 pad_00[0x30];
    u16 sub_count;
    u16 pad_32;
    u8 *sub_data_start;
    u16 vert_count_38;
    u16 vert_count_3a;
    EgCoreW10Vec4 *vert_buf_3c;
    u16 vert_count_40;
    u16 pad_42;
    u8 *vert_buf_44;
    u32 pad_48[2];
} EgCoreW10DrawUnit;

typedef struct EgCoreW10DrawSliceEntry {
    u32 banks[4];
} EgCoreW10DrawSliceEntry;

typedef struct EgCoreW10DrawSlice {
    EgCoreW10DrawUnit *pool_start;
    EgCoreW10DrawSliceEntry *unit_table;
    f32 min_x;
    f32 max_x;
    f32 min_y;
    f32 max_y;
    f32 min_z;
    f32 max_z;
} EgCoreW10DrawSlice;

typedef struct EgCoreW10DrawSlot {
    u8 pad_00;
    u8 flags_01;
    u8 pad_02[2];
    u8 pass_flags[2];
    u8 pad_06[2];
    EgCoreW10DrawSlice *slices[2];
    u8 pad_10[0x28];
    EgCoreW10QuadwordWords *extra_quads;
} EgCoreW10DrawSlot;

typedef struct EgCoreW10DrawDesc {
    u8 pad_00[3];
    u8 unit_count;
    u32 pad_04[3];
    u32 word_counts[1];
} EgCoreW10DrawDesc;

typedef struct EgCoreW10DigitVert {
    f32 u;
    f32 v;
    u32 color;
    f32 q;
    s16 vx;
    s16 vy;
    u32 z;
} EgCoreW10DigitVert;

/* Existing canonical globals */
extern s32 g_egcore_overlay_locked;
extern EgCoreW10EnvMatrices g_egfield_env_matrices;
extern const EgCoreW10Mat44 g_egfield_identity_matrix;
extern EgCoreW10AttachSlot g_egcore_attach_slots[EGCORE_W10_ATTACH_SLOT_COUNT];
extern const u64 g_egcore_w8_tex0_28b8;
extern const u64 g_egcore_w8_tex0_28c0;
extern u32 *g_egcore_gif_cursor;
extern EgCoreW10ModelSpec g_egcore_model_specs[];
extern s32 g_egequip_reward_table;
extern u8 g_egequip_env_state[];
extern void *g_egcore_draw_slice_cursor;
extern u32 *g_egcore_draw_pool_cursor;
extern u8 *g_egboot_scratch_bank_ptr_0;
extern u8 *g_egboot_scratch_bank_ptr_1;
extern u8 *g_egboot_scratch_bank_ptr_2;
extern u8 *g_egboot_scratch_bank_ptr_3;
extern u32 *g_egcore_gif_buffers[2];

/* New Wave 10 globals */
extern const u64 g_egcore_w10_tex0_28e0;
extern EgCoreW10Vec4 g_egcore_w10_attach_uv_quads[40];
extern const EgCoreW10Vec4 g_egcore_w10_attach_unit_vec;
extern EgCoreW10IVec4 g_egcore_w10_attach_screen_pts[4];
extern EgCoreW10IVec4 g_egcore_w10_attach_rgba;
extern const f32 g_egcore_w10_fov_margin;
extern const f32 g_egcore_w10_bounds_min_init;
extern const f32 g_egcore_w10_bounds_max_init;
extern const u8 g_egcore_w10_fmt_6d[4];
extern EgCoreW10Vec4 g_egcore_w10_attach_world_pos;
extern EgCoreW10Mat44 g_egcore_w10_attach_proj_mat;
extern EgCoreW10Mat44 g_egcore_w10_attach_work_mat;
extern u8 g_egcore_w10_hud_strip_palette_src[EGCORE_W10_HUD_PALETTE_SIZE];

/* External callees */
extern void func_001020E0(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void EgBoot_SetGsAlpha(s32 reg, s32 a, s32 b, s32 c, s32 d, s32 fix);
extern f32 sinf(f32 x);
extern f32 CRT__cosf(f32 x);
extern void *EgCore_BeginGifTexPacket(const u64 *tex0_data);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void sceVu0RotMatrixZ(EgCoreW10Mat44 *dst, const EgCoreW10Mat44 *src, f32 angle);
extern void sceVu0RotMatrixX(EgCoreW10Mat44 *dst, const EgCoreW10Mat44 *src, f32 angle);
extern void sceVu0RotMatrixY(EgCoreW10Mat44 *dst, const EgCoreW10Mat44 *src, f32 angle);
extern s32 Math_StepTowardS16(s32 target, s16 *current, s32 step);
extern s32 sprintf(char *buf, const char *fmt, ...);
extern void Memory_CopyWords(u32 *dst, const u32 *src, s32 count);

/* VU0 macro-mode math helpers */
static inline EgCoreW10Vec4 egcore_w10_vu0_sub_xyz_keep_w(EgCoreW10Vec4 a, EgCoreW10Vec4 b) {
    EgCoreW10Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline EgCoreW10Vec4 egcore_w10_vu0_add_xyz_keep_w(EgCoreW10Vec4 a, EgCoreW10Vec4 b) {
    EgCoreW10Vec4 out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

static inline EgCoreW10Vec4 egcore_w10_vu0_mul_mat_vec(const EgCoreW10Mat44 *m, EgCoreW10Vec4 v) {
    EgCoreW10Vec4 out;
    out.x = (m->cols[0].x * v.x) + (m->cols[1].x * v.y) + (m->cols[2].x * v.z) + (m->cols[3].x * v.w);
    out.y = (m->cols[0].y * v.x) + (m->cols[1].y * v.y) + (m->cols[2].y * v.z) + (m->cols[3].y * v.w);
    out.z = (m->cols[0].z * v.x) + (m->cols[1].z * v.y) + (m->cols[2].z * v.z) + (m->cols[3].z * v.w);
    out.w = (m->cols[0].w * v.x) + (m->cols[1].w * v.y) + (m->cols[2].w * v.z) + (m->cols[3].w * v.w);
    return out;
}

static inline void egcore_w10_vu0_mul_mat_mat(EgCoreW10Mat44 *dst, const EgCoreW10Mat44 *a, const EgCoreW10Mat44 *b) {
    s32 i;
    for (i = 0; i < 4; i++) {
        dst->cols[i] = egcore_w10_vu0_mul_mat_vec(a, b->cols[i]);
    }
}

static inline s32 egcore_w10_ftoi4(f32 x) {
    return (s32)(x * 16.0f);
}

static inline EgCoreW10IVec4 egcore_w10_vu0_project_ftoi4(const EgCoreW10Mat44 *m, EgCoreW10Vec4 v) {
    EgCoreW10Vec4 clip = egcore_w10_vu0_mul_mat_vec(m, v);
    f32 q = 1.0f / clip.w;
    EgCoreW10IVec4 out;
    out.x = egcore_w10_ftoi4(clip.x * q);
    out.y = egcore_w10_ftoi4(clip.y * q);
    out.z = egcore_w10_ftoi4(clip.z * q);
    out.w = egcore_w10_ftoi4(clip.w * q);
    return out;
}

/* GIF cursor and buffer helpers */
static inline void egcore_w10_emit_gif_header4(u32 w0, u32 w1, u32 w2, u32 w3) {
    u32 *cur = g_egcore_gif_cursor;
    cur[0] = w0;
    cur[1] = w1;
    cur[2] = w2;
    cur[3] = w3;
    g_egcore_gif_cursor = cur + 4;
}

static inline void egcore_w10_emit_gif_sprite_entry(const EgCoreW10Vec4 *uv, const EgCoreW10IVec4 *rgba, const EgCoreW10IVec4 *xyz) {
    EgCoreW10Quadword *dst = (EgCoreW10Quadword *)(void *)g_egcore_gif_cursor;
    dst[0] = *(const EgCoreW10Quadword *)(const void *)uv;
    dst[1] = *(const EgCoreW10Quadword *)(const void *)rgba;
    dst[2] = *(const EgCoreW10Quadword *)(const void *)xyz;
    g_egcore_gif_cursor = (u32 *)(void *)(dst + 3);
}

static inline void egcore_w10_emit_digit_vert(f32 u, f32 v, u32 color, f32 q, s16 vx, s16 vy, u32 z) {
    EgCoreW10DigitVert *vert = (EgCoreW10DigitVert *)(void *)g_egcore_gif_cursor;
    vert->u = u;
    vert->v = v;
    vert->color = color;
    vert->q = q;
    vert->vx = vx;
    vert->vy = vy;
    vert->z = z;
    g_egcore_gif_cursor += 6;
}

static inline void egcore_w10_format_s32(u8 *dst, const u8 *fmt, s32 value) {
    (void)sprintf((char *)dst, (const char *)fmt, value);
}

/* Draw-slice & scratchpad helpers */
static inline u32 egcore_w10_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline EgCoreW10DrawSlice *egcore_w10_alloc_slice_block(u32 unit_count, EgCoreW10DrawSliceEntry **out_entries) {
    EgCoreW10DrawSlice *slice = (EgCoreW10DrawSlice *)g_egcore_draw_slice_cursor;
    EgCoreW10DrawSliceEntry *entries = (EgCoreW10DrawSliceEntry *)(slice + 1);
    g_egcore_draw_slice_cursor = (void *)(entries + unit_count);
    *out_entries = entries;
    return slice;
}

static inline EgCoreW10QuadwordWords *egcore_w10_alloc_extra_quads(void) {
    EgCoreW10QuadwordWords *quads = (EgCoreW10QuadwordWords *)g_egcore_draw_slice_cursor;
    g_egcore_draw_slice_cursor = (void *)(quads + 4);
    return quads;
}

static inline void egcore_w10_copy_quad_words(EgCoreW10QuadwordWords *dst, const EgCoreW10QuadwordWords *src) {
    Memory_CopyWords((u32 *)(void *)dst, (const u32 *)(const void *)src, 4);
}

static inline u16 egcore_w10_sub_entry_word_count(const u8 *sub_entry) {
    return *(const u16 *)(sub_entry + 2U);
}

static inline u8 *egcore_w10_advance_sub_entry(u8 *sub_entry, u16 word_count) {
    return sub_entry + 0x30U + ((u32)word_count << 5);
}

static inline EgCoreW10DrawUnit *egcore_w10_pool_as_units(u32 *pool) {
    return (EgCoreW10DrawUnit *)(void *)pool;
}

static inline u8 *egcore_w10_unit_offset_bytes(EgCoreW10DrawUnit *base, s32 byte_offset) {
    return (u8 *)(void *)base + byte_offset;
}

static inline EgCoreW10Vec4 *egcore_w10_bytes_as_vec4(u8 *ptr) {
    return (EgCoreW10Vec4 *)(void *)ptr;
}

/* Lifted functions */
void EgCore_DrawAttachmentOverlays(s32 mode);
void EgCore_InitHudStripPalette(void);
void EgCore_AllocDrawSliceWithScratchBanks(EgCoreW10DrawSlot *slot, const EgCoreW10DrawDesc *desc, s32 mode, s32 pass_idx);

#endif /* EG_CORE_DRAW_ATTACHMENT_OVERLAYS_H */
