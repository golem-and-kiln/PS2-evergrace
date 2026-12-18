#include "core/subdivide_env_tri.h"

static EgVu0Vec4 egcore_w17_vu0_mul_mat_vec(
    const EgVu0Vec4 cols[4],
    EgCoreW17Vec4 v) {
    EgVu0Vec4 acc;
    EgVu0Vec4 out;

    acc.x = (cols[0].x * v.x) + (cols[1].x * v.y) + (cols[2].x * v.z);
    acc.y = (cols[0].y * v.x) + (cols[1].y * v.y) + (cols[2].y * v.z);
    acc.z = (cols[0].z * v.x) + (cols[1].z * v.y) + (cols[2].z * v.z);
    acc.w = (cols[0].w * v.x) + (cols[1].w * v.y) + (cols[2].w * v.z);
    g_eg_vu0.acc = acc;

    out.x = acc.x + (cols[3].x * v.w);
    out.y = acc.y + (cols[3].y * v.w);
    out.z = acc.z + (cols[3].z * v.w);
    out.w = acc.w + (cols[3].w * v.w);
    return out;
}

static void egcore_w17_vu0_project_subdiv_mid(
    EgCoreW17Vec4 mid_obj,
    u32 with_fog,
    s32 pos_vf_idx,
    s32 stq_vf_idx,
    s32 env_vf_idx,
    EgCoreW17Qword *out_pos,
    EgCoreW17Qword *out_stq,
    EgCoreW17Vec4 *out_env_uv) {
    f32 vf0_w = eg_vu0_vf0().w;
    EgVu0Vec4 screen_xf = egcore_w17_vu0_mul_mat_vec(&g_eg_vu0.vf[1], mid_obj);
    f32 screen_q = vf0_w / screen_xf.w;
    EgVu0Vec4 screen_proj;
    EgVu0Vec4 stq_vec;
    EgVu0Vec4 env_xf;
    f32 env_q;
    EgVu0Vec4 env_proj;

    screen_proj.x = screen_xf.x * screen_q;
    screen_proj.y = screen_xf.y * screen_q;
    screen_proj.z = screen_xf.z * screen_q;
    if (with_fog != 0U) {
        f32 fog_w = (g_eg_vu0.vf[12].w * screen_q) - g_eg_vu0.vf[12].z;

        if (fog_w < g_eg_vu0.vf[12].x) {
            fog_w = g_eg_vu0.vf[12].x;
        }
        if (fog_w > g_eg_vu0.vf[12].y) {
            fog_w = g_eg_vu0.vf[12].y;
        }
        screen_proj.w = fog_w;
    } else {
        screen_proj.w = screen_xf.w * screen_q;
    }

    stq_vec.x = 0.0f;
    stq_vec.y = 0.0f;
    stq_vec.z = screen_q;
    stq_vec.w = 0.0f;

    *out_pos = egcore_w17_vu0_ftoi4_qword(screen_proj);
    *out_stq = egcore_w17_vu0_to_qword(stq_vec);
    g_eg_vu0.vf[pos_vf_idx] = egcore_w17_qword_to_vu0(*out_pos);
    g_eg_vu0.vf[stq_vf_idx] = stq_vec;

    env_xf = egcore_w17_vu0_mul_mat_vec(&g_eg_vu0.vf[22], mid_obj);
    env_q = vf0_w / env_xf.w;
    g_eg_vu0.q = env_q;

    env_proj.x = env_xf.x * env_q;
    env_proj.y = env_xf.y * env_q;
    env_proj.z = env_xf.z * env_q;
    env_proj.w = env_xf.w * env_q;
    g_eg_vu0.vf[env_vf_idx] = env_proj;
    *out_env_uv = egcore_w17_vu0_to_vec4(env_proj);
}

static void egcore_w17_apply_subdiv_clip(EgCoreW17Qword *pos) {
    if (((u32)pos->swords[2] > EGCORE_W17_CLIP_Z_MAX) ||
        (((pos->words[0] | pos->words[1]) & EGCORE_W17_CLIP_XY_MASK) != 0U)) {
        pos->words[3] |= EGCORE_W17_ADC_BIT;
    }
}

