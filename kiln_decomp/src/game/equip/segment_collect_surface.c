#include "equip/segment_collect_surface.h"

static s32 eg_equip_w9_surface_in_poly_xz(
    const EgEquipW9Vec4 *const *poly_verts,
    const s32 *next_idx,
    s32 vert_count,
    f32 rel_x,
    f32 rel_z,
    f32 norm_y
) {
    s32 edge_idx;

    for (edge_idx = vert_count - 1; edge_idx >= 0; edge_idx--) {
        const EgEquipW9Vec4 *curr = poly_verts[edge_idx];
        const EgEquipW9Vec4 *next = poly_verts[next_idx[edge_idx]];

        if (0.0f < norm_y) {
            f32 lhs = (rel_z - curr->z) * (next->x - curr->x);
            f32 rhs = (next->z - curr->z) * (rel_x - curr->x);
            if (lhs < rhs) {
                return 0;
            }
        }
        if (norm_y < 0.0f) {
            f32 lhs = (next->z - curr->z) * (rel_x - curr->x);
            f32 rhs = (rel_z - curr->z) * (next->x - curr->x);
            if (lhs < rhs) {
                return 0;
            }
        }
    }

    return 1;
}

static void eg_equip_w9_record_surface_contact(
    EgEquipW9Actor *surface,
    const EgEquipW9Vec4 *rel_pos,
    const EgEquipW9Vec4 *v0,
    const EgEquipW9Vec4 *normal,
    u8 tag
) {
    u8 idx = g_egfield_push_impulses.contact_count_01;
    f32 num = normal->x * (v0->x - rel_pos->x)
            + normal->z * (v0->z - rel_pos->z)
            + normal->y * v0->y;

    g_egfield_push_impulses.contact_tag[idx] = tag;
    g_egfield_push_impulses.contact_ny[idx] = normal->y;
    g_egfield_push_impulses.contact_y[idx] = (num / normal->y) + surface->pos.y;
    g_egfield_push_impulses.contact_surface[idx] = surface;
    g_egfield_push_impulses.contact_count_01 = (u8)(idx + 1U);
}

void EgEquip_CollectSurfaceContacts(EgEquipW9Actor *actor, EgEquipW9Actor *surface, EgEquipW9Vec4 *rel_pos) {
    s32 tri_next[3];
    s32 quad_next[4];
    EgEquipW9Matrix4 rot_mat;
    const EgEquipW9MeshHeader *mesh;
    const EgEquipW9Vec4 *verts;
    const EgEquipW9Vec4 *normals;
    const EgEquipW9MeshPrim *prim;
    u32 tri_rem;
    u32 quad_rem;
    s32 i;

    (void)actor;

    for (i = 0; i < 3; i++) {
        tri_next[i] = g_egequip_w8_push_tri_next[i];
    }
    for (i = 0; i < 4; i++) {
        quad_next[i] = g_egequip_w8_push_quad_next[i];
    }

    if (surface->angle != 0.0f) {
        f32 inv_angle = EgUtil_WrapAngle(-surface->angle);
        sceVu0RotMatrixY(&rot_mat, &g_egfield_identity_matrix, inv_angle);
        *rel_pos = eg_equip_w9_mat_mul_vec3(&rot_mat, *rel_pos);
    }

    EgField_ScaleMeshToScratchpad(surface->rig, &surface->scale);

    mesh = surface->rig->mesh;
    verts = g_egfield_active_vertex_ptr;
    normals = eg_equip_w9_mesh_normals(mesh);
    prim = mesh->prims;
    tri_rem = mesh->tri_count;
    quad_rem = mesh->quad_count;

    while (tri_rem > 0U) {
        u16 header_u16 = eg_equip_w9_prim_header_u16(prim);
        tri_rem--;

        if (header_u16 != 0U && (prim->flag_a == 0xFFU || prim->flag_b == 0xFFU)) {
            const EgEquipW9Vec4 *normal = &normals[prim->normal_idx];
            if (normal->y != 0.0f) {
                const EgEquipW9Vec4 *poly_verts[3];
                poly_verts[0] = &verts[prim->vert_idx[0]];
                poly_verts[1] = &verts[prim->vert_idx[1]];
                poly_verts[2] = &verts[prim->vert_idx[2]];

                if (eg_equip_w9_surface_in_poly_xz(poly_verts, tri_next, 3, rel_pos->x, rel_pos->z, normal->y) != 0) {
                    eg_equip_w9_record_surface_contact(surface, rel_pos, poly_verts[0], normal, prim->flag_a);
                }
            }
        }
        prim++;
    }

    while (quad_rem > 0U) {
        u16 header_u16 = eg_equip_w9_prim_header_u16(prim);
        quad_rem--;

        if (header_u16 != 0U && header_u16 != 0xFFFFU && (prim->flag_a == 0xFFU || prim->flag_b == 0xFFU)) {
            const EgEquipW9Vec4 *normal = &normals[prim->normal_idx];
            if (normal->y != 0.0f) {
                const EgEquipW9Vec4 *poly_verts[4];
                poly_verts[0] = &verts[prim->vert_idx[0]];
                poly_verts[1] = &verts[prim->vert_idx[1]];
                poly_verts[2] = &verts[prim->vert_idx[2]];
                poly_verts[3] = &verts[prim->vert_idx[3]];

                if (eg_equip_w9_surface_in_poly_xz(poly_verts, quad_next, 4, rel_pos->x, rel_pos->z, normal->y) != 0) {
                    eg_equip_w9_record_surface_contact(surface, rel_pos, poly_verts[0], normal, prim->flag_a);
                }
            }
        }
        prim++;
    }
}

