#include "common.h"
#include "util/vu0_vec4_load.h"

static EgUtilW16IVec4 egutil_w16_project_one(
    const EgUtilW16Vec4 *src,
    s32 out_idx,
    s32 proj_idx,
    s32 with_fog
) {
    EgUtilW16Vec4 v = *src;
    EgVu0Vec4 acc;
    EgVu0Vec4 transformed;
    EgVu0Vec4 proj;
    EgUtilW16IVec4 out;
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

    q = eg_vu0_vf0().w / transformed.w;
    g_eg_vu0.q = q;

    proj.x = transformed.x * q;
    proj.y = transformed.y * q;
    proj.z = transformed.z * q;
    if (with_fog != 0) {
        g_eg_vu0.acc.w = g_eg_vu0.vf[12].w * eg_vu0_vf0().w;
        proj.w = g_eg_vu0.acc.w + g_eg_vu0.vf[13].w * q;
    } else {
        proj.w = transformed.w * q;
    }
    g_eg_vu0.vf[proj_idx] = proj;

    out.x = (s32)(proj.x * 16.0f);
    out.y = (s32)(proj.y * 16.0f);
    out.z = (s32)(proj.z * 16.0f);
    out.w = (s32)(proj.w * 16.0f);
    eg_vu0_load_vec4(out_idx, &out);

    return out;
}

static EgUtilW16IVec4 egutil_w16_light_one(
    const EgUtilW16Vec4 *normal,
    const EgUtilW16Vec4 *color,
    s32 out_idx,
    s32 color_idx
) {
    EgUtilW16Vec4 n = *normal;
    EgUtilW16Vec4 c = *color;
    EgVu0Vec4 vf0 = eg_vu0_vf0();
    EgVu0Vec4 dot_v;
    EgVu0Vec4 acc;
    EgVu0Vec4 lit;
    EgUtilW16IVec4 out;

    eg_vu0_load_vec4(color_idx, &c);
    dot_v.x = g_eg_vu0.vf[5].x * n.x + g_eg_vu0.vf[6].x * n.y + g_eg_vu0.vf[7].x * n.z;
    dot_v.y = g_eg_vu0.vf[5].y * n.x + g_eg_vu0.vf[6].y * n.y + g_eg_vu0.vf[7].y * n.z;
    dot_v.z = g_eg_vu0.vf[5].z * n.x + g_eg_vu0.vf[6].z * n.y + g_eg_vu0.vf[7].z * n.z;
    dot_v.w = g_eg_vu0.vf[5].w * n.x + g_eg_vu0.vf[6].w * n.y + g_eg_vu0.vf[7].w * n.z;

    dot_v.x = (dot_v.x > vf0.x) ? dot_v.x : vf0.x;
    dot_v.y = (dot_v.y > vf0.x) ? dot_v.y : vf0.x;
    dot_v.z = (dot_v.z > vf0.x) ? dot_v.z : vf0.x;
    dot_v.w = (dot_v.w > vf0.x) ? dot_v.w : vf0.x;

    acc.x = g_eg_vu0.vf[8].x * dot_v.x + g_eg_vu0.vf[9].x * dot_v.y + g_eg_vu0.vf[10].x * dot_v.z;
    acc.y = g_eg_vu0.vf[8].y * dot_v.x + g_eg_vu0.vf[9].y * dot_v.y + g_eg_vu0.vf[10].y * dot_v.z;
    acc.z = g_eg_vu0.vf[8].z * dot_v.x + g_eg_vu0.vf[9].z * dot_v.y + g_eg_vu0.vf[10].z * dot_v.z;
    acc.w = g_eg_vu0.vf[8].w * dot_v.x + g_eg_vu0.vf[9].w * dot_v.y + g_eg_vu0.vf[10].w * dot_v.z;
    g_eg_vu0.acc = acc;

    lit.x = (acc.x + g_eg_vu0.vf[11].x * vf0.w) * c.x;
    lit.y = (acc.y + g_eg_vu0.vf[11].y * vf0.w) * c.y;
    lit.z = (acc.z + g_eg_vu0.vf[11].z * vf0.w) * c.z;
    lit.w = (acc.w + g_eg_vu0.vf[11].w * vf0.w) * c.w;

    out.x = (s32)lit.x;
    out.y = (s32)lit.y;
    out.z = (s32)lit.z;
    out.w = (s32)lit.w;
    eg_vu0_load_vec4(out_idx, &out);

    return out;
}

void EgUtil_Vu0LoadTransformMatrix(const EgUtilW16Mat4 *mat) {
    eg_vu0_load_vec4(1, &mat->cols[0]);
    eg_vu0_load_vec4(2, &mat->cols[1]);
    eg_vu0_load_vec4(3, &mat->cols[2]);
    eg_vu0_load_vec4(4, &mat->cols[3]);
}

void EgUtil_Vu0LoadLightDirMatrix(const EgUtilW16Mat3 *mat) {
    eg_vu0_load_vec4(5, &mat->cols[0]);
    eg_vu0_load_vec4(6, &mat->cols[1]);
    eg_vu0_load_vec4(7, &mat->cols[2]);
}

void EgUtil_Vu0LoadLightColorMatrix(const EgUtilW16Mat4 *mat) {
    eg_vu0_load_vec4(8, &mat->cols[0]);
    eg_vu0_load_vec4(9, &mat->cols[1]);
    eg_vu0_load_vec4(10, &mat->cols[2]);
    eg_vu0_load_vec4(11, &mat->cols[3]);
}

