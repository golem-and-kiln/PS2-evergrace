#include "equip/test_sphere_segment.h"

static void eg_equip_w8_record_push_impulse(
    const EgEquipW8Actor *target_actor,
    const EgEquipW8Actor *wall_actor,
    const EgEquipW8Vec4 *probe_pos,
    const EgEquipW8Matrix4 *rot_mat,
    u8 tag,
    f32 hit_x,
    f32 hit_y,
    f32 hit_z,
    f32 dist_sq
) {
    EgEquipW8Vec4 hit_pos;
    f32 dist;
    f32 world_x;
    f32 world_z;
    u8 idx;

    hit_pos.x = hit_x;
    hit_pos.y = hit_y;
    hit_pos.z = hit_z;
    hit_pos.w = 0.0f;

    if (g_egfield_push_impulses.count_00 < EGEQUIP_W8_PUSH_CAP) {
        dist = sqrtf(dist_sq);
        idx = g_egfield_push_impulses.count_00;
        g_egfield_push_impulses.push_dist[idx] = g_egfield_push_radius_x - dist;
    }

    if (wall_actor->angle != 0.0f) {
        hit_pos = eg_equip_w8_mat_mul_vec3(rot_mat, hit_pos);
        FlushCache(0);
    }

    world_x = hit_pos.x + wall_actor->pos.x;
    world_z = hit_pos.z + wall_actor->pos.z;
    idx = g_egfield_push_impulses.count_00;
    g_egfield_push_impulses.push_angle[idx] = atan2f(target_actor->pos.x - world_x, target_actor->pos.z - world_z);
    g_egfield_push_impulses.push_tag[idx] = tag;
    g_egfield_push_impulses.count_00 = (u8)(idx + 1U);
    (void)probe_pos;
}

static s32 eg_equip_w8_push_face_in_poly_yz(
    const EgEquipW8Vec4 *verts,
    const EgEquipW8MeshPrim *prim,
    const s32 *next_idx,
    s32 vert_count,
    f32 probe_y,
    f32 hit_z,
    f32 norm_x
) {
    s32 edge_idx;

    for (edge_idx = vert_count - 1; edge_idx >= 0; edge_idx--) {
        const EgEquipW8Vec4 *curr = &verts[prim->vert_idx[edge_idx]];
        const EgEquipW8Vec4 *next = &verts[prim->vert_idx[next_idx[edge_idx]]];
        f32 dy_p = probe_y - curr->y;
        f32 dz_p = hit_z - curr->z;
        f32 dy_e = next->y - curr->y;
        f32 dz_e = next->z - curr->z;
        f32 cross = dz_e * dy_p - dy_e * dz_p;

        if (cross > 0.0f) {
            if (norm_x > 0.0f) {
                return 0;
            }
        } else if (cross < 0.0f) {
            if (norm_x < 0.0f) {
                return 0;
            }
        }
    }

    return 1;
}

static s32 eg_equip_w8_push_face_in_poly_xy(
    const EgEquipW8Vec4 *verts,
    const EgEquipW8MeshPrim *prim,
    const s32 *next_idx,
    s32 vert_count,
    f32 hit_x,
    f32 probe_y,
    f32 norm_z
) {
    s32 edge_idx;

    for (edge_idx = vert_count - 1; edge_idx >= 0; edge_idx--) {
        const EgEquipW8Vec4 *curr = &verts[prim->vert_idx[edge_idx]];
        const EgEquipW8Vec4 *next = &verts[prim->vert_idx[next_idx[edge_idx]]];
        f32 dx_p = hit_x - curr->x;
        f32 dy_p = probe_y - curr->y;
        f32 dx_e = next->x - curr->x;
        f32 dy_e = next->y - curr->y;
        f32 cross = dy_e * dx_p - dx_e * dy_p;

        if (cross > 0.0f) {
            if (norm_z > 0.0f) {
                return 0;
            }
        } else if (cross < 0.0f) {
            if (norm_z < 0.0f) {
                return 0;
            }
        }
    }

    return 1;
}

