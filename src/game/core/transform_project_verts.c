#include "core/transform_project_verts.h"

static EgVu0Vec4 egcore_w18_vu0_mul_mat_vec(const EgCoreW18Vec4 *src) {
    EgCoreW18Vec4 v = *src;
    EgVu0Vec4 acc;
    EgVu0Vec4 out;

    acc.x = g_eg_vu0.vf[1].x * v.x + g_eg_vu0.vf[2].x * v.y + g_eg_vu0.vf[3].x * v.z;
    acc.y = g_eg_vu0.vf[1].y * v.x + g_eg_vu0.vf[2].y * v.y + g_eg_vu0.vf[3].y * v.z;
    acc.z = g_eg_vu0.vf[1].z * v.x + g_eg_vu0.vf[2].z * v.y + g_eg_vu0.vf[3].z * v.z;
    acc.w = g_eg_vu0.vf[1].w * v.x + g_eg_vu0.vf[2].w * v.y + g_eg_vu0.vf[3].w * v.z;
    g_eg_vu0.acc = acc;

    out.x = acc.x + g_eg_vu0.vf[4].x * v.w;
    out.y = acc.y + g_eg_vu0.vf[4].y * v.w;
    out.z = acc.z + g_eg_vu0.vf[4].z * v.w;
    out.w = acc.w + g_eg_vu0.vf[4].w * v.w;
    return out;
}

static EgCoreW18IVec4 egcore_w18_project_vert_no_fog(const EgCoreW18Vec4 *src, s32 vf_idx) {
    EgVu0Vec4 transformed = egcore_w18_vu0_mul_mat_vec(src);
    f32 q = (transformed.w != 0.0f) ? (eg_vu0_vf0().w / transformed.w) : 0.0f;
    EgCoreW18IVec4 out;

    g_eg_vu0.q = q;
    out.x = egcore_w18_ftoi4_lane(transformed.x * q);
    out.y = egcore_w18_ftoi4_lane(transformed.y * q);
    out.z = egcore_w18_ftoi4_lane(transformed.z * q);
    out.w = egcore_w18_ftoi4_lane(transformed.w * q);
    eg_vu0_load_vec4(vf_idx, &out);
    return out;
}

static EgCoreW18IVec4 egcore_w18_project_vert_fog(const EgCoreW18Vec4 *src, s32 vf_idx) {
    EgVu0Vec4 transformed = egcore_w18_vu0_mul_mat_vec(src);
    EgVu0Vec4 fog_params = g_eg_vu0.vf[12];
    f32 q = (transformed.w != 0.0f) ? (eg_vu0_vf0().w / transformed.w) : 0.0f;
    f32 fog_val;
    EgCoreW18IVec4 out;

    g_eg_vu0.q = q;
    fog_val = (fog_params.w * q) - fog_params.z;
    if (fog_val < fog_params.x) {
        fog_val = fog_params.x;
    }
    if (fog_val > fog_params.y) {
        fog_val = fog_params.y;
    }

    out.x = egcore_w18_ftoi4_lane(transformed.x * q);
    out.y = egcore_w18_ftoi4_lane(transformed.y * q);
    out.z = egcore_w18_ftoi4_lane(transformed.z * q);
    out.w = egcore_w18_ftoi4_lane(fog_val);
    eg_vu0_load_vec4(vf_idx, &out);
    return out;
}

static s32 egcore_w18_mip_lod_offset(const EgCoreW18Vec4 *src) {
    f32 abs_x = (0.0f < src->x) ? src->x : -src->x;
    f32 abs_sum = (0.0f < src->z) ? (abs_x + src->z) : (abs_x - src->z);
    u32 idx = (u32)(s32)abs_sum & 0x1FU;
    return g_egboot_w8_mip_lod_int_table[idx];
}

