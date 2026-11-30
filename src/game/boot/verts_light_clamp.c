#include "boot/verts_light_clamp.h"

static void egboot_w21_project_and_clip_vert(
    const EgBootW21Vec4 *src,
    EgBootW21IVec4 *dst,
    s32 vf_idx
) {
    EgBootW21Vec4 v = *src;
    EgVu0Vec4 acc;
    EgVu0Vec4 transformed;
    EgVu0Vec4 proj;
    EgBootW21IVec4 out;
    f32 q;

    acc.x = g_eg_vu0.vf[1].x * v.x + g_eg_vu0.vf[2].x * v.y + g_eg_vu0.vf[3].x * v.z;
    acc.y = g_eg_vu0.vf[1].y * v.x + g_eg_vu0.vf[2].y * v.y + g_eg_vu0.vf[3].y * v.z;
    acc.z = g_eg_vu0.vf[1].z * v.x + g_eg_vu0.vf[2].z * v.y + g_eg_vu0.vf[3].z * v.z;
    acc.w = g_eg_vu0.vf[1].w * v.x + g_eg_vu0.vf[2].w * v.y + g_eg_vu0.vf[3].w * v.z;
    g_eg_vu0.acc = acc;

    transformed.x = acc.x + g_eg_vu0.vf[4].x * v.w;
    transformed.y = acc.y + g_eg_vu0.vf[4].y * v.w;
    transformed.z = acc.z + g_eg_vu0.vf[4].z * v.w;
    transformed.w = acc.w + g_eg_vu0.vf[4].w * v.w;

    q = (transformed.w != 0.0f) ? (eg_vu0_vf0().w / transformed.w) : 0.0f;
    g_eg_vu0.q = q;

    proj.x = transformed.x * q;
    proj.y = transformed.y * q;
    proj.z = transformed.z * q;
    proj.w = transformed.w * q;

    out.x = (s32)(proj.x * 16.0f);
    out.y = (s32)(proj.y * 16.0f);
    out.z = (s32)(proj.z * 16.0f);
    out.w = (s32)(proj.w * 16.0f);
    egboot_w21_vu0_store_ivec4(vf_idx, &out);

    if (((u32)out.z > EGBOOT_W21_CLIP_Z_MAX) ||
        ((((u32)out.x | (u32)out.y) & EGBOOT_W21_CLIP_XY_MASK) != 0U)) {
        out.w = (s32)((u32)out.w | EGBOOT_W21_CLIP_ADC_FLAG);
    }

    *dst = out;
}

static void egboot_w21_light_clamp_vert(
    const EgBootW21Vec4 *src,
    EgBootW21IVec4 *dst,
    s32 vf_idx,
    s32 pow4_xyz
) {
    EgBootW21Vec4 n = *src;
    EgVu0Vec4 vf0 = eg_vu0_vf0();
    EgVu0Vec4 vf26 = g_eg_vu0.vf[26];
    EgVu0Vec4 vf27 = g_eg_vu0.vf[27];
    EgVu0Vec4 acc_dir;
    EgVu0Vec4 dot_v;
    EgVu0Vec4 lit;
    EgBootW21IVec4 out;

    acc_dir.x = g_eg_vu0.vf[5].x * n.x + g_eg_vu0.vf[6].x * n.y;
    acc_dir.y = g_eg_vu0.vf[5].y * n.x + g_eg_vu0.vf[6].y * n.y;
    acc_dir.z = g_eg_vu0.vf[5].z * n.x + g_eg_vu0.vf[6].z * n.y;
    acc_dir.w = g_eg_vu0.vf[5].w * n.x + g_eg_vu0.vf[6].w * n.y;

    dot_v.x = acc_dir.x + g_eg_vu0.vf[7].x * n.z;
    dot_v.y = acc_dir.y + g_eg_vu0.vf[7].y * n.z;
    dot_v.z = acc_dir.z + g_eg_vu0.vf[7].z * n.z;
    dot_v.w = acc_dir.w + g_eg_vu0.vf[7].w * n.z;

    if (pow4_xyz != 0) {
        dot_v.x = dot_v.x * dot_v.x;
        dot_v.y = dot_v.y * dot_v.y;
        dot_v.z = dot_v.z * dot_v.z;
        dot_v.x = dot_v.x * dot_v.x;
        dot_v.y = dot_v.y * dot_v.y;
        dot_v.z = dot_v.z * dot_v.z;
    }

    dot_v.x = (dot_v.x > vf0.x) ? dot_v.x : vf0.x;
    dot_v.y = (dot_v.y > vf0.x) ? dot_v.y : vf0.x;
    dot_v.z = (dot_v.z > vf0.x) ? dot_v.z : vf0.x;
    dot_v.w = (dot_v.w > vf0.x) ? dot_v.w : vf0.x;

    g_eg_vu0.acc.x = g_eg_vu0.vf[8].x * dot_v.x + g_eg_vu0.vf[9].x * dot_v.y;
    g_eg_vu0.acc.y = g_eg_vu0.vf[8].y * dot_v.x + g_eg_vu0.vf[9].y * dot_v.y;
    g_eg_vu0.acc.z = g_eg_vu0.vf[8].z * dot_v.x + g_eg_vu0.vf[9].z * dot_v.y;
    g_eg_vu0.acc.w = acc_dir.w;

    lit.x = (g_eg_vu0.acc.x + g_eg_vu0.vf[10].x * dot_v.z + g_eg_vu0.vf[11].x) * vf26.x;
    lit.y = (g_eg_vu0.acc.y + g_eg_vu0.vf[10].y * dot_v.z + g_eg_vu0.vf[11].y) * vf26.y;
    lit.z = (g_eg_vu0.acc.z + g_eg_vu0.vf[10].z * dot_v.z + g_eg_vu0.vf[11].z) * vf26.z;
    lit.w = (vf0.w + dot_v.w) * vf26.w;

    lit.x = (lit.x < vf27.x) ? lit.x : vf27.x;
    lit.y = (lit.y < vf27.y) ? lit.y : vf27.y;
    lit.z = (lit.z < vf27.z) ? lit.z : vf27.z;
    lit.w = (lit.w < vf27.w) ? lit.w : vf27.w;

    out.x = (s32)lit.x;
    out.y = (s32)lit.y;
    out.z = (s32)lit.z;
    out.w = (s32)lit.w;
    egboot_w21_vu0_store_ivec4(vf_idx, &out);

    *dst = out;
}

