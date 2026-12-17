#ifndef EG_CORE_DRAW_SLOT_HUD_H
#define EG_CORE_DRAW_SLOT_HUD_H

#include "common.h"
#include <math.h>

#define EGCORE_W11_HUD_INDEX_COUNT 11U
#define EGCORE_W11_HUD_STRIP_COUNT 10U

typedef struct EgCoreW11Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreW11Vec4;

typedef struct EgCoreW11Mat44 {
    EgCoreW11Vec4 cols[4];
} EgCoreW11Mat44;

typedef struct EgCoreW11EnvMatrices {
    EgCoreW11Mat44 mat_a;
    EgCoreW11Mat44 mat_b;
    EgCoreW11Mat44 mat_c;
    EgCoreW11Vec4 cam_pos;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} EgCoreW11EnvMatrices;

typedef struct EgCoreW11HudStripHeader {
    u32 words[4];
} EgCoreW11HudStripHeader;

typedef struct EgCoreW11HudStripVertex {
    u32 r;
    u32 g;
    u32 b;
    u32 a;
    u32 flags_x;
    u32 y_coord;
    u32 z_depth;
    u32 pad_1c;
} EgCoreW11HudStripVertex;

typedef struct EgCoreW11HudStripQuad {
    EgCoreW11HudStripHeader header;
    EgCoreW11HudStripVertex verts[4];
} EgCoreW11HudStripQuad;

typedef struct EgCoreW11TexSlot {
    s8 slot_id;
    u8 table_size;
    u8 pad_02[0x2E];
} EgCoreW11TexSlot;

typedef struct EgCoreW11DrawUnit {
    u8 pad_00[0x30];
    u16 sub_count;
    u16 pad_32;
    u8 *sub_data_start;
    u8 pad_38[0x18];
} EgCoreW11DrawUnit;

typedef struct EgCoreW11DrawSlice {
    EgCoreW11DrawUnit *pool_start;
    u8 *tail_data;
} EgCoreW11DrawSlice;

typedef struct EgCoreW11DrawDesc {
    u8 pad_00[2];
    u8 flags_02;
    u8 part_count;
    u8 part_count_alt;
    u8 cloth_flag;
    u8 tex_upload_count;
    u8 tex_count;
    u8 part_flags[0x28];
} EgCoreW11DrawDesc;

typedef struct EgCoreW11DrawSlot {
    u8 part_count;
    u8 flags_01;
    s16 item_id;
    u8 part_flags[4];
    EgCoreW11DrawSlice *slice_a[2];
    EgCoreW11DrawSlice *slice_b[2];
    u32 model_data;
    u32 pad_1c;
    u32 pad_20;
    u32 pad_24;
    u32 pad_28;
    EgCoreW11TexSlot **tex_table;
    u32 pad_30;
    void *sound_handle_ptr;
    u32 draw_state;
} EgCoreW11DrawSlot;

typedef struct EgCoreW11ContactSource {
    u8 pad_00;
    u8 flags_01;
    u8 pad_02[2];
    f32 radius;
    u32 pad_08[2];
    f32 force_x;
    f32 force_y;
    f32 force_z;
    u32 pad_1c;
    EgCoreW11Vec4 center;
} EgCoreW11ContactSource;

typedef struct EgCoreW11ContactOut {
    f32 dir_x[4];
    f32 dir_y[4];
    f32 dir_z[4];
    f32 dir_w[4];
    EgCoreW11Vec4 forces[4];
} EgCoreW11ContactOut;

/* Existing canonical globals */
extern s32 g_egequip_reward_table;
extern EgCoreW11HudStripQuad *g_egcore_hud_strip_quads;
extern const u8 g_egcore_w10_hud_strip_palette_src[];
extern u8 g_egcore_w7_hud_strip_palette[];
extern u32 *g_egcore_draw_pool_cursor;
extern void *g_egcore_draw_slice_cursor;
extern u32 g_egscript_gs_packet_table[];
extern s32 g_egfield_warp_sound_handle;
extern u32 g_egstage_w9_sound_handle_1;
extern u32 g_egstage_w9_sound_handle_tbl[];
extern EgCoreW11EnvMatrices g_egfield_env_matrices;
extern u32 g_egequip_default_state_id;