static s32 eg_equip_w9_segment_hits_bounds(
    const EgEquipW9Vec4 *target_pos,
    const EgEquipW9Vec4 *origin_pos,
    const EgEquipW9Vec4 *ray_delta,
    f32 horiz_mag,
    f32 radius_xz,
    f32 min_y,
    f32 max_y
) {
    f32 bound_x;
    f32 bound_z;
    f32 bound_y_min;
    f32 bound_y_max;
    f32 cross;

    if (origin_pos->x < target_pos->x) {
        bound_x = target_pos->x - radius_xz;
        if (origin_pos->x < bound_x && (origin_pos->x + ray_delta->x) < bound_x) {
            return 0;
        }
    } else {
        bound_x = target_pos->x + radius_xz;
        if (bound_x < origin_pos->x && bound_x < (origin_pos->x + ray_delta->x)) {
            return 0;
        }
    }

    if (origin_pos->z < target_pos->z) {
        bound_z = target_pos->z - radius_xz;
        if (origin_pos->z < bound_z && (origin_pos->z + ray_delta->z) < bound_z) {
            return 0;
        }
    } else {
        bound_z = target_pos->z + radius_xz;
        if (bound_z < origin_pos->z && bound_z < (origin_pos->z + ray_delta->z)) {
            return 0;
        }
    }

    bound_y_min = target_pos->y + min_y;
    if (origin_pos->y < bound_y_min && (origin_pos->y + ray_delta->y) < bound_y_min) {
        return 0;
    }

    bound_y_max = target_pos->y + max_y;
    if (bound_y_max < origin_pos->y && bound_y_max < (origin_pos->y + ray_delta->y)) {
        return 0;
    }

    cross = (target_pos->z - origin_pos->z) * ray_delta->x - (target_pos->x - origin_pos->x) * ray_delta->z;
    if (cross <= 0.0f) {
        cross = -cross;
    }
    if (radius_xz < (cross / horiz_mag)) {
        return 0;
    }

    return 1;
}

