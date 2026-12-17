#ifndef EG_BOOT_VERTS_LIGHT_CLAMP_H
#define EG_BOOT_VERTS_LIGHT_CLAMP_H

#include "common.h"
#include "eg_vu0_state.h"

#define EGBOOT_W21_CLIP_Z_MAX 0x00FFFFFFU
#define EGBOOT_W21_CLIP_XY_MASK 0xFFFF0000U
#define EGBOOT_W21_CLIP_ADC_FLAG 0x8000U

typedef struct EgBootW21Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgBootW21Vec4;

_Static_assert(sizeof(EgBootW21Vec4) == 0x10U, "EgBootW21Vec4 must be 16 bytes");

typedef struct EgBootW21IVec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EgBootW21IVec4;

_Static_assert(sizeof(EgBootW21IVec4) == 0x10U, "EgBootW21IVec4 must be 16 bytes");

extern const EgBootW21Vec4 g_egboot_w21_color_max;

/* Lifted functions */
void EgBoot_TransformProjectClipVerts(
    const EgBootW21Vec4 *src_verts,
    EgBootW21IVec4 *dst_verts,
    EgBootW21Vec4 *unused_proj,
    s32 vtx_count
);
void EgBoot_LightClampVerts(
    const EgBootW21Vec4 *color_scale,
    const EgBootW21Vec4 *src_normals,
    EgBootW21IVec4 *dst_colors,
    s32 count
);
void EgBoot_LightPow4ClampVerts(
    const EgBootW21Vec4 *color_scale,
    const EgBootW21Vec4 *src_normals,
    EgBootW21IVec4 *dst_colors,
    s32 count
);
void EgBoot_LightVertsFloat(
    const EgBootW21Vec4 *color_scale,
    const EgBootW21Vec4 *src_normals,
    EgBootW21Vec4 *dst_colors,
    s32 count
);

/* Inline VU0 transfer helpers */
static inline void egboot_w21_vu0_load_vec4(s32 idx, const EgBootW21Vec4 *src) {
    eg_vu0_load_vec4(idx, src);
}

static inline void egboot_w21_vu0_store_ivec4(s32 idx, const EgBootW21IVec4 *src) {
    eg_vu0_load_vec4(idx, src);
}

#endif /* EG_BOOT_VERTS_LIGHT_CLAMP_H */
