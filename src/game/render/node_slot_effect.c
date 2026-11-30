#include "common.h"
#include "render/node_slot_effect.h"

void EgRender_RunScriptSlot(EgRenderScriptSlot *slot) {
    s32 i;
    s32 any_active;
    s32 running;
    u32 scratch_word;
    u8 *next_pc;

    if (slot->wait_flag != 0) {
        any_active = 0;
        for (i = 0; i < 16; i++) {
            if (slot->nodes[i].callback != NULL) {
                slot->nodes[i].callback(slot, &slot->nodes[i]);
                if (slot->nodes[i].callback != NULL) {
                    any_active = 1;
                }
            }
        }
        if (any_active != 0) {
            return;
        }
        slot->wait_flag = 0;
        slot->pc = slot->saved_pc;
    }

    running = 1;
    while (running != 0) {
        u8 opcode = *slot->pc;

        if (opcode < 0x65) {
            next_pc = g_egrender_opcode_handlers[opcode](slot, slot->pc, &scratch_word);
            if (slot->immediate_flag != 0) {
                slot->pc = next_pc;
            } else {
                for (i = 0; i < 16; i++) {
                    if (slot->nodes[i].callback != NULL) {
                        slot->wait_flag = 1;
                        running = 0;
                        slot->saved_pc = next_pc;
                    }
                }
                if (slot->wait_flag == 0) {
                    slot->pc = next_pc;
                }
            }
        } else {
            slot->pc = g_egrender_control_handlers[opcode - 0x65](slot, &running);
        }
    }
}

s32 EgRender_ApplyFadeNode(void *unused_ctx, EgRenderFadeNode *fade_node) {
    s32 i;

    (void)unused_ctx;
    if (fade_node->target_kind == 2) {
        for (i = 0; i < g_egrender_obj_pool_count; i++) {
            EgRenderPoolObj *pool_obj = &g_egrender_obj_pool_base[i];

            if (pool_obj->id_byte == fade_node->target_id) {
                pool_obj->alpha = fade_node->alpha_val;
                if (fade_node->alpha_val != 0) {
                    pool_obj->fade_timer = (f32)fade_node->fade_frames;
                }
            }
        }
    } else if (fade_node->target_kind == 3) {
        for (i = 0; i < 32; i++) {
            EgRenderEntitySlot *entity_slot = &g_egrender_entity_slots[i];

            if (entity_slot->active_ptr != 0 && entity_slot->id_byte == fade_node->target_id) {
                entity_slot->alpha = fade_node->alpha_val;
                if (fade_node->alpha_val != 0) {
                    entity_slot->fade_timer = (f32)fade_node->fade_frames;
                }
            }
        }
    }

    fade_node->active = 0;
    return 0;
}

u8 *EgRender_DispatchScriptNode(EgRenderScriptSlot *slot, u8 *stream, s32 *out_result) {
    u16 flags_and_cmd = (u16)(stream[2] | (stream[3] << 8));
    u8 arg_count = stream[1];
    u16 cmd_id;
    s32 free_idx;
    s32 j;
    EgRenderScriptNode *node;

    slot->immediate_flag = (u8)(flags_and_cmd >> 15);
    cmd_id = flags_and_cmd & 0x7FFF;
    stream += 4;

    for (free_idx = 0; free_idx < 16; free_idx++) {
        if (slot->nodes[free_idx].callback == NULL) {
            break;
        }
    }

    node = &slot->nodes[free_idx];
    node->callback = g_egrender_node_callbacks[cmd_id];

    for (j = 0; j < arg_count; j++) {
        u8 opcode = *stream;
        stream = g_egrender_opcode_handlers[opcode](slot, stream, &node->args[j]);
    }
    for (; j < 16; j++) {
        node->args[j] = 0;
    }

    *out_result = node->callback(slot, node);
    return stream;
}

