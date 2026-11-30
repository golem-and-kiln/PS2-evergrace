#ifndef EG_CORE_TRANSFORM_PROJECT_VERTS_MUL_H
#define EG_CORE_TRANSFORM_PROJECT_VERTS_MUL_H

#include <string.h>
#include "common.h"
#include "eg_vu0_state.h"

#define EGCORE_W19_MIP_LOD_COUNT 32U
#define EGCORE_W19_SKY_HORIZON_VTX_LIMIT 24
#define EGCORE_W19_SKY_FIXED_Z 0x20
#define EGCORE_W19_SKY_HEIGHT_SCALE 1000.0f
#define EGCORE_W19_FIXED4_SCALE 16.0f
#define EGCORE_W19_GS_ADC_BIT 0x8000U
#define EGCORE_W19_GS_XY_OVERFLOW_MASK 0xFFFF0000U
#define EGCORE_W19_GS_Z_MAX 0x00FFFFFFU
#define EGCORE_W19_ALPHA_SCALE_MUL 128.0f
#define EGCORE_W19_ALPHA_SCALE_DIV 0.0078125f
#define EGCORE_W19_BONE_SKIP_PART_ID 0xFFU

typedef struct EgCoreW19Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreW19Vec4;

_Static_assert(sizeof(EgCoreW19Vec4) == 0x10U, "EgCoreW19Vec4 must be 16 bytes");

typedef struct EgCoreW19IVec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EgCoreW19IVec4;

_Static_assert(sizeof(EgCoreW19IVec4) == 0x10U, "EgCoreW19IVec4 must be 16 bytes");

typedef struct EgCoreW19Mat44 {
    EgCoreW19Vec4 cols[4];
} EgCoreW19Mat44;

_Static_assert(sizeof(EgCoreW19Mat44) == 0x40U, "EgCoreW19Mat44 must be 64 bytes");

typedef struct EgCoreW19Quadword {
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
} EgCoreW19Quadword;

_Static_assert(sizeof(EgCoreW19Quadword) == 0x10U, "EgCoreW19Quadword must be 16 bytes");

typedef struct EgCoreW19EnvMatrices {
    EgCoreW19Mat44 mat_00;
    EgCoreW19Mat44 mat_40;
    EgCoreW19Mat44 mat_80;
    EgCoreW19Vec4 cam_pos;
    f32 pitch;
    f32 yaw;
    u32 pad_d8[2];
} EgCoreW19EnvMatrices;

_Static_assert(sizeof(EgCoreW19EnvMatrices) == 0xE0U, "EgCoreW19EnvMatrices must be 224 bytes");

typedef struct EgCoreW19Bone {
    EgCoreW19Mat44 mat_00;
    u8 pad_40[0x6E];
    u8 part_idx_ae;
    u8 pad_af[0x11];
} EgCoreW19Bone;

_Static_assert(sizeof(EgCoreW19Bone) == 0xC0U, "EgCoreW19Bone must be 192 bytes");

typedef struct EgCoreW19BoneArray {
    const EgCoreW19Bone *bones;
} EgCoreW19BoneArray;

typedef struct EgCoreW19BoneMapDesc {
    u8 pad_00;
    u8 part_count_01;
} EgCoreW19BoneMapDesc;

typedef struct EgCoreW19RenderConfig {
    u32 pad_00[4];
    f32 alpha_scale_10;
} EgCoreW19RenderConfig;

typedef struct EgCoreW19DrawSliceEntry {
    EgCoreW19IVec4 *banks[4];
} EgCoreW19DrawSliceEntry;

typedef struct EgCoreW19DrawUnit {
    u8 pad_00[0x30];
    u16 batch_count_30;
    u16 pad_32;
    void *first_batch_34;
    u16 vert_count_38;
    u16 vert_count_3a;
    const EgCoreW19Vec4 *vert_buf_3c;
    u32 pad_40[4];
} EgCoreW19DrawUnit;

