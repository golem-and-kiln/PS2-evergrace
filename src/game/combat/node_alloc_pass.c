#include "common.h"
#include "combat/node_alloc_pass.h"

void EgCombat_CollectVisibleRenderTargets(void) {
    s32 slot_idx;
    u32 parity;

    g_egcombat_render_targets.count = 0;

    for (slot_idx = 0; slot_idx < 128; slot_idx += 1) {
        if (g_egcombat_actor_slots[slot_idx] != NULL &&
            EgCombat_IsActorActive(slot_idx) != 0 &&
            EgCombat_IsActorRenderable(slot_idx) != 0 &&
            EgCombat_IsActorCulled(slot_idx) == 0) {
            s32 entry_idx = g_egcombat_render_targets.count;
            EgCombatRenderTargetEntry *entry = &g_egcombat_render_targets.entries[entry_idx];
            EgCombatStageObject *stage_obj = &g_egcombat_stage_objects->objects[slot_idx];

            entry->actor = g_egcombat_actor_slots[slot_idx];
            entry->stage_obj = stage_obj;
            entry->slot_index = slot_idx;
            entry->sort_depth = stage_obj->sort_depth;
            entry->flags = 0;

            if (EgCombat_CheckStageRenderMode(0x23, 6) != 0) {
                entry->sort_depth /= 2;
            }

            parity = g_egcombat_frame_parity & 1;
            if (g_egcombat_depth_limits[parity] < entry->sort_depth) {
                entry->flags |= 0x10;
            }

            g_egcombat_render_targets.count += 1;
        }
    }
}

EgCombatRenderNode *EgCombat_AllocStagePassNode(s32 pass_mode) {
    EgCombatRenderNode *node = EgCombat_AllocRenderNode();
    EgCombatRenderPassDesc *pass_desc;
    void *packet_buf;

    if (node == NULL) {
        return NULL;
    }

    node->node_type = 1;

    if (pass_mode == 5) {
        pass_desc = &g_egcombat_pass_desc_mode5;
        node->payload.mesh_pass.pass_priority = 2;
    } else if (pass_mode == 0) {
        pass_desc = &g_egcombat_pass_desc_mode0;
        node->payload.mesh_pass.pass_priority = 4;
    } else if (pass_mode == 4) {
        pass_desc = &g_egcombat_pass_desc_mode4;
        node->payload.mesh_pass.pass_priority = 3;
    } else {
        pass_desc = &g_egcombat_pass_desc_default;
        node->payload.mesh_pass.pass_priority = 5;
    }

    packet_buf = EgCombat_ReservePassPacket(
        pass_desc,
        pass_desc->pass_param_a,
        pass_desc->pass_param_b,
        pass_desc->pass_param_c,
        pass_desc->pass_param_d);
    node->packet_buf = packet_buf;
    EgCombat_SubmitPassPacket(packet_buf);

    node->enabled = 1;
    node->callback = EgCombat_ExecuteMeshPass;
    node->payload.mesh_pass.counters[0] = 0;
    node->payload.mesh_pass.counters[1] = 0;
    node->payload.mesh_pass.counters[2] = 0;
    node->payload.mesh_pass.counters[3] = 0;
    node->payload.mesh_pass.counters[4] = 0;

    return node;
}

