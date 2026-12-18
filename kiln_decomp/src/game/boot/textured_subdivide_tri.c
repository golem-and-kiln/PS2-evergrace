#include "boot/textured_subdivide_tri.h"

static EgVu0Vec4 egboot_w18_vu0_project_subdiv_mid(
    EgBootW18Vec4 obj_pos,
    s32 with_fog,
    f32 *out_q) {
    EgVu0Vec4 acc;
    EgVu0Vec4 xf;
    EgVu0Vec4 proj;
    f32 q;

    acc.x = (g_eg_vu0.vf[1].x * obj_pos.x) + (g_eg_vu0.vf[2].x * obj_pos.y) + (g_eg_vu0.vf[3].x * obj_pos.z);
    acc.y = (g_eg_vu0.vf[1].y * obj_pos.x) + (g_eg_vu0.vf[2].y * obj_pos.y) + (g_eg_vu0.vf[3].y * obj_pos.z);
    acc.z = (g_eg_vu0.vf[1].z * obj_pos.x) + (g_eg_vu0.vf[2].z * obj_pos.y) + (g_eg_vu0.vf[3].z * obj_pos.z);
    acc.w = (g_eg_vu0.vf[1].w * obj_pos.x) + (g_eg_vu0.vf[2].w * obj_pos.y) + (g_eg_vu0.vf[3].w * obj_pos.z);
    g_eg_vu0.acc = acc;

    xf.x = acc.x + (g_eg_vu0.vf[4].x * obj_pos.w);
    xf.y = acc.y + (g_eg_vu0.vf[4].y * obj_pos.w);
    xf.z = acc.z + (g_eg_vu0.vf[4].z * obj_pos.w);
    xf.w = acc.w + (g_eg_vu0.vf[4].w * obj_pos.w);

    q = eg_vu0_vf0().w / xf.w;
    g_eg_vu0.q = q;
    *out_q = q;

    proj.x = xf.x * q;
    proj.y = xf.y * q;
    proj.z = xf.z * q;
    if (with_fog != 0) {
        f32 fog_w = (g_eg_vu0.vf[12].w * q) - g_eg_vu0.vf[12].z;
        if (g_eg_vu0.vf[12].x > fog_w) {
            fog_w = g_eg_vu0.vf[12].x;
        }
        if (g_eg_vu0.vf[12].y < fog_w) {
            fog_w = g_eg_vu0.vf[12].y;
        }
        proj.w = fog_w;
    } else {
        proj.w = xf.w * q;
    }

    return proj;
}

static void egboot_w18_apply_mid_adc_check(EgBootW18Qword *pos) {
    s32 z = pos->swords[2];
    if ((z < 0) || (z > 0x00FFFFFF) || (((pos->words[0] | pos->words[1]) & 0xFFFF0000U) != 0U)) {
        pos->words[3] |= EGBOOT_W18_ADC_BIT;
    }
}

static EgBootW18Qword *egboot_w18_begin_strip(
    EgBootW18Qword *pkt_base,
    EgBootW18Qword *gif_tag_buf,
    const EgBootW18Qword *prim_gif_tag,
    const EgBootW18StripHeader *strip,
    u8 flag_13f,
    u64 tex0_override,
    EgBootW18Qword **out_pkt_end) {
    u32 vtx_count = (u32)strip->vtx_count_02;
    EgBootW18Qword *pkt = pkt_base;

    gif_tag_buf->words[0] = vtx_count | EGBOOT_W18_ADC_BIT;
    *out_pkt_end = pkt_base + 6 + (vtx_count * 3U);
    pkt[0] = *prim_gif_tag;
    pkt += 1;

    if (flag_13f == 0U) {
        pkt[0].dwords[0] = strip->dword_08;
        pkt[0].dwords[1] = EGBOOT_W18_GS_REG_TEST_1;
        pkt[1].dwords[0] = strip->dword_10;
        pkt[1].dwords[1] = EGBOOT_W18_GS_REG_ALPHA_1;
        gif_tag_buf->words[1] = ((u32)strip->prim_00 << 15) | EGBOOT_W18_GIF_PRIM_BASE;
    } else {
        pkt[0].dwords[0] = EGBOOT_W18_TEST_OVERRIDE_VAL;
        pkt[0].dwords[1] = EGBOOT_W18_GS_REG_TEST_1;
        pkt[1].dwords[0] = tex0_override;
        pkt[1].dwords[1] = EGBOOT_W18_GS_REG_ALPHA_1;
        gif_tag_buf->words[1] = (((u32)strip->prim_00 | 0x40U) << 15) | EGBOOT_W18_GIF_PRIM_BASE;
    }

    pkt[2].dwords[0] = strip->dword_28;
    pkt[2].dwords[1] = EGBOOT_W18_GS_REG_TEX1_1;
    pkt[3].dwords[0] = strip->dword_18;
    pkt[3].dwords[1] = EGBOOT_W18_GS_REG_TEX0_1;
    pkt += 4;

    pkt[0] = *gif_tag_buf;
    return pkt + 1;
}

