#ifndef EG_STAGE_LIGHTING_FOG_H
#define EG_STAGE_LIGHTING_FOG_H

#include "common.h"

#define EGSTAGE_W12_AMBIENT_INV_SCALE 0.0078125f
#define EGSTAGE_W12_DEFAULT_CULL_DIST 256000.0f
#define EGSTAGE_W12_FOG_MAX 255.0f
#define EGSTAGE_W12_FOG_Z_STEP 1000.0f
#define EGSTAGE_W12_FOG_FIXED_SCALE 16.0f
#define EGSTAGE_W12_FOG_CUTOFF_INT 2

typedef struct EgStageW12Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgStageW12Vec4;

typedef struct EgStageW12Matrix4 {
    EgStageW12Vec4 cols[4];
} EgStageW12Matrix4;

_Static_assert(sizeof(EgStageW12Vec4) == 0x10, "EgStageW12Vec4 size");
_Static_assert(sizeof(EgStageW12Matrix4) == 0x40, "EgStageW12Matrix4 size");

/* Existing canonical globals */
extern EgStageW12Matrix4 g_egboot_vif_init_block_a;
extern EgStageW12Matrix4 g_egboot_vif_init_block_b;
extern EgStageW12Vec4 g_egboot_vif_init_block_c;
extern const EgStageW12Matrix4 g_egfield_identity_matrix;
extern const EgStageW12Matrix4 g_egfield_proj_basis_a;
extern f32 g_egboot_cull_draw_distance;

/* New globals in Band 0x15 Wave 12 */
extern f32 g_egstage_w12_fog_probe_max_z;
extern f32 g_egstage_w12_cull_draw_bias;

/* External callees */
extern void FlushCache(s32 mode);

/* Lifted functions */
void EgStage_InitLightingAndFog(
    f32 light_r,
    f32 light_g,
    f32 light_b,
    f32 ambient_r,
    f32 ambient_g,
    f32 ambient_b,
    f32 dir_x,
    f32 dir_y,
    f32 dir_z,
    s32 fog_offset,
    s32 skip_fog_cull,
    f32 fog_scale
);

#endif /* EG_STAGE_LIGHTING_FOG_H */
