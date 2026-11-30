#include "common.h"
#include "core/target_region_entity.h"

void EgCore_ClearRenderTargetRegion(u32 frame_addr) {
    u32 *packet_base = g_egcore_gif_ring_buffers[g_egcore_gif_ring_index];
    EgCoreClearTargetPacket *packet = (EgCoreClearTargetPacket *)packet_base;

    packet->setup_tag[0] = 6U;
    packet->setup_tag[1] = 0x10000000U;
    packet->setup_tag[2] = 0x0EU;
    packet->setup_tag[3] = 0U;

    packet->frame_val = (u64)((frame_addr >> 5) | 0x00040000U);
    packet->frame_reg = 0x4CULL;

    packet->zbuf_val = 0x0000000131000000ULL | (g_egcore_zbuf_base_page & 0x1FFULL);
    packet->zbuf_reg = 0x4EULL;

    packet->xyoffset_val = 0x0000780000007800ULL;
    packet->xyoffset_reg = 0x18ULL;

    packet->scissor_val = 0x00FF000000FF0000ULL;
    packet->scissor_reg = 0x40ULL;

    packet->test_val = 0x00030000ULL;
    packet->test_reg = 0x47ULL;

    packet->clamp_val = 0x00000005ULL;
    packet->clamp_reg = 0x08ULL;

    packet->sprite_tag[0] = 2U;
    packet->sprite_tag[1] = 0x20034000U;
    packet->sprite_tag[2] = 0x41U;
    packet->sprite_tag[3] = 0U;

    packet->vert_0_rgbaq[0] = 0U;
    packet->vert_0_rgbaq[1] = 0U;
    packet->vert_0_rgbaq[2] = 0U;
    packet->vert_0_rgbaq[3] = 0U;

    packet->vert_0_xyzf2[0] = 0x7800U;
    packet->vert_0_xyzf2[1] = 0x7800U;
    packet->vert_0_xyzf2[2] = 0U;
    packet->vert_0_xyzf2[3] = 0U;

    packet->vert_1_rgbaq[0] = 0U;
    packet->vert_1_rgbaq[1] = 0U;
    packet->vert_1_rgbaq[2] = 0U;
    packet->vert_1_rgbaq[3] = 0U;

    packet->vert_1_xyzf2[0] = 0x8800U;
    packet->vert_1_xyzf2[1] = 0x8800U;
    packet->vert_1_xyzf2[2] = 0U;
    packet->vert_1_xyzf2[3] = 0U;

    packet->end_tag[0] = 0x8001U;
    packet->end_tag[1] = 0x10000000U;
    packet->end_tag[2] = 0x0EU;
    packet->end_tag[3] = 0U;

    packet->reset_scissor_val = 0x00FE000100FE0001ULL;
    packet->reset_scissor_reg = 0x40ULL;

    EgCore_SubmitGifDmaSized(packet_base, (s32)(sizeof(*packet) >> 4));
    g_egcore_gif_ring_index = (g_egcore_gif_ring_index == 0) ? 1 : 0;
}

void EgCore_BuildEntityTransformMatrix(
    const EgCoreVec4f *ref_pos,
    const EgCoreEntityXformSource *source,
    EgCoreVec4f *out_matrix,
    f32 scale) {
    EgCoreVec4f trans_vec = g_egcore_xform_offset;
    EgCoreVec4f scale_vec;
    EgCoreVec4f rot_mat[4];
    EgCoreVec4f work_mat[4];
    EgCoreVec4f mul_mat[4];
    s32 i;

    sceVu0RotMatrixX(rot_mat, g_egcore_unit_rot_matrix, g_egcore_tilt_angle_x);

    scale_vec.x = scale;
    scale_vec.y = scale;
    scale_vec.z = scale;
    scale_vec.w = 1.0f;

    for (i = 0; i < 3; i++) {
        work_mat[i].x = source->basis[i].x * source->scale.x;
        work_mat[i].y = source->basis[i].y * source->scale.y;
        work_mat[i].z = source->basis[i].z * source->scale.z;
        work_mat[i].w = source->basis[i].w;
    }
    work_mat[3].x = source->origin.x - ref_pos->x;
    work_mat[3].y = source->origin.y - ref_pos->y;
    work_mat[3].z = source->origin.z - ref_pos->z;
    work_mat[3].w = source->origin.w;

    for (i = 0; i < 4; i++) {
        f32 mat_x = work_mat[i].x;
        f32 mat_y = work_mat[i].y;
        f32 mat_z = work_mat[i].z;
        f32 mat_w = work_mat[i].w;
        mul_mat[i].x = rot_mat[0].x * mat_x + rot_mat[1].x * mat_y + rot_mat[2].x * mat_z + rot_mat[3].x * mat_w;
        mul_mat[i].y = rot_mat[0].y * mat_x + rot_mat[1].y * mat_y + rot_mat[2].y * mat_z + rot_mat[3].y * mat_w;
        mul_mat[i].z = rot_mat[0].z * mat_x + rot_mat[1].z * mat_y + rot_mat[2].z * mat_z + rot_mat[3].z * mat_w;
        mul_mat[i].w = rot_mat[0].w * mat_x + rot_mat[1].w * mat_y + rot_mat[2].w * mat_z + rot_mat[3].w * mat_w;
    }

    for (i = 0; i < 4; i++) {
        work_mat[i].x = mul_mat[i].x * scale_vec.x;
        work_mat[i].y = mul_mat[i].y * scale_vec.y;
        work_mat[i].z = mul_mat[i].z * scale_vec.z;
        work_mat[i].w = mul_mat[i].w * scale_vec.w;
    }

    sceVu0TransMatrix(out_matrix, work_mat, &trans_vec);
}