/* New Wave 11 globals */
extern const u32 g_egcore_w11_hud_strip_indices[EGCORE_W11_HUD_INDEX_COUNT];
extern s32 g_egcore_w11_hud_strip_timer;
extern const EgCoreW11Vec4 g_egcore_w11_contact_back_axis;
extern const f32 g_egcore_w11_contact_jitter_amp;
extern const f32 g_egcore_w11_contact_jitter_phase;

/* External callees */
extern s32 FlagTable_GetBit(s32 group_index, s32 bit_index);
extern s32 Math_StepTowardU8(s32 target, u8 *current, s32 step);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern void EgCore_AllocDrawPartSlice(EgCoreW11DrawSlot *slot, const EgCoreW11DrawDesc *desc, s32 mode, s32 part_idx);
extern void EgField_ComputeRigBounds(EgCoreW11DrawSlot *slot, const EgCoreW11DrawDesc *desc, s32 part_idx);
extern void EgField_InitClothWork(EgCoreW11DrawSlot *slot, const EgCoreW11DrawDesc *desc, s32 mode);
extern u32 *EgField_UploadTexAndClut(u32 *tex_header);
extern void EgBoot_WriteGroupTag(EgCoreW11DrawSlot *slot, s32 tag_param);

/* Draw-pool & pointer helpers */
static inline const EgCoreW11DrawDesc *egcore_w11_pool_as_desc(const u32 *pool) {
    return (const EgCoreW11DrawDesc *)(const void *)pool;
}

static inline EgCoreW11TexSlot *egcore_w11_pool_as_tex_slot(u32 *pool) {
    return (EgCoreW11TexSlot *)(void *)pool;
}

static inline EgCoreW11TexSlot **egcore_w11_alloc_tex_table(u32 count) {
    EgCoreW11TexSlot **table = (EgCoreW11TexSlot **)g_egcore_draw_slice_cursor;
    u32 *words = (u32 *)table;
    g_egcore_draw_slice_cursor = (void *)(table + count);
    Memory_ZeroWords(words, count);
    return table;
}

static inline u16 egcore_w11_read_u16_at(const u8 *base, u32 offset) {
    return *(const u16 *)(const void *)(base + offset);
}

static inline u32 egcore_w11_read_u32_at(const u8 *base, u32 offset) {
    return *(const u32 *)(const void *)(base + offset);
}

static inline void egcore_w11_patch_tex0_u64(u8 *base, u32 offset, u32 tbp0, u32 cbp) {
    u64 *dst = (u64 *)(void *)(base + offset);
    u64 val = *dst;
    val = (val & ~0x3FFFULL) | (u64)(tbp0 & 0x3FFFU);
    val = (val & ~(0x3FFFULL << 37)) | ((u64)(cbp & 0x3FFFU) << 37);
    *dst = val;
}

/* VU0 macro-mode math helpers */
static inline EgCoreW11Vec4 egcore_w11_vu0_mul_mat3_vec(const EgCoreW11Mat44 *m, EgCoreW11Vec4 v) {
    EgCoreW11Vec4 out;
    out.x = (m->cols[0].x * v.x) + (m->cols[1].x * v.y) + (m->cols[2].x * v.z);
    out.y = (m->cols[0].y * v.x) + (m->cols[1].y * v.y) + (m->cols[2].y * v.z);
    out.z = (m->cols[0].z * v.x) + (m->cols[1].z * v.y) + (m->cols[2].z * v.z);
    out.w = v.w;
    return out;
}

/* Lifted functions */
void EgCore_UpdateHudStripQuads(void);
void EgCore_InitDrawSlot(EgCoreW11DrawSlot *slot, s32 mode, s32 item_id, s32 slot_idx);
void EgCore_UpdateDrawSlotTex0(EgCoreW11DrawSlot *slot, u32 tbp0, u32 cbp);
s32 EgCore_AddEnvContact(
    const EgCoreW11Vec4 *origin,
    EgCoreW11ContactOut *out_list,
    const EgCoreW11ContactSource *src,
    s32 index,
    f32 radius_bias,
    f32 y_bias
);

#endif /* EG_CORE_DRAW_SLOT_HUD_H */