typedef struct EgCoreW19DrawSlice {
    const EgCoreW19DrawUnit *pool_start;
    const EgCoreW19DrawSliceEntry *unit_table;
} EgCoreW19DrawSlice;

typedef struct EgCoreW19DrawSlot {
    u8 unit_count_00;
    u8 flags_01;
    u8 pad_02[6];
    const EgCoreW19DrawSlice *slices[2];
    u8 pad_10[0x10];
    const EgCoreW19BoneMapDesc *bone_desc_20;
} EgCoreW19DrawSlot;

typedef struct EgCoreW19Entity {
    u8 pad_00[0x80];
    EgCoreW19Mat44 mat_80;
    u8 pad_c0[0x4C];
    f32 alpha_10c;
    const EgCoreW19DrawSlot *draw_slot;
    u32 pad_114;
    const EgCoreW19BoneArray *bone_array;
    const EgCoreW19RenderConfig *render_cfg;
} EgCoreW19Entity;

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern const EgCoreW19Vec4 g_egboot_vif_init_block_c;
extern const s32 g_egboot_w8_mip_lod_int_table[EGCORE_W19_MIP_LOD_COUNT];
extern EgCoreW19EnvMatrices g_egfield_env_matrices;
extern f32 g_egcore_compass_height_scale;
extern const EgCoreW19Mat44 g_egfield_identity_matrix;
extern EgCoreW19Vec4 g_egcore_xform_offset;

/* New Wave 19 globals */
extern const f32 g_egcore_w19_sky_probe_radius;
extern const f32 g_egcore_w19_rot_x_neg_half_pi;

/* External callees */
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern void EgCore_ClearRenderTargetRegion(u32 frame_addr);
extern void sceVu0RotMatrixX(EgCoreW19Mat44 *dst, const EgCoreW19Mat44 *src, f32 angle);
extern void sceVu0TransMatrix(EgCoreW19Mat44 *dst, const EgCoreW19Mat44 *src, const EgCoreW19Vec4 *trans);
extern void EgCore_EmitMeshBatchPacket(
    EgCoreW19Quadword *gif_tag_quad,
    const EgCoreW19Quadword *hdr_quad,
    u32 dmatag_tag,
    const EgCoreW19DrawUnit *mesh,
    const EgCoreW19Quadword *vert_table
);
extern void EgCore_EmitTexturedMeshBatchPacket(
    EgCoreW19Quadword *gif_tag_scratch,
    const EgCoreW19Quadword *hdr_quad_b,
    const EgCoreW19Quadword *hdr_quad_a,
    u32 dmatag_tag,
    const EgCoreW19DrawUnit *mesh,
    const EgCoreW19Quadword *vert_table
);
extern void EgCore_SubmitDisplayEnvPacket(void);

static inline const EgCoreW19Quadword *egcore_w19_ivec4_as_quad(const EgCoreW19IVec4 *vec_ptr) {
    return (const EgCoreW19Quadword *)(const void *)vec_ptr;
}

/* Lifted Wave 19 functions */
void EgCore_TransformProjectVertsFogWave(
    const EgCoreW19Vec4 *src_positions,
    EgCoreW19IVec4 *dst_positions,
    EgCoreW19Vec4 *dst_proj,
    s32 vtx_count
);

void EgCore_TransformProjectVertsFogSkyHorizon(
    const EgCoreW19Vec4 *src_positions,
    EgCoreW19IVec4 *dst_positions,
    EgCoreW19Vec4 *dst_proj,
    s32 vtx_count
);

void EgCore_TransformProjectVertsNoFog(
    const EgCoreW19Vec4 *src_positions,
    EgCoreW19IVec4 *dst_positions,
    EgCoreW19Vec4 *dst_proj,
    s32 vtx_count
);

void EgCore_RenderEntityModel(
    const EgCoreW19Entity *entity,
    u32 clear_frame_addr,
    u32 flags,
    f32 scale
);

#endif /* EG_CORE_TRANSFORM_PROJECT_VERTS_MUL_H */