void EgCore_UpdateCompassStripQuads(void) {
    EgCoreHudStripQuad *quads = g_egcore_hud_strip_quads;
    EgCoreVec4f world_vec;
    f32 sin_yaw;
    f32 cos_yaw;
    f32 proj_y;
    f32 proj_w;
    f32 inv_w;
    s32 screen_y;
    s32 y_cursor;
    s32 i;

    EgCore_SetGsTestMode(0x47, 1, 7, 0, 0, 0, 0, 1, 3);

    sin_yaw = sinf(g_egcore_hud_proj_block.yaw_angle);
    world_vec.x = sin_yaw * g_egcore_compass_orbit_radius;
    world_vec.y = (g_egcore_compass_height_scale * 1000.0f) - g_egcore_hud_proj_block.height_offset;
    cos_yaw = CRT__cosf(g_egcore_hud_proj_block.yaw_angle);
    world_vec.z = cos_yaw * g_egcore_compass_orbit_radius;
    world_vec.w = 1.0f;

    proj_y = g_egcore_hud_proj_block.rows[0].y * world_vec.x
           + g_egcore_hud_proj_block.rows[1].y * world_vec.y
           + g_egcore_hud_proj_block.rows[2].y * world_vec.z
           + g_egcore_hud_proj_block.rows[3].y * world_vec.w;
    proj_w = g_egcore_hud_proj_block.rows[0].w * world_vec.x
           + g_egcore_hud_proj_block.rows[1].w * world_vec.y
           + g_egcore_hud_proj_block.rows[2].w * world_vec.z
           + g_egcore_hud_proj_block.rows[3].w * world_vec.w;
    inv_w = 1.0f / proj_w;
    screen_y = (s32)((proj_y * inv_w) * 16.0f);

    y_cursor = screen_y - 0x1400;
    for (i = 0; i < 9; i++) {
        if (y_cursor > 0x8700) {
            quads[i].verts[0].flags |= 0x8000U;
            quads[i].verts[2].flags |= 0x8000U;
        } else {
            quads[i].verts[0].flags &= ~0x8000U;
            quads[i].verts[2].flags &= ~0x8000U;
        }

        if (y_cursor < -0x400) {
            quads[i].verts[1].flags |= 0x8000U;
            quads[i].verts[3].flags |= 0x8000U;
        } else {
            quads[i].verts[1].flags &= ~0x8000U;
            quads[i].verts[3].flags &= ~0x8000U;
        }

        if (i == 0 && y_cursor >= 0x7901) {
            quads[i].verts[1].y = 0x7900;
            quads[i].verts[3].y = 0x7900;
        } else {
            quads[i].verts[1].y = y_cursor;
            quads[i].verts[3].y = y_cursor;
        }

        if (i == 8 && y_cursor <= 0x82FF) {
            quads[i].verts[0].y = 0x8700;
            quads[i].verts[2].y = 0x8700;
        } else {
            s32 next_y = y_cursor + 0x400;
            quads[i].verts[0].y = next_y;
            quads[i].verts[2].y = next_y;
        }

        y_cursor += 0x400;
    }

    EgCore_SubmitQuadStripBatch(g_egcore_hud_strip_quads, g_egcore_hud_strip_queue, 1, 0);
}