void EgRender_DisplayPromptOverlay(void) {
    u16 glyph_buf[32];
    EgRenderQuadWord overlay_color;
    u8 *str_cursor;
    s32 glyph_count;
    s32 glyph_idx;
    s32 pass_idx;

    overlay_color = g_egrender_overlay_color;
    glyph_count = 0;
    glyph_idx = 0;
    str_cursor = g_egrender_prompt_text;

    if (*str_cursor != 0) {
        do {
            glyph_count += 1;
            str_cursor = EgRender_DecodePromptGlyph(str_cursor, &glyph_buf[glyph_idx]);
            glyph_idx += 1;
        } while (*str_cursor != 0);
    }

    for (pass_idx = 0; pass_idx < 3; pass_idx++) {
        EgRender_BeginOverlayDraw(0, 0, 0);
        EgRender_DrawGlyphStrip(glyph_buf, &overlay_color, 0xE, 0x10, 0x1C0, 0xC8, 0x20, 1, glyph_count);
        EgRender_SceGsSyncPath(0, 0);
        EgRender_FlushCache(0);
        while ((*EGRENDER_DMAC_GIF_CHCR & 0x100) != 0) {
        }
        EgRender_EndOverlayDraw(0);
    }
    EgRender_SceGsSyncV(0);
}

s32 EgRender_UpdateMotionNode(void *unused_ctx, EgRenderMotionNode *motion_node) {
    EgRenderMotionTarget *target;
    f32 sin_yaw;
    f32 cos_yaw;

    (void)unused_ctx;
    target = EgRender_FindMotionTarget(motion_node->target_kind, motion_node->target_id);
    if (motion_node->remaining_frames != -1) {
        motion_node->remaining_frames -= 1;
        if (motion_node->remaining_frames < 0) {
            motion_node->active = 0;
            return 0;
        }
    }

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

    return 0;
}

void EgRender_SpawnEffectSlot(s32 mode, u32 user_param, u32 param_c, u32 param_d) {
    EgRenderQuadWord default_vec;
    EgRenderEffectSlot *effect_slot;
    u8 *prev_dma_cursor;
    s32 i;

    default_vec = g_egrender_default_effect_vec;
    effect_slot = NULL;
    for (i = 0; i < 8; i++) {
        if (g_egrender_effect_slots[i].active_ptr == NULL) {
            effect_slot = &g_egrender_effect_slots[i];
            break;
        }
    }
    if (effect_slot == NULL) {
        return;
    }

    prev_dma_cursor = g_egrender_dma_cursor;
    g_egrender_dma_cursor = &g_egrender_dma_scratch_pool[effect_slot->index * 0xA000];
    EgRender_SetupEffectDma(effect_slot, &g_egrender_effect_presets[mode], 9, param_c, param_d, &default_vec);
    effect_slot->flag143 = 0;
    effect_slot->field1FC = 0;

    if (mode == 0) {
        effect_slot->scale = 1000.0f;
        effect_slot->user_param = user_param;
        effect_slot->sub_state = 0;
        effect_slot->timer = 0;
        effect_slot->rand_phase = (u8)(((EgRender_Rand() & 0xFFFF) >> 14) + 4);
    } else if (mode == 1) {
        effect_slot->user_param = user_param;
        effect_slot->sub_state = 0;
        effect_slot->timer = 0;
    }

    EgRender_InitEffectAnim(&effect_slot->anim, effect_slot->active_ptr->anim_data);
    EgRender_StartEffectAnim(effect_slot, effect_slot->header_ptr->bank, effect_slot->header_ptr->id, &effect_slot->anim);
    g_egrender_dma_cursor = prev_dma_cursor;
}

void EgRender_InitParticlePool(void) {
    s32 i;

    EgRender_ZeroWords(g_egrender_particles, 0x5C00);
    for (i = 0; i < 256; i++) {
        EgRenderParticleSlot *particle = &g_egrender_particles[i];

        particle->index = (s16)i;
        particle->kind = 8;
        particle->aux = &g_egrender_particle_aux[i];
        particle->flag13F = 0;
        particle->scale = 1.0f;
        particle->pos_x = (f32)EgRender_Rand() * g_egrender_rand_scale * 0x1.0p-31f;
        particle->pos_z = 0.0f;
        particle->pos_y = (f32)EgRender_Rand() * g_egrender_rand_scale * 0x1.0p-31f;
        particle->field3C = 1.0f;
        particle->field2C = 1.0f;
        particle->color_r = 128.0f;
        particle->color_g = 128.0f;
        particle->color_b = 128.0f;
        particle->color_a = 128.0f;
        if (g_egrender_scene_config.mode_threshold == particle->pos_z) {
            particle->update_cb = EgRender_ParticleUpdateB;
        } else {
            particle->update_cb = EgRender_ParticleUpdateA;
        }
        particle->draw_cb = EgRender_ParticleDrawDefault;
        particle->cleanup_cb = EgRender_ParticleCleanupDefault;
        particle->field128 = 0;
        particle->field164 = 0;
    }
}

