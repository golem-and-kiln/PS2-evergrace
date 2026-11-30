#ifndef EG_CORE_ENTITY_EVAL_PART_H
#define EG_CORE_ENTITY_EVAL_PART_H

#include "common.h"
#include <math.h>
#include <stdint.h>

#define EGCORE_SPR_BASE      0x70000000u
#define EGCORE_GIF_DMAC_CHCR 0x1000A000u
#define EGCORE_GIF_DMAC_TADR 0x1000A030u

typedef struct EgCoreVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreVec4;

typedef struct EgCoreMat44 {
    EgCoreVec4 row[4];
} EgCoreMat44;

typedef struct EgCoreTex0Reg {
    u64 val;
} EgCoreTex0Reg;

typedef struct EgCoreGlyphBox {
    s16 w;
    s16 h;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgCoreGlyphBox;

typedef struct EgCoreGlyphScratch {
    u32 words[128];
} EgCoreGlyphScratch;

typedef struct EgCoreShiftJisGlyphEntry {
    u16 code;
    u16 group;
    s32 rgb;
    const EgCoreGlyphBox *box;
} EgCoreShiftJisGlyphEntry;

typedef struct EgCoreEntityBounds {
    f32 radius;
    f32 pad_04;
    f32 pad_08;
    f32 min_y;
    f32 max_y;
} EgCoreEntityBounds;

typedef struct EgCoreAnimState {
    u8 pad_00;
    u8 flags;
    u8 pad_02[0x16];
    u32 active;
    const EgCoreEntityBounds *bounds;
} EgCoreAnimState;

typedef struct EgCoreBone {
    u8 pad_00[0x80];
    EgCoreVec4 pos;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 pad_9c;
    u8 pad_a0[8];
    const struct EgCoreBone *parent;
} EgCoreBone;

typedef struct EgCoreBoneArray {
    const EgCoreBone *bones;
} EgCoreBoneArray;

typedef struct EgCoreMeshDrawHeader {
    u8 pad_00[0x38];
    u16 vert_count;
    u16 pad_3a;
    const EgCoreVec4 *verts;
} EgCoreMeshDrawHeader;

typedef struct EgCoreEntityLightState {
    u8 count;
    u8 pad_01[0x0F];
    EgCoreVec4 lights[2];
    EgCoreVec4 pad_30[2];
    EgCoreVec4 colors[2];
} EgCoreEntityLightState;

typedef struct EgCoreEntity EgCoreEntity;

typedef void (*EgCoreLightCallback)(EgCoreEntity *entity, const EgCoreMeshDrawHeader *mesh, s32 bone_idx, EgCoreVec4 *dst_colors);

struct EgCoreEntity {
    EgCoreVec4 pos;
    EgCoreVec4 pad_10;
    EgCoreVec4 rot;
    EgCoreVec4 scale;
    EgCoreMat44 mat_40;
    u8 pad_80[0x90];
    EgCoreAnimState *anim_state;
    u32 pad_114;
    EgCoreBoneArray *bone_array;
    u32 pad_11c;
    EgCoreEntityLightState *light_state;
    u32 pad_124;
    EgCoreLightCallback light_cb;
    u8 pad_12c[0x15];
    u8 transform_mode;
    u8 pad_142;
    u8 hidden_flag;
    u8 pad_144[0xD5];
    u8 flip_x;
};

typedef struct EgCoreTaskSlot {
    u8 active;
    u8 pulse_flag;
    u8 flags;
    u8 pad_03;
    f32 radius;
    u32 pad_08;
    const EgCoreEntity *owner;
    EgCoreVec4 color;
    EgCoreVec4 pos;
    u8 pad_30[0x10];
} EgCoreTaskSlot;

typedef struct EgCorePartDesc {
    s8 part_id;
    u8 max_parts;
    u8 pad_02[4];
    u16 bone_index;
    u8 pad_08[8];
    EgCoreVec4 local_pos;
    EgCoreVec4 local_dir;
} EgCorePartDesc;

typedef struct EgCoreModelHolder {
    u8 pad_00[0x2C];
    const EgCorePartDesc *const *parts;
} EgCoreModelHolder;

/* External globals */
extern s32 g_egequip_default_state_id;
extern s32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u32 *g_egcore_gif_cursor;

extern const EgCoreMat44 g_egfield_identity_matrix;
extern const EgCoreVec4 g_egcore_default_quad;
extern const EgCoreVec4 g_egfield_w8_bone_aim_axis_b;
extern const EgCoreTaskSlot g_egcore_task_slots[32];

extern const f32 g_egcore_w9_float_a58c;
extern const f32 g_egcore_w9_float_a590;
extern const f32 g_egcore_w9_angle_a5a8;
extern const f32 g_egcore_w9_angle_a5ac;
extern const f32 g_egcore_w9_angle_a5b0;
extern const f32 g_egcore_w9_angle_a5b4;
extern const f32 g_egcore_w9_angle_a5b8;
extern const f32 g_egcore_w9_angle_a5bc;
extern const f32 g_egcore_w9_angle_a5c0;
extern const f32 g_egcore_w9_angle_a5c4;

extern const EgCoreTex0Reg g_egcore_w9_tex0_2e80;
extern const EgCoreTex0Reg g_egcore_w9_tex0_2e90;
extern const EgCoreTex0Reg g_egcore_w9_tex0_2e98;
extern const EgCoreTex0Reg g_egcore_w9_tex0_2ea0;
extern const EgCoreTex0Reg g_egcore_w9_tex0_2ea8;

extern const EgCoreGlyphBox g_egcore_w9_glyph_box_2eb0;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_2f78;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_2f8c;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_2fa0;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_2fb4;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_2fc8;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_2fdc;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_2ff0;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_3004;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_3018;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_302c;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_3040;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_3054;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_3068;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_307c;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_3090;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_30a4;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_30b8;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_30cc;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_30e0;
extern const EgCoreGlyphBox g_egcore_w9_glyph_box_30f4;

/* External callees */
extern f32 sinf(f32 x);
extern f32 sqrtf(f32 x);
extern f32 atan2f(f32 y, f32 x);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern void func_0011B030(const EgCoreTex0Reg *tex0, const EgCoreGlyphBox *box, s32 x, s32 y, s32 z, s32 rgb, s32 flags);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern const u8 *EgAnim_DecodeNextGlyph(const u8 *text, u16 *out_glyph);
extern void *EgAnim_InitGridSpritesA(u16 packed_id, void *dst);
extern void SCE__internal_sub_001BECB8(void *start, void *end);
extern void sceGsSetDefLoadImage(void *lp, s16 dbp, s16 dbw, s16 dpsm, s16 x, s16 y, s16 w, s16 h);
extern void sceVu0TransMatrix(EgCoreMat44 *dst, const EgCoreMat44 *src, const EgCoreVec4 *trans);
extern void sceVu0RotMatrixX(EgCoreMat44 *dst, const EgCoreMat44 *src, f32 angle);
extern void sceVu0RotMatrixY(EgCoreMat44 *dst, const EgCoreMat44 *src, f32 angle);
extern void sceVu0RotMatrixZ(EgCoreMat44 *dst, const EgCoreMat44 *src, f32 angle);
extern f32 EgUtil_WrapAngle(f32 angle);

/* MMIO and pointer helpers */
static inline void egcore_mmio_write32(u32 addr, u32 val) {
    *(volatile u32 *)(uintptr_t)addr = val;
}

static inline u32 egcore_mmio_read32(u32 addr) {
    return *(volatile u32 *)(uintptr_t)addr;
}

static inline u64 egcore_mmio_read64(u32 addr) {
    return *(volatile u64 *)(uintptr_t)addr;
}

static inline void *egcore_spr_ptr(u32 offset) {
    return (void *)(uintptr_t)(EGCORE_SPR_BASE + offset);
}

static inline u32 egcore_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 *egcore_glyph_word_ptr(EgCoreGlyphScratch *scratch, u32 byte_offset) {
    return &scratch->words[byte_offset >> 2];
}

/* VU0 macro-mode math helpers */
static inline EgCoreVec4 egcore_vu0_mul_xyzw(EgCoreVec4 a, EgCoreVec4 b) {
    EgCoreVec4 out;
    out.x = a.x * b.x;
    out.y = a.y * b.y;
    out.z = a.z * b.z;
    out.w = a.w * b.w;
    return out;
}

static inline EgCoreVec4 egcore_vu0_mul_xyz_keep_w(EgCoreVec4 a, EgCoreVec4 b) {
    EgCoreVec4 out;
    out.x = a.x * b.x;
    out.y = a.y * b.y;
    out.z = a.z * b.z;
    out.w = a.w;
    return out;
}

static inline EgCoreVec4 egcore_vu0_mul_mat_vec(EgCoreVec4 r0, EgCoreVec4 r1, EgCoreVec4 r2, EgCoreVec4 r3, EgCoreVec4 v) {
    EgCoreVec4 out;
    out.x = r0.x * v.x + r1.x * v.y + r2.x * v.z + r3.x * v.w;
    out.y = r0.y * v.x + r1.y * v.y + r2.y * v.z + r3.y * v.w;
    out.z = r0.z * v.x + r1.z * v.y + r2.z * v.z + r3.z * v.w;
    out.w = r0.w * v.x + r1.w * v.y + r2.w * v.z + r3.w * v.w;
    return out;
}

static inline EgCoreVec4 egcore_vu0_mul_mat3_vec_keep_w(EgCoreVec4 r0, EgCoreVec4 r1, EgCoreVec4 r2, EgCoreVec4 v) {
    EgCoreVec4 out;
    out.x = r0.x * v.x + r1.x * v.y + r2.x * v.z;
    out.y = r0.y * v.x + r1.y * v.y + r2.y * v.z;
    out.z = r0.z * v.x + r1.z * v.y + r2.z * v.z;
    out.w = v.w;
    return out;
}

static inline EgCoreMat44 egcore_vu0_mul_mat44(const EgCoreMat44 *lhs, const EgCoreMat44 *rhs) {
    EgCoreMat44 out;
    s32 i;
    for (i = 0; i < 4; i++) {
        out.row[i] = egcore_vu0_mul_mat_vec(lhs->row[0], lhs->row[1], lhs->row[2], lhs->row[3], rhs->row[i]);
    }
    return out;
}

/* Lifted function declarations */
void EgCore_SetupEntityLights(EgCoreEntity *entity);
void EgCore_ApplyDynamicLightAttenuation(EgCoreEntity *entity, const EgCoreMeshDrawHeader *mesh, s32 bone_idx, EgCoreVec4 *dst_colors);
void EgCore_DrawFormattedText(const u8 *text, s32 x, s32 y, s32 z, s32 flags, s32 skip_lines, s32 pulse_enable);
void EgCore_EvalEntityPartTransformA(const EgCoreEntity *entity, const EgCoreModelHolder *holder, s32 part_id, EgCoreVec4 *out_pos, EgCoreVec4 *out_dir_angles);
void EgCore_EvalEntityPartTransformB(const EgCoreEntity *entity, const EgCoreModelHolder *holder, s32 part_id, EgCoreVec4 *out_pos, EgCoreVec4 *out_dir_angles);

#endif /* EG_CORE_ENTITY_EVAL_PART_H */