static void eg_equip_w8_collect_prim_push(
    const EgEquipW8Actor *target_actor,
    const EgEquipW8Actor *wall_actor,
    EgEquipW8Vec4 *probe_pos,
    const EgEquipW8Matrix4 *rot_mat,
    const EgEquipW8Vec4 *verts,
    const EgEquipW8Vec4 *norm,
    const EgEquipW8MeshPrim *prim,
    const s32 *next_idx,
    s32 vert_count,
    f32 y_min,
    f32 y_max,
    f32 min_y_init,
    f32 max_y_init
) {
    const EgEquipW8Vec4 *v0 = &verts[prim->vert_idx[0]];
    f32 min_y = min_y_init;
    f32 max_y = max_y_init;
    f32 y_samples[2];
    s32 vert_idx;
    s32 sample_idx;

    if (norm->y == 0.0f) {
        f32 dist_xz = (probe_pos->x - v0->x) * norm->x + (probe_pos->z - v0->z) * norm->z;
        f32 abs_dist_xz;

        if (dist_xz < 0.0f) {
            return;
        }
        abs_dist_xz = (dist_xz > 0.0f) ? dist_xz : -dist_xz;
        if (abs_dist_xz > g_egfield_push_radius_z) {
            return;
        }
    }

    for (vert_idx = vert_count - 1; vert_idx >= 0; vert_idx--) {
        f32 vy = verts[prim->vert_idx[vert_idx]].y;
        if (vy < min_y) {
            min_y = vy;
        }
        if (vy > max_y) {
            max_y = vy;
        }
    }

    if (max_y <= y_min || y_max <= min_y) {
        return;
    }

    y_samples[0] = (y_min < min_y) ? min_y : y_min;
    y_samples[1] = (max_y < y_max) ? max_y : y_max;

    for (sample_idx = 1; sample_idx >= 0; sample_idx--) {
        f32 probe_y = y_samples[sample_idx];
        f32 num;
        f32 den;
        f32 hit_x;
        f32 hit_z;
        f32 abs_nx;
        s32 use_yz;
        s32 in_face;
        s32 edge_idx;
        s32 stop_prim = 0;

        probe_pos->y = probe_y;

        if (norm->y != 0.0f) {
            f32 dot = (probe_pos->x - v0->x) * norm->x
                    + (probe_y - v0->y) * norm->y
                    + (probe_pos->z - v0->z) * norm->z;
            f32 abs_dot;

            if (dot < 0.0f) {
                continue;
            }
            abs_dot = (dot > 0.0f) ? dot : -dot;
            if (abs_dot > g_egfield_push_radius_z) {
                continue;
            }
        }

        num = norm->x * (probe_pos->x - v0->x)
            + norm->y * (probe_pos->y - v0->y)
            + norm->z * (probe_pos->z - v0->z);
        den = norm->x * norm->x + norm->z * norm->z;
        if (den == 0.0f) {
            continue;
        }

        hit_x = ((-num) * norm->x) / den + probe_pos->x;
        hit_z = ((-num) * norm->z) / den + probe_pos->z;

        abs_nx = (norm->x > 0.0f) ? norm->x : -norm->x;
        if (norm->z > 0.0f) {
            use_yz = (norm->z < abs_nx);
        } else {
            use_yz = ((-norm->z) < abs_nx);
        }

        if (use_yz) {
            in_face = eg_equip_w8_push_face_in_poly_yz(verts, prim, next_idx, vert_count, probe_y, hit_z, norm->x);
        } else {
            in_face = eg_equip_w8_push_face_in_poly_xy(verts, prim, next_idx, vert_count, hit_x, probe_y, norm->z);
        }

        if (in_face) {
            f32 dx = probe_pos->x - hit_x;
            f32 dz = probe_pos->z - hit_z;
            f32 dist_sq = dx * dx + dz * dz;

            if (dist_sq <= g_egfield_push_radius_sq) {
                if (g_egfield_push_impulses.count_00 >= EGEQUIP_W8_PUSH_CAP) {
                    return;
                }
                eg_equip_w8_record_push_impulse(
                    target_actor,
                    wall_actor,
                    probe_pos,
                    rot_mat,
                    prim->reserved_02,
                    hit_x,
                    0.0f,
                    hit_z,
                    dist_sq
                );
                if (norm->y == 0.0f) {
                    return;
                }
            }
        }

        for (edge_idx = vert_count - 1; edge_idx >= 0; edge_idx--) {
            const EgEquipW8Vec4 *va = &verts[prim->vert_idx[edge_idx]];
            const EgEquipW8Vec4 *vb = &verts[prim->vert_idx[next_idx[edge_idx]]];
            f32 dy_ab = vb->y - va->y;
            f32 cur_y;
            f32 edge_x;
            f32 edge_z;
            f32 dx;
            f32 dz;
            f32 dist_sq;

            if (dy_ab == 0.0f) {
                continue;
            }

            cur_y = probe_pos->y;
            if (cur_y < va->y) {
                if (cur_y < vb->y) {
                    continue;
                }
            } else if (va->y < cur_y) {
                if (vb->y < cur_y) {
                    continue;
                }
            }

            edge_x = ((vb->x - va->x) * (cur_y - va->y)) / dy_ab + va->x;
            edge_z = ((vb->z - va->z) * (cur_y - va->y)) / dy_ab + va->z;
            dx = probe_pos->x - edge_x;
            dz = probe_pos->z - edge_z;
            dist_sq = dx * dx + dz * dz;

            if (dist_sq <= g_egfield_push_radius_sq) {
                if (g_egfield_push_impulses.count_00 >= EGEQUIP_W8_PUSH_CAP) {
                    return;
                }
                eg_equip_w8_record_push_impulse(
                    target_actor,
                    wall_actor,
                    probe_pos,
                    rot_mat,
                    prim->reserved_02,
                    edge_x,
                    0.0f,
                    edge_z,
                    dist_sq
                );
                if (norm->y == 0.0f) {
                    stop_prim = 1;
                    break;
                }
            }
        }

        if (stop_prim) {
            return;
        }
    }
}

