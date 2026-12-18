#include "common.h"
#include "render/motion_static_dynamic.h"

static void EgRender_ApplyMotionAnimStep(void *raw_host, EgRenderMotionAnimNode *motion_anim_node) {
    EgRenderHostMotionView *host_view = raw_host;

    if (motion_anim_node->motion_mode == 0) {
        host_view->pos_x += motion_anim_node->vel_x;
        host_view->pos_y += motion_anim_node->vel_y;
        host_view->pos_z += motion_anim_node->vel_z;
    } else if (motion_anim_node->motion_mode == 1) {
        f32 sin_yaw = sinf(host_view->yaw);
        f32 cos_yaw = CRT__cosf(host_view->yaw);

        host_view->pos_x += (motion_anim_node->vel_z * sin_yaw) + (motion_anim_node->vel_x * cos_yaw);
        host_view->pos_z += (motion_anim_node->vel_z * cos_yaw) + (motion_anim_node->vel_x * sin_yaw);
        host_view->pos_y += motion_anim_node->vel_y;
    }

    if (motion_anim_node->remaining_frames == -1) {
        if (EgField_UpdateEntityAnimAlt(raw_host, motion_anim_node->anim_id, 0) != 0) {
            motion_anim_node->active = 0;
        }
    } else {
        EgField_UpdateEntityAnimAlt(raw_host, motion_anim_node->anim_id, 1);
    }
}

s32 EgRender_StepDynamicStaticMotionAnim(void *unused_ctx, EgRenderMotionAnimNode *motion_anim_node) {
    s32 i;

    (void)unused_ctx;

    if (motion_anim_node->remaining_frames != -1) {
        motion_anim_node->remaining_frames -= 1;
        if (motion_anim_node->remaining_frames < 0) {
            motion_anim_node->active = 0;
            return 0;
        }
    }

    if (motion_anim_node->target_kind == 2) {
        for (i = 0; i < g_egboot_entity_b_count; i++) {
            if (g_egboot_entity_b_list[i].target_id == motion_anim_node->target_id) {
                EgRender_ApplyMotionAnimStep(&g_egboot_entity_b_list[i], motion_anim_node);
            }
        }
    } else if (motion_anim_node->target_kind == 3) {
        for (i = 0; i < 32; i++) {
            if (g_egboot_static_nodes_220[i].active_ptr != NULL &&
                g_egboot_static_nodes_220[i].target_id == motion_anim_node->target_id) {
                EgRender_ApplyMotionAnimStep(&g_egboot_static_nodes_220[i], motion_anim_node);
            }
        }
    }

    return 0;
}

s32 EgRender_FindNthNearestStaticHost(EgRenderVec4f *origin, s32 rank_index) {
    f32 distances[32];
    s32 host_indices[32];
    s32 active_count = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 32; i++) {
        if (g_egboot_static_nodes_220[i].active_ptr != NULL) {
            void *raw_host = &g_egboot_static_nodes_220[i];
            EgRenderVec4f *host_pos = raw_host;
            f32 dx = host_pos->x - origin->x;
            f32 dy = host_pos->y - origin->y;
            f32 dz = host_pos->z - origin->z;

            distances[active_count] = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
            host_indices[active_count] = i;
            active_count += 1;
        }
    }

    for (i = active_count; i < 32; i++) {
        host_indices[i] = 0xFF;
    }

    for (i = 0; i < 31 && host_indices[i] != 0xFF; i++) {
        for (j = i + 1; j < 32 && host_indices[j] != 0xFF; j++) {
            if (distances[j] < distances[i]) {
                f32 swap_dist = distances[i];
                s32 swap_index = host_indices[i];

                distances[i] = distances[j];
                host_indices[i] = host_indices[j];
                distances[j] = swap_dist;
                host_indices[j] = swap_index;
            }
        }
    }

    if (rank_index < 0 || rank_index >= 32) {
        return -1;
    }

    if (host_indices[rank_index] == 0xFF) {
        for (i = rank_index - 1; i >= 0; i--) {
            s32 candidate_idx = host_indices[i];

            if (candidate_idx != 0xFF) {
                EgRenderStaticActiveInfo *active_info = g_egboot_static_nodes_220[candidate_idx].active_ptr;

                if (active_info->detail_24->skip_static_host_134 == 0) {
                    return candidate_idx;
                }
            }
        }
        return -1;
    }

    while (rank_index < 32 && host_indices[rank_index] != 0xFF) {
        s32 candidate_idx = host_indices[rank_index];
        EgRenderStaticActiveInfo *active_info = g_egboot_static_nodes_220[candidate_idx].active_ptr;

        if (active_info->detail_24->skip_static_host_134 == 0) {
            return candidate_idx;
        }
        rank_index += 1;
    }

    return -1;
}
