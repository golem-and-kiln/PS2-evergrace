#include "common.h"
#include "core/quad_viewport_probe.h"

void EgCore_InitProbeVolume(const void *unused_ctx, EgCoreProbeVolume *probe) {
    u32 i;

    (void)unused_ctx;
    for (i = 0; i < 4U; i++) {
        probe->axis_vectors[i][0] = g_egboot_vif_init_block_a[i].x;
        probe->axis_vectors[i][1] = g_egboot_vif_init_block_a[i].y;
        probe->axis_vectors[i][2] = g_egboot_vif_init_block_a[i].z;
        probe->axis_vectors[i][3] = g_egboot_vif_init_block_a[i].w;
    }

    probe->origin[0] = g_egboot_vif_init_block_b[0].x;
    probe->origin[1] = g_egboot_vif_init_block_b[0].y;
    probe->origin[2] = g_egboot_vif_init_block_b[0].z;
    probe->origin[3] = g_egboot_vif_init_block_b[0].w;

    probe->extents[0] = g_egboot_vif_init_block_b[3].x;
    probe->extents[1] = g_egboot_vif_init_block_b[3].y;
    probe->extents[2] = g_egboot_vif_init_block_b[3].z;
    probe->extents[3] = g_egboot_vif_init_block_b[3].w;

    probe->axis_vectors[0][0] *= 0.5f;
    probe->axis_vectors[1][0] *= 0.5f;
    probe->axis_vectors[2][0] *= 0.5f;
    probe->extents[0] *= 1.5f;
    probe->extents[1] *= 1.5f;
    probe->extents[2] *= 1.5f;
}

void EgCore_SelectModelAnimClip(EgCoreModelUnit *model_unit, s32 clip_id) {
    void *raw_mesh = model_unit->mesh_ctrl;
    EgCoreMeshCtrlDetail *mesh_ctrl = raw_mesh;
    void *raw_track = model_unit->anim_ctrl->active_track;
    EgCoreAnimTrackDetail *track = raw_track;
    u32 joint_count;
    u32 clip_count;
    u32 clip_index;
    EgCoreAnimClip *clip;
    EgCoreAnimJoint *joint;
    EgCoreMeshFrameDetail *frame;
    EgCoreMeshPacket *dma_packet;
    u8 frame_index;

    if (mesh_ctrl == NULL) {
        return;
    }
    joint_count = track->joint_count;
    clip_count = track->clip_count;
    for (clip_index = 0; clip_index < clip_count; clip_index++) {
        if ((s32)track->clips[clip_index].clip_id == clip_id) {
            break;
        }
    }
    raw_track = model_unit->anim_ctrl->active_track;
    track = raw_track;
    if (clip_index == track->clip_count) {
        return;
    }

    clip = &track->clips[clip_index];
    mesh_ctrl->active_clip_id = (u8)clip_id;
    mesh_ctrl->clip_timer = 0U;
    mesh_ctrl->status_word = 0U;
    mesh_ctrl->param_a = clip->param_a;
    mesh_ctrl->param_b = clip->param_b;

    frame = mesh_ctrl->frame_buffer;
    joint = clip->joints;
    while (joint_count != 0U) {
        if (joint->active_flag != 0U) {
            if ((frame->tag_word.raw_qword & 0x0100000000000000ULL) == 0ULL) {
                frame->tag_word.parts.byte_four = 0U;
                if ((frame->tag_word.raw_qword & 0xFC00000000000000ULL) == 0ULL) {
                    void *raw_joint_base = clip->joints;
                    u8 *joint_bytes = raw_joint_base;
                    void *raw_quad_block = joint_bytes + joint->byte_offset;
                    EgCoreAnimQuadBlock *quad_block = raw_quad_block;

                    frame->matrix_quad = quad_block->first_quad;
                    frame->aux_quad = quad_block->second_quad;
                }
            }
        }
        joint++;
        frame++;
        joint_count--;
    }

    dma_packet = mesh_ctrl->dma_packet;
    if (dma_packet != NULL) {
        frame_index = model_unit->anim_ctrl->active_track->frame_index;
        dma_packet->middle_quad = model_unit->mesh_ctrl->frame_buffer[frame_index].matrix_quad;
    }
}

void EgCore_UpdateActorAttachStatus(OverlayGifPacketEgCoreEntityBody *entity, s32 new_status) {
    u32 i;

    for (i = 0; i < EGCORE_ATTACH_SLOT_COUNT; i++) {
        OverlayGifPacketEgCoreAttachSlot *slot = &g_egcore_attach_slots[i];

        if (slot->status != 0U && slot->owner == entity && slot->status >= 9U) {
            slot->status = (u8)new_status;
            return;
        }
    }

    for (i = 0; i < EGCORE_ATTACH_SLOT_COUNT; i++) {
        OverlayGifPacketEgCoreAttachSlot *slot = &g_egcore_attach_slots[i];

        if (slot->status == 0U) {
            slot->status = (u8)new_status;
            slot->owner = entity;
            slot->timer = 0;
            return;
        }
    }
}

