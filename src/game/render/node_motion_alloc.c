#include "common.h"
#include "render/node_motion_alloc.h"

s32 EgRender_AllocScriptSlot(s16 script_id, u32 param_val) {
    u32 key;
    u32 script_count;
    u32 *cursor;
    u32 match_idx;
    s32 slot_idx;
    s32 i;
    void *raw_slot;
    EgRenderFullScriptSlot *slot;

    if (g_egrender_command_queue_head != 0) {
        return -1;
    }

    key = ((u32)(u16)script_id << 16) | 0x64U;
    script_count = g_egrender_script_count;
    cursor = g_egrender_script_table;
    for (match_idx = 0; match_idx < script_count; match_idx++) {
        u32 entry_val = *cursor;
        cursor += 1;
        if (entry_val == key) {
            break;
        }
    }

    if (match_idx == script_count) {
        return -1;
    }

    for (slot_idx = 0; slot_idx < 32; slot_idx++) {
        if (g_egrender_command_slots[slot_idx].active == 0) {
            break;
        }
    }
    if (slot_idx == 32) {
        return -1;
    }

    raw_slot = &g_egrender_command_slots[slot_idx];
    slot = raw_slot;
    slot->active = 1;
    slot->wait_flag = 0;
    slot->pc = cursor;
    slot->owner_handle = (g_egrender_sce_context != NULL) ? (s32)(s64)g_egrender_sce_context : -1;
    slot->param = param_val;
    slot->script_id = script_id;

    for (i = 15; i >= 0; i--) {
        slot->regs_a[i] = 0;
    }
    for (i = 15; i >= 0; i--) {
        slot->regs_b[i] = 0;
    }
    for (i = 15; i >= 0; i--) {
        slot->nodes[i].callback = NULL;
    }

    return slot_idx;
}

EgRenderActorSlot *EgRender_FindNthNearestActor(EgRenderVec3 *origin, s32 rank_index) {
    s16 indices[350];
    f32 dists[350];
    f32 last_dist;
    s32 i;
    s32 j;

    last_dist = -255.0f;
    for (i = 0; i < 350; i++) {
        void *raw_actor = &g_egrender_actor_slots[i];
        void *raw_emit = &g_egrender_emitter_callbacks[i];
        EgRenderVec3 *actor_pos = raw_actor;
        EgRenderEmitterFlags *emit_flags = raw_emit;

        if (g_egrender_actor_slots[i].active_ptr != 0 &&
            emit_flags->field2C == 0 &&
            emit_flags->flag340 == 1) {
            f32 dx = origin->x - actor_pos->x;
            f32 dy = origin->y - actor_pos->y;
            f32 dz = origin->z - actor_pos->z;

            if (dx < 0.0f) {
                dx = -dx;
            }
            if (dy < 0.0f) {
                dy = -dy;
            }
            if (dz < 0.0f) {
                dz = -dz;
            }

            last_dist = (f32)EgRender_Sqrt((f64)(dx * dx + dy * dy + dz * dz));
            indices[i] = (s16)i;
            dists[i] = last_dist;
        } else {
            indices[i] = (s16)i;
            dists[i] = g_egrender_invalid_dist;
        }
    }

    if (last_dist == -255.0f) {
        return NULL;
    }

    for (i = 0; i < 349; i++) {
        for (j = i; j < 350; j++) {
            if (dists[j] < dists[i]) {
                f32 swap_dist = dists[i];
                s16 swap_idx = indices[i];

                dists[i] = dists[j];
                dists[j] = swap_dist;
                indices[i] = indices[j];
                indices[j] = swap_idx;
            }
        }
    }

    if (dists[rank_index] == g_egrender_invalid_dist_end) {
        return NULL;
    }

    return &g_egrender_actor_slots[indices[rank_index]];
}

