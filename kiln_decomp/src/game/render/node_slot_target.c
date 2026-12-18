#include "render/node_slot_target.h"

static void eg_render_w12_enqueue_split_layer(
    u32 handle,
    const EgRenderW12LayerEntry *layer,
    s32 start_y,
    s32 slice_h,
    s32 total_w,
    s32 total_h
) {
    if (slice_h <= 128) {
        EgAnim_EnqueueWaveTexUpload(
            handle,
            layer->tex_id,
            0,
            (s16)start_y,
            (s16)total_w,
            (s16)slice_h,
            (s16)layer->split_mode,
            (s16)layer->mode_param,
            (s16)total_h
        );
    } else {
        EgAnim_EnqueueWaveTexUpload(
            handle,
            layer->tex_id,
            0,
            (s16)start_y,
            (s16)total_w,
            128,
            (s16)layer->split_mode,
            (s16)layer->mode_param,
            (s16)total_h
        );
        EgAnim_EnqueueWaveTexUpload(
            handle + (u32)(total_w << 7),
            layer->tex_id,
            0,
            (s16)(start_y + 128),
            (s16)total_w,
            (s16)(slice_h - 128),
            (s16)layer->split_mode,
            (s16)layer->mode_param,
            (s16)total_h
        );
    }
}

void EgRender_TryDispatchChannelSlot(void) {
    s32 i;

    for (i = 0; i < EGRENDER_W12_CHANNEL_SLOT_COUNT; i++) {
        EgRenderW12ChannelSlot *slot = &g_eganim_w6_channel_slots[i];

        if (slot->active_04 == 0u) {
            continue;
        }
        if (slot->task_id != -1) {
            EgRenderW12Task *task = &g_egmenu_tasks[slot->task_id];

            if (task->active_id != g_egequip_default_state_id || task->state_04 != 0u) {
                continue;
            }
        }
        slot->task_id = (s16)EgRender_DispatchEffectSlot(
            0,
            12,
            (s32)slot->mode_05,
            slot,
            slot->entity
        );
        return;
    }
}

void EgRender_SpawnEmitterTask(
    EgRenderW12Entity *source_entity,
    s32 param_a,
    s32 param_b,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    f32 base_angle,
    f32 jitter
) {
    s32 i;

    for (i = 0; i < EGRENDER_W12_ENTITY_COUNT; i++) {
        EgRenderW12Entity *slot_entity = &g_egmenu_task_entities[i];
        EgRenderW12Task *task;

        if (slot_entity->data_ptr != NULL) {
            continue;
        }
        task = &g_egmenu_tasks[i];
        if (task->active_id == g_egequip_default_state_id) {
            continue;
        }

        task->slot_id = (s16)i;
        task->param = NULL;
        task->emitter_active_341 = 1u;
        slot_entity->record_index = task->slot_id;
        task->state_20 = g_egequip_default_state_id;
        slot_entity->pos = source_entity->pos;
        task->owner = source_entity;
        slot_entity->data_ptr = source_entity->data_ptr;
        task->callback = EgRender_UpdateEmitterSlot;

        task->payload.emitter_slot.target_entity = source_entity;
        task->payload.emitter_slot.pos_x = pos_x;
        task->payload.emitter_slot.pos_y = pos_y;
        task->payload.emitter_slot.pos_z = pos_z;
        task->payload.emitter_slot.base_angle = base_angle;
        task->payload.emitter_slot.jitter = jitter;
        task->payload.emitter_slot.param_20 = param_a;
        task->payload.emitter_slot.max_count = param_b;
        task->payload.emitter_slot.cur_count = 0;
        return;
    }
}

s32 EgRender_DispatchEntityAssetSlot(
    s32 unused0,
    s32 attach_id,
    const EgRenderW12DispatchParam *param,
    EgRenderW12Entity *source_entity
) {
    EgRenderW12EntityData *asset = g_egmenu_asset_table_b[param->asset_index];
    s32 dispatch_mode;

    (void)unused0;
    if (source_entity->entity_type == 0u && attach_id < 100) {
        s32 equip_idx = attach_id / 10;

        attach_id = attach_id % 10;
        source_entity->data_ptr = g_egfield_equip_slots[equip_idx].data_ptr;
    }

    dispatch_mode = (s32)g_egactor_w6_dispatch_lut[asset->flags_01];
    return EgRender_DispatchEffectSlot(0, dispatch_mode, attach_id, asset, source_entity);
}

void EgRender_TickAmbientSlotPool(void) {
    EgRender_UpdateAmbientParticle(&g_egrender_slot_pool);
    EgRender_EmitAmbientSlotPool(&g_egrender_slot_pool);
    EgRender_UpdateAmbientSlotPool(&g_egrender_slot_pool);
}

