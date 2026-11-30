#ifndef EG_CORE_TARGET_REGION_ENTITY_H
#define EG_CORE_TARGET_REGION_ENTITY_H

#include "common.h"
#include "core/uv_shift_packed.h"

typedef struct EgCoreClearTargetPacket {
    u32 setup_tag[4];
    u64 frame_val;
    u64 frame_reg;
    u64 zbuf_val;
    u64 zbuf_reg;
    u64 xyoffset_val;
    u64 xyoffset_reg;
    u64 scissor_val;
    u64 scissor_reg;
    u64 test_val;
    u64 test_reg;
    u64 clamp_val;
    u64 clamp_reg;
    u32 sprite_tag[4];
    u32 vert_0_rgbaq[4];
    u32 vert_0_xyzf2[4];
    u32 vert_1_rgbaq[4];
    u32 vert_1_xyzf2[4];
    u32 end_tag[4];
    u64 reset_scissor_val;
    u64 reset_scissor_reg;
} EgCoreClearTargetPacket;

typedef struct EgCoreEntityXformSource {
    EgCoreVec4f origin;
    u32 pad_10[8];
    EgCoreVec4f scale;
    u32 pad_40[16];
    EgCoreVec4f basis[4];
} EgCoreEntityXformSource;

typedef struct EgCoreHudProjBlock {
    EgCoreVec4f rows[4];
    u32 mid_words[0x11];
    f32 height_offset;
    u32 pad_88[3];
    f32 yaw_angle;
} EgCoreHudProjBlock;

typedef struct EgCoreHudStripVertex {
    u32 lead_words[5];
    s32 y;
    u32 pad_18;
    u32 flags;
} EgCoreHudStripVertex;

typedef struct EgCoreHudStripQuad {
    u32 header[4];
    EgCoreHudStripVertex verts[4];
} EgCoreHudStripQuad;

extern u32 *g_egcore_gif_ring_buffers[2];
extern s32 g_egcore_gif_ring_index;
extern u64 g_egcore_zbuf_base_page;
extern EgCoreVec4f g_egcore_xform_offset;
extern EgCoreVec4f g_egcore_unit_rot_matrix[4];
extern const f32 g_egcore_tilt_angle_x;
extern EgCoreHudStripQuad *g_egcore_hud_strip_quads;
extern EgCoreHudProjBlock g_egcore_hud_proj_block;
extern f32 g_egcore_compass_orbit_radius;
extern f32 g_egcore_compass_height_scale;
extern s32 g_egcore_hud_strip_queue;

extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern void sceVu0RotMatrixX(EgCoreVec4f *dst, const EgCoreVec4f *src, f32 angle);
extern void sceVu0TransMatrix(EgCoreVec4f *dst, const EgCoreVec4f *src, const EgCoreVec4f *vec);
extern void EgCore_SetGsTestMode(s32 test_reg, s32 mode_a, s32 mode_b, s32 mode_c, s32 mode_d, s32 mode_e, s32 mode_f, s32 mode_g, s32 mode_h);
extern void EgCore_SubmitQuadStripBatch(EgCoreHudStripQuad *quads, s32 queue_id, s32 count_flag, s32 extra_flag);

void EgCore_ClearRenderTargetRegion(u32 frame_addr);
void EgCore_BuildEntityTransformMatrix(const EgCoreVec4f *ref_pos, const EgCoreEntityXformSource *source, EgCoreVec4f *out_matrix, f32 scale);
void EgCore_UpdateCompassStripQuads(void);

#endif /* EG_CORE_TARGET_REGION_ENTITY_H */
