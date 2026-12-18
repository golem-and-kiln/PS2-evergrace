#include "core/transform_project_verts_mul.h"

static EgCoreW19Vec4 egcore_w19_mul_mat4_vec(const EgCoreW19Vec4 *src) {
    EgCoreW19Vec4 v = *src;
    EgVu0Vec4 acc;
    EgCoreW19Vec4 out;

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

static void egcore_w19_project_vert_no_fog(
    const EgCoreW19Vec4 *src,
    EgCoreW19IVec4 *dst_pos,
    s32 vf_pos_idx
) {
    EgCoreW19Vec4 transformed = egcore_w19_mul_mat4_vec(src);
    EgCoreW19Vec4 proj;
    EgCoreW19IVec4 out;
    f32 q;

    q = eg_vu0_vf0().w / transformed.w;
    g_eg_vu0.q = q;

    proj.x = transformed.x * q;
    proj.y = transformed.y * q;
    proj.z = transformed.z * q;
    proj.w = transformed.w * q;

    out.x = (s32)(proj.x * EGCORE_W19_FIXED4_SCALE);
    out.y = (s32)(proj.y * EGCORE_W19_FIXED4_SCALE);
    out.z = (s32)(proj.z * EGCORE_W19_FIXED4_SCALE);
    out.w = (s32)(proj.w * EGCORE_W19_FIXED4_SCALE);
    eg_vu0_load_vec4(vf_pos_idx, &out);
    *dst_pos = out;
}

static void egcore_w19_project_vert_fog(
    const EgCoreW19Vec4 *src,
    EgCoreW19IVec4 *dst_pos,
    EgCoreW19Vec4 *dst_proj,
    s32 vf_pos_idx,
    s32 vf_stq_idx
) {
    EgCoreW19Vec4 transformed = egcore_w19_mul_mat4_vec(src);
    EgVu0Vec4 vf0 = eg_vu0_vf0();
    EgVu0Vec4 fog_params = g_eg_vu0.vf[12];
    EgCoreW19Vec4 proj;
    EgCoreW19IVec4 out;
    f32 fog_val;
    f32 q;

    q = vf0.w / transformed.w;
    g_eg_vu0.q = q;

    proj.x = transformed.x * q;
    proj.y = transformed.y * q;
    proj.z = transformed.z * q;

    fog_val = (fog_params.w * q) - fog_params.z;
    if (fog_val < fog_params.x) {
        fog_val = fog_params.x;
    }
    if (fog_val > fog_params.y) {
        fog_val = fog_params.y;
    }
    proj.w = fog_val;

    if (dst_proj != NULL) {
        EgCoreW19Vec4 stq;
        stq.x = 0.0f;
        stq.y = 0.0f;
        stq.z = q;
        stq.w = 0.0f;
        eg_vu0_load_vec4(vf_stq_idx, &stq);
        *dst_proj = stq;
    }

    out.x = (s32)(proj.x * EGCORE_W19_FIXED4_SCALE);
    out.y = (s32)(proj.y * EGCORE_W19_FIXED4_SCALE);
    out.z = (s32)(proj.z * EGCORE_W19_FIXED4_SCALE);
    out.w = (s32)(proj.w * EGCORE_W19_FIXED4_SCALE);
    eg_vu0_load_vec4(vf_pos_idx, &out);
    *dst_pos = out;
}

static void egcore_w19_apply_adc_clip_u24(EgCoreW19IVec4 *dst_pos) {
    if (((u32)dst_pos->z > EGCORE_W19_GS_Z_MAX) ||
        ((((u32)dst_pos->x | (u32)dst_pos->y) & EGCORE_W19_GS_XY_OVERFLOW_MASK) != 0U)) {
        dst_pos->w = (s32)((u32)dst_pos->w | EGCORE_W19_GS_ADC_BIT);
    }
}

static void egcore_w19_apply_adc_clip_s32(EgCoreW19IVec4 *dst_pos) {
    if ((dst_pos->z < 0) ||
        ((((u32)dst_pos->x | (u32)dst_pos->y) & EGCORE_W19_GS_XY_OVERFLOW_MASK) != 0U)) {
        dst_pos->w = (s32)((u32)dst_pos->w | EGCORE_W19_GS_ADC_BIT);
    }
}

static s32 egcore_w19_sample_wave_offset(const EgCoreW19Vec4 *src) {
    f32 abs_x = (0.0f < src->x) ? src->x : -src->x;
    f32 abs_sum = (0.0f < src->z) ? (abs_x + src->z) : (abs_x - src->z);
    u32 idx = (u32)(s32)abs_sum & 0x1FU;
    return g_egboot_w8_mip_lod_int_table[idx];
}

static void egcore_w19_mul_mat3_cols(
    EgCoreW19Mat44 *dst,
    const EgCoreW19Mat44 *lhs,
    const EgCoreW19Mat44 *rhs
) {
    EgVu0Vec4 acc = { 0.0f, 0.0f, 0.0f, 0.0f };
    s32 i;

    eg_vu0_load_vec4(16, &lhs->cols[0]);
    eg_vu0_load_vec4(17, &lhs->cols[1]);
    eg_vu0_load_vec4(18, &lhs->cols[2]);

    for (i = 0; i < 3; i++) {
        EgCoreW19Vec4 c = rhs->cols[i];
        EgCoreW19Vec4 res;

        acc.x = lhs->cols[0].x * c.x + lhs->cols[1].x * c.y;
        acc.y = lhs->cols[0].y * c.x + lhs->cols[1].y * c.y;
        acc.z = lhs->cols[0].z * c.x + lhs->cols[1].z * c.y;
        res.x = acc.x + lhs->cols[2].x * c.z;
        res.y = acc.y + lhs->cols[2].y * c.z;
        res.z = acc.z + lhs->cols[2].z * c.z;
        res.w = c.w;

        eg_vu0_load_vec4(22 + i, &res);
        dst->cols[i] = res;
    }

    g_eg_vu0.acc = acc;
}

static void egcore_w19_mul_mat4(
    EgCoreW19Mat44 *dst,
    const EgCoreW19Mat44 *lhs,
    const EgCoreW19Mat44 *rhs
) {
    EgVu0Vec4 acc = { 0.0f, 0.0f, 0.0f, 0.0f };
    s32 i;

    eg_vu0_load_vec4(16, &lhs->cols[0]);
    eg_vu0_load_vec4(17, &lhs->cols[1]);
    eg_vu0_load_vec4(18, &lhs->cols[2]);
    eg_vu0_load_vec4(19, &lhs->cols[3]);

    for (i = 0; i < 4; i++) {
        EgCoreW19Vec4 c = rhs->cols[i];
        EgCoreW19Vec4 res;

        acc.x = lhs->cols[0].x * c.x + lhs->cols[1].x * c.y + lhs->cols[2].x * c.z;
        acc.y = lhs->cols[0].y * c.x + lhs->cols[1].y * c.y + lhs->cols[2].y * c.z;
        acc.z = lhs->cols[0].z * c.x + lhs->cols[1].z * c.y + lhs->cols[2].z * c.z;
        acc.w = lhs->cols[0].w * c.x + lhs->cols[1].w * c.y + lhs->cols[2].w * c.z;

        res.x = acc.x + lhs->cols[3].x * c.w;
        res.y = acc.y + lhs->cols[3].y * c.w;
        res.z = acc.z + lhs->cols[3].z * c.w;
        res.w = acc.w + lhs->cols[3].w * c.w;

        eg_vu0_load_vec4(22 + i, &res);
        dst->cols[i] = res;
    }

    g_eg_vu0.acc = acc;
}

static void egcore_w19_scale_mat4_cols(
    EgCoreW19Mat44 *dst,
    const EgCoreW19Mat44 *src,
    const EgCoreW19Vec4 *scale_vec
) {
    s32 i;

    eg_vu0_load_vec4(16, scale_vec);
    for (i = 0; i < 4; i++) {
        EgCoreW19Vec4 scaled;
        scaled.x = src->cols[i].x * scale_vec->x;
        scaled.y = src->cols[i].y * scale_vec->y;
        scaled.z = src->cols[i].z * scale_vec->z;
        scaled.w = src->cols[i].w * scale_vec->w;
        eg_vu0_load_vec4(22 + i, &scaled);
        dst->cols[i] = scaled;
    }
}

/* 0x00110228 */
void EgCore_TransformProjectVertsFogWave(
    const EgCoreW19Vec4 *src_positions,
    EgCoreW19IVec4 *dst_positions,
    EgCoreW19Vec4 *dst_proj,
    s32 vtx_count
) {
    s32 remaining = vtx_count;
    s32 idx = 0;

    eg_vu0_load_vec4(12, &g_egboot_vif_init_block_c);

    while (remaining >= 3) {
        egcore_w19_project_vert_fog(&src_positions[idx + 0], &dst_positions[idx + 0], &dst_proj[idx + 0], 16, 26);
        egcore_w19_project_vert_fog(&src_positions[idx + 1], &dst_positions[idx + 1], &dst_proj[idx + 1], 17, 27);
        egcore_w19_project_vert_fog(&src_positions[idx + 2], &dst_positions[idx + 2], &dst_proj[idx + 2], 18, 28);
        dst_positions[idx + 0].y += egcore_w19_sample_wave_offset(&src_positions[idx + 0]);
        dst_positions[idx + 1].y += egcore_w19_sample_wave_offset(&src_positions[idx + 1]);
        dst_positions[idx + 2].y += egcore_w19_sample_wave_offset(&src_positions[idx + 2]);
        egcore_w19_apply_adc_clip_u24(&dst_positions[idx + 0]);
        egcore_w19_apply_adc_clip_u24(&dst_positions[idx + 1]);
        egcore_w19_apply_adc_clip_u24(&dst_positions[idx + 2]);
        idx += 3;
        remaining -= 3;
    }

    while (remaining > 0) {
        egcore_w19_project_vert_fog(&src_positions[idx], &dst_positions[idx], &dst_proj[idx], 16, 26);
        dst_positions[idx].y += egcore_w19_sample_wave_offset(&src_positions[idx]);
        egcore_w19_apply_adc_clip_u24(&dst_positions[idx]);
        idx += 1;
        remaining -= 1;
    }
}

/* 0x00110640 */
void EgCore_TransformProjectVertsFogSkyHorizon(
    const EgCoreW19Vec4 *src_positions,
    EgCoreW19IVec4 *dst_positions,
    EgCoreW19Vec4 *dst_proj,
    s32 vtx_count
) {
    EgVu0Vec4 saved_vf[4];
    EgCoreW19Vec4 probe;
    EgCoreW19IVec4 proj_probe;
    f32 sin_yaw;
    f32 cos_yaw;
    s32 horizon_y;
    s32 idx;

    (void)dst_proj;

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
    probe.x = sin_yaw * g_egcore_w19_sky_probe_radius;
    probe.y = (g_egcore_compass_height_scale * EGCORE_W19_SKY_HEIGHT_SCALE) - g_egfield_env_matrices.cam_pos.y;
    cos_yaw = CRT__cosf(g_egfield_env_matrices.yaw);
    probe.z = cos_yaw * g_egcore_w19_sky_probe_radius;
    probe.w = 1.0f;

    egcore_w19_project_vert_no_fog(&probe, &proj_probe, 16);
    horizon_y = proj_probe.y;

    g_eg_vu0.vf[1] = saved_vf[0];
    g_eg_vu0.vf[2] = saved_vf[1];
    g_eg_vu0.vf[3] = saved_vf[2];
    g_eg_vu0.vf[4] = saved_vf[3];

    idx = 0;
    while (idx < (vtx_count - 2)) {
        egcore_w19_project_vert_fog(&src_positions[idx + 0], &dst_positions[idx + 0], NULL, 16, 26);
        egcore_w19_project_vert_fog(&src_positions[idx + 1], &dst_positions[idx + 1], NULL, 17, 27);
        egcore_w19_project_vert_fog(&src_positions[idx + 2], &dst_positions[idx + 2], NULL, 18, 28);
        if (idx < EGCORE_W19_SKY_HORIZON_VTX_LIMIT) {
            dst_positions[idx + 0].y = horizon_y;
            dst_positions[idx + 1].y = horizon_y;
            dst_positions[idx + 2].y = horizon_y;
        }
        egcore_w19_apply_adc_clip_s32(&dst_positions[idx + 0]);
        egcore_w19_apply_adc_clip_s32(&dst_positions[idx + 1]);
        egcore_w19_apply_adc_clip_s32(&dst_positions[idx + 2]);
        dst_positions[idx + 0].z = EGCORE_W19_SKY_FIXED_Z;
        dst_positions[idx + 1].z = EGCORE_W19_SKY_FIXED_Z;
        dst_positions[idx + 2].z = EGCORE_W19_SKY_FIXED_Z;
        idx += 3;
    }

    while (idx < vtx_count) {
        egcore_w19_project_vert_fog(&src_positions[idx], &dst_positions[idx], NULL, 16, 26);
        egcore_w19_apply_adc_clip_s32(&dst_positions[idx]);
        dst_positions[idx].z = EGCORE_W19_SKY_FIXED_Z;
        idx += 1;
    }
}

/* 0x00110F80 */
void EgCore_TransformProjectVertsNoFog(
    const EgCoreW19Vec4 *src_positions,
    EgCoreW19IVec4 *dst_positions,
    EgCoreW19Vec4 *dst_proj,
    s32 vtx_count
) {
    s32 remaining = vtx_count;
    s32 idx = 0;

    (void)dst_proj;

    while (remaining >= 3) {
        egcore_w19_project_vert_no_fog(&src_positions[idx + 0], &dst_positions[idx + 0], 16);
        egcore_w19_project_vert_no_fog(&src_positions[idx + 1], &dst_positions[idx + 1], 17);
        egcore_w19_project_vert_no_fog(&src_positions[idx + 2], &dst_positions[idx + 2], 18);
        idx += 3;
        remaining -= 3;
    }

    while (remaining > 0) {
        egcore_w19_project_vert_no_fog(&src_positions[idx], &dst_positions[idx], 16);
        idx += 1;
        remaining -= 1;
    }
}

/* 0x00111F28 */
void EgCore_RenderEntityModel(
    const EgCoreW19Entity *entity,
    u32 clear_frame_addr,
    u32 flags,
    f32 scale
) {
    EgCoreW19Vec4 xform_offset = g_egcore_xform_offset;
    const EgCoreW19DrawSlot *draw_slot = entity->draw_slot;
    u32 slice_idx = (draw_slot->slices[1] != NULL) ? 1U : 0U;
    s32 dmatag_alpha = (s32)((entity->alpha_10c * EGCORE_W19_ALPHA_SCALE_MUL) *
                            entity->render_cfg->alpha_scale_10 *
                            EGCORE_W19_ALPHA_SCALE_DIV);

    if ((flags & 1U) != 0U) {
        EgCore_ClearRenderTargetRegion(clear_frame_addr);
    }

    if ((flags & 8U) == 0U) {
        EgCoreW19Vec4 scale_vec;
        EgCoreW19Mat44 base_mat;
        EgCoreW19Mat44 work_mat;
        EgCoreW19Quadword gif_tag_quad;
        EgCoreW19Quadword hdr_quad_b;
        EgCoreW19Quadword hdr_quad_a;
        u32 textured_mode = flags & 4U;
        u32 unit_count;
        u32 unit_idx;

        (void)memset(&work_mat, 0, sizeof(work_mat));
        (void)memset(&gif_tag_quad, 0, sizeof(gif_tag_quad));
        (void)memset(&hdr_quad_b, 0, sizeof(hdr_quad_b));
        (void)memset(&hdr_quad_a, 0, sizeof(hdr_quad_a));

        scale_vec.x = scale;
        scale_vec.y = scale;
        scale_vec.z = scale;
        scale_vec.w = 1.0f;

        sceVu0RotMatrixX(&base_mat, &g_egfield_identity_matrix, g_egcore_w19_rot_x_neg_half_pi);
        egcore_w19_mul_mat3_cols(&base_mat, &base_mat, &entity->mat_80);

        if (textured_mode == 0U) {
            gif_tag_quad.w1 = 0x10024000U;
            gif_tag_quad.w2 = 4U;
            gif_tag_quad.w3 = 0U;

            hdr_quad_b.w0 = 1U;
            hdr_quad_b.w1 = 0x10000000U;
            hdr_quad_b.w2 = 1U;
            hdr_quad_b.w3 = 0U;
        } else {
            gif_tag_quad.w2 = 0x42U;
            gif_tag_quad.w3 = 0U;

            hdr_quad_b.w0 = 1U;
            hdr_quad_b.w1 = 0x10000000U;
            hdr_quad_b.w2 = 1U;
            hdr_quad_b.w3 = 0U;

            hdr_quad_a.w0 = 4U;
            hdr_quad_a.w1 = 0x10000000U;
            hdr_quad_a.w2 = 0xEU;
            hdr_quad_a.w3 = 0U;
        }

        if ((draw_slot->flags_01 & 1U) == 0U) {
            unit_count = draw_slot->unit_count_00;
        } else {
            unit_count = draw_slot->bone_desc_20->part_count_01;
        }

        for (unit_idx = 0U; unit_idx < unit_count; unit_idx++) {
            u32 part_idx;
            const EgCoreW19DrawSlice *slice;
            const EgCoreW19DrawUnit *mesh;
            const EgCoreW19DrawSliceEntry *unit_entry;
            EgCoreW19IVec4 *vert_scratch;

            draw_slot = entity->draw_slot;
            if ((draw_slot->flags_01 & 1U) != 0U) {
                const EgCoreW19Bone *bone = &entity->bone_array->bones[unit_idx];
                part_idx = bone->part_idx_ae;
                if (part_idx == EGCORE_W19_BONE_SKIP_PART_ID) {
                    continue;
                }

                slice = draw_slot->slices[slice_idx];
                mesh = &slice->pool_start[part_idx];
                if (mesh->vert_count_38 == 0U) {
                    continue;
                }

                egcore_w19_mul_mat4(&work_mat, &base_mat, &bone->mat_00);
                egcore_w19_scale_mat4_cols(&work_mat, &work_mat, &scale_vec);
            } else {
                part_idx = unit_idx;
                egcore_w19_scale_mat4_cols(&work_mat, &base_mat, &scale_vec);
            }

            sceVu0TransMatrix(&work_mat, &work_mat, &xform_offset);
            eg_vu0_load_vec4(1, &work_mat.cols[0]);
            eg_vu0_load_vec4(2, &work_mat.cols[1]);
            eg_vu0_load_vec4(3, &work_mat.cols[2]);
            eg_vu0_load_vec4(4, &work_mat.cols[3]);

            slice = entity->draw_slot->slices[slice_idx];
            unit_entry = &slice->unit_table[part_idx];
            mesh = &slice->pool_start[part_idx];
            vert_scratch = unit_entry->banks[0];

            EgCore_TransformProjectVertsNoFog(
                mesh->vert_buf_3c,
                vert_scratch,
                NULL,
                (s32)mesh->vert_count_38
            );

            if (textured_mode == 0U) {
                EgCore_EmitMeshBatchPacket(
                    &gif_tag_quad,
                    &hdr_quad_b,
                    (u32)dmatag_alpha,
                    mesh,
                    egcore_w19_ivec4_as_quad(vert_scratch)
                );
            } else {
                EgCore_EmitTexturedMeshBatchPacket(
                    &gif_tag_quad,
                    &hdr_quad_b,
                    &hdr_quad_a,
                    (u32)dmatag_alpha,
                    mesh,
                    egcore_w19_ivec4_as_quad(vert_scratch)
                );
            }
        }
    }

    if ((flags & 2U) != 0U) {
        EgCore_SubmitDisplayEnvPacket();
    }
}
