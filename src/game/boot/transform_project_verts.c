#include "boot/transform_project_verts.h"

static EgBootW20Vec4 egboot_w20_mul_mat4_vec(const EgBootW20Vec4 *src) {
    EgBootW20Vec4 v = *src;
    EgVu0Vec4 acc;
    EgBootW20Vec4 out;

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

static void egboot_w20_project_vert_with_stq(
    const EgBootW20Vec4 *src,
    EgBootW20IVec4 *dst_pos,
    EgBootW20Vec4 *dst_proj,
    s32 vf_pos_idx,
    s32 vf_stq_idx
) {
    EgBootW20Vec4 transformed = egboot_w20_mul_mat4_vec(src);
    EgVu0Vec4 vf0 = eg_vu0_vf0();
    EgBootW20Vec4 stq;
    EgBootW20Vec4 proj;
    EgBootW20IVec4 out;
    f32 q;

    stq.x = 0.0f;
    stq.y = 0.0f;
    stq.z = 0.0f;
    stq.w = 0.0f;

    q = vf0.w / transformed.w;
    g_eg_vu0.q = q;

    proj.x = transformed.x * q;
    proj.y = transformed.y * q;
    proj.z = transformed.z * q;
    proj.w = transformed.w * q;

    stq.z += q;
    eg_vu0_load_vec4(vf_stq_idx, &stq);
    *dst_proj = stq;

    out.x = (s32)(proj.x * EGBOOT_W20_FIXED4_SCALE);
    out.y = (s32)(proj.y * EGBOOT_W20_FIXED4_SCALE);
    out.z = (s32)(proj.z * EGBOOT_W20_FIXED4_SCALE);
    out.w = (s32)(proj.w * EGBOOT_W20_FIXED4_SCALE);
    eg_vu0_load_vec4(vf_pos_idx, &out);
    *dst_pos = out;
}

static void egboot_w20_project_vert_no_stq(
    const EgBootW20Vec4 *src,
    EgBootW20IVec4 *dst_pos,
    s32 vf_pos_idx
) {
    EgBootW20Vec4 transformed = egboot_w20_mul_mat4_vec(src);
    EgBootW20Vec4 proj;
    EgBootW20IVec4 out;
    f32 q;

    q = eg_vu0_vf0().w / transformed.w;
    g_eg_vu0.q = q;

    proj.x = transformed.x * q;
    proj.y = transformed.y * q;
    proj.z = transformed.z * q;
    proj.w = transformed.w * q;

    out.x = (s32)(proj.x * EGBOOT_W20_FIXED4_SCALE);
    out.y = (s32)(proj.y * EGBOOT_W20_FIXED4_SCALE);
    out.z = (s32)(proj.z * EGBOOT_W20_FIXED4_SCALE);
    out.w = (s32)(proj.w * EGBOOT_W20_FIXED4_SCALE);
    eg_vu0_load_vec4(vf_pos_idx, &out);
    *dst_pos = out;
}

static void egboot_w20_project_vert_fog(
    const EgBootW20Vec4 *src,
    EgBootW20IVec4 *dst_pos,
    EgBootW20Vec4 *dst_proj,
    s32 vf_pos_idx,
    s32 vf_stq_idx
) {
    EgBootW20Vec4 transformed = egboot_w20_mul_mat4_vec(src);
    EgVu0Vec4 vf0 = eg_vu0_vf0();
    EgVu0Vec4 fog_params = g_eg_vu0.vf[12];
    EgBootW20Vec4 stq;
    EgBootW20Vec4 proj;
    EgBootW20IVec4 out;
    f32 fog_val;
    f32 q;

    stq.x = 0.0f;
    stq.y = 0.0f;
    stq.z = 0.0f;
    stq.w = 0.0f;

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

    stq.z += q;
    eg_vu0_load_vec4(vf_stq_idx, &stq);
    *dst_proj = stq;

    out.x = (s32)(proj.x * EGBOOT_W20_FIXED4_SCALE);
    out.y = (s32)(proj.y * EGBOOT_W20_FIXED4_SCALE);
    out.z = (s32)(proj.z * EGBOOT_W20_FIXED4_SCALE);
    out.w = (s32)(proj.w * EGBOOT_W20_FIXED4_SCALE);
    eg_vu0_load_vec4(vf_pos_idx, &out);
    *dst_pos = out;
}

static void egboot_w20_apply_adc_clip_u24(EgBootW20IVec4 *dst_pos) {
    if (((u32)dst_pos->z > EGBOOT_W20_GS_Z_MAX) ||
        ((((u32)dst_pos->x | (u32)dst_pos->y) & EGBOOT_W20_GS_XY_OVERFLOW_MASK) != 0U)) {
        dst_pos->w = (s32)((u32)dst_pos->w | EGBOOT_W20_GS_ADC_BIT);
    }
}

static void egboot_w20_apply_adc_clip_s32(EgBootW20IVec4 *dst_pos) {
    if ((dst_pos->z < 0) ||
        ((((u32)dst_pos->x | (u32)dst_pos->y) & EGBOOT_W20_GS_XY_OVERFLOW_MASK) != 0U)) {
        dst_pos->w = (s32)((u32)dst_pos->w | EGBOOT_W20_GS_ADC_BIT);
    }
}

static s32 egboot_w20_sample_wave_offset(const EgBootW20Vec4 *src) {
    f32 abs_x = (0.0f < src->x) ? src->x : -src->x;
    f32 abs_sum = (0.0f < src->z) ? (abs_x + src->z) : (abs_x - src->z);
    u32 idx = (u32)(s32)abs_sum & 0x1FU;
    return g_egboot_w8_mip_lod_int_table[idx];
}

/* 0x0010F168 */
void EgBoot_TransformProjectVerts(
    const EgBootW20Vec4 *src_positions,
    EgBootW20IVec4 *dst_positions,
    EgBootW20Vec4 *dst_proj,
    s32 vtx_count
) {
    s32 remaining = vtx_count;
    s32 idx = 0;

    while (remaining >= 3) {
        egboot_w20_project_vert_with_stq(&src_positions[idx + 0], &dst_positions[idx + 0], &dst_proj[idx + 0], 16, 26);
        egboot_w20_project_vert_with_stq(&src_positions[idx + 1], &dst_positions[idx + 1], &dst_proj[idx + 1], 17, 27);
        egboot_w20_project_vert_with_stq(&src_positions[idx + 2], &dst_positions[idx + 2], &dst_proj[idx + 2], 18, 28);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx + 0]);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx + 1]);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx + 2]);
        idx += 3;
        remaining -= 3;
    }

    while (remaining > 0) {
        egboot_w20_project_vert_with_stq(&src_positions[idx], &dst_positions[idx], &dst_proj[idx], 16, 26);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx]);
        idx += 1;
        remaining -= 1;
    }
}

