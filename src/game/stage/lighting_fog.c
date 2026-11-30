#include "stage/lighting_fog.h"

static void egstage_w12_mul_matrix4(
    EgStageW12Matrix4 *dst,
    const EgStageW12Matrix4 *lhs,
    const EgStageW12Matrix4 *rhs
) {
    s32 col;

    for (col = 0; col < 4; col++) {
        f32 rx = rhs->cols[col].x;
        f32 ry = rhs->cols[col].y;
        f32 rz = rhs->cols[col].z;
        f32 rw = rhs->cols[col].w;

        dst->cols[col].x =
            (lhs->cols[0].x * rx) + (lhs->cols[1].x * ry) +
            (lhs->cols[2].x * rz) + (lhs->cols[3].x * rw);
        dst->cols[col].y =
            (lhs->cols[0].y * rx) + (lhs->cols[1].y * ry) +
            (lhs->cols[2].y * rz) + (lhs->cols[3].y * rw);
        dst->cols[col].z =
            (lhs->cols[0].z * rx) + (lhs->cols[1].z * ry) +
            (lhs->cols[2].z * rz) + (lhs->cols[3].z * rw);
        dst->cols[col].w =
            (lhs->cols[0].w * rx) + (lhs->cols[1].w * ry) +
            (lhs->cols[2].w * rz) + (lhs->cols[3].w * rw);
    }
}

static EgStageW12Vec4 egstage_w12_transform_vec4(
    const EgStageW12Matrix4 *mat,
    const EgStageW12Vec4 *vec
) {
    EgStageW12Vec4 out;

    out.x = (mat->cols[0].x * vec->x) + (mat->cols[1].x * vec->y) +
            (mat->cols[2].x * vec->z) + (mat->cols[3].x * vec->w);
    out.y = (mat->cols[0].y * vec->x) + (mat->cols[1].y * vec->y) +
            (mat->cols[2].y * vec->z) + (mat->cols[3].y * vec->w);
    out.z = (mat->cols[0].z * vec->x) + (mat->cols[1].z * vec->y) +
            (mat->cols[2].z * vec->z) + (mat->cols[3].z * vec->w);
    out.w = (mat->cols[0].w * vec->x) + (mat->cols[1].w * vec->y) +
            (mat->cols[2].w * vec->z) + (mat->cols[3].w * vec->w);
    return out;
}

/* 0x001520C0 */
void EgStage_InitLightingAndFog(
    f32 light_r,
    f32 light_g,
    f32 light_b,
    f32 ambient_r,
    f32 ambient_g,
    f32 ambient_b,
    f32 dir_x,
    f32 dir_y,
    f32 dir_z,
    s32 fog_offset,
    s32 skip_fog_cull,
    f32 fog_scale
) {
    /*
     * Note: the binary normalizes {dir_x, dir_y, dir_z} and two zero vectors
     * into stack-local vectors at 0x0015217C..0x00152204, then discards them
     * and stores the unnormalized inputs directly into the light matrix.
     */
    g_egboot_vif_init_block_b.cols[0].x = light_r;
    g_egboot_vif_init_block_b.cols[0].y = light_g;
    g_egboot_vif_init_block_b.cols[0].z = light_b;
    g_egboot_vif_init_block_b.cols[0].w = 0.0f;

    g_egboot_vif_init_block_b.cols[1].x = 0.0f;
    g_egboot_vif_init_block_b.cols[1].y = 0.0f;
    g_egboot_vif_init_block_b.cols[1].z = 0.0f;
    g_egboot_vif_init_block_b.cols[1].w = 0.0f;

    g_egboot_vif_init_block_b.cols[2].x = 0.0f;
    g_egboot_vif_init_block_b.cols[2].y = 0.0f;
    g_egboot_vif_init_block_b.cols[2].z = 0.0f;
    g_egboot_vif_init_block_b.cols[2].w = 0.0f;

    g_egboot_vif_init_block_b.cols[3].x = ambient_r * EGSTAGE_W12_AMBIENT_INV_SCALE;
    g_egboot_vif_init_block_b.cols[3].y = ambient_g * EGSTAGE_W12_AMBIENT_INV_SCALE;
    g_egboot_vif_init_block_b.cols[3].z = ambient_b * EGSTAGE_W12_AMBIENT_INV_SCALE;
    g_egboot_vif_init_block_b.cols[3].w = 1.0f;

    g_egboot_vif_init_block_a.cols[0].x = dir_x;
    g_egboot_vif_init_block_a.cols[0].y = 0.0f;
    g_egboot_vif_init_block_a.cols[0].z = 0.0f;
    g_egboot_vif_init_block_a.cols[0].w = 0.0f;

    g_egboot_vif_init_block_a.cols[1].x = dir_y;
    g_egboot_vif_init_block_a.cols[1].y = 0.0f;
    g_egboot_vif_init_block_a.cols[1].z = 0.0f;
    g_egboot_vif_init_block_a.cols[1].w = 0.0f;

    g_egboot_vif_init_block_a.cols[2].x = dir_z;
    g_egboot_vif_init_block_a.cols[2].y = 0.0f;
    g_egboot_vif_init_block_a.cols[2].z = 0.0f;
    g_egboot_vif_init_block_a.cols[2].w = 0.0f;

    g_egboot_vif_init_block_a.cols[3].w = 0.0f;

    g_egboot_cull_draw_distance = EGSTAGE_W12_DEFAULT_CULL_DIST;

    if ((fog_scale != 0.0f) && (skip_fog_cull == 0)) {
        EgStageW12Matrix4 proj_mat;
        f32 z_dist;

        g_egboot_vif_init_block_c.x = 0.0f;
        g_egboot_vif_init_block_c.y = EGSTAGE_W12_FOG_MAX;
        g_egboot_vif_init_block_c.z = (f32)fog_offset;
        g_egboot_vif_init_block_c.w = fog_scale * EGSTAGE_W12_FOG_MAX;
        FlushCache(0);

        egstage_w12_mul_matrix4(&proj_mat, &g_egfield_proj_basis_a, &g_egfield_identity_matrix);

        for (z_dist = 0.0f; z_dist < g_egstage_w12_fog_probe_max_z; z_dist += EGSTAGE_W12_FOG_Z_STEP) {
            EgStageW12Vec4 probe_pos;
            EgStageW12Vec4 clip_pos;
            f32 inv_w;
            f32 fog_val;
            s32 fog_i4;
            s32 fog_int;

            FlushCache(0);
            probe_pos.x = 0.0f;
            probe_pos.y = 0.0f;
            probe_pos.z = z_dist;
            probe_pos.w = 1.0f;

            clip_pos = egstage_w12_transform_vec4(&proj_mat, &probe_pos);
            inv_w = 1.0f / clip_pos.w;
            fog_val = (g_egboot_vif_init_block_c.w * inv_w) - g_egboot_vif_init_block_c.z;

            if (fog_val < g_egboot_vif_init_block_c.x) {
                fog_val = g_egboot_vif_init_block_c.x;
            }
            if (fog_val > g_egboot_vif_init_block_c.y) {
                fog_val = g_egboot_vif_init_block_c.y;
            }

            fog_i4 = (s32)(fog_val * EGSTAGE_W12_FOG_FIXED_SCALE);
            fog_int = fog_i4 >> 4;
            if (fog_int < EGSTAGE_W12_FOG_CUTOFF_INT) {
                break;
            }
        }

        if (z_dist < g_egboot_cull_draw_distance) {
            g_egboot_cull_draw_distance = z_dist;
        }
    }

    g_egboot_cull_draw_distance += g_egstage_w12_cull_draw_bias;
}
