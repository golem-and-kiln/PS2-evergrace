#include "field/cull_box_visible.h"

static EgFieldW12IVec4 egfield_w12_project_vertex(const EgFieldW12Vec4 *src, s32 vf_idx) {
    EgFieldW12Vec4 v = *src;
    EgVu0Vec4 acc;
    EgVu0Vec4 transformed;
    EgVu0Vec4 proj;
    EgFieldW12IVec4 out;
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
    proj.w = transformed.w * q;

    out.x = (s32)(proj.x * 16.0f);
    out.y = (s32)(proj.y * 16.0f);
    out.z = (s32)(proj.z * 16.0f);
    out.w = (s32)(proj.w * 16.0f);
    eg_vu0_load_vec4(vf_idx, &out);

    return out;
}

s32 EgField_IsCullBoxVisible(const EgFieldW12CullBox *cull_box) {
    const EgFieldW12Vec4 *verts = egfield_w12_cull_box_verts(cull_box);
    EgFieldW12IVec4 *scratchpad = egfield_w12_scratchpad_vecs();
    u32 count = cull_box->vertex_count;
    u32 remaining = count;
    u32 idx = 0U;
    s32 has_min_x = 0;
    s32 has_max_x = 0;
    s32 has_min_y = 0;
    s32 has_max_y = 0;
    s32 has_front_z = 0;

    while (remaining >= 3U) {
        scratchpad[idx + 0U] = egfield_w12_project_vertex(&verts[idx + 0U], 16);
        scratchpad[idx + 1U] = egfield_w12_project_vertex(&verts[idx + 1U], 17);
        scratchpad[idx + 2U] = egfield_w12_project_vertex(&verts[idx + 2U], 18);
        idx += 3U;
        remaining -= 3U;
    }

    while (remaining > 0U) {
        scratchpad[idx] = egfield_w12_project_vertex(&verts[idx], 16);
        idx += 1U;
        remaining -= 1U;
    }

    if (count == 0U) {
        return 0;
    }

    for (idx = 0U; idx < count; idx++) {
        s32 x = scratchpad[idx].x;
        s32 y = scratchpad[idx].y;
        s32 z = scratchpad[idx].z;

        if (x >= EGFIELD_W12_CLIP_MIN_X) {
            has_min_x = 1;
        }
        if (x <= EGFIELD_W12_CLIP_MAX_X) {
            has_max_x = 1;
        }
        if (y >= EGFIELD_W12_CLIP_MIN_Y) {
            has_min_y = 1;
        }
        if (y <= EGFIELD_W12_CLIP_MAX_Y) {
            has_max_y = 1;
        }
        if (z >= 0) {
            has_front_z = 1;
        }
    }

    return (has_min_x != 0 && has_max_x != 0 && has_min_y != 0 && has_max_y != 0 && has_front_z != 0) ? 1 : 0;
}