EgCombatRenderNode *EgCombat_AllocBatchPassNode(void) {
    EgCombatRenderNode *node = EgCombat_AllocRenderNode();
    s32 raw_count;
    s32 batch_count;
    void *packet_buf;
    s32 i;

    if (node == NULL) {
        return NULL;
    }

    node->node_type = 1;
    raw_count = g_egcombat_overlay_entry_limit;
    batch_count = raw_count / 8;
    if ((raw_count & 7) != 0) {
        batch_count += 1;
    }
    if (batch_count == 0) {
        batch_count = 1;
    }

    g_egcombat_pass_desc_batch.packet_size = batch_count * 50 + 8;
    packet_buf = EgCombat_ReservePassPacket(
        &g_egcombat_pass_desc_batch,
        g_egcombat_pass_desc_batch.pass_param_a,
        g_egcombat_pass_desc_batch.pass_param_b,
        g_egcombat_pass_desc_batch.pass_param_c,
        g_egcombat_pass_desc_batch.pass_param_d);
    node->packet_buf = packet_buf;
    EgCombat_SubmitPassPacket(packet_buf);

    node->payload.batch_pass.batch_count = batch_count;
    node->payload.batch_pass.state_a0 = 0;
    node->payload.batch_pass.state_a4 = 0;
    node->payload.batch_pass.state_a8 = 0;

    for (i = 31; i >= 0; i -= 1) {
        node->payload.batch_pass.sub_handles[i] = 0;
    }

    node->enabled = 1;
    node->callback = EgCombat_ExecuteBatchPass;
    return node;
}

EgCombatRenderNode *EgCombat_AllocTargetHudNode(s32 owner_id) {
    EgCombatRenderNode *node = EgCombat_AllocRenderNode();
    void *packet_buf;
    s32 target_id;

    if (node == NULL) {
        return NULL;
    }

    node->node_type = 1;
    packet_buf = EgCombat_ReservePassPacket(
        &g_egcombat_pass_desc_overlay,
        g_egcombat_pass_desc_overlay.pass_param_a,
        g_egcombat_pass_desc_overlay.pass_param_b,
        g_egcombat_pass_desc_overlay.pass_param_c,
        g_egcombat_pass_desc_overlay.pass_param_d);
    node->packet_buf = packet_buf;
    EgCombat_SubmitPassPacket(packet_buf);

    node->payload.sprite_pass.phase = 0;
    node->payload.sprite_pass.timer = 0;

    if (g_egcombat_overlay_queue.count > 0) {
        u32 parity = g_egcombat_frame_parity & 1;
        EgCombatActorRenderData *actor_data;

        target_id = g_egcombat_overlay_queue.entries[0].target_id;
        actor_data = g_egcombat_target_actors[target_id][parity];
        node->payload.sprite_pass.tex_handle = actor_data->tex_handle;
        node->payload.sprite_pass.param_x = g_egcombat_overlay_queue.entries[0].pos_x;
        node->payload.sprite_pass.param_y = EgCombat_ComputeTargetOffsetY(
            (target_id * 10) | (s32)parity,
            0,
            2);
    } else {
        target_id = -1;
        node->payload.sprite_pass.tex_handle = 0;
        node->payload.sprite_pass.param_x = -1;
        node->payload.sprite_pass.param_y = -1;
    }

    node->payload.sprite_pass.target_index = target_id;
    node->payload.sprite_pass.owner_id = owner_id;
    node->callback = EgCombat_UpdateTargetOverlayNode;

    return node;
}

void EgCombat_PopulateBatchPassHandles(EgCombatRenderNode *node) {
    EgCombatBatchPacketHeader *packet_hdr = node->packet_buf;
    s32 base_offset_a = packet_hdr->base_offset_a;
    s32 base_offset_b = packet_hdr->base_offset_b;
    s32 slot_idx = 0;
    s32 outer_idx;

    for (outer_idx = 0; outer_idx < 4; outer_idx += 1) {
        s32 dma_off_b = base_offset_b + outer_idx * 50;
        s32 dma_off_a = base_offset_a + 8;
        s32 inner_idx;

        for (inner_idx = 0; inner_idx < 8; inner_idx += 1) {
            EgCombatOverlayQueueEntry *queue_entry = &g_egcombat_overlay_queue.entries[slot_idx];
            s32 target_id = -1;

            if (slot_idx < g_egcombat_overlay_queue.count) {
                target_id = queue_entry->target_id;
            }

            node->payload.batch_pass.sub_handles[slot_idx] = EgCombat_AllocOverlayGlyph(
                target_id,
                queue_entry->kind,
                queue_entry->pos_x,
                queue_entry->pos_y,
                dma_off_a,
                dma_off_b + 8,
                0x7F,
                0x808080,
                packet_hdr->priority + 1);

            slot_idx += 1;
            dma_off_a += 50;
        }
    }
}

