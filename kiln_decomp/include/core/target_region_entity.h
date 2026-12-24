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

typedef struct TargetRegionEntityEgCoreHudStripVertex {
    u32 lead_words[5];
    s32 y;
    u32 pad_18;
    u32 flags;
} TargetRegionEntityEgCoreHudStripVertex;

typedef struct TargetRegionEntityEgCoreHudStripQuad {
    u32 header[4];
    TargetRegionEntityEgCoreHudStripVertex verts[4];
} TargetRegionEntityEgCoreHudStripQuad;

extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern u64 g_egcore_zbuf_base_page;
extern EgCoreVec4f g_egcore_xform_offset;
extern EgCoreVec4f g_egfield_identity_matrix[4];
extern const f32 g_egcore_tilt_angle_x;
extern TargetRegionEntityEgCoreHudStripQuad *g_egcore_hud_strip_quads;
extern EgCoreHudProjBlock g_egboot_camera_view;
extern f32 g_egcore_compass_orbit_radius;
extern f32 g_egcore_compass_height_scale;
extern u32 g_egfield_render_settings;

extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern void sceVu0RotMatrixX(EgCoreVec4f *dst, const EgCoreVec4f *src, f32 angle);
extern void sceVu0TransMatrix(EgCoreVec4f *dst, const EgCoreVec4f *src, const EgCoreVec4f *vec);
extern void EgBoot_SetGsTest(s32 reg, s32 ate, s32 atst, s32 aref, s32 afail, s32 date, s32 datm, s32 zte, s32 ztst);
extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);
extern void EgBoot_StartGifDma(u32 src_addr, u32 qwc, u32 dma_mode, s32 skip_cache_flush);

static inline void EgCore_SendGifPacketWords(const void *pkt, s32 qwc) {
    GifDma_SendScratchpadChain((u32)(uintptr_t)pkt, (u32)qwc);
}

static inline void EgCore_StartHudStripGifDma(TargetRegionEntityEgCoreHudStripQuad *quads, u32 qwc, u32 dma_mode, s32 skip_cache_flush) {
    EgBoot_StartGifDma((u32)(uintptr_t)quads, qwc, dma_mode, skip_cache_flush);
}

void EgCore_ClearRenderTargetRegion(u32 frame_addr);
void EgCore_BuildEntityTransformMatrix(const EgCoreVec4f *ref_pos, const EgCoreEntityXformSource *source, EgCoreVec4f *out_matrix, f32 scale);
void EgCore_UpdateCompassStripQuads(void);

#endif /* EG_CORE_TARGET_REGION_ENTITY_H */