s32 EgEquip_ProbeSegmentAgainstWorld(
    const EgEquipW9Vec4 *origin_pos,
    const EgEquipW9Vec4 *probe_angles,
    EgEquipW9Vec4 *out_hit_pos,
    f32 max_dist
) {
    EgEquipW9Vec4 origin_copy;
    EgEquipW9Vec4 ray_delta;
    f32 horiz_mag;
    f32 yaw;
    s32 idx;
    s32 last_idx;

    origin_copy = *origin_pos;

    if (max_dist < 0.0f) {
        yaw = EgUtil_WrapAngle(probe_angles->y + g_egequip_w9_probe_back_yaw_offset);
        horiz_mag = -(max_dist * CRT__cosf(probe_angles->x));
        ray_delta.x = horiz_mag * sinf(yaw);
        ray_delta.y = max_dist * sinf(probe_angles->x);
        ray_delta.z = horiz_mag * CRT__cosf(yaw);
        ray_delta.w = max_dist * max_dist;
    } else {
        yaw = EgUtil_WrapAngle(probe_angles->y);
        horiz_mag = max_dist * CRT__cosf(probe_angles->x);
        ray_delta.x = horiz_mag * sinf(yaw);
        ray_delta.y = -(max_dist * sinf(probe_angles->x));
        ray_delta.z = horiz_mag * CRT__cosf(yaw);
        ray_delta.w = max_dist * max_dist;
    }

    g_egequip_w9_probe_hits.hit_count = 0;

    for (idx = 0; idx < g_egboot_entity_b_count; idx++) {
        EgEquipW9EntityB *entity = &g_egboot_entity_b_list[idx];
        const EgEquipW9RigBounds *bounds;

        if (entity->hidden_143 != 0U || entity->rig->mesh == NULL) {
            continue;
        }

        bounds = entity->rig->bounds;
        if (eg_equip_w9_segment_hits_bounds(
                &entity->pos,
                &origin_copy,
                &ray_delta,
                horiz_mag,
                bounds->radius_xz * entity->scale.x,
                bounds->min_y * entity->scale.y,
                bounds->max_y * entity->scale.y
            ) != 0) {
            EgEquipW9Vec4 rel = eg_equip_w9_vec_sub_xyz(origin_copy, entity->pos);
            EgEquip_ProbeEntityMesh(entity, &origin_copy, &ray_delta, &rel);
        }
    }

    for (idx = 0; idx < g_egboot_entity_a_count; idx++) {
        EgEquipW9Actor *actor = &g_egboot_entity_a_list[idx];
        const EgEquipW9RigBounds *bounds;

        if (actor->hidden_143 != 0U || actor->rig->mesh == NULL) {
            continue;
        }

        bounds = actor->rig->bounds;
        if (eg_equip_w9_segment_hits_bounds(
                &actor->pos,
                &origin_copy,
                &ray_delta,
                horiz_mag,
                bounds->radius_xz,
                bounds->min_y,
                bounds->max_y
            ) != 0) {
            EgEquipW9Vec4 rel = eg_equip_w9_vec_sub_xyz(origin_copy, actor->pos);
            EgEquip_ProbeEntityMesh(actor, &origin_copy, &ray_delta, &rel);
        }
    }

    last_idx = g_egequip_w9_probe_hits.hit_count - 1;
    g_egequip_w9_probe_hits.hit_count = last_idx;
    if (last_idx == -1) {
        return 0;
    }

    if (out_hit_pos != NULL) {
        *out_hit_pos = g_egequip_w9_probe_hits.hit_pos[last_idx];
    }
    g_egequip_w9_probe_last_hit_actor = g_egequip_w9_probe_hits.hit_actor[g_egequip_w9_probe_hits.hit_count];
    return 1;
}

