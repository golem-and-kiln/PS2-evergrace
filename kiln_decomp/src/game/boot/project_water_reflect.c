#include "boot/project_water_reflect.h"

static EgBootW19Qword egboot_w19_project_reflect_vert(
    const EgBootW19Vec4 *src,
    s32 out_vf_idx) {
    EgVu0Vec4 projected = egboot_w19_vu0_mul_mat_vec(&g_eg_vu0.vf[1], *src);
    f32 q = eg_vu0_vf0().w / projected.w;

    g_eg_vu0.q = q;
    projected.x *= q;
    projected.y *= q;
    projected.z *= q;
    projected.w *= q;
    g_eg_vu0.vf[out_vf_idx] = projected;

    return egboot_w19_vu0_ftoi4_vec(projected);
}

static s32 egboot_w19_mip_lod_offset(const EgBootW19Vec4 *src) {
    f32 abs_x = (0.0f < src->x) ? src->x : -src->x;
    f32 sum_xz = (0.0f < src->z) ? (abs_x + src->z) : (abs_x - src->z);
    s32 table_idx = ((s32)sum_xz) & 0x1F;

    return g_egboot_w8_mip_lod_int_table[table_idx];
}

static void egboot_w19_apply_reflect_clip(EgBootW19Qword *dst) {
    if ((dst->swords[2] < 0) ||
        (((dst->words[0] | dst->words[1]) & EGBOOT_W19_CLIP_XY_MASK) != 0U)) {
        dst->words[3] |= EGBOOT_W19_ADC_BIT;
    }
}

static void egboot_w19_project_subdiv_midpoint(
    const EgBootW19Vec4 *mid_obj,
    s32 out_vf_idx,
    s32 stq_vf_idx,
    u32 with_fog,
    EgBootW19Qword *out_pos,
    EgBootW19Qword *out_stq) {
    EgVu0Vec4 projected = egboot_w19_vu0_mul_mat_vec(&g_eg_vu0.vf[1], *mid_obj);
    f32 q = eg_vu0_vf0().w / projected.w;
    EgVu0Vec4 stq_vec;

    g_eg_vu0.q = q;
    projected.x *= q;
    projected.y *= q;
    projected.z *= q;

    if (with_fog != 0U) {
        f32 fog = (g_eg_vu0.vf[12].w * q) - g_eg_vu0.vf[12].z;
        if (fog < g_eg_vu0.vf[12].x) {
            fog = g_eg_vu0.vf[12].x;
        }
        if (fog > g_eg_vu0.vf[12].y) {
            fog = g_eg_vu0.vf[12].y;
        }
        projected.w = fog;
    } else {
        projected.w *= q;
    }

    stq_vec.x = 0.0f;
    stq_vec.y = 0.0f;
    stq_vec.z = q;
    stq_vec.w = 0.0f;

    g_eg_vu0.vf[out_vf_idx] = projected;
    g_eg_vu0.vf[stq_vf_idx] = stq_vec;

    *out_pos = egboot_w19_vu0_ftoi4_vec(projected);
    out_stq->floats[0] = stq_vec.x;
    out_stq->floats[1] = stq_vec.y;
    out_stq->floats[2] = stq_vec.z;
    out_stq->floats[3] = stq_vec.w;
}

static void egboot_w19_apply_subdiv_clip(EgBootW19Qword *pos) {
    if (((u32)pos->swords[2] > EGBOOT_W19_CLIP_Z_MAX) ||
        (((pos->words[0] | pos->words[1]) & EGBOOT_W19_CLIP_XY_MASK) != 0U)) {
        pos->words[3] |= EGBOOT_W19_ADC_BIT;
    }
}