static void egboot_w18_flush_strip(
    EgBootW18Qword *pkt_base,
    const EgBootW18Qword *pkt,
    const EgBootW18Qword *pkt_end,
    u32 vtx_count) {
    if (pkt != pkt_end) {
        s32 extra_verts = egboot_w18_added_verts(pkt_end, pkt);
        EgBootW18Qword *cur_base = egboot_w18_gif_buf(g_egcore_gif_buffer_index);
        cur_base[5].words[0] = (u32)((s32)vtx_count + extra_verts) | EGBOOT_W18_ADC_BIT;
    }

    GifDma_SendScratchpadChain(
        (u32)(uintptr_t)pkt_base,
        egboot_w18_qwc_diff(pkt_end, pkt_base));
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
}

static EgBootW18Qword egboot_w18_vu0_pack_spec_lit_rgbaq(
    EgBootW18Vec4 base_color,
    EgBootW18Vec4 vtx_color,
    EgBootW18Vec4 spec_weights) {
    EgVu0Vec4 lit;
    EgVu0Vec4 acc;
    EgVu0Vec4 spec;
    EgBootW18Qword out;
    f32 cap = base_color.w;

    lit.x = base_color.x * vtx_color.x;
    lit.y = base_color.y * vtx_color.y;
    lit.z = base_color.z * vtx_color.z;
    lit.w = cap;

    acc.x = g_eg_vu0.vf[22].x * spec_weights.x;
    acc.y = g_eg_vu0.vf[22].y * spec_weights.x;
    acc.z = g_eg_vu0.vf[22].z * spec_weights.x;
    acc.w = g_eg_vu0.acc.w;
    g_eg_vu0.acc = acc;

    spec.x = acc.x + (g_eg_vu0.vf[23].x * spec_weights.y);
    spec.y = acc.y + (g_eg_vu0.vf[23].y * spec_weights.y);
    spec.z = acc.z + (g_eg_vu0.vf[23].z * spec_weights.y);
    spec.w = vtx_color.w;

    g_eg_vu0.vf[17] = spec;
    g_eg_vu0.vf[18] = egboot_w18_vec4_to_vu0(spec_weights);

    lit.x += spec.x;
    lit.y += spec.y;
    lit.z += spec.z;
    if (cap < lit.x) {
        lit.x = cap;
    }
    if (cap < lit.y) {
        lit.y = cap;
    }
    if (cap < lit.z) {
        lit.z = cap;
    }
    lit.w = eg_vu0_vf0().w * spec.w;

    out.swords[0] = egboot_w18_ftoi0_lane(lit.x);
    out.swords[1] = egboot_w18_ftoi0_lane(lit.y);
    out.swords[2] = egboot_w18_ftoi0_lane(lit.z);
    out.swords[3] = egboot_w18_ftoi0_lane(lit.w);
    eg_vu0_load_vec4(16, &out);
    return out;
}

static EgBootW18Qword egboot_w18_vu0_pack_stq_keep_w(f32 u, f32 v, EgBootW18Vec4 proj) {
    g_eg_vu0.vf[20].x = u;
    g_eg_vu0.vf[20].y = v;
    g_eg_vu0.vf[21] = egboot_w18_vec4_to_vu0(proj);
    g_eg_vu0.vf[19].x = u * proj.z;
    g_eg_vu0.vf[19].y = v * proj.z;
    g_eg_vu0.vf[19].z = eg_vu0_vf0().z + proj.z;
    return egboot_w18_vu0_store_qword(19);
}