/* 0x0010F390 */
void EgBoot_TransformProjectVertsWave(
    const EgBootW20Vec4 *src_positions,
    EgBootW20IVec4 *dst_positions,
    EgBootW20Vec4 *dst_proj,
    s32 vtx_count
) {
    s32 remaining = vtx_count;
    s32 idx = 0;

    while (remaining >= 3) {
        egboot_w20_project_vert_with_stq(&src_positions[idx + 0], &dst_positions[idx + 0], &dst_proj[idx + 0], 16, 26);
        egboot_w20_project_vert_with_stq(&src_positions[idx + 1], &dst_positions[idx + 1], &dst_proj[idx + 1], 17, 27);
        egboot_w20_project_vert_with_stq(&src_positions[idx + 2], &dst_positions[idx + 2], &dst_proj[idx + 2], 18, 28);
        dst_positions[idx + 0].y += egboot_w20_sample_wave_offset(&src_positions[idx + 0]);
        dst_positions[idx + 1].y += egboot_w20_sample_wave_offset(&src_positions[idx + 1]);
        dst_positions[idx + 2].y += egboot_w20_sample_wave_offset(&src_positions[idx + 2]);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx + 0]);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx + 1]);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx + 2]);
        idx += 3;
        remaining -= 3;
    }

    while (remaining > 0) {
        egboot_w20_project_vert_with_stq(&src_positions[idx], &dst_positions[idx], &dst_proj[idx], 16, 26);
        dst_positions[idx].y += egboot_w20_sample_wave_offset(&src_positions[idx]);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx]);
        idx += 1;
        remaining -= 1;
    }
}