s32 EgEquip_TestCylinderSegment(
    const EgEquipW9Vec4 *pos_a,
    const EgEquipW9Vec4 *pos_b,
    const EgEquipW9Vec4 *pos_c,
    EgEquipW9Vec4 *out_push,
    f32 radius_a,
    f32 radius_b,
    f32 height_offset
) {
    f32 sum_radius = radius_a + radius_b;
    EgEquipW9Vec4 abs_diff;
    EgEquipW9Vec4 diff;
    f32 dist_xz;
    s32 y_hit = 0;

    abs_diff = eg_equip_w9_vec_abs_xyz(eg_equip_w9_vec_sub_xyz(*pos_b, *pos_a));
    if (abs_diff.x > sum_radius || abs_diff.z > sum_radius) {
        return 0;
    }

    dist_xz = sqrtf(abs_diff.x * abs_diff.x + abs_diff.z * abs_diff.z);
    if (dist_xz > sum_radius) {
        return 0;
    }

    diff = eg_equip_w9_vec_sub_xyz(*pos_b, *pos_a);
    if (0.0f <= diff.y && diff.y <= height_offset) {
        y_hit = 1;
    } else if (abs_diff.y <= radius_a) {
        y_hit = 1;
    } else {
        f32 dy_top = pos_a->y - (pos_b->y - height_offset);
        f32 abs_dy_top = (0.0f < dy_top) ? dy_top : -dy_top;
        if (abs_dy_top <= radius_a) {
            y_hit = 1;
        }
    }

    if (y_hit == 0) {
        return 0;
    }

    if (out_push == NULL) {
        return 1;
    }

    if (radius_b < dist_xz) {
        f32 scale = (dist_xz - radius_b) / dist_xz;
        out_push->x = ((pos_b->x - pos_a->x) * scale);
        out_push->y = ((pos_b->y - pos_a->y) * scale);
        out_push->z = ((pos_b->z - pos_a->z) * scale);
        out_push->w = 1.0f;
    } else {
        EgEquipW9Vec4 delta_c = eg_equip_w9_vec_sub_xyz(*pos_c, *pos_a);
        f32 len_3d;

        (void)sqrtf(delta_c.x * delta_c.x + delta_c.z * delta_c.z);
        len_3d = sqrtf(dist_xz * dist_xz + radius_b * radius_b);
        out_push->x = (len_3d * delta_c.x) / len_3d;
        out_push->y = (len_3d * delta_c.y) / len_3d;
        out_push->z = (len_3d * delta_c.z) / len_3d;
        out_push->w = 1.0f;
    }

    return 1;
}