static EgCoreW17Qword egcore_w17_vu0_pack_env_stq(
    const EgCoreW17Vec4 *env_uv,
    const EgCoreW17Vec4 *stq_scale,
    const EgCoreW17Qword *stq) {
    EgVu0Vec4 out;
    f32 q = stq->floats[2];

    g_eg_vu0.vf[17] = egcore_w17_vec4_to_vu0(*env_uv);
    g_eg_vu0.vf[16] = egcore_w17_qword_to_vu0(*stq);

    out.x = (env_uv->x * stq_scale->x) * q;
    out.y = (env_uv->y * stq_scale->y) * q;
    out.z = stq_scale->z * q;
    out.w = stq_scale->w;
    g_eg_vu0.vf[18] = out;

    return egcore_w17_vu0_to_qword(out);
}

/* 0x00114058 */
EgCoreW17Qword *EgCore_SubdivideEnvTriOnce(
    EgCoreW17Qword *pkt_end,
    const EgCoreW17Vec4 *obj_v0,
    const EgCoreW17Vec4 *obj_v1,
    const EgCoreW17Vec4 *obj_v2,
    const EgCoreW17Qword *pos_v0,
    const EgCoreW17Qword *pos_v1,
    const EgCoreW17Qword *pos_v2,
    const EgCoreW17Vec4 *strip_v0,
    const EgCoreW17Vec4 *strip_v1,
    const EgCoreW17Vec4 *strip_v2,
    const EgCoreW17Vec4 *env_uv_v0,
    const EgCoreW17Vec4 *env_uv_v1,
    const EgCoreW17Vec4 *env_uv_v2,
    const EgCoreW17Qword *pkt_v0,
    const EgCoreW17Qword *pkt_v1,
    const EgCoreW17Qword *pkt_v2,
    u32 prim_flags) {
    EgCoreW17Qword rgba_quad;
    EgCoreW17Vec4 stq_scale;
    EgCoreW17Vec4 mid_obj[3];
    EgCoreW17Qword pos[6];
    EgCoreW17Qword stq[6];
    EgCoreW17Vec4 env_uv[6];
    EgCoreW17Vec4 mid_strip[3];
    EgCoreW17Qword *pkt = pkt_end;
    f32 vf0_w = eg_vu0_vf0().w;
    f32 half_q = vf0_w / (vf0_w + vf0_w);
    u32 with_fog = (prim_flags & 0xFFFFU) & EGCORE_W17_PRIM_FOG_BIT;
    u32 adc_history = 3U;
    s32 idx;

    (void)memset(&rgba_quad, 0, sizeof(rgba_quad));
    stq_scale = g_egcore_w15_uv_stq_scale;
    rgba_quad.words[3] = EGCORE_W17_DEFAULT_ALPHA;

    g_eg_vu0.q = half_q;
    mid_obj[0] = egcore_w17_avg_vec4(obj_v0, obj_v2, half_q);
    mid_obj[1] = egcore_w17_avg_vec4(obj_v0, obj_v1, half_q);
    mid_obj[2] = egcore_w17_avg_vec4(obj_v2, obj_v1, half_q);

    pos[0] = *pos_v0;
    pos[4] = *pos_v1;
    pos[5] = *pos_v2;

    for (idx = 0; idx < 3; idx++) {
        s32 stq_vf = (with_fog != 0U) ? 19 : (19 + idx);

        egcore_w17_vu0_project_subdiv_mid(
            mid_obj[idx],
            with_fog,
            26 + idx,
            stq_vf,
            16 + idx,
            &pos[idx + 1],
            &stq[idx + 1],
            &env_uv[idx + 1]);
    }

    egcore_w17_apply_subdiv_clip(&pos[1]);
    egcore_w17_apply_subdiv_clip(&pos[2]);
    egcore_w17_apply_subdiv_clip(&pos[3]);

    env_uv[0] = *env_uv_v0;
    env_uv[4] = *env_uv_v1;
    env_uv[5] = *env_uv_v2;

    stq[0] = *pkt_v0;
    stq[4] = *pkt_v1;
    stq[5] = *pkt_v2;

    g_eg_vu0.q = half_q;
    mid_strip[0] = egcore_w17_avg_xy_vec4(strip_v0, strip_v2, half_q);
    mid_strip[1] = egcore_w17_avg_xy_vec4(strip_v0, strip_v1, half_q);
    mid_strip[2] = egcore_w17_avg_xy_vec4(strip_v1, strip_v2, half_q);

    for (idx = 0; idx < 3; idx++) {
        stq[idx + 1].floats[0] = mid_strip[idx].x * stq[idx + 1].floats[2];
        stq[idx + 1].floats[1] = mid_strip[idx].y * stq[idx + 1].floats[2];
    }

    for (idx = 0; idx < EGCORE_W17_SUBDIV_EMIT_COUNT; idx++) {
        u32 xyzf2_w;

        pkt[0] = egcore_w17_vu0_pack_env_stq(&env_uv[idx], &stq_scale, &stq[idx]);
        pkt[1] = rgba_quad;
        pkt[2] = pos[idx];

        xyzf2_w = pkt[2].words[3];
        adc_history = ((adc_history << 1) & 0x7U) | ((u32)((s32)(xyzf2_w & EGCORE_W17_ADC_BIT) >> 15));
        if (adc_history != 0U) {
            pkt[2].words[3] = xyzf2_w | EGCORE_W17_ADC_BIT;
        }
        pkt += 3;
    }

    return pkt;
}