void EgEquip_CollectWallPushImpulses(
    EgEquipW8Actor *target_actor,
    EgEquipW8Actor *wall_actor,
    EgEquipW8Vec4 *probe_pos,
    f32 actor_height
) {
    s32 tri_next[3];
    s32 quad_next[4];
    EgEquipW8Matrix4 rot_mat;
    const EgEquipW8MeshHeader *mesh;
    const EgEquipW8Vec4 *normals;
    const EgEquipW8Vec4 *verts;
    const EgEquipW8MeshPrim *prim;
    f32 y_min;
    f32 y_max;
    u32 tri_rem;
    u32 quad_rem;

    tri_next[0] = g_egequip_w8_push_tri_next[0];
    tri_next[1] = g_egequip_w8_push_tri_next[1];
    tri_next[2] = g_egequip_w8_push_tri_next[2];
    quad_next[0] = g_egequip_w8_push_quad_next[0];
    quad_next[1] = g_egequip_w8_push_quad_next[1];
    quad_next[2] = g_egequip_w8_push_quad_next[2];
    quad_next[3] = g_egequip_w8_push_quad_next[3];

    if (wall_actor->angle != 0.0f) {
        f32 inv_angle = EgUtil_WrapAngle(-wall_actor->angle);
        f32 fwd_angle;

        sceVu0RotMatrixY(&rot_mat, &g_egfield_identity_matrix, inv_angle);
        *probe_pos = eg_equip_w8_mat_mul_vec3(&rot_mat, *probe_pos);
        fwd_angle = EgUtil_WrapAngle(wall_actor->angle);
        sceVu0RotMatrixY(&rot_mat, &g_egfield_identity_matrix, fwd_angle);
    }

    y_min = probe_pos->y - actor_height;
    y_max = probe_pos->y - g_egequip_w8_push_y_offset;

    EgField_ScaleMeshToScratchpad(
        eg_equip_w8_rig_to_mesh_host(wall_actor->rig),
        eg_equip_w8_vec4_to_field_vec4(&wall_actor->scale)
    );

    mesh = wall_actor->rig->mesh;
    verts = g_egfield_active_vertex_ptr;
    normals = eg_equip_w8_mesh_normals(mesh);
    prim = mesh->prims;
    tri_rem = mesh->tri_count;
    quad_rem = mesh->quad_count;

    while (tri_rem > 0U) {
        tri_rem--;
        if (prim->flag_a == 0xFFU
            && (prim->reserved_02 != 0xFFU || target_actor->faction_kind_141 == 3U)) {
            eg_equip_w8_collect_prim_push(
                target_actor,
                wall_actor,
                probe_pos,
                &rot_mat,
                verts,
                &normals[prim->normal_idx],
                prim,
                tri_next,
                3,
                y_min,
                y_max,
                g_egequip_w8_push_tri_min_y_init,
                g_egequip_w8_push_tri_max_y_init
            );
        }
        prim++;
    }

    while (quad_rem > 0U) {
        quad_rem--;
        if (prim->flag_a == 0xFFU
            && prim->flag_b != 0xFFU
            && (prim->reserved_02 != 0xFFU || target_actor->faction_kind_141 == 3U)) {
            eg_equip_w8_collect_prim_push(
                target_actor,
                wall_actor,
                probe_pos,
                &rot_mat,
                verts,
                &normals[prim->normal_idx],
                prim,
                quad_next,
                4,
                y_min,
                y_max,
                g_egequip_w8_push_quad_min_y_init,
                g_egequip_w8_push_quad_max_y_init
            );
        }
        prim++;
    }
}