void EgEquip_UpdateCameraAvoidance(void) {
    f32 zoom_scale;
    f32 dist_clamp_a;
    f32 dist_clamp_b;
    f32 dist_center;
    f32 min_dist;
    f32 cur_target;

    zoom_scale = (g_egworld_slot_value_12 != 0) ? g_egequip_w9_cam_zoom_scale_a : g_egequip_w9_cam_zoom_scale_b;
    EgEquip_UpdateCameraProbeDistances();

    dist_clamp_a = g_egfield_stage_work_a.cam_dist_target;
    dist_clamp_b = dist_clamp_a;

    if (g_egworld_slot_value_12 != 0) {
        f32 d2 = g_egequip_w8_cam_probe_dists[2];
        f32 d3 = g_egequip_w8_cam_probe_dists[3];
        dist_clamp_b = ((d2 < d3) ? d3 : d2) * zoom_scale;

        EgWorld_LerpStepFloatTowards(
            &g_egequip_w9_cam_angle_offsets[2],
            0.0f,
            g_egequip_w9_cam_pitch_reset_ratio,
            g_egequip_w9_cam_pitch_reset_min
        );
        EgWorld_LerpStepFloatTowards(
            &g_egequip_w9_cam_angle_offsets[3],
            0.0f,
            g_egequip_w9_cam_pitch_reset_ratio,
            g_egequip_w9_cam_pitch_reset_min
        );
    } else {
        f32 d2 = g_egequip_w8_cam_probe_dists[2];
        f32 d3 = g_egequip_w8_cam_probe_dists[3];
        s32 step_count;
        s32 step;

        dist_center = g_egequip_w8_cam_probe_dist_center;
        if (d2 < dist_center || d3 < dist_center) {
            dist_clamp_b = g_egfield_stage_work_a.cam_dist_cur;
            if (d2 < d3) {
                EgWorld_LerpStepFloatTowards(&dist_clamp_b, d2, g_egequip_w9_cam_dist_step_in_ratio, 1.0f);
            } else {
                EgWorld_LerpStepFloatTowards(&dist_clamp_b, d3, g_egequip_w9_cam_dist_step_out_ratio, 1.0f);
            }
        }

        step_count = (g_egequip_w8_cam_probe_hit_types[2] == 1 &&
                      g_egequip_w8_cam_probe_dists[2] < g_egequip_w8_cam_probe_dist_center)
                         ? 4
                         : 1;
        for (step = 0; step < step_count; step++) {
            if (g_egequip_w8_cam_probe_hit_types[2] == 1 &&
                g_egequip_w8_cam_probe_dists[2] < g_egequip_w8_cam_probe_dist_center) {
                f32 delta = g_egequip_w8_cam_probe_dist_center - g_egequip_w8_cam_probe_dists[2];
                f32 target = -((delta * g_egequip_w9_cam_pitch_a_scale_2) * g_egequip_w9_cam_pitch_a_scale_1);
                EgWorld_LerpStepFloatTowards(
                    &g_egequip_w9_cam_angle_offsets[2],
                    target,
                    g_egequip_w9_cam_pitch_a_ratio,
                    g_egequip_w9_cam_pitch_a_min
                );
            }
            EgWorld_LerpStepFloatTowards(
                &g_egequip_w9_cam_angle_offsets[2],
                0.0f,
                g_egequip_w9_cam_pitch_a_decay_ratio,
                g_egequip_w9_cam_pitch_a_decay_min
            );
        }

        step_count = (g_egequip_w8_cam_probe_hit_types[3] == 1 &&
                      g_egequip_w8_cam_probe_dists[3] < g_egequip_w8_cam_probe_dist_center)
                         ? 4
                         : 1;
        for (step = 0; step < step_count; step++) {
            if (g_egequip_w8_cam_probe_hit_types[3] == 1 &&
                g_egequip_w8_cam_probe_dists[3] < g_egequip_w8_cam_probe_dist_center) {
                f32 delta = g_egequip_w8_cam_probe_dist_center - g_egequip_w8_cam_probe_dists[3];
                f32 target = (delta * g_egequip_w9_cam_pitch_b_scale_2) * g_egequip_w9_cam_pitch_b_scale_1;
                EgWorld_LerpStepFloatTowards(
                    &g_egequip_w9_cam_angle_offsets[3],
                    target,
                    g_egequip_w9_cam_pitch_b_ratio,
                    g_egequip_w9_cam_pitch_b_min
                );
            }
            EgWorld_LerpStepFloatTowards(
                &g_egequip_w9_cam_angle_offsets[3],
                0.0f,
                g_egequip_w9_cam_pitch_b_decay_ratio,
                g_egequip_w9_cam_pitch_b_decay_min
            );
        }
    }

    dist_center = g_egequip_w8_cam_probe_dist_center;
    if ((g_egequip_w8_cam_probe_dist_a[0] < dist_center && g_egequip_w8_cam_probe_dist_a[1] < dist_center) ||
        g_egworld_slot_value_12 != 0) {
        f32 d0 = g_egequip_w8_cam_probe_dists[0];
        f32 d1 = g_egequip_w8_cam_probe_dists[1];
        dist_clamp_a = ((d0 < d1) ? d1 : d0) * zoom_scale;

        EgWorld_LerpStepFloatTowards(
            &g_egequip_w9_cam_angle_offsets[0],
            0.0f,
            g_egequip_w9_cam_yaw_reset_ratio,
            g_egequip_w9_cam_yaw_reset_min
        );
        EgWorld_LerpStepFloatTowards(
            &g_egequip_w9_cam_angle_offsets[1],
            0.0f,
            g_egequip_w9_cam_yaw_reset_ratio,
            g_egequip_w9_cam_yaw_reset_min
        );
    } else {
        EgEquipW9Vec4 diff = eg_equip_w9_vec_sub_xyz(g_egfield_spawn_pos.pos, g_egfield_spawn_pos.prev_pos);
        EgEquipW9Vec4 diff_sq = eg_equip_w9_vec_mul_xyz(diff, diff);
        f32 move_dist = sqrtf(diff_sq.x + diff_sq.y + diff_sq.z);
        f32 speed_gain = (move_dist + 20.0f) * g_egequip_w9_cam_yaw_speed_gain;
        f32 d0;
        f32 d1;

        d0 = g_egequip_w8_cam_probe_dists[0];
        if (d0 < dist_center) {
            f32 yaw_val = ((dist_center - d0) * speed_gain) * g_egequip_w9_cam_yaw_a_scale;
            if (g_egequip_w9_cam_yaw_a_max < yaw_val) {
                yaw_val = g_egequip_w9_cam_yaw_a_max;
            }
            EgWorld_LerpStepFloatTowards(
                &g_egequip_w9_cam_angle_offsets[0],
                -yaw_val,
                g_egequip_w9_cam_yaw_a_ratio,
                g_egequip_w9_cam_yaw_a_min
            );
        } else {
            EgWorld_LerpStepFloatTowards(
                &g_egequip_w9_cam_angle_offsets[0],
                0.0f,
                g_egequip_w9_cam_yaw_a_decay_ratio,
                g_egequip_w9_cam_yaw_a_decay_min
            );
        }

        dist_center = g_egequip_w8_cam_probe_dist_center;
        d1 = g_egequip_w8_cam_probe_dists[1];
        if (d1 < dist_center) {
            f32 yaw_val = ((dist_center - d1) * speed_gain) * g_egequip_w9_cam_yaw_b_scale;
            if (g_egequip_w9_cam_yaw_b_max < yaw_val) {
                yaw_val = g_egequip_w9_cam_yaw_b_max;
            }
            EgWorld_LerpStepFloatTowards(
                &g_egequip_w9_cam_angle_offsets[1],
                yaw_val,
                g_egequip_w9_cam_yaw_b_ratio,
                g_egequip_w9_cam_yaw_b_min
            );
        } else {
            EgWorld_LerpStepFloatTowards(
                &g_egequip_w9_cam_angle_offsets[1],
                0.0f,
                g_egequip_w9_cam_yaw_b_decay_ratio,
                g_egequip_w9_cam_yaw_b_decay_min
            );
        }
    }

    min_dist = (dist_clamp_a < dist_clamp_b) ? dist_clamp_a : dist_clamp_b;
    cur_target = g_egfield_stage_work_a.cam_dist_target;
    if (min_dist != cur_target && min_dist < cur_target) {
        g_egfield_stage_work_a.follow_target_z = (g_egfield_stage_work_a.follow_target_z * min_dist) / cur_target;
        g_egfield_stage_work_a.cam_dist_target = min_dist;
    } else {
        g_egfield_stage_work_a.follow_target_z = g_egfield_stage_work_a.follow_offset_z;
    }

    g_egfield_env_matrices.cam_rot.y = EgUtil_WrapAngle(
        g_egfield_env_matrices.cam_rot.y + g_egequip_w9_cam_angle_offsets[0] + g_egequip_w9_cam_angle_offsets[1]
    );
    g_egfield_env_matrices.cam_rot.x = EgUtil_WrapAngle(
        g_egfield_env_matrices.cam_rot.x + g_egequip_w9_cam_angle_offsets[2] + g_egequip_w9_cam_angle_offsets[3]
    );
}