void EgUtil_Vu0LoadFogParams(const EgUtilW16Vec4 *fog_offset, const EgUtilW16Vec4 *fog_scale) {
    eg_vu0_load_vec4(12, fog_offset);
    eg_vu0_load_vec4(13, fog_scale);
}

void EgUtil_Vu0ProjectVec4(EgUtilW16IVec4 *dst, const EgUtilW16Vec4 *src) {
    *dst = egutil_w16_project_one(src, 16, 26, 0);
}

void EgUtil_Vu0ProjectVec4Fog(EgUtilW16IVec4 *dst, const EgUtilW16Vec4 *src) {
    *dst = egutil_w16_project_one(src, 16, 26, 1);
}

void EgUtil_Vu0ProjectTriVec4(
    EgUtilW16IVec4 *dst0,
    EgUtilW16IVec4 *dst1,
    EgUtilW16IVec4 *dst2,
    const EgUtilW16Vec4 *src0,
    const EgUtilW16Vec4 *src1,
    const EgUtilW16Vec4 *src2
) {
    EgUtilW16Vec4 v0 = *src0;
    EgUtilW16Vec4 v1 = *src1;
    EgUtilW16Vec4 v2 = *src2;

    *dst0 = egutil_w16_project_one(&v0, 16, 26, 0);
    *dst1 = egutil_w16_project_one(&v1, 17, 27, 0);
    *dst2 = egutil_w16_project_one(&v2, 18, 28, 0);
}

void EgUtil_Vu0ProjectTriVec4Fog(
    EgUtilW16IVec4 *dst0,
    EgUtilW16IVec4 *dst1,
    EgUtilW16IVec4 *dst2,
    const EgUtilW16Vec4 *src0,
    const EgUtilW16Vec4 *src1,
    const EgUtilW16Vec4 *src2
) {
    EgUtilW16Vec4 v0 = *src0;
    EgUtilW16Vec4 v1 = *src1;
    EgUtilW16Vec4 v2 = *src2;

    *dst0 = egutil_w16_project_one(&v0, 16, 26, 1);
    *dst1 = egutil_w16_project_one(&v1, 17, 27, 1);
    *dst2 = egutil_w16_project_one(&v2, 18, 28, 1);
}

void EgUtil_Vu0LightVertexColor(EgUtilW16IVec4 *dst, const EgUtilW16Vec4 *normal, const EgUtilW16Vec4 *color) {
    *dst = egutil_w16_light_one(normal, color, 16, 19);
}

void EgUtil_Vu0LightTriVertexColors(
    EgUtilW16IVec4 *dst0,
    EgUtilW16IVec4 *dst1,
    EgUtilW16IVec4 *dst2,
    const EgUtilW16Vec4 *normal0,
    const EgUtilW16Vec4 *normal1,
    const EgUtilW16Vec4 *normal2,
    const EgUtilW16Vec4 *color0,
    const EgUtilW16Vec4 *color1,
    const EgUtilW16Vec4 *color2
) {
    EgUtilW16Vec4 n0 = *normal0;
    EgUtilW16Vec4 n1 = *normal1;
    EgUtilW16Vec4 n2 = *normal2;
    EgUtilW16Vec4 c0 = *color0;
    EgUtilW16Vec4 c1 = *color1;
    EgUtilW16Vec4 c2;

    *dst0 = egutil_w16_light_one(&n0, &c0, 16, 19);
    c2 = *color2;
    *dst1 = egutil_w16_light_one(&n1, &c1, 17, 20);
    *dst2 = egutil_w16_light_one(&n2, &c2, 18, 21);
}

void EgUtil_ScaleVec3(EgUtilW16Vec4 *dst, const EgUtilW16Vec4 *src, f32 scale) {
    EgUtilW16Vec4 out = *src;

    out.x *= scale;
    out.y *= scale;
    out.z *= scale;

    *dst = out;
}

void EgUtil_ScaleVec4(EgUtilW16Vec4 *dst, const EgUtilW16Vec4 *src, f32 scale) {
    EgUtilW16Vec4 v = *src;
    EgUtilW16Vec4 out;

    out.x = v.x * scale;
    out.y = v.y * scale;
    out.z = v.z * scale;
    out.w = v.w * scale;

    *dst = out;
}

void EgUtil_InitFontWindow(
    s32 pos_x,
    s32 pos_y,
    s32 width,
    s32 height,
    s32 offset_x,
    s32 offset_y,
    s32 screen_w,
    s32 screen_h,
    s32 pos_z
) {
    g_egutil_font_ctx.start_x = (pos_x + offset_x) - (screen_w / 2);
    g_egutil_font_ctx.start_y = ((pos_y / 2) + offset_y) - (screen_h / 2);
    g_egutil_font_ctx.box_w = (width < 16) ? 16 : width;
    g_egutil_font_ctx.box_h = height / 2;
    g_egutil_font_ctx.pos_z = pos_z;
    g_egutil_font_ctx.color_r = 0xFFU;
    g_egutil_font_ctx.color_g = 0xFFU;
    g_egutil_font_ctx.color_b = 0xFFU;
    g_egutil_font_ctx.text_len = 0;
    g_egutil_font_ctx.write_ptr = &g_egutil_w9_font_dma_buf;
}