/* 0x0010F738 */
void EgBoot_TransformProjectVertsSkyHorizon(
    const EgBootW20Vec4 *src_positions,
    EgBootW20IVec4 *dst_positions,
    EgBootW20Vec4 *dst_proj,
    s32 vtx_count
) {
    EgVu0Vec4 saved_vf[4];
    EgBootW20Vec4 probe;
    EgBootW20IVec4 proj_probe;
    f32 sin_yaw;
    f32 cos_yaw;
    s32 horizon_y;
    s32 idx;

    (void)dst_proj;

    saved_vf[0] = g_eg_vu0.vf[1];
    saved_vf[1] = g_eg_vu0.vf[2];
    saved_vf[2] = g_eg_vu0.vf[3];
    saved_vf[3] = g_eg_vu0.vf[4];

    eg_vu0_load_vec4(1, &g_egfield_env_matrices.mat_40.cols[0]);
    eg_vu0_load_vec4(2, &g_egfield_env_matrices.mat_40.cols[1]);
    eg_vu0_load_vec4(3, &g_egfield_env_matrices.mat_40.cols[2]);
    eg_vu0_load_vec4(4, &g_egfield_env_matrices.mat_40.cols[3]);

    sin_yaw = sinf(g_egfield_env_matrices.yaw);
    probe.x = sin_yaw * g_egboot_w20_sky_probe_radius;
    probe.y = (g_egcore_compass_height_scale * EGBOOT_W20_SKY_HEIGHT_SCALE) - g_egfield_env_matrices.cam_pos.y;
    cos_yaw = CRT__cosf(g_egfield_env_matrices.yaw);
    probe.z = cos_yaw * g_egboot_w20_sky_probe_radius;
    probe.w = 1.0f;

    egboot_w20_project_vert_no_stq(&probe, &proj_probe, 16);
    horizon_y = proj_probe.y;

    g_eg_vu0.vf[1] = saved_vf[0];
    g_eg_vu0.vf[2] = saved_vf[1];
    g_eg_vu0.vf[3] = saved_vf[2];
    g_eg_vu0.vf[4] = saved_vf[3];

    idx = 0;
    while (idx < (vtx_count - 2)) {
        egboot_w20_project_vert_no_stq(&src_positions[idx + 0], &dst_positions[idx + 0], 16);
        egboot_w20_project_vert_no_stq(&src_positions[idx + 1], &dst_positions[idx + 1], 17);
        egboot_w20_project_vert_no_stq(&src_positions[idx + 2], &dst_positions[idx + 2], 18);
        if (idx < EGBOOT_W20_SKY_HORIZON_VTX_LIMIT) {
            dst_positions[idx + 0].y = horizon_y;
            dst_positions[idx + 1].y = horizon_y;
            dst_positions[idx + 2].y = horizon_y;
        }
        egboot_w20_apply_adc_clip_s32(&dst_positions[idx + 0]);
        egboot_w20_apply_adc_clip_s32(&dst_positions[idx + 1]);
        egboot_w20_apply_adc_clip_s32(&dst_positions[idx + 2]);
        dst_positions[idx + 0].z = EGBOOT_W20_SKY_FIXED_Z;
        dst_positions[idx + 1].z = EGBOOT_W20_SKY_FIXED_Z;
        dst_positions[idx + 2].z = EGBOOT_W20_SKY_FIXED_Z;
        idx += 3;
    }

    while (idx < vtx_count) {
        egboot_w20_project_vert_no_stq(&src_positions[idx], &dst_positions[idx], 16);
        egboot_w20_apply_adc_clip_s32(&dst_positions[idx]);
        dst_positions[idx].z = EGBOOT_W20_SKY_FIXED_Z;
        idx += 1;
    }
}

/* 0x0010FF88 */
void EgBoot_TransformProjectVertsFog(
    const EgBootW20Vec4 *src_positions,
    EgBootW20IVec4 *dst_positions,
    EgBootW20Vec4 *dst_proj,
    s32 vtx_count
) {
    s32 remaining = vtx_count;
    s32 idx = 0;

    eg_vu0_load_vec4(12, &g_egboot_vif_init_block_c);

    while (remaining >= 3) {
        egboot_w20_project_vert_fog(&src_positions[idx + 0], &dst_positions[idx + 0], &dst_proj[idx + 0], 16, 26);
        egboot_w20_project_vert_fog(&src_positions[idx + 1], &dst_positions[idx + 1], &dst_proj[idx + 1], 17, 27);
        egboot_w20_project_vert_fog(&src_positions[idx + 2], &dst_positions[idx + 2], &dst_proj[idx + 2], 18, 28);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx + 0]);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx + 1]);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx + 2]);
        idx += 3;
        remaining -= 3;
    }

    while (remaining > 0) {
        egboot_w20_project_vert_fog(&src_positions[idx], &dst_positions[idx], &dst_proj[idx], 16, 26);
        egboot_w20_apply_adc_clip_u24(&dst_positions[idx]);
        idx += 1;
        remaining -= 1;
    }
}