static EgBootW19Qword egboot_w19_vu0_avg_color(
    const EgBootW19Qword *a,
    const EgBootW19Qword *b,
    f32 half_q) {
    EgVu0Vec4 va;
    EgVu0Vec4 vb;
    EgVu0Vec4 avg;
    const f32 inv_16 = 0.0625f;

    va.x = (f32)a->swords[0] * inv_16;
    va.y = (f32)a->swords[1] * inv_16;
    va.z = (f32)a->swords[2] * inv_16;
    va.w = (f32)a->swords[3] * inv_16;

    vb.x = (f32)b->swords[0] * inv_16;
    vb.y = (f32)b->swords[1] * inv_16;
    vb.z = (f32)b->swords[2] * inv_16;
    vb.w = (f32)b->swords[3] * inv_16;

    avg.x = (va.x + vb.x) * half_q;
    avg.y = (va.y + vb.y) * half_q;
    avg.z = (va.z + vb.z) * half_q;
    avg.w = (va.w + vb.w) * half_q;

    g_eg_vu0.vf[31] = vb;
    return egboot_w19_vu0_ftoi4_vec(avg);
}

static void egboot_w19_write_strip_header(
    EgBootW19Qword **pkt_ptr,
    EgBootW19Qword *gif_tag_buf,
    const EgBootW19Qword *prim_gif_tag,
    const EgBootW19StripHeader *strip,
    u8 flag_13f,
    u64 tex0_override) {
    EgBootW19Qword *pkt = *pkt_ptr;
    u32 vtx_count = (u32)strip->vtx_count_02;
    u32 prim = (u32)strip->prim_00;

    gif_tag_buf->words[0] = vtx_count | EGBOOT_W19_ADC_BIT;
    pkt[0] = *prim_gif_tag;
    pkt += 1;

    if (flag_13f == 0U) {
        pkt[0].dwords[0] = strip->dword_08;
        pkt[0].dwords[1] = EGBOOT_W19_GS_REG_TEST_1;
        pkt[1].dwords[0] = strip->dword_10;
        pkt[1].dwords[1] = EGBOOT_W19_GS_REG_ALPHA_1;
        gif_tag_buf->words[1] = (prim << 15) | EGBOOT_W19_GIF_PRIM_BASE;
    } else {
        pkt[0].dwords[0] = EGBOOT_W19_TEST_OVERRIDE_VAL;
        pkt[0].dwords[1] = EGBOOT_W19_GS_REG_TEST_1;
        pkt[1].dwords[0] = tex0_override;
        pkt[1].dwords[1] = EGBOOT_W19_GS_REG_ALPHA_1;
        gif_tag_buf->words[1] = ((prim | 0x40U) << 15) | EGBOOT_W19_GIF_PRIM_BASE;
    }

    pkt[2].dwords[0] = strip->dword_28;
    pkt[2].dwords[1] = EGBOOT_W19_GS_REG_TEX1_1;
    pkt[3].dwords[0] = strip->dword_18;
    pkt[3].dwords[1] = EGBOOT_W19_GS_REG_TEX0_1;
    pkt += 4;

    pkt[0] = *gif_tag_buf;
    *pkt_ptr = pkt + 1;
}

static EgBootW19Qword *egboot_w19_flush_gif_buffer(EgBootW19Qword *pkt) {
    u32 buf_idx = g_egcore_gif_buffer_index;
    EgBootW19Qword *base_ptr = egboot_w19_gif_buf(buf_idx);
    u32 next_idx;

    GifDma_SendScratchpadChain((u32)(uintptr_t)base_ptr, egboot_w19_qwc_diff(pkt, base_ptr));
    next_idx = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    g_egcore_gif_buffer_index = next_idx;
    return egboot_w19_gif_buf(next_idx);
}

static void egboot_w19_flush_gif_if_nonempty(EgBootW19Qword *pkt) {
    u32 buf_idx = g_egcore_gif_buffer_index;
    EgBootW19Qword *base_ptr = egboot_w19_gif_buf(buf_idx);

    if (pkt != base_ptr) {
        GifDma_SendScratchpadChain((u32)(uintptr_t)base_ptr, egboot_w19_qwc_diff(pkt, base_ptr));
        g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
    }
}