static void egcore_w18_apply_sky_clip(EgCoreW18IVec4 *dst_pos) {
    if ((dst_pos->z < 0) ||
        ((((u32)dst_pos->x | (u32)dst_pos->y) & EGCORE_W18_GS_XY_OVERFLOW_MASK) != 0U)) {
        dst_pos->w = (s32)((u32)dst_pos->w | EGCORE_W18_GS_ADC_BIT);
    }
    dst_pos->z = EGCORE_W18_SKY_FIXED_Z;
}

/* 0x00110A30 */
void EgCore_TransformProjectVertsSkyHorizonFog(
    const EgCoreW18Vec4 *src_positions,
    EgCoreW18IVec4 *dst_positions,
    EgCoreW18Vec4 *unused_proj,
    s32 vtx_count
) {
    EgVu0Vec4 saved_vf[4];
    EgCoreW18Vec4 probe;
    EgCoreW18IVec4 proj_probe;
    f32 sin_yaw;
    f32 cos_yaw;
    s32 horizon_y;
    s32 idx;

    (void)unused_proj;

    eg_vu0_load_vec4(12, &g_egboot_vif_init_block_c);

    saved_vf[0] = g_eg_vu0.vf[1];
    saved_vf[1] = g_eg_vu0.vf[2];
    saved_vf[2] = g_eg_vu0.vf[3];
    saved_vf[3] = g_eg_vu0.vf[4];

    eg_vu0_load_vec4(1, &g_egfield_env_matrices.mat_40.cols[0]);
    eg_vu0_load_vec4(2, &g_egfield_env_matrices.mat_40.cols[1]);
    eg_vu0_load_vec4(3, &g_egfield_env_matrices.mat_40.cols[2]);
    eg_vu0_load_vec4(4, &g_egfield_env_matrices.mat_40.cols[3]);

    sin_yaw = sinf(g_egfield_env_matrices.yaw);
    probe.x = sin_yaw * g_egcore_w18_sky_probe_radius;
    probe.y = (g_egcore_compass_height_scale * EGCORE_W18_SKY_HEIGHT_SCALE) - g_egfield_env_matrices.cam_pos.y;
    cos_yaw = CRT__cosf(g_egfield_env_matrices.yaw);
    probe.z = cos_yaw * g_egcore_w18_sky_probe_radius;
    probe.w = 1.0f;

    proj_probe = egcore_w18_project_vert_no_fog(&probe, 16);
    horizon_y = proj_probe.y;

    g_eg_vu0.vf[1] = saved_vf[0];
    g_eg_vu0.vf[2] = saved_vf[1];
    g_eg_vu0.vf[3] = saved_vf[2];
    g_eg_vu0.vf[4] = saved_vf[3];

    idx = 0;
    while (idx < (vtx_count - 2)) {
        dst_positions[idx + 0] = egcore_w18_project_vert_fog(&src_positions[idx + 0], 16);
        dst_positions[idx + 1] = egcore_w18_project_vert_fog(&src_positions[idx + 1], 17);
        dst_positions[idx + 2] = egcore_w18_project_vert_fog(&src_positions[idx + 2], 18);

        if (idx < EGCORE_W18_SKY_HORIZON_VTX_LIMIT) {
            dst_positions[idx + 0].y = horizon_y;
            dst_positions[idx + 1].y = horizon_y;
            dst_positions[idx + 2].y = horizon_y;
        } else {
            dst_positions[idx + 0].y += egcore_w18_mip_lod_offset(&src_positions[idx + 0]);
            dst_positions[idx + 1].y += egcore_w18_mip_lod_offset(&src_positions[idx + 1]);
            dst_positions[idx + 2].y += egcore_w18_mip_lod_offset(&src_positions[idx + 2]);
        }

        egcore_w18_apply_sky_clip(&dst_positions[idx + 0]);
        egcore_w18_apply_sky_clip(&dst_positions[idx + 1]);
        egcore_w18_apply_sky_clip(&dst_positions[idx + 2]);
        idx += 3;
    }

    while (idx < vtx_count) {
        dst_positions[idx] = egcore_w18_project_vert_fog(&src_positions[idx], 16);
        dst_positions[idx].y += egcore_w18_mip_lod_offset(&src_positions[idx]);
        egcore_w18_apply_sky_clip(&dst_positions[idx]);
        idx += 1;
    }
}