void EgCombat_BuildTransformedBoundsNode(EgCombatModelController *ctrl) {
    EgCombatBoundsBox bounds;
    EgCombatVec4f box_color = g_egcombat_default_box_color;
    EgCombatVec4f box_offset;
    EgCombatRect4i rect;
    EgCombatModelState *model_state;
    EgCombatModelHeader *model_hdr;
    EgCombatMeshInfo *mesh_info;
    u8 part_count;
    s32 part_idx;
    f32 init_min;
    f32 init_max;

    box_offset.x = 0.0f;
    box_offset.y = 0.0f;
    box_offset.z = 0.0f;
    box_offset.w = 1.0f;

    model_state = ctrl->state_obj;
    model_hdr = model_state->model_hdr;
    if (model_hdr->skip_bounds == 1) {
        return;
    }

    if (EgCombat_IsBoundsPreviewEnabled(0) != 1) {
        return;
    }

    EgCombat_BindMeshContext(&g_egcombat_mesh_context, 0, 1);
    EgCombat_UpdateMeshMatrices(&g_egcombat_mesh_context);

    init_min = g_egcombat_bounds_init_min;
    init_max = g_egcombat_bounds_init_max;
    bounds.min_pt.x = init_min;
    bounds.min_pt.y = init_min;
    bounds.min_pt.z = init_min;
    bounds.max_pt.x = init_max;
    bounds.max_pt.y = init_max;
    bounds.max_pt.z = init_max;

    mesh_info = g_egcombat_mesh_context.mesh_info;
    part_count = mesh_info->header->part_count;
    if (part_count != 0) {
        EgCombatBoneRecord *bone_records = g_egcombat_mesh_context.bone_table->records;

        for (part_idx = 0; part_idx < (s32)part_count; part_idx += 1) {
            EgCombatBoneRecord *part_bone = &bone_records[part_idx];
            u8 geom_idx = part_bone->geom_idx;
            EgCombatGeomPart *geom;
            u16 vert_count;
            u8 matrix_idx;
            EgCombatMatrix4f *matrix;
            EgCombatVec4f *verts;
            s32 vert_idx;

            if (geom_idx == 0xFF) {
                continue;
            }

            geom = &mesh_info->geom_table->entries[geom_idx];
            vert_count = geom->vert_count;
            if (vert_count == 0) {
                continue;
            }

            matrix_idx = part_bone->matrix_idx;
            verts = geom->verts;
            matrix = &bone_records[matrix_idx].matrix;

            for (vert_idx = 0; vert_idx < (s32)vert_count; vert_idx += 1) {
                EgCombatVec4f vert = verts[vert_idx];
                f32 tx = matrix->cols[0].x * vert.x + matrix->cols[1].x * vert.y +
                         matrix->cols[2].x * vert.z + matrix->cols[3].x * vert.w;
                f32 ty = matrix->cols[0].y * vert.x + matrix->cols[1].y * vert.y +
                         matrix->cols[2].y * vert.z + matrix->cols[3].y * vert.w;
                f32 tz = matrix->cols[0].z * vert.x + matrix->cols[1].z * vert.y +
                         matrix->cols[2].z * vert.z + matrix->cols[3].z * vert.w;

                if (tx < bounds.min_pt.x) {
                    bounds.min_pt.x = tx;
                }
                if (ty < bounds.min_pt.y) {
                    bounds.min_pt.y = ty;
                }
                if (tz < bounds.min_pt.z) {
                    bounds.min_pt.z = tz;
                }
                if (tx > bounds.max_pt.x) {
                    bounds.max_pt.x = tx;
                }
                if (ty > bounds.max_pt.y) {
                    bounds.max_pt.y = ty;
                }
                if (tz > bounds.max_pt.z) {
                    bounds.max_pt.z = tz;
                }
            }
        }
    }

    model_hdr = model_state->model_hdr;
    rect.min_x = model_hdr->min_x + 2;
    rect.min_y = model_hdr->min_y + 2;
    rect.max_x = model_hdr->max_x - 4;
    rect.max_y = model_hdr->max_y - 4;

    model_state->bounds_node = EgCombat_AllocBoundsBoxNode(
        3,
        &rect,
        &bounds,
        &box_color,
        &box_offset);
    ctrl->callback = EgCombat_UpdateBoundsBoxController;
}