void EgEquip_UpdateActionPhaseAndTrigger(EgEquipW9Actor *actor, EgEquipW9ActionState *action) {
    EgEquipW9ActorDescriptor *desc;
    u8 bit_idx;
    s8 slot_idx;
    f32 angle_diff;

    action->prev_timer_bc = action->timer_1c;
    EgEquip_UpdateTimedMotion(actor, action, 1);

    desc = actor->rig->descriptor;
    bit_idx = desc->phases_80[desc->attach_idx_f4].bit_idx_00;
    if ((((s32)action->phase_mask_00 >> bit_idx) & 1) != 0) {
        if (!(action->timer_1c < (actor->target_angle_208 + 1000.0f))) {
            u8 slot = (u8)desc->attach_idx_f4;
            const EgEquipW9AttachPhaseEntry *entry;

            action->mode_08 = 6U;
            action->attach_slot_b6 = slot;
            entry = &actor->rig->descriptor->phases_80[slot];
            action->submode_67 = 3U;
            action->status_09 = entry->bit_idx_00;
            action->sub_flag_66 = 1U;
            EgCore_TriggerEntityAttachment(actor, (s32)entry->attach_id_01 + 7);
            return;
        }
    }

    desc = actor->rig->descriptor;
    slot_idx = desc->attach_slot_6e;
    if (slot_idx != -1) {
        f32 cur_timer = action->timer_1c;
        const EgEquipW9TimeWindow *win = &action->windows_80[slot_idx];

        if (win->max_time < cur_timer && !(cur_timer < win->min_time)) {
            u8 slot = (u8)desc->attach_slot_6e;
            const EgEquipW9AttachPhaseEntry *entry;

            action->mode_08 = 6U;
            action->attach_slot_b6 = slot;
            entry = &actor->rig->descriptor->phases_80[slot];
            action->submode_67 = 3U;
            action->status_09 = entry->bit_idx_00;
            action->sub_flag_66 = 1U;
            EgCore_TriggerEntityAttachment(actor, (s32)entry->attach_id_01 + 7);
            return;
        }
    }

    angle_diff = EgUtil_AngleAbsDiff(action->angle_14, actor->angle);
    if (g_egequip_w9_action_turn_threshold < angle_diff) {
        if ((actor->rig->descriptor->action_turn_min_time_60 * 0.5f) < action->timer_1c) {
            action->mode_08 = 5U;
        }
    }
}