/* 0x0010FAB0 */
void EgBoot_ProjectWaterReflectVerts(
    const EgBootW19Vec4 *src_positions,
    EgBootW19Qword *dst_positions,
    EgBootW19Vec4 *dst_proj,
    s32 vtx_count) {
    EgVu0Vec4 saved_vf[4];
    EgBootW19Vec4 probe_pos;
    EgBootW19Qword probe_screen;
    s32 probe_y;
    s32 idx;
    s32 limit3;
    const EgBootW19Vec4 *src = src_positions;
    EgBootW19Qword *dst = dst_positions;

    (void)dst_proj;

    for (idx = 0; idx < 4; idx++) {
        saved_vf[idx] = g_eg_vu0.vf[1 + idx];
    }

    egboot_w19_vu0_load_mat44(&g_eg_vu0.vf[1], &g_egfield_env_matrices.mat_40);

    probe_pos.x = sinf(g_egfield_env_matrices.yaw) * g_egboot_w19_reflect_dist;
    probe_pos.y = (g_egcore_compass_height_scale * EGBOOT_W19_REFLECT_PROBE_Y_SCALE)
        - g_egfield_env_matrices.cam_pos.y;
    probe_pos.z = CRT__cosf(g_egfield_env_matrices.yaw) * g_egboot_w19_reflect_dist;
    probe_pos.w = 1.0f;

    probe_screen = egboot_w19_project_reflect_vert(&probe_pos, 16);
    probe_y = probe_screen.swords[1];

    for (idx = 0; idx < 4; idx++) {
        g_eg_vu0.vf[1 + idx] = saved_vf[idx];
    }

    idx = 0;
    limit3 = vtx_count - 2;
    if (limit3 > 0) {
        while (idx < limit3) {
            dst[0] = egboot_w19_project_reflect_vert(&src[0], 16);
            dst[1] = egboot_w19_project_reflect_vert(&src[1], 17);
            dst[2] = egboot_w19_project_reflect_vert(&src[2], 18);

            if (idx < EGBOOT_W19_REFLECT_PROBE_VERT_LIMIT) {
                dst[0].swords[1] = probe_y;
                dst[1].swords[1] = probe_y;
                dst[2].swords[1] = probe_y;
            } else {
                dst[0].swords[1] += egboot_w19_mip_lod_offset(&src[0]);
                dst[1].swords[1] += egboot_w19_mip_lod_offset(&src[1]);
                dst[2].swords[1] += egboot_w19_mip_lod_offset(&src[2]);
            }

            egboot_w19_apply_reflect_clip(&dst[0]);
            egboot_w19_apply_reflect_clip(&dst[1]);
            egboot_w19_apply_reflect_clip(&dst[2]);

            dst[0].words[2] = EGBOOT_W19_REFLECT_Z_FIXED;
            dst[1].words[2] = EGBOOT_W19_REFLECT_Z_FIXED;
            dst[2].words[2] = EGBOOT_W19_REFLECT_Z_FIXED;

            idx += 3;
            src += 3;
            dst += 3;
        }
    }

    while (idx < vtx_count) {
        dst[0] = egboot_w19_project_reflect_vert(&src[0], 16);
        dst[0].swords[1] += egboot_w19_mip_lod_offset(&src[0]);
        egboot_w19_apply_reflect_clip(&dst[0]);
        dst[0].words[2] = EGBOOT_W19_REFLECT_Z_FIXED;

        idx += 1;
        src += 1;
        dst += 1;
    }
}