/* 0x0010E820 */
EgBootW18Qword *EgBoot_SubdivideTexturedTri(
    EgBootW18Qword *pkt_end,
    const EgBootW18Vec4 *obj_v0,
    const EgBootW18Vec4 *obj_v1,
    const EgBootW18Vec4 *obj_v2,
    const EgBootW18Qword *pos_v0,
    const EgBootW18Qword *pos_v1,
    const EgBootW18Qword *pos_v2,
    const EgBootW18StripVertex *strip_v0,
    const EgBootW18StripVertex *strip_v1,
    const EgBootW18StripVertex *strip_v2,
    const EgBootW18Qword *pkt_v0,
    const EgBootW18Qword *pkt_v1,
    const EgBootW18Qword *pkt_v2,
    u32 prim_flags,
    s32 subdiv_depth) {
    u32 prim = prim_flags & 0xFFFFU;
    s32 with_fog = ((prim & EGBOOT_W18_PRIM_FOG_BIT) != 0U) ? 1 : 0;
    EgBootW18Vec4 mid_obj[3];
    EgBootW18StripVertex mid_strip[3];
    const EgBootW18Vec4 *obj_ptrs[6];
    const EgBootW18StripVertex *strip_ptrs[6];
    EgBootW18Qword verts_stq[6];
    EgBootW18Qword verts_pos[6];
    EgBootW18Qword verts_rgba[6];
    f32 mid_q[3];
    EgVu0Vec4 proj_mid0;
    EgVu0Vec4 proj_mid1;
    EgVu0Vec4 proj_mid2;
    EgBootW18Qword *pkt = pkt_end;
    EgBootW18Qword *sub_pkt_end = pkt_end + EGBOOT_W18_SUBDIV_RESERVE_QWC;
    s32 next_depth = subdiv_depth - 1;
    u32 adc_history = 3U;
    s32 idx;

    /* Midpoints of object-space vertices in [mid02, mid01, mid12] order */
    mid_obj[0].x = (obj_v0->x + obj_v2->x) * 0.5f;
    mid_obj[0].y = (obj_v0->y + obj_v2->y) * 0.5f;
    mid_obj[0].z = (obj_v0->z + obj_v2->z) * 0.5f;
    mid_obj[0].w = (obj_v0->w + obj_v2->w) * 0.5f;

    mid_obj[1].x = (obj_v0->x + obj_v1->x) * 0.5f;
    mid_obj[1].y = (obj_v0->y + obj_v1->y) * 0.5f;
    mid_obj[1].z = (obj_v0->z + obj_v1->z) * 0.5f;
    mid_obj[1].w = (obj_v0->w + obj_v1->w) * 0.5f;

    mid_obj[2].x = (obj_v2->x + obj_v1->x) * 0.5f;
    mid_obj[2].y = (obj_v2->y + obj_v1->y) * 0.5f;
    mid_obj[2].z = (obj_v2->z + obj_v1->z) * 0.5f;
    mid_obj[2].w = (obj_v2->w + obj_v1->w) * 0.5f;

    verts_pos[0] = *pos_v0;
    verts_pos[4] = *pos_v1;
    verts_pos[5] = *pos_v2;

    proj_mid0 = egboot_w18_vu0_project_subdiv_mid(mid_obj[0], with_fog, &mid_q[0]);
    proj_mid1 = egboot_w18_vu0_project_subdiv_mid(mid_obj[1], with_fog, &mid_q[1]);
    proj_mid2 = egboot_w18_vu0_project_subdiv_mid(mid_obj[2], with_fog, &mid_q[2]);

    verts_pos[1] = egboot_w18_vu0_ftoi4_qword(proj_mid0);
    verts_pos[2] = egboot_w18_vu0_ftoi4_qword(proj_mid1);
    verts_pos[3] = egboot_w18_vu0_ftoi4_qword(proj_mid2);

    eg_vu0_load_vec4(16, &verts_pos[1]);
    eg_vu0_load_vec4(17, &verts_pos[2]);
    eg_vu0_load_vec4(18, &verts_pos[3]);

    egboot_w18_apply_mid_adc_check(&verts_pos[1]);
    egboot_w18_apply_mid_adc_check(&verts_pos[2]);
    egboot_w18_apply_mid_adc_check(&verts_pos[3]);

    /* Midpoint UV coordinates and perspective-correct STQ */
    mid_strip[0].u_00 = (strip_v0->u_00 + strip_v2->u_00) * 0.5f;
    mid_strip[0].v_04 = (strip_v0->v_04 + strip_v2->v_04) * 0.5f;
    mid_strip[0].pad_08 = 0U;
    mid_strip[0].pos_idx_0c = 0;
    mid_strip[0].color_idx_0e = 0;
    mid_strip[0].color_10 = mid_obj[2];

    mid_strip[1].u_00 = (strip_v0->u_00 + strip_v1->u_00) * 0.5f;
    mid_strip[1].v_04 = (strip_v0->v_04 + strip_v1->v_04) * 0.5f;
    mid_strip[1].pad_08 = 0U;
    mid_strip[1].pos_idx_0c = 0;
    mid_strip[1].color_idx_0e = 0;
    mid_strip[1].color_10 = mid_obj[1];

    mid_strip[2].u_00 = (strip_v2->u_00 + strip_v1->u_00) * 0.5f;
    mid_strip[2].v_04 = (strip_v2->v_04 + strip_v1->v_04) * 0.5f;
    mid_strip[2].pad_08 = 0U;
    mid_strip[2].pos_idx_0c = 0;
    mid_strip[2].color_idx_0e = 0;
    mid_strip[2].color_10 = mid_obj[2];

    verts_stq[0] = pkt_v0[0];
    verts_stq[4] = pkt_v1[0];
    verts_stq[5] = pkt_v2[0];

    for (idx = 0; idx < 3; idx++) {
        verts_stq[idx + 1].floats[0] = mid_strip[idx].u_00 * mid_q[idx];
        verts_stq[idx + 1].floats[1] = mid_strip[idx].v_04 * mid_q[idx];
        verts_stq[idx + 1].floats[2] = mid_q[idx];
        verts_stq[idx + 1].floats[3] = 0.0f;
    }

    g_eg_vu0.vf[26] = egboot_w18_vec4_to_vu0((EgBootW18Vec4){ verts_stq[1].floats[0], verts_stq[1].floats[1], mid_q[0], 0.0f });
    g_eg_vu0.vf[27] = egboot_w18_vec4_to_vu0((EgBootW18Vec4){ verts_stq[2].floats[0], verts_stq[2].floats[1], mid_q[1], 0.0f });
    g_eg_vu0.vf[28] = egboot_w18_vec4_to_vu0((EgBootW18Vec4){ verts_stq[3].floats[0], verts_stq[3].floats[1], mid_q[2], 0.0f });
    g_eg_vu0.q = 0.5f;

    /* Midpoint RGBAQ colors */
    verts_rgba[0] = pkt_v0[1];
    verts_rgba[1] = egboot_w18_vu0_avg_rgba_qword(&pkt_v0[1], &pkt_v2[1]);
    verts_rgba[2] = egboot_w18_vu0_avg_rgba_qword(&pkt_v0[1], &pkt_v1[1]);
    verts_rgba[3] = egboot_w18_vu0_avg_rgba_qword(&pkt_v1[1], &pkt_v2[1]);
    verts_rgba[4] = pkt_v1[1];
    verts_rgba[5] = pkt_v2[1];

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

    for (idx = 0; idx < 5; idx++) {
        u32 xyzf2_w;

        pkt[0] = verts_stq[idx];
        pkt[1] = verts_rgba[idx];
        pkt[2] = verts_pos[idx];

        xyzf2_w = pkt[2].words[3];
        adc_history = ((adc_history << 1) & 0x7U) | ((u32)((s32)(xyzf2_w & EGBOOT_W18_ADC_BIT) >> 15));

        if (adc_history != 0U) {
            if ((next_depth >= 0)
                && (idx >= 2)
                && (egboot_w18_has_subdiv_space(g_egcore_gif_buffer_index, sub_pkt_end) != 0)
                && (adc_history != 7U)) {
                s32 i0;
                s32 i1;
                s32 i2;
                const EgBootW18Qword *p0;
                const EgBootW18Qword *p1;
                const EgBootW18Qword *p2;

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

                sub_pkt_end = EgBoot_SubdivideTexturedTri(
                    sub_pkt_end,
                    obj_ptrs[i0],
                    obj_ptrs[i1],
                    obj_ptrs[i2],
                    &verts_pos[i0],
                    &verts_pos[i1],
                    &verts_pos[i2],
                    strip_ptrs[i0],
                    strip_ptrs[i1],
                    strip_ptrs[i2],
                    p0,
                    p1,
                    p2,
                    prim,
                    next_depth);
            }

            pkt[2].words[3] |= EGBOOT_W18_ADC_BIT;
        }

        pkt += 3;
    }

    return sub_pkt_end;
}