void EgCombat_HandleMenuInput(EgCombatMenuController *ctrl) {
    EgCombatMenuPanel *panel = ctrl->panel;
    EgCombatMenuExtraPanel *extra_panel = ctrl->extra_panel;
    u8 btn_down;
    u8 btn_up;
    s32 i;

    if (ctrl->pending_sfx != -1) {
        if (EgCombat_IsSfxPlaying(ctrl->pending_sfx) == 1) {
            return;
        }
    }

    ctrl->pending_sfx = -1;

    if (g_egcombat_pad_input.btn_confirm == 1) {
        ctrl->pending_sfx = 0x74;
        EgCombat_PlayUiSound(0x74);
        EgCombat_PlayVoiceLine(g_egcombat_menu_voice_handle, 1, 0x3C, 0, 0x40, 0x7F);
        ctrl->callback = EgCombat_OnMenuConfirmed;
        return;
    }

    if (g_egcombat_pad_input.btn_cancel == 1) {
        if (panel->widget_a != NULL) {
            panel->widget_a->close_flag = 1;
        }
        if (panel->widget_e != NULL) {
            panel->widget_e->close_flag = 1;
        }
        if (panel->widget_d != NULL) {
            panel->widget_d->close_flag = 1;
        }
        if (panel->widget_b != NULL) {
            panel->widget_b->close_flag = 1;
        }
        if (panel->widget_c != NULL) {
            panel->widget_c->close_flag = 1;
        }
        for (i = 0; i < 3; i += 1) {
            if (panel->slot_widgets[i] != NULL) {
                panel->slot_widgets[i]->close_flag = 1;
            }
        }

        panel->group_a->fade_flag = 1;
        panel->group_b->fade_flag = 1;
        panel->exit_flag = 1;
        if (extra_panel != NULL) {
            extra_panel->exit_flag = 1;
        }

        EgCombat_PlayVoiceLine(g_egcombat_menu_voice_table[2], 2, 0x3C, 0, 0x40, 0x7F);
        ctrl->callback = EgCombat_OnMenuCancelled;
        return;
    }

    btn_down = g_egcombat_pad_input.btn_down;
    if (btn_down == 1 || (btn_down >= 0x18 && (btn_down & 7) == 0)) {
        ctrl->selection += 1;
        if (ctrl->selection >= 5) {
            ctrl->selection = 0;
        }
        EgCombat_UpdateMenuSelection(ctrl->selection);
        EgCombat_PlayVoiceLine(g_egcombat_menu_voice_handle, 0, 0x3C, 0, 0x40, 0x7F);
        return;
    }

    btn_up = g_egcombat_pad_input.btn_up;
    if (btn_up == 1 || (btn_up >= 0x18 && (btn_up & 7) == 0)) {
        ctrl->selection -= 1;
        if (ctrl->selection < 0) {
            ctrl->selection = 4;
        }
        EgCombat_UpdateMenuSelection(ctrl->selection);
        EgCombat_PlayVoiceLine(g_egcombat_menu_voice_handle, 0, 0x3C, 0, 0x40, 0x7F);
    }
}