void EgRender_UpdateEmitterSlot(void *unused_ctx, EgRenderEmitterObj *emitter) {
    EgRenderVec4 local_vec;
    f32 offset_angle;
    f32 jitter;
    s32 max_count;

    (void)unused_ctx;
    offset_angle = 0.0f;
    jitter = emitter->sub.jitter_range;
    local_vec.x = emitter->sub.pos_x;
    local_vec.y = emitter->sub.pos_y;
    local_vec.z = emitter->sub.pos_z;
    local_vec.w = 1.0f;

    if (jitter == 0.0f) {
        offset_angle = jitter - (f32)EgRender_Rand() * jitter * 0x1.0p-30f;
    }

    EgRender_EmitParticleBurst(
        emitter->sub.target_id,
        emitter->sub.target_id,
        0,
        &local_vec,
        1,
        emitter->sub.param20,
        emitter->sub.base_value + offset_angle);

    max_count = emitter->sub.max_count;
    if (max_count != -1) {
        emitter->sub.cur_count += 1;
        if (emitter->sub.cur_count >= max_count) {
            EgRender_StopEmitter(emitter->entity_id);
        }
    }
}

void EgRender_ResetEffectSlots(void) {
    s32 i;

    EgRender_ZeroWords(g_egrender_effect_slots, 0x4A0);
    for (i = 0; i < 8; i++) {
        g_egrender_effect_slots[i].index = (s16)i;
        g_egrender_effect_slots[i].active_ptr = NULL;
    }
}

s32 EgRender_UpdateYawNode(void *unused_ctx, EgRenderYawNode *yaw_node) {
    EgRenderMotionTarget *target;

    (void)unused_ctx;
    target = EgRender_FindMotionTarget(yaw_node->target_kind, yaw_node->target_id);
    if (yaw_node->remaining_frames != -1) {
        yaw_node->remaining_frames -= 1;
        if (yaw_node->remaining_frames < 0) {
            yaw_node->active = 0;
            return 0;
        }
    }

    target->yaw = EgRender_WrapAngle(target->yaw + yaw_node->delta_yaw);
    return 0;
}

void EgRender_UpdateCommandOverlay(void) {
    if (g_egrender_active_command_id != 0 && g_egrender_input_trigger == 1) {
        if (g_egrender_command_pending == 0) {
            g_egrender_command_pending = 1;
            EgRender_DisplayPromptOverlay();
            EgRender_PauseSubSystem();
        }
    }

    if (g_egrender_command_pending != 0) {
        EgRender_RunPauseOverlay();
        g_egrender_command_queue_tail = 1;
    } else if (g_egrender_command_queue_tail != 0) {
        EgRender_PauseSubSystem();
        EgRender_RunPauseOverlay();
        g_egrender_command_queue_tail = 0;
    }
}

void EgRender_StopAllEmitterSlots(void) {
    s32 i;

    for (i = 0; i < 350; i++) {
        if (g_egrender_actor_slots[i].active_ptr != 0 &&
            g_egrender_emitter_callbacks[i].callback == EgRender_UpdateEmitterSlot) {
            EgRender_StopEmitter(i);
        }
    }
}

void EgRender_UpdateEffectSlots(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        EgRenderEffectSlot *effect_slot = &g_egrender_effect_slots[i];

        if (effect_slot->active_ptr != NULL) {
            g_egrender_effect_update_table[effect_slot->active_ptr->type_id](effect_slot);
            EgRender_SubmitEffectAnim(
                effect_slot,
                effect_slot->header_ptr->bank,
                effect_slot->header_ptr->id,
                &effect_slot->anim);
        }
    }
}

void EgRender_InitRenderStateImpl(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        EgRenderLayerEntry *layer = &g_egrender_scene_config.layers[i];

        if (layer->enabled == 1) {
            EgRender_LoadLayerTexture(
                &g_egrender_layer_handles[i],
                layer->tex_id,
                0,
                0,
                (s32)layer->width_q << 2,
                (s32)layer->height_q << 2);
        }
    }
}