static u32 egcore_w18_count_culled_verts(
    const EgCoreW18MeshEntry *entries,
    const EgCoreW18MeshEntry *entries_end,
    const EgCoreW18Quadword *vert_table
) {
    const EgCoreW18MeshEntry *entry = entries;
    u32 culled_count = 0U;

    while (entry != entries_end) {
        if ((vert_table[entry->vert_index].words[3] & EGCORE_W18_VERT_CULL_FLAG) != 0U) {
            culled_count += 1U;
        }
        entry += 1;
    }

    return culled_count;
}

static EgCoreW18Quadword egcore_w18_vu0_pack_stq(
    const EgCoreW18Vec4 *coord,
    const EgCoreW18Vec4 *stq_scale,
    const EgCoreW18Quadword *uv_q
) {
    EgVu0Vec4 vf17;
    EgVu0Vec4 vf18;
    EgVu0Vec4 vf16;
    EgCoreW18Quadword out;

    vf17.x = coord->x;
    vf17.y = coord->y;
    vf17.z = coord->z;
    vf17.w = coord->w;

    vf18.x = vf17.x * stq_scale->x;
    vf18.y = vf17.y * stq_scale->y;
    vf18.z = stq_scale->z;
    vf18.w = stq_scale->w;

    vf16.x = uv_q->floats[0];
    vf16.y = uv_q->floats[1];
    vf16.z = uv_q->floats[2];
    vf16.w = uv_q->floats[3];

    vf18.x *= vf16.z;
    vf18.y *= vf16.z;
    vf18.z *= vf16.z;

    g_eg_vu0.vf[17] = vf17;
    g_eg_vu0.vf[16] = vf16;
    g_eg_vu0.vf[18] = vf18;

    out.floats[0] = vf18.x;
    out.floats[1] = vf18.y;
    out.floats[2] = vf18.z;
    out.floats[3] = vf18.w;
    return out;
}

static EgCoreW18Quadword *egcore_w18_subdivide_tri(
    EgCoreW18Quadword *pkt_end,
    const EgCoreW18MeshEntry *entry,
    const EgCoreW18Quadword *pkt,
    const EgCoreW18MeshDrawHeader *mesh,
    const EgCoreW18Quadword *vert_table,
    const EgCoreW18Vec4 *proj_coords,
    u32 adc_history,
    u32 prim_flags
) {
    const EgCoreW18Vec4 *obj_verts = mesh->vert_pos_3c;
    const EgCoreW18MeshEntry *e0;
    const EgCoreW18MeshEntry *e1;
    const EgCoreW18MeshEntry *e2;
    const EgCoreW18Quadword *p0;
    const EgCoreW18Quadword *p1;
    const EgCoreW18Quadword *p2;

    if ((adc_history & 1U) != 0U) {
        e0 = entry - 2;
        e1 = entry - 1;
        e2 = entry;
        p0 = pkt - 6;
        p1 = pkt - 3;
        p2 = pkt;
    } else if ((adc_history & 2U) != 0U) {
        e0 = entry;
        e1 = entry - 2;
        e2 = entry - 1;
        p0 = pkt;
        p1 = pkt - 6;
        p2 = pkt - 3;
    } else {
        e0 = entry - 1;
        e1 = entry;
        e2 = entry - 2;
        p0 = pkt - 3;
        p1 = pkt;
        p2 = pkt - 6;
    }

    return EgCore_SubdivideEnvTexturedTri(
        pkt_end,
        &obj_verts[e0->vert_index],
        &obj_verts[e1->vert_index],
        &obj_verts[e2->vert_index],
        &vert_table[e0->vert_index],
        &vert_table[e1->vert_index],
        &vert_table[e2->vert_index],
        e0,
        e1,
        e2,
        &proj_coords[e0->vert_index],
        &proj_coords[e1->vert_index],
        &proj_coords[e2->vert_index],
        p0,
        p1,
        p2,
        prim_flags,
        EGCORE_W18_SUBDIV_DEPTH
    );
}