/* 0x001145F8 */
EgCoreW17Qword *EgCore_SubdivideEnvTexturedTri(
    EgCoreW17Qword *pkt_end,
    const EgCoreW17Vec4 *obj_v0,
    const EgCoreW17Vec4 *obj_v1,
    const EgCoreW17Vec4 *obj_v2,
    const EgCoreW17Qword *pos_v0,
    const EgCoreW17Qword *pos_v1,
    const EgCoreW17Qword *pos_v2,
    const EgCoreW17Vec4 *strip_v0,
    const EgCoreW17Vec4 *strip_v1,
    const EgCoreW17Vec4 *strip_v2,
    const EgCoreW17Vec4 *env_uv_v0,
    const EgCoreW17Vec4 *env_uv_v1,
    const EgCoreW17Vec4 *env_uv_v2,
    const EgCoreW17Qword *pkt_v0,
    const EgCoreW17Qword *pkt_v1,
    const EgCoreW17Qword *pkt_v2,
    u32 prim_flags,
    s32 subdiv_depth) {
    EgCoreW17Qword rgba_quad;
    EgCoreW17Vec4 stq_scale;
    EgCoreW17Vec4 mid_obj[3];
    EgCoreW17Vec4 mid_uv[3];
    EgCoreW17Vec4 mid_strip[3];
    EgCoreW17Qword pos[6];
    EgCoreW17Qword stq[6];
    EgCoreW17Vec4 env_uv[6];
    const EgCoreW17Vec4 *obj_ptrs[6];
    const EgCoreW17Vec4 *strip_ptrs[6];
    const EgCoreW17Vec4 *uv_ptrs[6];
    EgCoreW17Qword *pkt = pkt_end;
    EgCoreW17Qword *sub_pkt_end = pkt_end + EGCORE_W17_SUBDIV_RESERVE_QWC;
    u32 prim = prim_flags & 0xFFFFU;
    u32 with_fog = prim & EGCORE_W17_PRIM_FOG_BIT;
    s32 next_depth = subdiv_depth - 1;
    f32 vf0_w = eg_vu0_vf0().w;
    f32 half_q = vf0_w / (vf0_w + vf0_w);
    u32 adc_history = 3U;
    s32 idx;

    (void)memset(&rgba_quad, 0, sizeof(rgba_quad));
    stq_scale = g_egcore_w15_uv_stq_scale;
    rgba_quad.words[3] = EGCORE_W17_DEFAULT_ALPHA;

    g_eg_vu0.q = half_q;
    mid_obj[0] = egcore_w17_avg_vec4(obj_v0, obj_v2, half_q);
    mid_obj[1] = egcore_w17_avg_vec4(obj_v0, obj_v1, half_q);
    mid_obj[2] = egcore_w17_avg_vec4(obj_v2, obj_v1, half_q);

    pos[0] = *pos_v0;
    pos[4] = *pos_v1;
    pos[5] = *pos_v2;

    for (idx = 0; idx < 3; idx++) {
        s32 stq_vf = (with_fog != 0U) ? 19 : (19 + idx);

        egcore_w17_vu0_project_subdiv_mid(
            mid_obj[idx],
            with_fog,
            26 + idx,
            stq_vf,
            16 + idx,
            &pos[idx + 1],
            &stq[idx + 1],
            &env_uv[idx + 1]);
    }

    egcore_w17_apply_subdiv_clip(&pos[1]);
    egcore_w17_apply_subdiv_clip(&pos[2]);
    egcore_w17_apply_subdiv_clip(&pos[3]);

    env_uv[0] = *env_uv_v0;
    env_uv[4] = *env_uv_v1;
    env_uv[5] = *env_uv_v2;

    g_eg_vu0.q = half_q;
    mid_uv[0] = egcore_w17_avg_vec4(env_uv_v0, env_uv_v2, half_q);
    mid_uv[1] = egcore_w17_avg_vec4(env_uv_v0, env_uv_v1, half_q);
    mid_uv[2] = egcore_w17_avg_vec4(env_uv_v1, env_uv_v2, half_q);

    mid_strip[0] = egcore_w17_avg_xy_vec4(strip_v0, strip_v2, half_q);
    mid_strip[1] = egcore_w17_avg_xy_vec4(strip_v0, strip_v1, half_q);
    mid_strip[2] = egcore_w17_avg_xy_vec4(strip_v1, strip_v2, half_q);

    stq[0] = *pkt_v0;
    stq[4] = *pkt_v1;
    stq[5] = *pkt_v2;

    for (idx = 0; idx < 3; idx++) {
        stq[idx + 1].floats[0] = mid_strip[idx].x * stq[idx + 1].floats[2];
        stq[idx + 1].floats[1] = mid_strip[idx].y * stq[idx + 1].floats[2];
    }

    obj_ptrs[0] = obj_v0;
    obj_ptrs[1] = &mid_obj[0];
    obj_ptrs[2] = &mid_obj[1];
    obj_ptrs[3] = &mid_obj[2];
    obj_ptrs[4] = obj_v1;
    obj_ptrs[5] = obj_v2;

    strip_ptrs[0] = strip_v0;
    strip_ptrs[1] = &mid_strip[0];
    strip_ptrs[2] = &mid_strip[1];
    strip_ptrs[3] = &mid_strip[2];
    strip_ptrs[4] = strip_v1;
    strip_ptrs[5] = strip_v2;

    uv_ptrs[0] = env_uv_v0;
    uv_ptrs[1] = &mid_uv[0];
    uv_ptrs[2] = &mid_uv[1];
    uv_ptrs[3] = &mid_uv[2];
    uv_ptrs[4] = env_uv_v1;
    uv_ptrs[5] = env_uv_v2;

    for (idx = 0; idx < EGCORE_W17_SUBDIV_EMIT_COUNT; idx++) {
        u32 xyzf2_w;

        pkt[0] = egcore_w17_vu0_pack_env_stq(&env_uv[idx], &stq_scale, &stq[idx]);
        pkt[1] = rgba_quad;
        pkt[2] = pos[idx];

        xyzf2_w = pkt[2].words[3];
        adc_history = ((adc_history << 1) & 0x7U) | ((u32)((s32)(xyzf2_w & EGCORE_W17_ADC_BIT) >> 15));

        if (adc_history != 0U) {
            if ((next_depth >= 0)
                && (idx >= 2)
                && (egcore_w17_has_subdiv_space(g_egcore_gif_buffer_index, sub_pkt_end) != 0)
                && (adc_history != 7U)) {
                s32 i0;
                s32 i1;
                s32 i2;
                const EgCoreW17Qword *p0;
                const EgCoreW17Qword *p1;
                const EgCoreW17Qword *p2;

                if ((adc_history & 1U) != 0U) {
                    i0 = idx - 2;
                    i1 = idx - 1;
                    i2 = idx;
                    p0 = pkt - 6;
                    p1 = pkt - 3;
                    p2 = pkt;
                } else if ((adc_history & 2U) != 0U) {
                    i0 = idx;
                    i1 = idx - 2;
                    i2 = idx - 1;
                    p0 = pkt;
                    p1 = pkt - 6;
                    p2 = pkt - 3;
                } else {
                    i0 = idx - 1;
                    i1 = idx;
                    i2 = idx - 2;
                    p0 = pkt - 3;
                    p1 = pkt;
                    p2 = pkt - 6;
                }

                sub_pkt_end = EgCore_SubdivideEnvTexturedTri(
                    sub_pkt_end,
                    obj_ptrs[i0],
                    obj_ptrs[i1],
                    obj_ptrs[i2],
                    &pos[i0],
                    &pos[i1],
                    &pos[i2],
                    strip_ptrs[i0],
                    strip_ptrs[i1],
                    strip_ptrs[i2],
                    uv_ptrs[i0],
                    uv_ptrs[i1],
                    uv_ptrs[i2],
                    p0,
                    p1,
                    p2,
                    prim,
                    next_depth);
            }

            pkt[2].words[3] |= EGCORE_W17_ADC_BIT;
        }

        pkt += 3;
    }

    return sub_pkt_end;
}