void EgRender_EnqueueEnvLayerDraws(void) {
    s32 layer_idx;

    for (layer_idx = 0; layer_idx < EGRENDER_W12_LAYER_COUNT; layer_idx++) {
        const EgRenderW12LayerEntry *layer = &g_egequip_env_state.layers[layer_idx];
        s32 total_w;
        s32 total_h;
        s32 scroll_step;
        s32 split_y;
        s32 first_h;
        u32 handle;

        if (layer->enabled != 1u) {
            continue;
        }

        total_w = (s32)((u32)layer->width_q << 2);
        total_h = (s32)((u32)layer->height_q << 2);
        scroll_step = (s32)layer->scroll_step;
        handle = g_egrender_layer_handles[layer_idx];

        if (layer->split_mode == 0u) {
            if (scroll_step > 0) {
                s32 rows_per_cycle = total_h / scroll_step;
                u32 phase = (u32)g_egequip_default_state_id % (u32)rows_per_cycle;

                split_y = (s32)phase * scroll_step;
            } else {
                s32 abs_step = (scroll_step >= 0) ? scroll_step : -scroll_step;
                u32 step_tick = (u32)g_egequip_default_state_id / (u32)abs_step;
                u32 step_rem = (u32)g_egequip_default_state_id % (u32)abs_step;

                if (step_rem != 0u) {
                    continue;
                }
                split_y = (s32)(step_tick % (u32)total_h);
            }

            first_h = total_h - split_y;
            EgAnim_EnqueueTexUpload(handle, layer->tex_id, 0, (s16)split_y, (s16)total_w, (s16)first_h);
            if (split_y != 0) {
                EgAnim_EnqueueTexUpload(
                    handle + (u32)(total_w * first_h),
                    layer->tex_id,
                    0,
                    0,
                    (s16)total_w,
                    (s16)split_y
                );
            }
        } else {
            if (scroll_step > 0) {
                s32 rows_per_cycle = total_h / scroll_step;
                u32 phase = (u32)g_egequip_default_state_id % (u32)rows_per_cycle;

                split_y = (s32)phase * scroll_step;
            } else {
                s32 abs_step = (scroll_step >= 0) ? scroll_step : -scroll_step;
                u32 step_tick = (u32)g_egequip_default_state_id / (u32)abs_step;

                split_y = (s32)(step_tick % (u32)total_h);
            }

            first_h = total_h - split_y;
            eg_render_w12_enqueue_split_layer(handle, layer, split_y, first_h, total_w, total_h);
            if (split_y != 0) {
                eg_render_w12_enqueue_split_layer(
                    handle + (u32)(total_w * first_h),
                    layer,
                    0,
                    split_y,
                    total_w,
                    total_h
                );
            }
        }
    }
}

void EgRender_UpdateSpecialEntityState(EgRenderW12SpecialEntity *entity) {
    u8 state = entity->state_1f0;

    switch (state) {
        case 0u:
            if (EgField_UpdateEntityAnimAlt(&entity->base, 0, 0) != 0) {
                entity->state_1f0 = 1u;
                entity->timer_1f2 = 0;
            }
            break;
        case 1u:
            EgField_UpdateEntityAnimAlt(&entity->base, 1, 1);
            entity->timer_1f2 += 1;
            if (entity->timer_1f2 >= 61) {
                entity->link_1f4->link_active_1f0 = 0;
            }
            if (entity->link_1f4->link_active_1f0 == 0) {
                entity->base.pos.y -= 250.0f;
                entity->base.dead_flag_143 = state;
                entity->state_1f0 = 2u;
                EgRender_SpawnEffectParticles(
                    &entity->base,
                    eg_render_w12_entity_pos_vec3(&entity->base),
                    16,
                    0,
                    0,
                    0.2f,
                    250.0f
                );
            }
            break;
        case 2u:
            if (EgField_UpdateEntityAnimAlt(&entity->base, 2, 0) != 0) {
                entity->state_1f0 = 6u;
                entity->timer_208 = 300.0f;
            }
            break;
        case 6u: {
            f32 timer = entity->timer_208;

            entity->timer_208 = timer - 1.0f;
            if (timer < 0.0f) {
                entity->base.data_ptr = NULL;
            }
            break;
        }
        default:
            break;
    }
}

u8 *EgRender_ReadScriptOperand(const EgRenderW12ScriptSlot *slot, u8 *stream, u32 *out_value) {
    u8 kind = stream[3];
    u8 index = stream[1];

    switch (kind) {
        case 0u:
            *out_value = slot->ints_20[index];
            break;
        case 1u:
            *out_value = eg_render_w12_f32_to_u32(slot->floats_60[index]);
            break;
        case 2u:
            *out_value = (u32)g_egactor_slot_masks_a[g_egequip_reward_table][index];
            break;
        case 3u:
            *out_value = eg_render_w12_f32_to_u32(g_egactor_slot_masks_b[g_egequip_reward_table][index]);
            break;
        case 4u:
            *out_value = (u32)FlagTable_GetBit(g_egequip_reward_table, (s32)index);
            break;
        default:
            break;
    }

    return stream + 4;
}