static s32 eg_equip_w8_point_in_poly_dominant(
    const EgEquipW8Vec4 *verts,
    const EgEquipW8MeshPrim *prim,
    const s32 *next_idx,
    s32 vert_count,
    const EgEquipW8Vec4 *hit_pos,
    const EgEquipW8Vec4 *norm
) {
    f32 abs_nx = (norm->x > 0.0f) ? norm->x : -norm->x;
    f32 abs_ny = (norm->y > 0.0f) ? norm->y : -norm->y;
    f32 abs_nz = (norm->z > 0.0f) ? norm->z : -norm->z;
    s32 use_yz = 0;
    s32 use_xz = 0;
    s32 edge_idx;

    if (norm->y > 0.0f ? (norm->y < abs_nx) : (abs_ny < abs_nx)) {
        if (norm->z > 0.0f ? (norm->z < abs_nx) : (abs_nz < abs_nx)) {
            use_yz = 1;
        }
    } else {
        f32 cmp_ny = (norm->y > 0.0f) ? norm->y : abs_ny;
        if (norm->z > 0.0f ? (norm->z < cmp_ny) : (abs_nz < cmp_ny)) {
            use_xz = 1;
        }
    }

    if (use_yz) {
        for (edge_idx = vert_count - 1; edge_idx >= 0; edge_idx--) {
            const EgEquipW8Vec4 *va = &verts[prim->vert_idx[edge_idx]];
            const EgEquipW8Vec4 *vb = &verts[prim->vert_idx[next_idx[edge_idx]]];
            f32 cross = (vb->z - va->z) * (hit_pos->y - va->y) - (vb->y - va->y) * (hit_pos->z - va->z);

            if (cross > 0.0f) {
                if (norm->x > 0.0f) {
                    return 0;
                }
            } else if (cross < 0.0f) {
                if (norm->x < 0.0f) {
                    return 0;
                }
            }
        }
    } else if (use_xz) {
        for (edge_idx = vert_count - 1; edge_idx >= 0; edge_idx--) {
            const EgEquipW8Vec4 *va = &verts[prim->vert_idx[edge_idx]];
            const EgEquipW8Vec4 *vb = &verts[prim->vert_idx[next_idx[edge_idx]]];
            f32 cross = (vb->x - va->x) * (hit_pos->z - va->z) - (vb->z - va->z) * (hit_pos->x - va->x);

            if (cross > 0.0f) {
                if (norm->y > 0.0f) {
                    return 0;
                }
            } else if (cross < 0.0f) {
                if (norm->y < 0.0f) {
                    return 0;
                }
            }
        }
    } else {
        for (edge_idx = vert_count - 1; edge_idx >= 0; edge_idx--) {
            const EgEquipW8Vec4 *va = &verts[prim->vert_idx[edge_idx]];
            const EgEquipW8Vec4 *vb = &verts[prim->vert_idx[next_idx[edge_idx]]];
            f32 cross = (vb->y - va->y) * (hit_pos->x - va->x) - (vb->x - va->x) * (hit_pos->y - va->y);

            if (cross > 0.0f) {
                if (norm->z > 0.0f) {
                    return 0;
                }
            } else if (cross < 0.0f) {
                if (norm->z < 0.0f) {
                    return 0;
                }
            }
        }
    }

    return 1;
}

static s32 eg_equip_w8_test_sphere_prim(
    const EgEquipW8Vec4 *rel_end,
    const EgEquipW8Vec4 *rel_start,
    const EgEquipW8Vec4 *verts,
    const EgEquipW8Vec4 *norm,
    const EgEquipW8MeshPrim *prim,
    const s32 *next_idx,
    s32 vert_count,
    f32 radius,
    s32 skip_straddle_on_ff,
    EgEquipW8Vec4 *out_hit_local
) {
    const EgEquipW8Vec4 *v0 = &verts[prim->vert_idx[0]];
    f32 dot_end = (rel_end->x - v0->x) * norm->x
                + (rel_end->y - v0->y) * norm->y
                + (rel_end->z - v0->z) * norm->z;
    EgEquipW8Vec4 hit_local;
    f32 t;

    if (skip_straddle_on_ff && prim->flag_b == 0xFFU) {
        f32 abs_dot = (dot_end > 0.0f) ? dot_end : -dot_end;
        if (abs_dot > radius) {
            return 0;
        }
    } else {
        f32 abs_dot = (dot_end > 0.0f) ? dot_end : -dot_end;
        if (abs_dot > radius) {
            f32 dot_start = (rel_start->x - v0->x) * norm->x
                          + (rel_start->y - v0->y) * norm->y
                          + (rel_start->z - v0->z) * norm->z;
            if (dot_end > 0.0f || dot_start < 0.0f) {
                return 0;
            }
        }
    }

    t = -((rel_end->x - v0->x) * norm->x
        + (rel_end->y - v0->y) * norm->y
        + (rel_end->z - v0->z) * norm->z);

    hit_local.x = t * norm->x + rel_end->x;
    hit_local.y = t * norm->y + rel_end->y;
    hit_local.z = t * norm->z + rel_end->z;
    hit_local.w = 0.0f;

    if (!eg_equip_w8_point_in_poly_dominant(verts, prim, next_idx, vert_count, &hit_local, norm)) {
        return 0;
    }

    *out_hit_local = hit_local;
    return 1;
}