static void egboot_w21_light_float_vert(
    const EgBootW21Vec4 *src,
    EgBootW21Vec4 *dst,
    s32 vf_idx
) {
    EgBootW21Vec4 n = *src;
    EgVu0Vec4 vf0 = eg_vu0_vf0();
    EgVu0Vec4 acc_dir;
    EgVu0Vec4 dot_v;
    EgBootW21Vec4 out;

    acc_dir.x = g_eg_vu0.vf[5].x * n.x + g_eg_vu0.vf[6].x * n.y;
    acc_dir.y = g_eg_vu0.vf[5].y * n.x + g_eg_vu0.vf[6].y * n.y;
    acc_dir.z = g_eg_vu0.vf[5].z * n.x + g_eg_vu0.vf[6].z * n.y;
    acc_dir.w = g_eg_vu0.vf[5].w * n.x + g_eg_vu0.vf[6].w * n.y;

    dot_v.x = acc_dir.x + g_eg_vu0.vf[7].x * n.z;
    dot_v.y = acc_dir.y + g_eg_vu0.vf[7].y * n.z;
    dot_v.z = acc_dir.z + g_eg_vu0.vf[7].z * n.z;
    dot_v.w = acc_dir.w + g_eg_vu0.vf[7].w * n.z;

    dot_v.x = (dot_v.x > vf0.x) ? dot_v.x : vf0.x;
    dot_v.y = (dot_v.y > vf0.x) ? dot_v.y : vf0.x;
    dot_v.z = (dot_v.z > vf0.x) ? dot_v.z : vf0.x;
    dot_v.w = (dot_v.w > vf0.x) ? dot_v.w : vf0.x;

    g_eg_vu0.acc.x = g_eg_vu0.vf[8].x * dot_v.x + g_eg_vu0.vf[9].x * dot_v.y;
    g_eg_vu0.acc.y = g_eg_vu0.vf[8].y * dot_v.x + g_eg_vu0.vf[9].y * dot_v.y;
    g_eg_vu0.acc.z = g_eg_vu0.vf[8].z * dot_v.x + g_eg_vu0.vf[9].z * dot_v.y;
    g_eg_vu0.acc.w = acc_dir.w;

    out.x = g_eg_vu0.acc.x + g_eg_vu0.vf[10].x * dot_v.z + g_eg_vu0.vf[11].x;
    out.y = g_eg_vu0.acc.y + g_eg_vu0.vf[10].y * dot_v.z + g_eg_vu0.vf[11].y;
    out.z = g_eg_vu0.acc.z + g_eg_vu0.vf[10].z * dot_v.z + g_eg_vu0.vf[11].z;
    out.w = g_eg_vu0.vf[27].w + vf0.x;
    egboot_w21_vu0_load_vec4(vf_idx, &out);

    *dst = out;
}

