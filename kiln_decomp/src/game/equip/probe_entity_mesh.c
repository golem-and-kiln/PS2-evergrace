#include "common.h"
#include "equip/probe_entity_mesh.h"

static s32 eg_equip_w11_point_in_poly_zy(
    const EgEquipW11Vec4 *verts,
    const EgEquipW11MeshPrim *prim,
    const s32 *next_idx,
    s32 vert_count,
    const EgEquipW11Vec4 *hit_local,
    f32 norm_x
) {
    s32 edge_idx;

    for (edge_idx = vert_count - 1; edge_idx >= 0; edge_idx--) {
        const EgEquipW11Vec4 *curr = &verts[prim->vert_idx[edge_idx]];
        const EgEquipW11Vec4 *next = &verts[prim->vert_idx[next_idx[edge_idx]]];
        f32 dz_p = hit_local->z - curr->z;
        f32 dy_p = hit_local->y - curr->y;
        f32 dz_e = next->z - curr->z;
        f32 dy_e = next->y - curr->y;
        f32 cross = dy_e * dz_p - dz_e * dy_p;

        if (0.0f < cross && 0.0f < norm_x) {
            return 0;
        }
        if (cross < 0.0f && norm_x < 0.0f) {
            return 0;
        }
    }

    return 1;
}

static s32 eg_equip_w11_point_in_poly_xz(
    const EgEquipW11Vec4 *verts,
    const EgEquipW11MeshPrim *prim,
    const s32 *next_idx,
    s32 vert_count,
    const EgEquipW11Vec4 *hit_local,
    f32 norm_y
) {
    s32 edge_idx;

    for (edge_idx = vert_count - 1; edge_idx >= 0; edge_idx--) {
        const EgEquipW11Vec4 *curr = &verts[prim->vert_idx[edge_idx]];
        const EgEquipW11Vec4 *next = &verts[prim->vert_idx[next_idx[edge_idx]]];
        f32 dx_p = hit_local->x - curr->x;
        f32 dz_p = hit_local->z - curr->z;
        f32 dx_e = next->x - curr->x;
        f32 dz_e = next->z - curr->z;
        f32 cross = dz_e * dx_p - dx_e * dz_p;

        if (0.0f < cross && 0.0f < norm_y) {
            return 0;
        }
        if (cross < 0.0f && norm_y < 0.0f) {
            return 0;
        }
    }

    return 1;
}

static s32 eg_equip_w11_point_in_poly_yx(
    const EgEquipW11Vec4 *verts,
    const EgEquipW11MeshPrim *prim,
    const s32 *next_idx,
    s32 vert_count,
    const EgEquipW11Vec4 *hit_local,
    f32 norm_z
) {
    s32 edge_idx;

    for (edge_idx = vert_count - 1; edge_idx >= 0; edge_idx--) {
        const EgEquipW11Vec4 *curr = &verts[prim->vert_idx[edge_idx]];
        const EgEquipW11Vec4 *next = &verts[prim->vert_idx[next_idx[edge_idx]]];
        f32 dy_p = hit_local->y - curr->y;
        f32 dx_p = hit_local->x - curr->x;
        f32 dy_e = next->y - curr->y;
        f32 dx_e = next->x - curr->x;
        f32 cross = dx_e * dy_p - dy_e * dx_p;

        if (0.0f < cross && 0.0f < norm_z) {
            return 0;
        }
        if (cross < 0.0f && norm_z < 0.0f) {
            return 0;
        }
    }

    return 1;
}

static s32 eg_equip_w11_point_in_poly_dominant(
    const EgEquipW11Vec4 *verts,
    const EgEquipW11MeshPrim *prim,
    const s32 *next_idx,
    s32 vert_count,
    const EgEquipW11Vec4 *hit_local,
    const EgEquipW11Vec4 *norm
) {
    f32 abs_nx = eg_equip_w11_abs_f32(norm->x);
    f32 abs_ny = eg_equip_w11_abs_f32(norm->y);
    f32 abs_nz = eg_equip_w11_abs_f32(norm->z);

    if (abs_ny < abs_nx && abs_nz < abs_nx) {
        return eg_equip_w11_point_in_poly_zy(verts, prim, next_idx, vert_count, hit_local, norm->x);
    }
    if (abs_nz < abs_ny) {
        return eg_equip_w11_point_in_poly_xz(verts, prim, next_idx, vert_count, hit_local, norm->y);
    }
    return eg_equip_w11_point_in_poly_yx(verts, prim, next_idx, vert_count, hit_local, norm->z);
}