/* 0x0010E368 */
EgBootW19Qword *EgBoot_SubdivideTriStripOnce(
    EgBootW19Qword *pkt_end,
    const EgBootW19Vec4 *obj_v0,
    const EgBootW19Vec4 *obj_v1,
    const EgBootW19Vec4 *obj_v2,
    const EgBootW19Qword *pos_v0,
    const EgBootW19Qword *pos_v1,
    const EgBootW19Qword *pos_v2,
    const EgBootW19StripVertex *strip_v0,
    const EgBootW19StripVertex *strip_v1,
    const EgBootW19StripVertex *strip_v2,
    const EgBootW19Qword *pkt_v0,
    const EgBootW19Qword *pkt_v1,
    const EgBootW19Qword *pkt_v2,
    u32 prim_flags) {
    EgBootW19Vec4 mid_obj[3];
    EgBootW19Qword stq[6];
    EgBootW19Qword pos[6];
    EgBootW19Qword col[6];
    EgBootW19Qword *pkt = pkt_end;
    f32 vf0_w = eg_vu0_vf0().w;
    f32 half_q = vf0_w / (vf0_w + vf0_w);
    u32 with_fog = prim_flags & EGBOOT_W19_PRIM_FOG_BIT;
    u32 adc_history = 3U;
    s32 i;

    g_eg_vu0.q = half_q;

    mid_obj[0].x = (obj_v0->x + obj_v2->x) * half_q;
    mid_obj[0].y = (obj_v0->y + obj_v2->y) * half_q;
    mid_obj[0].z = (obj_v0->z + obj_v2->z) * half_q;
    mid_obj[0].w = (obj_v0->w + obj_v2->w) * half_q;

    mid_obj[1].x = (obj_v0->x + obj_v1->x) * half_q;
    mid_obj[1].y = (obj_v0->y + obj_v1->y) * half_q;
    mid_obj[1].z = (obj_v0->z + obj_v1->z) * half_q;
    mid_obj[1].w = (obj_v0->w + obj_v1->w) * half_q;

    mid_obj[2].x = (obj_v2->x + obj_v1->x) * half_q;
    mid_obj[2].y = (obj_v2->y + obj_v1->y) * half_q;
    mid_obj[2].z = (obj_v2->z + obj_v1->z) * half_q;
    mid_obj[2].w = (obj_v2->w + obj_v1->w) * half_q;

    pos[0] = *pos_v0;
    pos[4] = *pos_v1;
    pos[5] = *pos_v2;

    egboot_w19_project_subdiv_midpoint(&mid_obj[0], 16, 26, with_fog, &pos[1], &stq[1]);
    egboot_w19_project_subdiv_midpoint(&mid_obj[1], 17, 27, with_fog, &pos[2], &stq[2]);
    egboot_w19_project_subdiv_midpoint(&mid_obj[2], 18, 28, with_fog, &pos[3], &stq[3]);

    egboot_w19_apply_subdiv_clip(&pos[1]);
    egboot_w19_apply_subdiv_clip(&pos[2]);
    egboot_w19_apply_subdiv_clip(&pos[3]);

    stq[0] = pkt_v0[0];
    stq[4] = pkt_v1[0];
    stq[5] = pkt_v2[0];

    stq[1].floats[0] = ((strip_v0->u_00 + strip_v2->u_00) * half_q) * stq[1].floats[2];
    stq[1].floats[1] = ((strip_v0->v_04 + strip_v2->v_04) * half_q) * stq[1].floats[2];
    stq[2].floats[0] = ((strip_v0->u_00 + strip_v1->u_00) * half_q) * stq[2].floats[2];
    stq[2].floats[1] = ((strip_v0->v_04 + strip_v1->v_04) * half_q) * stq[2].floats[2];
    stq[3].floats[0] = ((strip_v1->u_00 + strip_v2->u_00) * half_q) * stq[3].floats[2];
    stq[3].floats[1] = ((strip_v1->v_04 + strip_v2->v_04) * half_q) * stq[3].floats[2];

    col[0] = pkt_v0[1];
    col[1] = egboot_w19_vu0_avg_color(&pkt_v0[1], &pkt_v2[1], half_q);
    col[2] = egboot_w19_vu0_avg_color(&pkt_v0[1], &pkt_v1[1], half_q);
    col[3] = egboot_w19_vu0_avg_color(&pkt_v1[1], &pkt_v2[1], half_q);
    col[4] = pkt_v1[1];
    col[5] = pkt_v2[1];

    for (i = 0; i < EGBOOT_W19_SUBDIV_EMIT_COUNT; i++) {
        u32 xyzf2_w;

        pkt[0] = stq[i];
        pkt[1] = col[i];
        pkt[2] = pos[i];

        xyzf2_w = pkt[2].words[3];
        adc_history = ((adc_history << 1) & 0x7U) | ((u32)((s32)(xyzf2_w & EGBOOT_W19_ADC_BIT) >> 15));
        if (adc_history != 0U) {
            pkt[2].words[3] = xyzf2_w | EGBOOT_W19_ADC_BIT;
        }
        pkt += 3;
    }

    return pkt;
}