static s32 eg_equip_w8_test_sphere_segment_mesh(
    EgEquipW8Actor *actor,
    EgEquipW8Vec4 *rel_end,
    EgEquipW8Vec4 *rel_start,
    EgEquipW8Vec4 *out_hit,
    f32 radius,
    s32 exact_ff_only
) {
    s32 tri_next[3];
    s32 quad_next[4];
    EgEquipW8Matrix4 rot_mat;
    const EgEquipW8MeshHeader *mesh;
    const EgEquipW8Vec4 *verts;
    const EgEquipW8Vec4 *normals;
    const EgEquipW8MeshPrim *prim;
    EgEquipW8Vec4 hit_local;
    u32 tri_rem;
    u32 quad_rem;
    s32 hit = 0;

    tri_next[0] = g_egequip_w8_hit_tri_next[0];
    tri_next[1] = g_egequip_w8_hit_tri_next[1];
    tri_next[2] = g_egequip_w8_hit_tri_next[2];
    quad_next[0] = g_egequip_w8_hit_quad_next[0];
    quad_next[1] = g_egequip_w8_hit_quad_next[1];
    quad_next[2] = g_egequip_w8_hit_quad_next[2];
    quad_next[3] = g_egequip_w8_hit_quad_next[3];

    if (actor->angle != 0.0f) {
        f32 inv_angle = EgUtil_WrapAngle(-actor->angle);
        f32 fwd_angle;

        sceVu0RotMatrixY(&rot_mat, &g_egfield_identity_matrix, inv_angle);
        *rel_end = eg_equip_w8_mat_mul_vec4(&rot_mat, *rel_end);
        *rel_start = eg_equip_w8_mat_mul_vec4(&rot_mat, *rel_start);
        fwd_angle = EgUtil_WrapAngle(actor->angle);
        sceVu0RotMatrixY(&rot_mat, &g_egfield_identity_matrix, fwd_angle);
    }

    EgField_ScaleMeshToScratchpad(
        eg_equip_w8_rig_to_mesh_host(actor->rig),
        eg_equip_w8_vec4_to_field_vec4(&actor->scale)
    );

    mesh = actor->rig->mesh;
    verts = g_egfield_active_vertex_ptr;
    normals = eg_equip_w8_mesh_normals(mesh);
    prim = mesh->prims;
    tri_rem = mesh->tri_count;
    quad_rem = mesh->quad_count;

    while (tri_rem > 0U) {
        s32 valid;

        tri_rem--;
        if (exact_ff_only) {
            valid = (prim->flag_a == 0xFFU && prim->reserved_02 != 0xFFU);
        } else {
            valid = ((prim->flag_a != 0U || prim->flag_b != 0U) && prim->reserved_02 != 0xFFU);
        }

        if (valid) {
            hit = eg_equip_w8_test_sphere_prim(
                rel_end,
                rel_start,
                verts,
                &normals[prim->normal_idx],
                prim,
                tri_next,
                3,
                radius,
                !exact_ff_only,
                &hit_local
            );
            if (hit) {
                break;
            }
        }
        prim++;
    }

    if (!hit) {
        while (quad_rem > 0U) {
            s32 valid;

            quad_rem--;
            if (exact_ff_only) {
                valid = (prim->flag_a == 0xFFU && prim->flag_b != 0xFFU && prim->reserved_02 != 0xFFU);
            } else {
                valid = ((prim->flag_a != 0U || prim->flag_b != 0U)
                         && !(prim->flag_a == 0xFFU && prim->flag_b == 0xFFU)
                         && prim->reserved_02 != 0xFFU);
            }

            if (valid) {
                hit = eg_equip_w8_test_sphere_prim(
                    rel_end,
                    rel_start,
                    verts,
                    &normals[prim->normal_idx],
                    prim,
                    quad_next,
                    4,
                    radius,
                    !exact_ff_only,
                    &hit_local
                );
                if (hit) {
                    break;
                }
            }
            prim++;
        }
    }

    if (!hit) {
        return 0;
    }

    if (out_hit != NULL) {
        if (actor->angle != 0.0f) {
            *out_hit = eg_equip_w8_mat_mul_vec4(&rot_mat, hit_local);
        } else {
            hit_local = *out_hit;
        }
        *out_hit = eg_equip_w8_vec_add_xyz(hit_local, actor->pos);
    }

    return 1;
}

s32 EgEquip_TestSphereSegmentMeshA(
    EgEquipW8Actor *actor,
    EgEquipW8Vec4 *rel_end,
    EgEquipW8Vec4 *rel_start,
    EgEquipW8Vec4 *out_hit,
    f32 radius
) {
    return eg_equip_w8_test_sphere_segment_mesh(actor, rel_end, rel_start, out_hit, radius, 0);
}

s32 EgEquip_TestSphereSegmentMeshB(
    EgEquipW8Actor *actor,
    EgEquipW8Vec4 *rel_end,
    EgEquipW8Vec4 *rel_start,
    EgEquipW8Vec4 *out_hit,
    f32 radius
) {
    return eg_equip_w8_test_sphere_segment_mesh(actor, rel_end, rel_start, out_hit, radius, 1);
}