static void eg_equip_w11_probe_prim(
    EgEquipW11Actor *entity,
    const EgEquipW11Vec4 *origin_pos,
    EgEquipW11Vec4 *ray_delta,
    const EgEquipW11Vec4 *rel_pos,
    const EgEquipW11Vec4 *rel_end,
    const EgEquipW11Matrix4 *rot_mat,
    const EgEquipW11Vec4 *verts,
    const EgEquipW11Vec4 *norm,
    const EgEquipW11MeshPrim *prim,
    const s32 *next_idx,
    s32 vert_count,
    f32 fov_limit
) {
    const EgEquipW11Vec4 *v0 = &verts[prim->vert_idx[0]];
    f32 d_start = (rel_pos->x - v0->x) * norm->x
                + (rel_pos->y - v0->y) * norm->y
                + (rel_pos->z - v0->z) * norm->z;
    f32 seg_x;
    f32 seg_y;
    f32 seg_z;
    f32 denom;
    f32 scale_t;
    EgEquipW11Vec4 hit_local;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist_sq;
    s32 hit_idx;

    if (d_start < 0.0f) {
        return;
    }

    seg_x = rel_end->x - rel_pos->x;
    seg_y = rel_end->y - rel_pos->y;
    seg_z = rel_end->z - rel_pos->z;
    denom = norm->x * seg_x + norm->y * seg_y + norm->z * seg_z;
    if (denom == 0.0f) {
        return;
    }

    scale_t = -d_start;
    hit_local.x = (scale_t * seg_x) / denom + rel_pos->x;
    hit_local.y = (scale_t * seg_y) / denom + rel_pos->y;
    hit_local.z = (scale_t * seg_z) / denom + rel_pos->z;
    hit_local.w = 0.0f;

    if (!eg_equip_w11_point_in_poly_dominant(verts, prim, next_idx, vert_count, &hit_local, norm)) {
        return;
    }

    if (hit_local.x == rel_pos->x && hit_local.z == rel_pos->z) {
        if (rel_pos->y <= hit_local.y && rel_end->y <= hit_local.y) {
            return;
        }
        if (hit_local.y <= rel_pos->y && hit_local.y <= rel_end->y) {
            return;
        }
    } else {
        f32 hit_yaw = atan2f(hit_local.x - rel_pos->x, hit_local.z - rel_pos->z);
        f32 yaw_diff = EgUtil_AngleAbsDiff(origin_pos->w, entity->rot.y + hit_yaw);
        if (fov_limit <= yaw_diff) {
            return;
        }
    }

    dx = rel_pos->x - hit_local.x;
    dy = rel_pos->y - hit_local.y;
    dz = rel_pos->z - hit_local.z;
    dist_sq = dx * dx + dy * dy + dz * dz;
    if (ray_delta->w <= dist_sq) {
        return;
    }

    ray_delta->w = dist_sq;
    hit_idx = g_egequip_w9_probe_hits.hit_count;
    g_egequip_w9_probe_hits.hit_pos[hit_idx].w = sqrtf(dist_sq);

    if (entity->rot.y != 0.0f) {
        g_egequip_w9_probe_hits.hit_normal[hit_idx] = eg_equip_w11_mat_mul_vec4(rot_mat, *norm);
    } else {
        g_egequip_w9_probe_hits.hit_normal[hit_idx] = *norm;
    }

    g_egequip_w9_probe_hits.hit_actor[hit_idx] = entity;
    g_egequip_w9_probe_hits.hit_pos[hit_idx].x = hit_local.x + entity->pos.x;
    g_egequip_w9_probe_hits.hit_pos[hit_idx].y = hit_local.y + entity->pos.y;
    g_egequip_w9_probe_hits.hit_pos[hit_idx].z = hit_local.z + entity->pos.z;
    g_egequip_w9_probe_hits.hit_prim_header[hit_idx] = eg_equip_w11_prim_header_u32(prim);
    g_egequip_w9_probe_hits.hit_count = hit_idx + 1;
}

