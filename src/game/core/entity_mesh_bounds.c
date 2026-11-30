#include "common.h"
#include "core/entity_mesh_bounds.h"

s32 EgCore_CheckEntityMeshBounds(const EgCoreProbeEntity *target, const EgCoreProbeEntity *source) {
    EgCoreVec4f rot_mat[4];
    EgCoreVec4f diff_vec = g_egcore_probe_init_diff;
    f32 init_diff_y = diff_vec.y;
    u32 slot_idx = (target->mesh_ctrl->slices[1] != NULL) ? 1U : 0U;
    f32 yaw_angle;
    const EgCoreProbeMeshCtrl *mesh_ctrl;
    u8 unit_count;
    s32 has_bones;
    s32 i;

    yaw_angle = EgCore_NormalizeYawAngle(source->yaw_angle);
    sceVu0RotMatrixY(rot_mat, g_egcore_unit_rot_matrix, yaw_angle);
    sceVu0TransMatrix(rot_mat, rot_mat, &source->origin);

    mesh_ctrl = source->mesh_ctrl;
    has_bones = (s32)(mesh_ctrl->flags & 1U);
    if (has_bones != 0) {
        unit_count = mesh_ctrl->alt_header->unit_count;
    } else {
        unit_count = mesh_ctrl->unit_count;
    }

    for (i = 0; i < (s32)unit_count; i++) {
        u32 unit_index;
        const EgCoreProbeUnit *unit;
        s32 vert_count;
        const EgCoreVec4f *verts;
        s32 j;

        if (has_bones != 0) {
            unit_index = source->bone_nodes[0][i].unit_index;
            if (unit_index == 0xFFU) {
                continue;
            }
        } else {
            unit_index = (u32)i;
        }

        unit = &mesh_ctrl->slices[slot_idx]->units[unit_index];
        vert_count = (s32)unit->vert_count;
        if (vert_count == 0) {
            continue;
        }

        verts = unit->verts;
        for (j = 0; j < vert_count; j++) {
            f32 prev_diff_x = diff_vec.x;
            f32 abs_prev_x;
            EgCoreVec4f world_vec;

            world_vec.x = rot_mat[0].x * verts[j].x + rot_mat[1].x * verts[j].y
                        + rot_mat[2].x * verts[j].z + rot_mat[3].x * verts[j].w;
            world_vec.y = rot_mat[0].y * verts[j].x + rot_mat[1].y * verts[j].y
                        + rot_mat[2].y * verts[j].z + rot_mat[3].y * verts[j].w;
            world_vec.z = rot_mat[0].z * verts[j].x + rot_mat[1].z * verts[j].y
                        + rot_mat[2].z * verts[j].z + rot_mat[3].z * verts[j].w;
            world_vec.w = rot_mat[0].w * verts[j].x + rot_mat[1].w * verts[j].y
                        + rot_mat[2].w * verts[j].z + rot_mat[3].w * verts[j].w;

            diff_vec.x = world_vec.x - target->origin.x;
            diff_vec.y = world_vec.y - target->origin.y;
            diff_vec.z = world_vec.z - target->origin.z;
            diff_vec.w = world_vec.w;

            abs_prev_x = (prev_diff_x > 0.0f) ? prev_diff_x : -prev_diff_x;
            if (abs_prev_x <= 8000.0f && init_diff_y < 0.0f) {
                f32 cur_diff_z = diff_vec.z;
                f32 abs_cur_z = (cur_diff_z > 0.0f) ? cur_diff_z : -cur_diff_z;
                if (abs_cur_z <= 8000.0f) {
                    return 1;
                }
            }
        }
    }

    return 0;
}