s32 EgRender_UpdateTargetMotionNode(void *unused_ctx, EgRenderMotionNode *motion_node) {
    s32 i;
    f32 sin_yaw;
    f32 cos_yaw;

    (void)unused_ctx;
    if (motion_node->remaining_frames != -1) {
        motion_node->remaining_frames -= 1;
        if (motion_node->remaining_frames < 0) {
            motion_node->active = 0;
            return 0;
        }
    }

    if (motion_node->target_kind == 2) {
        for (i = 0; i < g_egrender_obj_pool_count; i++) {
            EgRenderPoolObj *pool_obj = &g_egrender_obj_pool_base[i];

            if (pool_obj->id_byte == motion_node->target_id) {
                void *raw_obj = pool_obj;
                EgRenderMotionTarget *target = raw_obj;

                if (motion_node->motion_mode == 0) {
                    target->pos_x += motion_node->vel_x;
                    target->pos_y += motion_node->vel_y;
                    target->pos_z += motion_node->vel_z;
                } else if (motion_node->motion_mode == 1) {
                    sin_yaw = EgRender_Sinf(target->yaw);
                    cos_yaw = EgRender_Cosf(target->yaw);
                    target->pos_x += motion_node->vel_z * sin_yaw + motion_node->vel_x * cos_yaw;
                    cos_yaw = EgRender_Cosf(target->yaw);
                    sin_yaw = EgRender_Sinf(target->yaw);
                    target->pos_z += motion_node->vel_z * cos_yaw + motion_node->vel_x * sin_yaw;
                    target->pos_y += motion_node->vel_y;
                }
            }
        }
    } else if (motion_node->target_kind == 3) {
        for (i = 0; i < 32; i++) {
            EgRenderEntitySlot *entity_slot = &g_egrender_entity_slots[i];

            if (entity_slot->active_ptr != 0 && entity_slot->id_byte == motion_node->target_id) {
                void *raw_ent = entity_slot;
                EgRenderMotionTarget *target = raw_ent;

                if (motion_node->motion_mode == 0) {
                    target->pos_x += motion_node->vel_x;
                    target->pos_y += motion_node->vel_y;
                    target->pos_z += motion_node->vel_z;
                } else if (motion_node->motion_mode == 1) {
                    sin_yaw = EgRender_Sinf(target->yaw);
                    cos_yaw = EgRender_Cosf(target->yaw);
                    target->pos_x += motion_node->vel_z * sin_yaw + motion_node->vel_x * cos_yaw;
                    cos_yaw = EgRender_Cosf(target->yaw);
                    sin_yaw = EgRender_Sinf(target->yaw);
                    target->pos_z += motion_node->vel_z * cos_yaw + motion_node->vel_x * sin_yaw;
                    target->pos_y += motion_node->vel_y;
                }
            }
        }
    }

    return 0;
}