/* 0x0010CDD0 */
void EgBoot_SubmitEntityGifTexturedExtraLit(
    const EgBootW19SceneNode *entity,
    EgBootW19Qword *gif_tag_buf,
    const EgBootW19Qword *prim_gif_tag,
    const EgBootW19MeshDesc *mesh_desc,
    const EgBootW19Qword *vtx_positions,
    const EgBootW19Vec4 *vtx_colors,
    const EgBootW19Vec4 *vtx_proj,
    const EgBootW19Vec4 *vtx_extra) {
    u8 flag_13f = entity->gif_render_mode_13f;
    u64 tex0_override = ((u64)(u32)CRT____fixunssfdi(entity->alpha_10c) << 32) | EGBOOT_W19_TEX0_OVERRIDE_LO;
    u32 cull_enabled = g_egboot_w9_cull_mode_table[entity->cull_render_mode_141];
    s32 remaining_strips = (s32)mesh_desc->strip_count_30;
    const EgBootW19StripHeader *strip = mesh_desc->strips_34;
    EgBootW19Qword *pkt = egboot_w19_gif_buf(g_egcore_gif_buffer_index);

    while (remaining_strips > 0) {
        u32 vtx_count = (u32)strip->vtx_count_02;
        const EgBootW19StripVertex *vtx = egboot_w19_strip_vertices(strip);
        const EgBootW19StripVertex *vtx_end = vtx + vtx_count;
        u32 adc_history = 0U;

        remaining_strips -= 1;

        if (cull_enabled != 0U) {
            const EgBootW19StripVertex *scan = vtx;
            u32 culled_count = 0U;

            do {
                if ((vtx_positions[scan->pos_idx_0c].words[3] & EGBOOT_W19_ADC_BIT) != 0U) {
                    culled_count += 1U;
                }
                scan += 1;
            } while (scan != vtx_end);

            if (culled_count == vtx_count) {
                strip = egboot_w19_next_strip(vtx_end);
                continue;
            }
        }

        egboot_w19_write_strip_header(
            &pkt,
            gif_tag_buf,
            prim_gif_tag,
            strip,
            flag_13f,
            tex0_override);

        do {
            s16 pos_idx = vtx->pos_idx_0c;
            s16 color_idx = vtx->color_idx_0e;
            u32 xyzf2_w;

            pkt[0] = egboot_w19_vu0_pack_stq(vtx->u_00, vtx->v_04, vtx_proj[pos_idx].z);
            pkt[1] = egboot_w19_vu0_pack_extra_lit_rgbaq(
                vtx_colors[color_idx],
                vtx->color_10,
                vtx_extra[pos_idx]);
            pkt[2] = vtx_positions[pos_idx];

            xyzf2_w = pkt[2].words[3];
            adc_history = ((adc_history << 1) & 0x7U) | ((u32)((s32)(xyzf2_w & EGBOOT_W19_ADC_BIT) >> 15));
            if (adc_history != 0U) {
                pkt[2].words[3] = xyzf2_w | EGBOOT_W19_ADC_BIT;
            }

            pkt += 3;
            vtx += 1;
        } while (vtx != vtx_end);

        strip = egboot_w19_next_strip(vtx_end);
        if (cull_enabled != 0U) {
            pkt = egboot_w19_flush_gif_buffer(pkt);
        } else {
            EgBootW19Qword *base_ptr = egboot_w19_gif_buf(g_egcore_gif_buffer_index);
            s32 needed_qwc = ((s32)strip->vtx_count_02 * 3) + 6;
            if (needed_qwc >= egboot_w19_remaining_qwc(base_ptr, pkt)) {
                pkt = egboot_w19_flush_gif_buffer(pkt);
            }
        }
    }

    egboot_w19_flush_gif_if_nonempty(pkt);
}