s32 EgEquip_ProbeEntityMesh(
    EgEquipW11Actor *entity,
    const EgEquipW11Vec4 *origin_pos,
    EgEquipW11Vec4 *ray_delta,
    EgEquipW11Vec4 *rel_pos
) {
    s32 tri_next[3];
    s32 quad_next[4];
    EgEquipW11Matrix4 rot_mat;
    EgEquipW11Vec4 rel_end;
    const EgEquipW11MeshHeader *mesh;
    const EgEquipW11Vec4 *verts;
    const EgEquipW11Vec4 *normals;
    const EgEquipW11MeshPrim *prim;
    u32 tri_rem;
    u32 quad_rem;

    tri_next[0] = 1;
    tri_next[1] = 2;
    tri_next[2] = 0;
    quad_next[0] = g_egequip_w8_hit_quad_next[0];
    quad_next[1] = g_egequip_w8_hit_quad_next[1];
    quad_next[2] = g_egequip_w8_hit_quad_next[2];
    quad_next[3] = g_egequip_w8_hit_quad_next[3];

    rel_end = eg_equip_w11_vec_add_xyz(*rel_pos, *ray_delta);

    if (entity->rot.y != 0.0f) {
        f32 inv_angle = EgUtil_WrapAngle(-entity->rot.y);
        f32 fwd_angle;

        sceVu0RotMatrixY(&rot_mat, &g_egfield_identity_matrix, inv_angle);
        *rel_pos = eg_equip_w11_mat_mul_vec3(&rot_mat, *rel_pos);
        rel_end = eg_equip_w11_mat_mul_vec3(&rot_mat, rel_end);

        fwd_angle = EgUtil_WrapAngle(entity->rot.y);
        sceVu0RotMatrixY(&rot_mat, &g_egfield_identity_matrix, fwd_angle);
    }

    EgField_ScaleMeshToScratchpad(entity->rig, &entity->scale);

    mesh = entity->rig->mesh;
    verts = g_egfield_active_vertex_ptr;
    normals = eg_equip_w11_mesh_normals(mesh);
    prim = mesh->prims;
    tri_rem = mesh->tri_count;
    quad_rem = mesh->quad_count;

    while (tri_rem > 0U) {
        tri_rem--;
        if ((prim->flag_a != 0U || prim->flag_b != 0U)
            && (prim->flag_a == 0xFFU || prim->flag_b == 0xFFU)
            && prim->flag_c != 0xFFU) {
            eg_equip_w11_probe_prim(
                entity,
                origin_pos,
                ray_delta,
                rel_pos,
                &rel_end,
                &rot_mat,
                verts,
                &normals[prim->normal_idx],
                prim,
                tri_next,
                3,
                g_egequip_w11_probe_fov_limit_tri
            );
        }
        prim++;
    }

    while (quad_rem > 0U) {
        quad_rem--;
        if ((prim->flag_a != 0U || prim->flag_b != 0U)
            && !(prim->flag_a == 0xFFU && prim->flag_b == 0xFFU)
            && (prim->flag_a == 0xFFU || prim->flag_b == 0xFFU)
            && prim->flag_c != 0xFFU) {
            eg_equip_w11_probe_prim(
                entity,
                origin_pos,
                ray_delta,
                rel_pos,
                &rel_end,
                &rot_mat,
                verts,
                &normals[prim->normal_idx],
                prim,
                quad_next,
                4,
                g_egequip_w11_probe_fov_limit_quad
            );
        }
        prim++;
    }

    return 0;
}

static s32 eg_equip_w11_finish_mode_6(EgEquipW11ActionState *action) {
    u8 slot = action->attach_slot_b6;
    f32 min_range = action->windows_80[slot].min_time;

    if (min_range < action->target_geom_0c.dist_3d_10) {
        action->move_dir_b7 = 1;
        action->move_dist_bc = action->target_geom_0c.dist_3d_10 - min_range;
        return 1;
    }

    action->move_dist_bc = 0.0f;
    action->move_dir_b7 = 0;
    return 1;
}