void EgCore_AllocDrawSlots(EgCoreDrawSlotPair *slot_pair, const EgCoreDrawDesc *desc, const void *unused_arg, s32 slice_index) {
    u32 pair_index = (slot_pair->slices[0] != NULL) ? 1U : 0U;
    u32 unit_count = desc->unit_count;
    void *raw_pool = g_egcore_draw_pool_cursor;
    EgCoreDrawUnit *pool_units = raw_pool;
    EgCoreDrawSlice *slice = g_egcore_draw_slice_cursor;
    void *raw_tail = pool_units + unit_count;
    EgCoreDrawTail *tail_block = raw_tail;
    u32 i;

    (void)unused_arg;
    g_egcore_draw_slice_cursor = slice + 1;
    slot_pair->slices[pair_index] = slice;
    slice->end_tail = tail_block;
    slice->start_unit = pool_units;

    for (i = 0; i < unit_count; i++) {
        if (pool_units[i].active_mask != 0U) {
            u32 branch_index = tail_block->flags & 0x7FFFU;

            slot_pair->slices[pair_index]->tail_marker = &tail_block->branches[branch_index].marker;
            break;
        }
    }

    g_egcore_draw_pool_cursor += desc->word_counts[slice_index];
}

s32 EgCore_IsIndexedQuadInViewport(const EgCoreIndexedVert *start, const EgCoreIndexedVert *end, const EgCoreScreenVec *coords) {
    const EgCoreIndexedVert *cur;
    s32 matched;

    cur = start;
    matched = 0;
    do {
        if (coords[cur->coord_index].x > 0.0f) {
            matched = 1;
            break;
        }
        cur++;
    } while (cur != end);
    if (!matched) {
        return 0;
    }

    cur = start;
    matched = 0;
    do {
        if (coords[cur->coord_index].x < 256.0f) {
            matched = 1;
            break;
        }
        cur++;
    } while (cur != end);
    if (!matched) {
        return 0;
    }

    cur = start;
    matched = 0;
    do {
        if (coords[cur->coord_index].y > 0.0f) {
            matched = 1;
            break;
        }
        cur++;
    } while (cur != end);
    if (!matched) {
        return 0;
    }

    cur = start;
    do {
        if (coords[cur->coord_index].y < 256.0f) {
            return 1;
        }
        cur++;
    } while (cur != end);
    return 0;
}

s32 EgCore_IsQuadListInViewport(const EgCoreScreenVec *start, const EgCoreScreenVec *end) {
    const EgCoreScreenVec *cur;
    s32 matched;

    cur = start;
    matched = 0;
    do {
        if (cur->x > 0.0f) {
            matched = 1;
            break;
        }
        cur++;
    } while (cur != end);
    if (!matched) {
        return 0;
    }

    cur = start;
    matched = 0;
    do {
        if (cur->x < 256.0f) {
            matched = 1;
            break;
        }
        cur++;
    } while (cur != end);
    if (!matched) {
        return 0;
    }

    cur = start;
    matched = 0;
    do {
        if (cur->y > 0.0f) {
            matched = 1;
            break;
        }
        cur++;
    } while (cur != end);
    if (!matched) {
        return 0;
    }

    cur = start;
    do {
        if (cur->y < 256.0f) {
            return 1;
        }
        cur++;
    } while (cur != end);
    return 0;
}

void EgCore_CollectTaskSlotContacts(EgCoreEntityProbe *entity, EgCoreProbeVolume *probe) {
    f32 radius = 0.0f;
    f32 half_height = 0.0f;
    s32 slot_col = 1;
    u32 i;

    EgCore_InitProbeVolume(entity, probe);
    if (entity->probe_mode == 0U) {
        half_height = entity->main_height * 0.5f;
        radius = entity->main_radius;
    } else if (entity->probe_mode == 3U) {
        half_height = entity->alt_height * 0.5f;
        radius = entity->alt_radius;
    }

    for (i = 0; i < EGCORE_TASK_SLOT_COUNT; i++) {
        OverlayGifPacketEgCoreTaskSlot *slot = &g_egcore_task_slots[i];

        if (slot->active != 0U && (slot->slot_flags & 2U) == 0U) {
            slot_col = EgCore_AddEnvContact(entity, probe, slot, slot_col, radius, half_height);
            if (slot_col >= 3) {
                return;
            }
        }
    }

    while (slot_col < 3) {
        probe->axis_vectors[0][slot_col] = 0.0f;
        probe->axis_vectors[1][slot_col] = 0.0f;
        probe->axis_vectors[2][slot_col] = 0.0f;
        slot_col++;
    }
}

void EgCore_SubmitDisplayEnvPacket(void) {
    u32 *packet_base = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
    void *raw_packet = packet_base;
    EgCoreGifEnvPacket *env_packet = raw_packet;
    u32 i;

    env_packet->gif_tag[0] = 0x8005U;
    env_packet->gif_tag[1] = 0x10000000U;
    env_packet->gif_tag[2] = 0xEU;
    env_packet->gif_tag[3] = 0U;

    if (g_egcore_display_env_flag != 0) {
        for (i = 0; i < 8U; i++) {
            env_packet->regs[i] = g_egcore_display_env.primary_regs[i];
        }
    } else {
        for (i = 0; i < 8U; i++) {
            env_packet->regs[i] = g_egcore_display_env.alt_regs[i];
        }
    }

    env_packet->tail_value = 0ULL;
    env_packet->tail_reg = 8ULL;
    EgCore_SendGifPacketWordsBase(packet_base, 6);
    g_egcore_gif_buffer_index = (g_egcore_gif_buffer_index == 0U) ? 1U : 0U;
}