static s32 eg_equip_w8_trace_ray_prim(
    const EgEquipW8Actor *actor,
    const EgEquipW8Vec4 *ray_start,
    const EgEquipW8Vec4 *local_start,
    const EgEquipW8Vec4 *local_end,
    const EgEquipW8Vec4 *verts,
    const EgEquipW8Vec4 *norm,
    const EgEquipW8MeshPrim *prim,
    const s32 *next_idx,
    s32 vert_count,
    f32 fov_limit,
    f32 *best_dist_sq
) {
    const EgEquipW8Vec4 *v0 = &verts[prim->vert_idx[0]];
    f32 d_start = (local_start->x - v0->x) * norm->x
                + (local_start->y - v0->y) * norm->y
                + (local_start->z - v0->z) * norm->z;
    f32 d_end;
    f32 seg_x;
    f32 seg_y;
    f32 seg_z;
    f32 denom;
    f32 scale_t;
    EgEquipW8Vec4 hit_local;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist_sq;

    if (d_start < 0.0f) {
        return 0;
    }

    d_end = (local_end->x - v0->x) * norm->x
          + (local_end->y - v0->y) * norm->y
          + (local_end->z - v0->z) * norm->z;
    if (d_end > 0.0f) {
        return 0;
    }

    seg_x = local_end->x - local_start->x;
    seg_y = local_end->y - local_start->y;
    seg_z = local_end->z - local_start->z;
    denom = norm->x * seg_x + norm->y * seg_y + norm->z * seg_z;
    if (denom == 0.0f) {
        return 0;
    }

    scale_t = -d_start;
    hit_local.x = (scale_t * seg_x) / denom + local_start->x;
    hit_local.y = (scale_t * seg_y) / denom + local_start->y;
    hit_local.z = (scale_t * seg_z) / denom + local_start->z;
    hit_local.w = 0.0f;

    if (!eg_equip_w8_point_in_poly_dominant(verts, prim, next_idx, vert_count, &hit_local, norm)) {
        return 0;
    }

    if (hit_local.x == local_start->x && hit_local.z == local_start->z) {
        if (local_start->y <= hit_local.y) {
            if (local_end->y <= hit_local.y) {
                return 0;
            }
        } else if (hit_local.y <= local_end->y) {
            return 0;
        }
    } else {
        f32 hit_yaw = atan2f(hit_local.x - local_start->x, hit_local.z - local_start->z);
        f32 yaw_diff = EgUtil_AngleAbsDiff(ray_start->w, actor->angle + hit_yaw);
        if (yaw_diff >= fov_limit) {
            return 0;
        }
    }

    dx = local_start->x - hit_local.x;
    dy = local_start->y - hit_local.y;
    dz = local_start->z - hit_local.z;
    dist_sq = dx * dx + dy * dy + dz * dz;
    if (dist_sq >= *best_dist_sq) {
        return 0;
    }

    *best_dist_sq = dist_sq;
    return 1;
}

s32 EgEquip_TraceCameraRayAgainstActor(
    EgEquipW8Actor *actor,
    const EgEquipW8Vec4 *ray_start,
    const EgEquipW8Vec4 *ray_end,
    f32 *best_dist_sq,
    s32 flag_offset
) {
    s32 tri_next[3];
    s32 quad_next[4];
    EgEquipW8Matrix4 rot_mat;
    EgEquipW8Vec4 local_start;
    EgEquipW8Vec4 local_end;
    const EgEquipW8MeshHeader *mesh;
    const EgEquipW8Vec4 *verts;
    const EgEquipW8Vec4 *normals;
    const EgEquipW8MeshPrim *prim;
    u32 tri_rem;
    u32 quad_rem;
    s32 hit_found = 0;

    tri_next[0] = 1;
    tri_next[1] = 2;
    tri_next[2] = 0;
    quad_next[0] = g_egequip_w8_cam_quad_next[0];
    quad_next[1] = g_egequip_w8_cam_quad_next[1];
    quad_next[2] = g_egequip_w8_cam_quad_next[2];
    quad_next[3] = g_egequip_w8_cam_quad_next[3];

    local_start = eg_equip_w8_vec_sub_xyz(*ray_start, actor->pos);
    local_end = eg_equip_w8_vec_sub_xyz(*ray_end, actor->pos);

    if (actor->angle != 0.0f) {
        f32 inv_angle = EgUtil_WrapAngle(-actor->angle);
        sceVu0RotMatrixY(&rot_mat, &g_egfield_identity_matrix, inv_angle);
        local_start = eg_equip_w8_mat_mul_vec4(&rot_mat, local_start);
        local_end = eg_equip_w8_mat_mul_vec4(&rot_mat, local_end);
    }

    EgField_ScaleMeshToScratchpad(
        eg_equip_w8_rig_to_mesh_host(actor->rig),
        eg_equip_w8_vec4_to_field_vec4(&actor->scale)
    );

    mesh = actor->rig->mesh;
    verts = g_egfield_active_vertex_ptr;
    normals = eg_equip_w8_mesh_normals(mesh);
    prim = mesh->prims;
    tri_rem = mesh->tri_count;
    quad_rem = mesh->quad_count;

    while (tri_rem > 0U) {
        tri_rem--;
        if (eg_equip_w8_prim_flag_at(prim, flag_offset) != 0U && prim->reserved_02 != 0xFFU) {
            if (eg_equip_w8_trace_ray_prim(
                    actor,
                    ray_start,
                    &local_start,
                    &local_end,
                    verts,
                    &normals[prim->normal_idx],
                    prim,
                    tri_next,
                    3,
                    g_egequip_w8_cam_ray_fov_limit_tri,
                    best_dist_sq
                )) {
                hit_found = 1;
            }
        }
        prim++;
    }

    while (quad_rem > 0U) {
        quad_rem--;
        if (eg_equip_w8_prim_flag_at(prim, flag_offset) != 0U && prim->reserved_02 != 0xFFU) {
            if (eg_equip_w8_trace_ray_prim(
                    actor,
                    ray_start,
                    &local_start,
                    &local_end,
                    verts,
                    &normals[prim->normal_idx],
                    prim,
                    quad_next,
                    4,
                    g_egequip_w8_cam_ray_fov_limit_quad,
                    best_dist_sq
                )) {
                hit_found = 1;
            }
        }
        prim++;
    }

    return hit_found;
}