static s32 eg_equip_w11_fallback_engage(EgEquipW11Actor *actor, EgEquipW11ActionState *action, s32 mode) {
    EgEquipW11ActorDescriptor *desc;
    s32 attach_id;

    if (mode == 0) {
        return 0;
    }

    if (!(action->target_geom_0c.dist_xz_0c < 2000.0f)) {
        return 0;
    }

    if (!(EgUtil_AngleAbsDiff(action->target_geom_0c.yaw_08, actor->rot.y) < g_egequip_w11_engage_angle_limit)) {
        return 0;
    }

    action->mode_08 = 6U;
    desc = actor->rig->descriptor;
    action->attach_slot_b6 = (u8)desc->attach_slot_6e;
    if (desc->attach_slot_6e == -1) {
        action->attach_slot_b6 = 0U;
    }

    attach_id = (s32)actor->rig->descriptor->phases_80[action->attach_slot_b6].attach_id_01 + 7;
    EgCore_TriggerEntityAttachment(actor, attach_id);
    return eg_equip_w11_finish_mode_6(action);
}

static s32 eg_equip_w11_handle_mode_2(EgEquipW11Actor *actor, EgEquipW11ActionState *action, s32 mode) {
    EgEquipW11Vec4 probe_angles;
    EgEquipW11Vec4 hit_pos_1;
    EgEquipW11Vec4 hit_pos_2;
    s32 hit1;
    s32 hit2;
    s32 sum_hits;

    hit_pos_1.x = 0.0f;
    hit_pos_1.y = 0.0f;
    hit_pos_1.z = 0.0f;
    hit_pos_1.w = 0.0f;
    hit_pos_2.x = 0.0f;
    hit_pos_2.y = 0.0f;
    hit_pos_2.z = 0.0f;
    hit_pos_2.w = 0.0f;

    probe_angles.x = 0.0f;
    probe_angles.z = 0.0f;
    probe_angles.y = EgUtil_WrapAngle(actor->rot.y + g_egequip_w11_evade_probe_yaw_offset);
    hit1 = (s16)EgEquip_ProbeSegmentAgainstWorld(&actor->pos, &probe_angles, &hit_pos_1, 2000.0f);

    probe_angles.y = EgUtil_WrapAngle(actor->rot.y - g_egequip_w11_evade_probe_yaw_offset);
    hit2 = EgEquip_ProbeSegmentAgainstWorld(&actor->pos, &probe_angles, &hit_pos_2, 2000.0f);

    sum_hits = (s16)(hit1 + hit2);
    if (sum_hits == 1) {
        action->move_dist_bc = hit_pos_2.w;
        action->move_speed_b8 = 1.0f;
    } else if (sum_hits == 0) {
        action->move_dist_bc = 2000.0f;
        action->move_speed_b8 = (f32)(1 - ((rand() & 1) << 1));
    } else if (sum_hits == 2) {
        action->move_dist_bc = hit_pos_1.w;
        action->move_speed_b8 = -1.0f;
    } else {
        return eg_equip_w11_fallback_engage(actor, action, mode);
    }

    action->status_09 = (action->move_speed_b8 == -1.0f) ? 2U : 3U;
    action->move_dir_b7 = 0;
    return 1;
}