void EgRender_AssignObjectSlots(EgRenderSlotHost *render_host) {
    EgRenderSlotTemplate *tmpl;
    EgRenderSlotTemplate *base_list;
    s32 out_idx;
    s32 i;
    s32 k;

    tmpl = render_host->active_ptr;
    if (tmpl == NULL || render_host->skip_flag != 0) {
        return;
    }

    base_list = NULL;
    if (render_host->mode == 0) {
        if (render_host == &g_egrender_primary_host) {
            base_list = g_egrender_primary_templates;
        } else {
            base_list = g_egrender_secondary_templates;
        }
    } else if (render_host->mode != 3) {
        return;
    }

    for (i = 7; i >= 0; i--) {
        render_host->slot_ids[i] = -1;
    }

    out_idx = 0;
    if (render_host->mode != 0) {
        u8 sub_count;

        if (tmpl->entries == NULL) {
            return;
        }
        k = 0;
        while (tmpl->entries[k] == NULL) {
            k += 1;
        }
        sub_count = tmpl->entries[k]->sub_count;
        if (sub_count == 0) {
            return;
        }
        for (i = 0; i < sub_count; i++) {
            EgRenderSlotDesc *desc = render_host->active_ptr->entries[i];

            if (desc != NULL && desc->table_idx != 0) {
                EgRenderSlotDispatchEntry *dispatch_entry = &g_egrender_slot_dispatch_table[desc->table_idx];

                render_host->slot_ids[out_idx] = (s16)EgRender_AllocRenderSlot(
                    0,
                    dispatch_entry->pass_param,
                    desc->sub_id,
                    &dispatch_entry->target,
                    render_host);
                out_idx += 1;
            }
        }
    } else {
        for (k = 0; k < 10; k++) {
            EgRenderSlotTemplate *cur_tmpl = &base_list[k];

            render_host->active_ptr = cur_tmpl;
            if (k == 5 || cur_tmpl->entries == NULL) {
                continue;
            }
            {
                s32 search_idx = 0;
                u8 sub_count;

                while (cur_tmpl->entries[search_idx] == NULL) {
                    search_idx += 1;
                }
                sub_count = cur_tmpl->entries[search_idx]->sub_count;
                if (sub_count == 0) {
                    continue;
                }
                for (i = 0; i < sub_count; i++) {
                    EgRenderSlotDesc *desc = render_host->active_ptr->entries[i];

                    if (desc != NULL && desc->table_idx != 0) {
                        EgRenderSlotDispatchEntry *dispatch_entry = &g_egrender_slot_dispatch_table[desc->table_idx];

                        render_host->slot_ids[out_idx] = (s16)EgRender_AllocRenderSlot(
                            0,
                            dispatch_entry->pass_param,
                            desc->sub_id,
                            &dispatch_entry->target,
                            render_host);
                        out_idx += 1;
                    }
                }
            }
        }
        render_host->active_ptr = &base_list[9];
    }
}

void EgRender_UpdateParticlePhysics(void) {
    s32 i;

    for (i = 0; i < 256; i++) {
        void *raw_particle = &g_egrender_particles[i];
        EgRenderParticlePhys *phys = raw_particle;

        if (phys->life_frames != 0) {
            phys->life_frames -= 1;
            phys->pos.x += phys->vel.x;
            phys->pos.y += phys->vel.y;
            phys->pos.z += phys->vel.z;
            phys->vel.y += 10.0f;
            phys->angle_x = EgRender_WrapAngle(phys->angle_x + phys->vel.x * g_egrender_rot_scale);
            phys->angle_y = EgRender_WrapAngle(phys->angle_y + phys->vel.z * g_egrender_rot_scale);
        }
    }
}

void EgRender_UpdateAnimChannels(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        EgRenderAnimChannel *channel = &g_egrender_anim_channels[i];

        if (channel->target == NULL) {
            continue;
        }
        channel->looping = 0;
        if (EgRender_UpdateChannelAnim(channel->target, channel->current_anim, 0) == 0) {
            continue;
        }

        if (channel->queue[0] != -1) {
            channel->current_anim = channel->queue[0];
            for (j = 0; j < 15; j++) {
                channel->queue[j] = channel->queue[j + 1];
            }
            channel->queue[15] = -1;
            EgRender_UpdateChannelAnim(channel->target, channel->current_anim, 1);
        } else if (channel->queue[1] != -1) {
            channel->current_anim = channel->queue[1];
            channel->queue[1] = -1;
            EgRender_UpdateChannelAnim(channel->target, channel->current_anim, 1);
        } else {
            channel->looping = 1;
            EgRender_UpdateChannelAnim(channel->target, channel->current_anim, 1);
        }
    }
}