static s32 eg_equip_w8_bounds_reject_segment(
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    f32 start_x,
    f32 start_y,
    f32 start_z,
    f32 end_x,
    f32 end_y,
    f32 end_z,
    f32 delta_x,
    f32 delta_z,
    f32 radius_xz,
    f32 min_y,
    f32 max_y,
    f32 cam_dist
) {
    f32 bound_x;
    f32 bound_z;
    f32 y_hi;
    f32 y_lo;
    f32 cross;

    if (start_x < pos_x) {
        bound_x = pos_x - radius_xz;
        if (start_x < bound_x && end_x < bound_x) {
            return 1;
        }
    } else {
        bound_x = pos_x + radius_xz;
        if (bound_x < start_x && bound_x < end_x) {
            return 1;
        }
    }

    if (start_z < pos_z) {
        bound_z = pos_z - radius_xz;
        if (start_z < bound_z && end_z < bound_z) {
            return 1;
        }
    } else {
        bound_z = pos_z + radius_xz;
        if (bound_z < start_z && bound_z < end_z) {
            return 1;
        }
    }

    y_hi = pos_y + max_y;
    if (y_hi < start_y && y_hi < end_y) {
        return 1;
    }

    y_lo = pos_y + min_y;
    if (start_y < y_lo && end_y < y_lo) {
        return 1;
    }

    cross = (pos_z - start_z) * delta_x - (pos_x - start_x) * delta_z;
    if (cross < 0.0f) {
        cross = -cross;
    }
    if (radius_xz * cam_dist < cross) {
        return 1;
    }

    return 0;
}

