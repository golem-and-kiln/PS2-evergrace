#ifndef EG_BOOT_TRANSFORM_PROJECT_VERTS_H
#define EG_BOOT_TRANSFORM_PROJECT_VERTS_H

#include "common.h"
#include "eg_vu0_state.h"

#define EGBOOT_W20_MIP_LOD_COUNT 32
#define EGBOOT_W20_SKY_HORIZON_VTX_LIMIT 24
#define EGBOOT_W20_SKY_FIXED_Z 0x20
#define EGBOOT_W20_GS_ADC_BIT 0x8000U
#define EGBOOT_W20_GS_XY_OVERFLOW_MASK 0xFFFF0000U
#define EGBOOT_W20_GS_Z_MAX 0x00FFFFFFU
#define EGBOOT_W20_FIXED4_SCALE 16.0f
#define EGBOOT_W20_SKY_HEIGHT_SCALE 1000.0f

typedef struct EgBootW20Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW20Vec4;

_Static_assert(sizeof(EgBootW20Vec4) == 0x10U, "EgBootW20Vec4 must be 16 bytes");

typedef struct EgBootW20IVec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EgBootW20IVec4;

_Static_assert(sizeof(EgBootW20IVec4) == 0x10U, "EgBootW20IVec4 must be 16 bytes");

typedef struct EgBootW20Mat44 {
    EgBootW20Vec4 cols[4];
} EgBootW20Mat44;

_Static_assert(sizeof(EgBootW20Mat44) == 0x40U, "EgBootW20Mat44 must be 64 bytes");

typedef struct EgBootW20EnvMatrices {
    EgBootW20Mat44 mat_00;
    EgBootW20Mat44 mat_40;
    EgBootW20Mat44 mat_80;
    EgBootW20Vec4 cam_pos;
    f32 pitch;
    f32 yaw;
    u32 pad_d8[2];
} EgBootW20EnvMatrices;

_Static_assert(sizeof(EgBootW20EnvMatrices) == 0xE0U, "EgBootW20EnvMatrices must be 224 bytes");

/* Existing canonical globals */
extern s32 g_egboot_w8_mip_lod_int_table[EGBOOT_W20_MIP_LOD_COUNT];
extern EgBootW20Vec4 g_egboot_vif_init_block_c;
extern EgBootW20EnvMatrices g_egfield_env_matrices;
extern f32 g_egcore_compass_height_scale;

/* New Wave 20 globals */
extern f32 g_egboot_w20_sky_probe_radius;

/* External callees */
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);

/* Lifted Wave 20 functions */
void EgBoot_TransformProjectVerts(
    const EgBootW20Vec4 *src_positions,
    EgBootW20IVec4 *dst_positions,
    EgBootW20Vec4 *dst_proj,
    s32 vtx_count
);
void EgBoot_TransformProjectVertsWave(
    const EgBootW20Vec4 *src_positions,
    EgBootW20IVec4 *dst_positions,
    EgBootW20Vec4 *dst_proj,
    s32 vtx_count
);
void EgBoot_TransformProjectVertsSkyHorizon(
    const EgBootW20Vec4 *src_positions,
    EgBootW20IVec4 *dst_positions,
    EgBootW20Vec4 *dst_proj,
    s32 vtx_count
);
void EgBoot_TransformProjectVertsFog(
    const EgBootW20Vec4 *src_positions,
    EgBootW20IVec4 *dst_positions,
    EgBootW20Vec4 *dst_proj,
    s32 vtx_count
);

#endif /* EG_BOOT_TRANSFORM_PROJECT_VERTS_H */