static s32 eg_equip_w11_handle_mode_3(EgEquipW11Actor *actor, EgEquipW11ActionState *action, s32 mode) {
    EgEquipW11Vec4 probe_angles;
    EgEquipW11Vec4 hit_pos_1;
    EgEquipW11Vec4 hit_pos_2;
    f32 dx;
    f32 dz;
    f32 probe_dist;
    s32 hit1;
    s32 hit2;
    s32 sum_hits;

    hit_pos_1.x = 0.0f;
    hit_pos_1.y = 0.0f;
    hit_pos_1.z = 0.0f;
    hit_pos_1.w = 0.0f;
    hit_pos_2.x = 0.0f;
    hit_pos_2.y = 0.0f;
    hit_pos_2.z = 0.0f;
    hit_pos_2.w = 0.0f;

    dx = g_egfield_spawn_pos.pos.x
       + CRT__cosf(g_egfield_spawn_pos.rot.y) * g_egequip_w11_flank_lateral_offset
       - actor->pos.x;
    dz = g_egfield_spawn_pos.pos.z
       - sinf(g_egfield_spawn_pos.rot.y) * g_egequip_w11_flank_lateral_offset
       - actor->pos.z;

    probe_angles.x = 0.0f;
    probe_angles.y = atan2f(dx, dz);
    probe_angles.z = 0.0f;
    probe_angles.w = 0.0f;
    probe_dist = action->target_geom_0c.dist_xz_0c + g_egequip_w11_flank_probe_dist_bias;
    hit1 = (s16)EgEquip_ProbeSegmentAgainstWorld(&actor->pos, &probe_angles, &hit_pos_1, probe_dist);

    dx = g_egfield_spawn_pos.pos.x
       - CRT__cosf(g_egfield_spawn_pos.rot.y) * g_egequip_w11_flank_lateral_offset
       - actor->pos.x;
    dz = g_egfield_spawn_pos.pos.z
       + sinf(g_egfield_spawn_pos.rot.y) * g_egequip_w11_flank_lateral_offset
       - actor->pos.z;

    probe_angles.y = atan2f(dx, dz);
    probe_dist = action->target_geom_0c.dist_xz_0c + g_egequip_w11_flank_probe_dist_bias;
    hit2 = EgEquip_ProbeSegmentAgainstWorld(&actor->pos, &probe_angles, &hit_pos_2, probe_dist);

    sum_hits = (s16)(hit1 + hit2);
    if (sum_hits == 1) {
        action->move_dist_bc = hit_pos_2.w;
        action->move_speed_b8 = 1.0f;
    } else if (sum_hits == 0) {
        action->move_speed_b8 = (f32)(1 - ((rand() & 1) << 1));
        action->move_dist_bc = action->target_geom_0c.dist_xz_0c + g_egequip_w11_flank_probe_dist_bias;
    } else if (sum_hits == 2) {
        action->move_dist_bc = hit_pos_1.w;
        action->move_speed_b8 = -1.0f;
    } else {
        return eg_equip_w11_fallback_engage(actor, action, mode);
    }

    action->move_dir_b7 = 0;
    return 1;
}

static s32 eg_equip_w11_handle_mode_7(EgEquipW11Actor *actor, EgEquipW11ActionState *action) {
    u16 idx = actor->rig->descriptor->attach_idx_f4;
    f32 max_range = action->windows_80[idx].max_time;
    EgEquipW11Vec4 hit_pos;

    hit_pos.x = 0.0f;
    hit_pos.y = 0.0f;
    hit_pos.z = 0.0f;
    hit_pos.w = 0.0f;

    if (action->target_geom_0c.dist_3d_10 < max_range) {
        EgEquipW11Vec4 probe_angles;
        f32 move_dist = max_range - action->target_geom_0c.dist_3d_10;

        action->move_dir_b7 = -1;
        action->move_dist_bc = move_dist;

        probe_angles.x = 0.0f;
        probe_angles.z = 0.0f;
        probe_angles.y = EgUtil_WrapAngle(actor->rot.y + g_egequip_w11_retreat_yaw_offset);
        probe_angles.w = 0.0f;

        if (EgEquip_ProbeSegmentAgainstWorld(&actor->pos, &probe_angles, &hit_pos, move_dist) != 0) {
            action->move_dist_bc = hit_pos.w;
        }
        return 1;
    }

    {
        u16 min_idx = actor->rig->descriptor->attach_idx_f4;
        f32 min_range = action->windows_80[min_idx].min_time;

        if (min_range < action->target_geom_0c.dist_3d_10) {
            f32 move_dist = action->target_geom_0c.dist_3d_10 - min_range;

            action->move_dir_b7 = 1;
            action->move_dist_bc = move_dist;
            if (EgEquip_ProbeSegmentAgainstWorld(&actor->pos, &actor->rot, &hit_pos, move_dist) != 0) {
                action->move_dist_bc = hit_pos.w;
            }
            return 1;
        }
    }

    action->move_dist_bc = 0.0f;
    action->move_dir_b7 = 0;
    return 1;
}

s32 EgEquip_SetupActionMoveProbe(EgEquipW11Actor *actor, EgEquipW11ActionState *action, s32 mode) {
    switch (action->mode_08) {
        case 2U:
            return eg_equip_w11_handle_mode_2(actor, action, mode);

        case 3U:
            return eg_equip_w11_handle_mode_3(actor, action, mode);

        case 4U:
        case 5U:
            return 1;

        case 6U:
            return eg_equip_w11_finish_mode_6(action);

        case 7U:
            return eg_equip_w11_handle_mode_7(actor, action);

        case 8U:
            action->move_speed_b8 = actor->rot.y;
            action->move_angle_c0 = 384.0f;
            return 1;

        default:
            return 1;
    }
}