void EgEquip_UpdateCameraProbeDistances(void) {
    EgEquipW8Vec4 target_pos;
    EgEquipW8Vec4 diff;
    EgEquipW8Vec4 diff_sq;
    EgEquipW8Vec4 ray_starts[4];
    EgEquipW8Vec4 ray_deltas[4];
    EgEquipW8Vec4 ray_ends[4];
    s32 ray_hit_types[4];
    f32 cam_dist;
    f32 cam_dist_sq;
    f32 horiz_dist;
    f32 pitch;
    f32 base_yaw;
    s32 idx;
    s32 entity_idx;

    target_pos.x = g_egfield_stage_work_a.target_pos.x;
    target_pos.y = g_egfield_stage_work_a.target_pos.y + g_egfield_stage_work_a.cam_target_y_offset;
    target_pos.z = g_egfield_stage_work_a.target_pos.z;
    target_pos.w = 0.0f;

    ray_hit_types[0] = g_egequip_w8_probe_hit_init[0];
    ray_hit_types[1] = g_egequip_w8_probe_hit_init[1];
    ray_hit_types[2] = g_egequip_w8_probe_hit_init[2];
    ray_hit_types[3] = g_egequip_w8_probe_hit_init[3];

    diff = eg_equip_w8_vec_sub_xyz(target_pos, g_egfield_w8_cam_pos);
    diff_sq = eg_equip_w8_vec_mul_xyz(diff, diff);

    cam_dist = sqrtf(diff_sq.x + diff_sq.y + diff_sq.z);
    cam_dist_sq = cam_dist * cam_dist;

    horiz_dist = sqrtf(diff_sq.x + diff_sq.z);
    pitch = (f32)atan2((f64)diff.y, (f64)horiz_dist);
    base_yaw = EgUtil_WrapAngle((f32)(atan2((f64)diff.x, (f64)diff.z) + g_egequip_w8_pi_f64));

    for (idx = 0; idx < 4; idx++) {
        f32 ray_yaw = base_yaw;
        f32 ray_pitch = pitch;
        f32 lateral_offset = 0.0f;
        f32 vertical_offset = 0.0f;
        f32 cos_yaw;
        f32 sin_yaw;
        f32 cos_pitch;
        f32 sin_pitch;
        f32 horiz_proj;

        if (idx == 0) {
            ray_yaw += g_egequip_w8_probe_yaw_offset_a;
            lateral_offset = -100.0f;
        } else if (idx == 1) {
            ray_yaw -= g_egequip_w8_probe_yaw_offset_b;
            lateral_offset = 100.0f;
        } else if (idx == 2) {
            ray_pitch -= g_egequip_w8_probe_pitch_offset_a;
            vertical_offset = 400.0f;
        } else if (idx == 3) {
            ray_pitch += g_egequip_w8_probe_pitch_offset_b;
            vertical_offset = -400.0f;
        }

        cos_yaw = CRT__cosf(ray_yaw);
        sin_yaw = sinf(ray_yaw);
        ray_starts[idx].x = target_pos.x - lateral_offset * cos_yaw;
        ray_starts[idx].y = target_pos.y + vertical_offset;
        ray_starts[idx].z = target_pos.z + lateral_offset * sin_yaw;
        ray_starts[idx].w = ray_yaw;

        cos_pitch = CRT__cosf(ray_pitch);
        sin_pitch = sinf(ray_pitch);
        horiz_proj = cam_dist * cos_pitch;

        ray_deltas[idx].x = horiz_proj * sinf(ray_yaw);
        ray_deltas[idx].y = -(cam_dist * sin_pitch);
        ray_deltas[idx].z = horiz_proj * CRT__cosf(ray_yaw);
        ray_deltas[idx].w = 0.0f;

        ray_ends[idx] = eg_equip_w8_vec_add_xyz(ray_starts[idx], ray_deltas[idx]);
        ray_ends[idx].w = cam_dist_sq + g_egequip_w8_probe_dist_bias_sq;
        ray_hit_types[idx] = 7;
    }

    for (idx = 0; idx < 4; idx++) {
        g_egequip_w8_cam_probe_dist_a[idx] = ray_ends[idx].w;
        g_egequip_w8_cam_probe_dist_b[idx] = ray_ends[idx].w;
    }

    for (entity_idx = 0; entity_idx < g_egboot_entity_a_count; entity_idx++) {
        EgEquipW8Actor *actor = &g_egboot_entity_a_list[entity_idx];
        const EgEquipW8RigBounds *bounds;

        if (actor->inactive_142 != 0U || actor->hidden_143 != 0U) {
            continue;
        }
        if (actor->rig->mesh == NULL) {
            continue;
        }

        bounds = actor->rig->bounds;
        if (eg_equip_w8_bounds_reject_segment(
                actor->pos.x,
                actor->pos.y,
                actor->pos.z,
                ray_starts[1].x,
                ray_starts[1].y,
                ray_starts[1].z,
                ray_ends[1].x,
                ray_ends[1].y,
                ray_ends[1].z,
                ray_deltas[1].x,
                ray_deltas[1].z,
                bounds->radius_xz,
                bounds->min_y,
                bounds->max_y,
                cam_dist
            )) {
            continue;
        }

        for (idx = 0; idx < 4; idx++) {
            if (EgEquip_TraceCameraRayAgainstActor(
                    actor,
                    &ray_starts[idx],
                    &ray_ends[idx],
                    &g_egequip_w8_cam_probe_dist_a[idx],
                    idx / 2
                )) {
                ray_hit_types[idx] = 1;
            }
        }
    }

    for (entity_idx = 0; entity_idx < g_egboot_entity_b_count; entity_idx++) {
        EgEquipW8EntityB *entity = &g_egboot_entity_b_list[entity_idx];
        const EgEquipW8RigBounds *bounds;

        if (entity->inactive_142 != 0U || entity->hidden_143 != 0U) {
            continue;
        }
        if (entity->rig->mesh == NULL) {
            continue;
        }
        if (entity->rig->flags_24[8] != 0U) {
            continue;
        }

        bounds = entity->rig->bounds;
        if (eg_equip_w8_bounds_reject_segment(
                entity->pos.x,
                entity->pos.y,
                entity->pos.z,
                ray_starts[1].x,
                ray_starts[1].y,
                ray_starts[1].z,
                ray_ends[1].x,
                ray_ends[1].y,
                ray_ends[1].z,
                ray_deltas[1].x,
                ray_deltas[1].z,
                bounds->radius_xz * entity->scale.x,
                bounds->min_y * entity->scale.y,
                bounds->max_y * entity->scale.y,
                cam_dist
            )) {
            continue;
        }

        for (idx = 0; idx < 4; idx++) {
            if (entity->rig->flags_24[0x0A] != 0U) {
                if (EgEquip_TraceCameraRayAgainstActor(
                        eg_equip_w8_entity_b_to_actor(entity),
                        &ray_starts[idx],
                        &ray_ends[idx],
                        &g_egequip_w8_cam_probe_dist_a[idx],
                        idx / 2
                    )) {
                    ray_hit_types[idx] = 1;
                }
            } else {
                if (EgEquip_TraceCameraRayAgainstActor(
                        eg_equip_w8_entity_b_to_actor(entity),
                        &ray_starts[idx],
                        &ray_ends[idx],
                        &g_egequip_w8_cam_probe_dist_b[idx],
                        idx / 2
                    )) {
                    ray_hit_types[idx] = 2;
                }
            }
        }
    }

    g_egequip_w8_cam_probe_dist_center = cam_dist;
    for (idx = 0; idx < 4; idx++) {
        f32 dist_a = sqrtf(g_egequip_w8_cam_probe_dist_a[idx]);
        f32 dist_b;

        g_egequip_w8_cam_probe_dist_a[idx] = dist_a;
        dist_b = sqrtf(g_egequip_w8_cam_probe_dist_b[idx]);
        g_egequip_w8_cam_probe_dist_b[idx] = dist_b;
        g_egequip_w8_cam_probe_dists[idx] = (dist_a < dist_b) ? dist_a : dist_b;
        g_egequip_w8_cam_probe_hit_types[idx] = ray_hit_types[idx];
    }
}