void *EgRender_ResolveTarget(u32 target_kind, u32 target_id, void *ctx) {
    s32 i;

    switch (target_kind) {
        case 0u:
            if (target_id == 0u) {
                return &g_egfield_spawn_pos;
            }
            return &g_egboot_root_scene_node;
        case 2u:
            for (i = 0; i < g_egboot_entity_b_count; i++) {
                if ((u32)eg_render_w12_entity_b_id(g_egboot_entity_b_list, i) == target_id) {
                    return eg_render_w12_entity_b_at(g_egboot_entity_b_list, i);
                }
            }
            return NULL;
        case 3u:
            for (i = 0; i < EGRENDER_W12_STATIC_NODE_COUNT; i++) {
                EgRenderW12StaticNode220 *node = &g_egboot_static_nodes_220[i];

                if (node->data_ptr != NULL && (u32)node->id_1f0 == target_id) {
                    return node;
                }
            }
            return NULL;
        case 4u:
            for (i = 0; i < EGRENDER_W12_STATIC_NODE_COUNT; i++) {
                EgRenderW12StaticNode1B0 *node = &g_egboot_static_nodes_1b0[i];

                if (node->data_ptr != NULL && (u32)node->id_150 == target_id) {
                    return node;
                }
            }
            return NULL;
        case 20u:
            return eg_render_w12_ptr_to_script_slot(ctx)->target_14;
        default:
            return NULL;
    }
}

s32 EgRender_NodeSetTargetBytes(EgRenderW12ScriptSlot *slot, EgRenderW12ScriptNode *node) {
    EgRenderW12TargetNode *target = eg_render_w12_ptr_to_target_node(
        EgRender_ResolveTarget(node->args[0], node->args[1], slot)
    );

    switch (target->entity_type) {
        case 0u:
        case 3u:
            target->target_param_c_1b1 = (u8)node->args[2];
            target->target_param_d_1b2 = (u8)node->args[3];
            break;
        case 2u:
            target->target_param_a_1a1 = (u8)node->args[2];
            target->target_param_b_1a2 = (u8)node->args[3];
            break;
        default:
            break;
    }

    node->callback = NULL;
    return 0;
}

s32 EgRender_NodeSetVisibilityMode(void *unused_ctx, EgRenderW12ScriptNode *node) {
    (void)unused_ctx;
    g_egboot_scene_dirty_flag = 1;
    g_egboot_visibility_mode = (s32)node->args[0];
    EgBoot_UpdateSceneNodeVisibility();
    node->callback = NULL;
    return 0;
}

s32 EgRender_NodeDestroyTargetActor(EgRenderW12ScriptSlot *slot, EgRenderW12ScriptNode *node) {
    void *target = EgRender_ResolveTarget(node->args[0], node->args[1], slot);

    if (node->args[0] == 2u) {
        EgEquip_ApplyDamageAndEffects(
            eg_render_w12_ptr_to_entity(target),
            -1,
            eg_render_w12_ptr_to_vec3(target)
        );
    }
    node->callback = NULL;
    return 0;
}

s32 EgRender_NodeSpawnTemplateActor(void *unused_ctx, EgRenderW12ScriptNode *node) {
    (void)unused_ctx;
    if (node->args[0] == 3u) {
        EgEquip_SpawnActorByTemplateId(
            (s32)node->args[1],
            eg_render_w12_u32_to_f32(node->args[2]),
            eg_render_w12_u32_to_f32(node->args[3]),
            eg_render_w12_u32_to_f32(node->args[4]),
            eg_render_w12_u32_to_f32(node->args[5])
        );
    }
    node->callback = NULL;
    return 0;
}

s32 EgRender_NodeCheckPlayerCondition(void *unused_ctx, EgRenderW12ScriptNode *node) {
    u32 mode = node->args[0];

    (void)unused_ctx;
    node->callback = NULL;

    switch (mode) {
        case 1u:
            return (s32)g_egfield_player_status.mode_03;
        case 2u:
            return (g_egequip_w7_player_hit_mode == 1u) ? 1 : 0;
        case 3u:
            return (g_egequip_w7_player_hit_mode == 2u) ? 1 : 0;
        case 4u:
            return (g_egequip_global_action_mode == 1u) ? 1 : 0;
        case 5u:
            return (g_egequip_global_action_mode == 2u) ? 1 : 0;
        case 6u:
            return (g_egequip_global_action_mode == 10u) ? 1 : 0;
        case 7u:
            return (g_egequip_global_action_mode == 0u) ? 1 : 0;
        default:
            return 0;
    }
}