/* 0x00113B88 */
void EgCore_EmitStqMeshBatchSubdiv(
    EgCoreW18Quadword *gif_tag_scratch,
    const EgCoreW18Quadword *hdr_quad,
    const EgCoreW18MeshDrawHeader *mesh,
    const EgCoreW18Quadword *vert_table,
    const EgCoreW18Quadword *unused_aux,
    const EgCoreW18Quadword *uv_q_table,
    const EgCoreW18Vec4 *proj_coords
) {
    EgCoreW18Quadword rgba_quad;
    EgCoreW18Vec4 stq_scale;
    s32 remaining_batches;
    const EgCoreW18MeshBatch *batch;

    (void)unused_aux;
    (void)memset(&rgba_quad, 0, sizeof(rgba_quad));
    rgba_quad.words[3] = EGCORE_W18_DEFAULT_ALPHA;
    stq_scale = g_egcore_w15_uv_stq_scale;

    remaining_batches = (s32)mesh->batch_count;
    batch = mesh->first_batch;

    while (remaining_batches > 0) {
        u32 nloop = (u32)batch->nloop;
        const EgCoreW18MeshEntry *entries = batch->entries;
        const EgCoreW18MeshEntry *entries_end = entries + nloop;

        remaining_batches -= 1;
        if ((u32)batch->batch_type != EGCORE_W18_BATCH_SKIP_TYPE) {
            u32 culled_count = egcore_w18_count_culled_verts(entries, entries_end, vert_table);
            if (culled_count != nloop) {
                EgCoreW18Quadword *buf_base = egcore_w18_gif_buf(g_egcore_gif_buffer_index);
                EgCoreW18Quadword *pkt_end = buf_base + 4 + (nloop * 3U);
                EgCoreW18Quadword *pkt = buf_base;
                const EgCoreW18MeshEntry *entry = entries;
                u32 adc_history = 0U;
                s32 tri_idx = 0;

                pkt[0] = *hdr_quad;
                egcore_w18_write_gif_ad(&pkt[1], EGCORE_W18_GIF_TEX1_DEFAULT, EGCORE_W18_GIF_REG_TEX1_1);
                egcore_w18_write_gif_ad(&pkt[2], EGCORE_W18_GIF_TEX0_PRIMARY, EGCORE_W18_GIF_REG_TEX0_1);
                gif_tag_scratch->words[0] = nloop | EGCORE_W18_GIF_NLOOP_EOP;
                pkt[3] = *gif_tag_scratch;
                pkt += 4;

                while (entry != entries_end) {
                    s32 vert_idx = (s32)entry->vert_index;
                    u32 w3;

                    pkt[0] = egcore_w18_vu0_pack_stq(&proj_coords[vert_idx], &stq_scale, &uv_q_table[vert_idx]);
                    pkt[1] = rgba_quad;
                    pkt[2] = vert_table[vert_idx];

                    w3 = pkt[2].words[3];
                    adc_history = ((adc_history << 1) & 7U) | ((w3 & EGCORE_W18_VERT_CULL_FLAG) >> 15);
                    if (adc_history != 0U) {
                        if ((adc_history != 7U) &&
                            (tri_idx >= 2) &&
                            (egcore_w18_has_subdiv_space(g_egcore_gif_buffer_index, pkt_end) != 0)) {
                            pkt_end = egcore_w18_subdivide_tri(
                                pkt_end,
                                entry,
                                pkt,
                                mesh,
                                vert_table,
                                proj_coords,
                                adc_history,
                                (u32)batch->flags_00
                            );
                        }
                        pkt[2].words[3] |= EGCORE_W18_VERT_CULL_FLAG;
                    }

                    pkt += 3;
                    entry += 1;
                    tri_idx += 1;
                }

                if (pkt != pkt_end) {
                    s32 added = egcore_w18_added_verts(pkt_end, pkt);
                    EgCoreW18Quadword *cur_base = egcore_w18_gif_buf(g_egcore_gif_buffer_index);
                    cur_base[3].words[0] = (nloop + (u32)added) | EGCORE_W18_GIF_NLOOP_EOP;
                }

                {
                    EgCoreW18Quadword *send_base = egcore_w18_gif_buf(g_egcore_gif_buffer_index);
                    u32 qwc = egcore_w18_qwc_diff(pkt_end, send_base);
                    GifDma_SendScratchpadChain(egcore_w18_ptr_to_u32(send_base), qwc);
                    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index < 1U) ? 1U : 0U;
                }
            }
        }
        batch = egcore_w18_batch_end(entries_end);
    }
}