/* 0x0010DA40 */
void EgBoot_SubmitEntityGifTexturedLitSpecSubdiv(
    const EgBootW18SceneNode *entity,
    EgBootW18Qword *gif_tag_buf,
    const EgBootW18Qword *prim_gif_tag,
    const EgBootW18MeshDesc *mesh_desc,
    const EgBootW18Qword *vtx_positions,
    const EgBootW18Vec4 *vtx_colors,
    const EgBootW18Vec4 *vtx_proj,
    const EgBootW18Vec4 *vtx_spec_weights) {
    u8 flag_13f = entity->gif_render_mode_13f;
    u64 tex0_override = ((u64)(u32)CRT____fixunssfdi(entity->alpha_10c) << 32) | EGBOOT_W18_TEX0_OVERRIDE_LO;
    u32 cull_enabled = g_egboot_w9_cull_mode_table[entity->cull_render_mode_141];
    s32 remaining_strips = (s32)mesh_desc->strip_count_30;
    const EgBootW18StripHeader *strip = mesh_desc->strips_34;

    while (remaining_strips > 0) {
        EgBootW18Qword *pkt_base = egboot_w18_gif_buf(g_egcore_gif_buffer_index);
        u32 vtx_count = (u32)strip->vtx_count_02;
        const EgBootW18StripVertex *vtx = egboot_w18_strip_vertices(strip);
        const EgBootW18StripVertex *vtx_end = vtx + vtx_count;
        EgBootW18Qword *pkt_end;
        EgBootW18Qword *pkt;
        u32 adc_history = 0U;
        s32 tri_idx = 0;

        remaining_strips -= 1;

        if (cull_enabled != 0U) {
            const EgBootW18StripVertex *scan = vtx;
            u32 culled_count = 0U;

            do {
                if ((vtx_positions[scan->pos_idx_0c].words[3] & EGBOOT_W18_ADC_BIT) != 0U) {
                    culled_count += 1U;
                }
                scan += 1;
            } while (scan != vtx_end);

            if (culled_count == vtx_count) {
                strip = egboot_w18_next_strip(vtx_end);
                continue;
            }
        }

        pkt = egboot_w18_begin_strip(
            pkt_base,
            gif_tag_buf,
            prim_gif_tag,
            strip,
            flag_13f,
            tex0_override,
            &pkt_end);

        do {
            s16 pos_idx = vtx->pos_idx_0c;
            s16 color_idx = vtx->color_idx_0e;
            u32 xyzf2_w;

            pkt[0] = egboot_w18_vu0_pack_stq_keep_w(vtx->u_00, vtx->v_04, vtx_proj[pos_idx]);
            pkt[1] = egboot_w18_vu0_pack_spec_lit_rgbaq(
                vtx_colors[color_idx],
                vtx->color_10,
                vtx_spec_weights[pos_idx]);
            pkt[2] = vtx_positions[pos_idx];

            xyzf2_w = pkt[2].words[3];
            adc_history = ((adc_history << 1) & 0x7U) | ((u32)((s32)(xyzf2_w & EGBOOT_W18_ADC_BIT) >> 15));

            if (adc_history != 0U) {
                if ((adc_history != 7U)
                    && (tri_idx >= 2)
                    && (egboot_w18_has_subdiv_space(g_egcore_gif_buffer_index, pkt_end) != 0)) {
                    const EgBootW18Vec4 *obj_verts = mesh_desc->vtx_positions_3c;
                    const EgBootW18StripVertex *s0;
                    const EgBootW18StripVertex *s1;
                    const EgBootW18StripVertex *s2;
                    const EgBootW18Qword *p0;
                    const EgBootW18Qword *p1;
                    const EgBootW18Qword *p2;

                    if ((adc_history & 1U) != 0U) {
                        s0 = vtx - 2;
                        s1 = vtx - 1;
                        s2 = vtx;
                        p0 = pkt - 6;
                        p1 = pkt - 3;
                        p2 = pkt;
                    } else if ((adc_history & 2U) != 0U) {
                        s0 = vtx;
                        s1 = vtx - 2;
                        s2 = vtx - 1;
                        p0 = pkt;
                        p1 = pkt - 6;
                        p2 = pkt - 3;
                    } else {
                        s0 = vtx - 1;
                        s1 = vtx;
                        s2 = vtx - 2;
                        p0 = pkt - 3;
                        p1 = pkt;
                        p2 = pkt - 6;
                    }

                    pkt_end = EgBoot_SubdivideTexturedTri(
                        pkt_end,
                        &obj_verts[s0->pos_idx_0c],
                        &obj_verts[s1->pos_idx_0c],
                        &obj_verts[s2->pos_idx_0c],
                        &vtx_positions[s0->pos_idx_0c],
                        &vtx_positions[s1->pos_idx_0c],
                        &vtx_positions[s2->pos_idx_0c],
                        s0,
                        s1,
                        s2,
                        p0,
                        p1,
                        p2,
                        (u32)strip->prim_00,
                        EGBOOT_W18_SUBDIV_DEPTH);
                }

                pkt[2].words[3] |= EGBOOT_W18_ADC_BIT;
            }

            pkt += 3;
            vtx += 1;
            tri_idx += 1;
        } while (vtx != vtx_end);

        egboot_w18_flush_strip(pkt_base, pkt, pkt_end, vtx_count);
        strip = egboot_w18_next_strip(vtx_end);
    }
}