void EgEquip_UpdateActorVerticalAndCollision(EgEquipW9Actor *actor) {
    EgEquipW9AnimState *anim = actor->anim_state;
    u8 state = anim->state_04;
    s32 skip_hover_step = 0;
    EgEquipW9ActorDescriptor *desc;

    if (state != 0x7FU && state >= 2U) {
        if (state < 8U) {
            desc = actor->rig->descriptor;
            skip_hover_step = (s32)desc->anim_mode_table_64[state];
        } else if (state >= 0x0CU) {
            skip_hover_step = (state < 0x20U) ? 1 : 0;
        }
    }

    if (actor->collision_flag_1b0 != 0U) {
        desc = actor->rig->descriptor;
        if (desc->collision_enabled_136 != 0U) {
            actor->pos.x = actor->prev_pos.x;
            actor->pos.z = actor->prev_pos.z;
            EgField_UpdateAndResolveCollisions(
                actor,
                eg_equip_w9_actor_push_work(actor),
                actor->target_angle_208,
                actor->turn_speed_204
            );
        }
        if (actor->collision_flag_1b0 != 0U) {
            s16 rec_idx = actor->record_index;
            g_egcore_model_specs[rec_idx].kind_08 = 0x0DU;
            g_egcore_model_specs[rec_idx].subkind_09 = 9U;
        }
        return;
    }

    if (skip_hover_step == 1) {
        if (anim->frame_06 < 2U || anim->frame_06 == anim->end_frame_08) {
            skip_hover_step = 0;
        }
    }

    desc = actor->rig->descriptor;
    if (skip_hover_step == 0) {
        EgWorld_StepFloatTowards(&actor->pos.y, actor->ground_y_1a4 - desc->hover_offset_128, 120.0f);
        desc = actor->rig->descriptor;
    }

    if (desc->hover_offset_128 != 0.0f && desc->bob_enabled_13c != 0U) {
        u32 phase = ((u32)g_egequip_default_state_id + (u32)(s32)actor->record_index) % 0x84U;
        actor->pos.y -= sinf((f32)phase / 21.0f) * 128.0f;
    }

    actor->prev_pos.y = actor->pos.y;
}