static EgCoreW18Vec4 egcore_w18_transform_cull_vert(const EgCoreW18Vec4 *src, s32 vf_idx) {
    EgVu0Vec4 transformed = egcore_w18_vu0_mul_mat_vec(src);
    EgCoreW18Vec4 out;

    out.x = transformed.x;
    out.y = transformed.y;
    out.z = transformed.z;
    out.w = transformed.w;
    eg_vu0_load_vec4(vf_idx, &out);
    return out;
}

/* 0x00115108 */
s32 EgCore_IsCullBoxInViewport(const EgCoreW18CullBox *cull_box) {
    const EgCoreW18Vec4 *verts = egcore_w18_cull_box_verts(cull_box);
    EgCoreW18Vec4 *scratchpad = egcore_w18_scratchpad_vec4s();
    u32 count = (u32)cull_box->vertex_count;
    u32 remaining = count;
    u32 idx = 0U;
    u32 check_idx;
    s32 matched;

    while (remaining >= 3U) {
        scratchpad[idx + 0U] = egcore_w18_transform_cull_vert(&verts[idx + 0U], 16);
        scratchpad[idx + 1U] = egcore_w18_transform_cull_vert(&verts[idx + 1U], 17);
        scratchpad[idx + 2U] = egcore_w18_transform_cull_vert(&verts[idx + 2U], 18);
        idx += 3U;
        remaining -= 3U;
    }

    while (remaining > 0U) {
        EgCoreW18Vec4 transformed = egcore_w18_transform_cull_vert(&verts[idx], 16);
        f32 q = (transformed.w != 0.0f) ? (eg_vu0_vf0().w / transformed.w) : 0.0f;
        EgVu0Vec4 proj_q;

        g_eg_vu0.q = q;
        proj_q.x = transformed.x * q;
        proj_q.y = transformed.y * q;
        proj_q.z = transformed.z * q;
        proj_q.w = transformed.w * q;
        g_eg_vu0.vf[26] = proj_q;

        scratchpad[idx] = transformed;
        idx += 1U;
        remaining -= 1U;
    }

    if (count == 0U) {
        return 0;
    }

    matched = 0;
    for (check_idx = 0U; check_idx < count; check_idx++) {
        if (0.0f < scratchpad[check_idx].x) {
            matched = 1;
            break;
        }
    }
    if (matched == 0) {
        return 0;
    }

    matched = 0;
    for (check_idx = 0U; check_idx < count; check_idx++) {
        if (scratchpad[check_idx].x < EGCORE_W18_VIEWPORT_MAX_COORD) {
            matched = 1;
            break;
        }
    }
    if (matched == 0) {
        return 0;
    }

    matched = 0;
    for (check_idx = 0U; check_idx < count; check_idx++) {
        if (0.0f < scratchpad[check_idx].y) {
            matched = 1;
            break;
        }
    }
    if (matched == 0) {
        return 0;
    }

    for (check_idx = 0U; check_idx < count; check_idx++) {
        if (scratchpad[check_idx].y < EGCORE_W18_VIEWPORT_MAX_COORD) {
            return 1;
        }
    }

    return 0;
}