/* 0x0010EF58 */
void EgBoot_TransformProjectClipVerts(
    const EgBootW21Vec4 *src_verts,
    EgBootW21IVec4 *dst_verts,
    EgBootW21Vec4 *unused_proj,
    s32 vtx_count
) {
    s32 remaining = vtx_count;
    s32 idx = 0;

    (void)unused_proj;

    while (remaining >= 3) {
        egboot_w21_project_and_clip_vert(&src_verts[idx + 0], &dst_verts[idx + 0], 16);
        egboot_w21_project_and_clip_vert(&src_verts[idx + 1], &dst_verts[idx + 1], 17);
        egboot_w21_project_and_clip_vert(&src_verts[idx + 2], &dst_verts[idx + 2], 18);
        idx += 3;
        remaining -= 3;
    }

    while (remaining > 0) {
        egboot_w21_project_and_clip_vert(&src_verts[idx], &dst_verts[idx], 16);
        idx += 1;
        remaining -= 1;
    }
}

/* 0x00108D08 */
void EgBoot_LightClampVerts(
    const EgBootW21Vec4 *color_scale,
    const EgBootW21Vec4 *src_normals,
    EgBootW21IVec4 *dst_colors,
    s32 count
) {
    s32 remaining = count;
    s32 idx = 0;

    egboot_w21_vu0_load_vec4(26, color_scale);
    egboot_w21_vu0_load_vec4(27, &g_egboot_w21_color_max);

    while (remaining >= 3) {
        egboot_w21_light_clamp_vert(&src_normals[idx + 0], &dst_colors[idx + 0], 16, 0);
        egboot_w21_light_clamp_vert(&src_normals[idx + 1], &dst_colors[idx + 1], 17, 0);
        egboot_w21_light_clamp_vert(&src_normals[idx + 2], &dst_colors[idx + 2], 18, 0);
        idx += 3;
        remaining -= 3;
    }

    while (remaining > 0) {
        egboot_w21_light_clamp_vert(&src_normals[idx], &dst_colors[idx], 16, 0);
        idx += 1;
        remaining -= 1;
    }
}

/* 0x00108EB8 */
void EgBoot_LightPow4ClampVerts(
    const EgBootW21Vec4 *color_scale,
    const EgBootW21Vec4 *src_normals,
    EgBootW21IVec4 *dst_colors,
    s32 count
) {
    s32 remaining = count;
    s32 idx = 0;

    egboot_w21_vu0_load_vec4(26, color_scale);
    egboot_w21_vu0_load_vec4(27, &g_egboot_w21_color_max);

    while (remaining >= 3) {
        /* All 3 unrolled lanes load from src_normals[idx] (0x0($a1)) in the original binary. */
        egboot_w21_light_clamp_vert(&src_normals[idx], &dst_colors[idx + 0], 16, 1);
        egboot_w21_light_clamp_vert(&src_normals[idx], &dst_colors[idx + 1], 17, 1);
        egboot_w21_light_clamp_vert(&src_normals[idx], &dst_colors[idx + 2], 18, 1);
        idx += 3;
        remaining -= 3;
    }

    while (remaining > 0) {
        egboot_w21_light_clamp_vert(&src_normals[idx], &dst_colors[idx], 16, 1);
        idx += 1;
        remaining -= 1;
    }
}

/* 0x00109098 */
void EgBoot_LightVertsFloat(
    const EgBootW21Vec4 *color_scale,
    const EgBootW21Vec4 *src_normals,
    EgBootW21Vec4 *dst_colors,
    s32 count
) {
    s32 remaining = count;
    s32 idx = 0;

    egboot_w21_vu0_load_vec4(26, color_scale);
    egboot_w21_vu0_load_vec4(27, &g_egboot_w21_color_max);

    while (remaining >= 3) {
        egboot_w21_light_float_vert(&src_normals[idx + 0], &dst_colors[idx + 0], 16);
        egboot_w21_light_float_vert(&src_normals[idx + 1], &dst_colors[idx + 1], 17);
        egboot_w21_light_float_vert(&src_normals[idx + 2], &dst_colors[idx + 2], 18);
        idx += 3;
        remaining -= 3;
    }

    while (remaining > 0) {
        egboot_w21_light_float_vert(&src_normals[idx], &dst_colors[idx], 16);
        idx += 1;
        remaining -= 1;
    }
}