s32 EgRender_StepMotionAnimNode(void *ctx, EgRenderMotionAnimNode *motion_anim_node) {
    void *raw_target = EgRender_FindMotionTarget(motion_anim_node->target_kind, motion_anim_node->target_id);
    EgRenderAnimTarget *anim_target = raw_target;
    void *raw_node = motion_anim_node;
    EgRenderMotionNode *motion_node = raw_node;

    EgRender_UpdateMotionNode(ctx, motion_node);
    if (motion_anim_node->active != 0) {
        if (motion_anim_node->anim_id == -1) {
            motion_anim_node->anim_id = anim_target->header_ptr->bank;
        }
        if (motion_anim_node->remaining_frames == -1) {
            if (EgRender_StepTargetAnim(anim_target, motion_anim_node->anim_id, 0) != 0) {
                motion_anim_node->active = 0;
            }
        } else {
            EgRender_StepTargetAnim(anim_target, motion_anim_node->anim_id, 1);
        }
    }

    return 0;
}

s32 EgRender_StepYawAnimNode(void *ctx, EgRenderYawAnimNode *yaw_anim_node) {
    void *raw_target = EgRender_FindMotionTarget(yaw_anim_node->target_kind, yaw_anim_node->target_id);
    EgRenderAnimTarget *anim_target = raw_target;
    void *raw_node = yaw_anim_node;
    EgRenderYawNode *yaw_node = raw_node;

    EgRender_UpdateYawNode(ctx, yaw_node);
    if (yaw_anim_node->active != 0) {
        if (yaw_anim_node->anim_id == -1) {
            yaw_anim_node->anim_id = anim_target->header_ptr->bank;
        }
        if (yaw_anim_node->remaining_frames == -1) {
            if (EgRender_StepTargetAnim(anim_target, yaw_anim_node->anim_id, 0) != 0) {
                yaw_anim_node->active = 0;
            }
        } else {
            EgRender_StepTargetAnim(anim_target, yaw_anim_node->anim_id, 1);
        }
    }

    return 0;
}

s32 EgRender_ResetCameraAndHost(void *unused_ctx, EgRenderValueNode *value_node) {
    (void)unused_ctx;
    if (value_node->value == 0) {
        u8 *sce_bytes = g_egrender_sce_context;
        void *cam_ptr = sce_bytes - 0x3C;

        g_egrender_camera_state.flag140 = 0;
        g_egrender_primary_host.yaw_04 = g_egrender_primary_host.yaw_1A4;
        EgRender_ResetHostState(&g_egrender_primary_host, 0x24);
        EgRender_ZeroWords(&g_egrender_camera_state, 0xDC);

        g_egrender_camera_state.flag1C6 = -1;
        g_egrender_camera_state.flag40 = 0;
        g_egrender_camera_state.flag70 = -1;
        g_egrender_camera_state.field148 = g_egrender_primary_host.yaw_04;
        g_egrender_camera_state.field04 = 50.0f;
        g_egrender_camera_state.field08 = 100.0f;
        g_egrender_camera_state.field0C = g_egrender_camera_scale;
        g_egrender_camera_state.field48 = g_egrender_primary_host.field24;
        g_egrender_camera_state.ptr1C = cam_ptr;
        g_egrender_primary_host.flag150 = 0;
        value_node->active = 0;
        g_egrender_camera_state.field44 = g_egrender_primary_host.field24;
        g_egrender_camera_state.ptr18 = cam_ptr;
    }

    return 0;
}

s32 EgRender_BindAnimChannel(void *unused_ctx, EgRenderTargetLookupNode *lookup_node) {
    EgRenderMotionTarget *target;
    EgRenderAnimChannel *channel;
    s32 i;
    s32 j;

    (void)unused_ctx;
    target = EgRender_FindMotionTarget(lookup_node->target_kind, lookup_node->target_id);
    for (i = 0; i < 16; i++) {
        if (g_egrender_anim_channels[i].target == target || g_egrender_anim_channels[i].target == NULL) {
            break;
        }
    }

    channel = &g_egrender_anim_channels[i];
    channel->current_anim = -1;
    channel->target = target;
    for (j = 15; j >= 0; j--) {
        channel->queue[j] = -1;
    }
    channel->looping = 0;
    lookup_node->active = 0;

    return 0;
}
