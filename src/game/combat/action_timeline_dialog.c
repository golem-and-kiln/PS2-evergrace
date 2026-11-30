#include "common.h"
#include "combat/action_timeline_dialog.h"

void EgCombat_HandleDialogInput(EgCombatDialogController *ctrl) {
    EgCombatDialogSubPanel *sub_panel = ctrl->sub_panel;
    EgCombatDialogStatus *status = ctrl->status;
    s32 sfx_id;
    s32 found_empty;
    u8 btn_left;
    u8 btn_right;
    s32 i;

    if (g_egcombat_pad_input.btn_confirm == 1) {
        EgCombat_PlayVoiceLine(g_egcombat_menu_voice_handle, 1, 0x3C, 0, 0x40, 0x7F);
        sfx_id = -1;
        EgCombat_DispatchPanelAction(ctrl->action_target, sub_panel->cursor_idx);

        switch (sub_panel->cursor_idx) {
            case 0:
                if (ctrl->mode_count < 5) {
                    if (EgCombat_CheckStageRenderMode(0x23, 1) != 0) {
                        sfx_id = 0x6A;
                    } else {
                        sfx_id = 0x6E;
                        EgCombat_SetStageRenderMode(0x23, 1, 1);
                    }
                } else {
                    sfx_id = 0x6A;
                }
                break;
            case 1:
                sfx_id = 0x6C;
                break;
            case 2:
                sfx_id = 0x71;
                break;
            case 3:
                sfx_id = 0x70;
                break;
            case 4:
                sfx_id = 0x72;
                break;
            default:
                break;
        }

        found_empty = 0;
        for (i = 0; i < g_egcombat_overlay_queue.count; i += 1) {
            if (g_egcombat_overlay_queue.entries[i].pos_y == 0) {
                found_empty = 1;
                break;
            }
        }

        if (found_empty != 0) {
            ctrl->pending_sfx = sfx_id;
            EgCombat_PlayUiSound(sfx_id);
        }

        sub_panel->confirmed = 1;
        ctrl->callback = EgCombat_OnDialogConfirmed;
        return;
    }

    if (g_egcombat_pad_input.btn_cancel == 1) {
        status->cancel_flag = 1;
        sub_panel->cancel_flag = 1;

        for (i = 0; i < 4; i += 1) {
            if (ctrl->widgets[i] != NULL) {
                ctrl->widgets[i]->close_flag = 1;
            }
        }

        EgCombat_PlayVoiceLine(g_egcombat_menu_voice_handle, 2, 0x3C, 0, 0x40, 0x7F);
        ctrl->callback = EgCombat_OnDialogCancelled;
        return;
    }

    btn_left = g_egcombat_pad_input.reserved_00[0];
    if (btn_left == 1 || (btn_left >= 0x18 && (btn_left & 7) == 0)) {
        sub_panel->cursor_idx -= 1;
        if (sub_panel->cursor_idx < 0) {
            sub_panel->cursor_idx = sub_panel->item_count - 1;
        }
        EgCombat_PlayVoiceLine(g_egcombat_menu_voice_handle, 0, 0x3C, 0, 0x40, 0x7F);
        return;
    }

    btn_right = g_egcombat_pad_input.reserved_00[1];
    if (btn_right == 1 || (btn_right >= 0x18 && (btn_right & 7) == 0)) {
        sub_panel->cursor_idx += 1;
        if (sub_panel->cursor_idx > sub_panel->item_count - 1) {
            sub_panel->cursor_idx = 0;
        }
        EgCombat_PlayVoiceLine(g_egcombat_menu_voice_handle, 0, 0x3C, 0, 0x40, 0x7F);
    }
}

void EgCombat_UpdateAndDrawTextBox(EgCombatTextBoxState *box, s32 draw_mode) {
    s32 draw_x;
    s32 draw_y;
    s32 text_x;
    s32 text_y;

    if (box->state == 0) {
        return;
    }

    if (box->state == 1) {
        if (box->cur_width < box->target_width) {
            if (box->target_width - box->cur_width < 0x28) {
                box->cur_width = box->target_width;
            } else {
                box->cur_width += 0x28;
            }
        }

        if (box->cur_width == box->target_width) {
            if (box->cur_height < box->target_height) {
                if (box->target_height - box->cur_height < 0x14) {
                    box->cur_height = box->target_height;
                } else {
                    box->cur_height += 0x14;
                }
                if (box->cur_height == box->target_height) {
                    box->state = 2;
                }
            }
            if (box->cur_width == box->target_width && box->cur_height == box->target_height) {
                box->state = 2;
            }
        }
    } else if (box->state == 3) {
        if (box->cur_height != 0) {
            if (box->cur_height < 0x14) {
                box->cur_height = 0;
            } else {
                box->cur_height -= 0x14;
            }
        }

        if (box->cur_height == 0) {
            if (box->cur_width > 0) {
                if (box->cur_width < 0x28) {
                    box->cur_width = 0;
                } else {
                    box->cur_width -= 0x28;
                }
            }
            if (box->cur_width == 0) {
                box->state = 0;
            }
        }

        if (box->cur_width == 0 && box->cur_height == 0) {
            box->state = 0;
        }
    }

    if (draw_mode == 0) {
        return;
    }

    if (box->cur_width != 0 && box->cur_height != 0) {
        if (box->pos_x != 0) {
            draw_x = box->pos_x - 4;
        } else {
            draw_x = 0x13C - (box->cur_width / 2);
        }

        if (box->pos_y != 0) {
            draw_y = box->pos_y + (((s32)box->target_height - (s32)box->cur_height) / 2);
        } else {
            draw_y = 0xE0 - ((s32)box->cur_height / 2);
        }

        if (draw_mode == 1) {
            EgCombat_DrawTextBoxFrameA(draw_x, draw_y, box->cur_width + 8, box->cur_height, 0x1E834);
        } else {
            EgCombat_DrawTextBoxFrameB(draw_x, draw_y, box->cur_width + 8, box->cur_height, 0x1E834);
        }
    }

    if (box->state == 2) {
        text_x = 0x14A - (box->target_width / 2);
        text_y = 0xEA - ((s32)box->target_height / 2);
        EgCombat_DrawTextBoxString(box->text, text_x, text_y, 0x7F, 0x1E848, box->text_alpha, 0);
    }
}

void EgCombat_FlushPendingVoiceSlots(void) {
    s32 i;

    for (i = 0; i < 10; i += 1) {
        s32 slot_val = g_egcombat_pending_voice_slots[i];

        if (slot_val == 0) {
            continue;
        }

        switch (i) {
            case 0:
                EgCombat_TriggerVoiceSlot(&g_egcombat_menu_voice_table[3], slot_val, 0x69010);
                EgCombat_CommitVoiceQueue(1);
                break;
            case 3:
                EgCombat_TriggerVoiceSlot(&g_egcombat_menu_voice_table[4], slot_val, 0x78010);
                EgCombat_CommitVoiceQueue(1);
                break;
            case 7:
                EgCombat_TriggerVoiceSlot(&g_egcombat_menu_voice_table[6], slot_val, 0x7D010);
                EgCombat_CommitVoiceQueue(1);
                break;
            case 9:
                EgCombat_TriggerVoiceSlot(&g_egcombat_menu_voice_handle, slot_val, 0x5010);
                EgCombat_CommitVoiceQueue(1);
                break;
            default:
                break;
        }

        g_egcombat_pending_voice_slots[i] = 0;
    }
}

void EgCombat_InitRenderMemoryPools(s32 pool_mode) {
    u32 cursor_a;
    u32 cursor_b;
    s32 i;
    s32 j;

    g_egcombat_vram_cursor_primary = EgCombat_AlignBufferCursor(g_egcombat_vram_cursor_primary, 0x80);
    g_egcombat_vram_cursor_secondary = EgCombat_AlignBufferCursor(g_egcombat_vram_cursor_secondary, 0x80);

    if (pool_mode == 0) {
        for (i = 0; i < 10; i += 1) {
            EgCombatRenderSlotPool *pool = &g_egcombat_render_slot_pools[i];

            for (j = 0; j < 40; j += 1) {
                pool->flags_a[j] = 0xFF;
                pool->flags_b[j] = 0;
                pool->entries[j] = 0;
            }
            g_egcombat_pending_voice_slots[i] = 0;
        }

        cursor_a = g_egcombat_vram_cursor_primary;
        g_egcombat_pool0_primary_addrs[0] = cursor_a;
        cursor_a += 0xA8000;
        g_egcombat_pool0_primary_addrs[1] = cursor_a;
        cursor_a += 0x68000;
        g_egcombat_pool0_primary_addrs[2] = cursor_a;
        cursor_a += 0x80000;
        g_egcombat_pool0_primary_addrs[3] = cursor_a;
        cursor_a += 0x68000;
        g_egcombat_pool0_primary_addrs[4] = cursor_a;
        cursor_a += 0x10000;
        g_egcombat_pool0_primary_addrs[5] = cursor_a;
        cursor_a += 0xA8000;
        g_egcombat_pool0_primary_addrs[6] = cursor_a;
        g_egcombat_pool0_primary_addrs[7] = cursor_a;
        cursor_a += 0x80000;
        g_egcombat_pool0_primary_addrs[8] = cursor_a;
        g_egcombat_pool0_primary_addrs[9] = cursor_a;
        cursor_a += 0x118000;
        g_egcombat_pool0_primary_addrs[10] = cursor_a;
        g_egcombat_pool0_work_base = cursor_a;
        cursor_a += 0x38000;
        g_egcombat_pool0_aux_base_a = cursor_a;
        cursor_a += 0x8000;
        g_egcombat_pool0_aux_base_b = cursor_a;
        cursor_a += 0x8000;
        g_egcombat_vram_cursor_primary = cursor_a;

        cursor_b = g_egcombat_vram_cursor_secondary;
        g_egcombat_pool0_secondary_addrs[0] = cursor_b;
        cursor_b += 0x14000;
        g_egcombat_pool0_secondary_addrs[1] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool0_secondary_addrs[2] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool0_secondary_addrs[3] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool0_secondary_addrs[4] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool0_secondary_addrs[5] = cursor_b;
        cursor_b += 0x14000;
        g_egcombat_pool0_secondary_addrs[6] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool0_secondary_addrs[7] = cursor_b;
        cursor_b += 0x1B800;
        g_egcombat_pool0_secondary_addrs[8] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool0_secondary_addrs[9] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool0_secondary_addrs[10] = cursor_b;
        g_egcombat_vram_cursor_secondary = cursor_b;

        for (i = 15; i >= 0; i -= 1) {
            g_egcombat_render_channel_states[i].active_flag = 1;
        }
        g_egcombat_active_render_slot = -1;
    } else if (pool_mode == 1) {
        for (i = 0; i < 10; i += 1) {
            EgCombatRenderSlotPool *pool = &g_egcombat_render_slot_pools[10 + i];

            for (j = 0; j < 40; j += 1) {
                pool->flags_a[j] = 0xFF;
                pool->flags_b[j] = 0;
                pool->entries[j] = 0;
            }
        }

        cursor_a = g_egcombat_vram_cursor_primary;
        g_egcombat_pool1_primary_addrs[0] = cursor_a;
        cursor_a += 0xA8000;
        g_egcombat_pool1_primary_addrs[1] = cursor_a;
        cursor_a += 0x68000;
        g_egcombat_pool1_primary_addrs[2] = cursor_a;
        cursor_a += 0x80000;
        g_egcombat_pool1_primary_addrs[3] = cursor_a;
        cursor_a += 0x68000;
        g_egcombat_pool1_primary_addrs[4] = cursor_a;
        cursor_a += 0x10000;
        g_egcombat_pool1_primary_addrs[5] = cursor_a;
        cursor_a += 0xA8000;
        g_egcombat_pool1_primary_addrs[6] = cursor_a;
        g_egcombat_pool1_primary_addrs[7] = cursor_a;
        cursor_a += 0x80000;
        g_egcombat_pool1_primary_addrs[8] = cursor_a;
        g_egcombat_pool1_primary_addrs[9] = cursor_a;
        cursor_a += 0x118000;
        g_egcombat_pool1_primary_addrs[10] = cursor_a;
        g_egcombat_pool1_work_base = cursor_a;
        cursor_a += 0x38000;
        g_egcombat_pool1_aux_base_a = cursor_a;
        cursor_a += 0x8000;
        g_egcombat_pool1_aux_base_b = cursor_a;
        cursor_a += 0x8000;
        g_egcombat_vram_cursor_primary = cursor_a;

        cursor_b = g_egcombat_vram_cursor_secondary;
        g_egcombat_pool1_secondary_addrs[0] = cursor_b;
        cursor_b += 0x14000;
        g_egcombat_pool1_secondary_addrs[1] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool1_secondary_addrs[2] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool1_secondary_addrs[3] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool1_secondary_addrs[4] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool1_secondary_addrs[5] = cursor_b;
        cursor_b += 0x14000;
        g_egcombat_pool1_secondary_addrs[6] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool1_secondary_addrs[7] = cursor_b;
        cursor_b += 0x1B800;
        g_egcombat_pool1_secondary_addrs[8] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool1_secondary_addrs[9] = cursor_b;
        cursor_b += 0x4000;
        g_egcombat_pool1_secondary_addrs[10] = cursor_b;
        g_egcombat_vram_cursor_secondary = cursor_b;
    }
}

void EgCombat_InitWindowPanelNodes(EgCombatWindowPanelCtrl *ctrl) {
    EgCombatWindowMetrics *metrics = ctrl->metrics;
    s32 i;

    if (metrics->skip_window == 1) {
        return;
    }

    ctrl->main_node = EgCombat_AllocWindowFrameNode(
        &g_egcombat_window_style_main,
        g_egcombat_window_style_main.uv_data,
        metrics->pos_x + 8,
        0,
        metrics->pos_y + 12,
        0x16,
        ctrl->rect_params,
        0x60,
        0x808080,
        metrics->priority + 1);

    ctrl->top_node = EgCombat_AllocWindowCornerNode(
        &g_egcombat_window_style_top,
        g_egcombat_window_style_top.uv_data,
        (metrics->pos_x + metrics->width - 0x18) << 4,
        (metrics->pos_y + 8) << 4,
        0x7F,
        0x808080,
        metrics->priority + 1);

    ctrl->mid_node = EgCombat_AllocWindowCornerNode(
        &g_egcombat_window_style_mid,
        g_egcombat_window_style_mid.uv_data,
        (metrics->pos_x + metrics->width - 0x18) << 4,
        (metrics->pos_y + metrics->height - 0x18) << 4,
        0x7F,
        0x808080,
        metrics->priority + 1);

    ctrl->top_node->enabled = 0;
    ctrl->mid_node->enabled = 0;

    for (i = 0; i < 10; i += 1) {
        ctrl->panel_slots_a[i] = 0;
        ctrl->panel_slots_b[i] = 0;
    }

    ctrl->initialized = 1;
    ctrl->callback = EgCombat_UpdateWindowPanel;
}

void EgCombat_StepActorActionTimeline(EgCombatActionActor *actor, s32 anim_id, s32 target_frame, EgCombatAnimTimeline *timeline) {
    EgCombatAnimScriptStream *script = timeline->script;
    s16 start_word_off = script->header.anim_offsets[anim_id];
    s32 *hit_table;
    void *raw_cursor;
    EgCombatAnimFrameHeader *frame;
    u8 *cur_bytes;
    s32 fx_count;
    s32 hit_count;
    s32 snd_count;
    EgCombatVec4f vec_a;
    EgCombatVec4f vec_b;

    if (start_word_off == 0) {
        return;
    }

    hit_table = &script->words[script->header.hit_table_word_offset];
    if (target_frame == 1) {
        timeline->cursor = &script->bytes[start_word_off * 4];
    }

    raw_cursor = timeline->cursor;
    frame = raw_cursor;
    if (frame->tag.end_sentinel == -1) {
        return;
    }

    if (frame->tag.frame_num == 0) {
        cur_bytes = timeline->cursor;
        cur_bytes += 8 + (s32)frame->fx_count * 8 + (s32)frame->hit_count * 8 + (s32)frame->snd_count * 4;
        timeline->cursor = cur_bytes;
        raw_cursor = cur_bytes;
        frame = raw_cursor;
    }

    if (target_frame != (s32)frame->tag.frame_num) {
        return;
    }

    cur_bytes = timeline->cursor;
    cur_bytes += 8;

    fx_count = frame->fx_count;
    while (fx_count > 0) {
        void *cmd_ptr = cur_bytes;
        EgCombatAnimFxCmd *fx_cmd = cmd_ptr;

        fx_count -= 1;
        EgCombat_SampleActorBoneVec(actor, actor->mesh_ctx, fx_cmd->bone_id, &vec_a, &vec_b);
        EgCombat_SpawnActionEffect(
            actor,
            fx_cmd->fx_type,
            fx_cmd->param_a,
            fx_cmd->param_b,
            &vec_a,
            &vec_b,
            0,
            (f32)fx_cmd->scale_tenths * 10.0f);
        cur_bytes += 8;
    }

    hit_count = frame->hit_count;
    while (hit_count > 0) {
        void *cmd_ptr = cur_bytes;
        EgCombatAnimHitCmd *hit_cmd = cmd_ptr;

        hit_count -= 1;
        EgCombat_RegisterActionHitbox(
            hit_cmd->arg_a,
            hit_cmd->arg_b,
            hit_cmd->arg_c,
            &hit_table[hit_cmd->table_idx],
            actor);
        cur_bytes += 8;
    }

    snd_count = frame->snd_count;
    while (snd_count > 0) {
        void *cmd_ptr = cur_bytes;
        EgCombatAnimSndCmd *snd_cmd = cmd_ptr;
        s32 voice_handle;

        snd_count -= 1;
        if (snd_cmd->bank_raw == 0) {
            voice_handle = actor->mesh_ctx->sound_banks[0];
        } else {
            voice_handle = g_egcombat_menu_voice_table[snd_cmd->bank_raw & 0x0F];
        }
        EgCombat_PlayBankSfx(voice_handle, snd_cmd->sfx_id, snd_cmd->param);
        cur_bytes += 4;
    }

    timeline->cursor = cur_bytes;
}

void EgCombat_StepPlayerActionTimeline(EgCombatActionActor *actor, s32 anim_id, s32 target_frame, EgCombatAnimTimeline *timeline) {
    EgCombatAnimScriptStream *script = timeline->script;
    s16 start_word_off = script->header.anim_offsets[anim_id];
    s32 *hit_table;
    void *raw_cursor;
    EgCombatAnimFrameHeader *frame;
    u8 *cur_bytes;
    s32 fx_count;
    s32 hit_count;
    s32 snd_count;
    EgCombatVec4f vec_a;
    EgCombatVec4f vec_b;

    if (start_word_off == 0) {
        return;
    }

    hit_table = &script->words[script->header.hit_table_word_offset];
    if (target_frame == 1) {
        timeline->cursor = &script->bytes[start_word_off * 4];
    }

    raw_cursor = timeline->cursor;
    frame = raw_cursor;
    if (frame->tag.end_sentinel == -1) {
        return;
    }

    if (frame->tag.frame_num == 0) {
        cur_bytes = timeline->cursor;
        cur_bytes += 8 + (s32)frame->fx_count * 8 + (s32)frame->hit_count * 8 + (s32)frame->snd_count * 4;
        timeline->cursor = cur_bytes;
        raw_cursor = cur_bytes;
        frame = raw_cursor;
    }

    if (target_frame != (s32)frame->tag.frame_num) {
        return;
    }

    cur_bytes = timeline->cursor;
    cur_bytes += 8;

    fx_count = frame->fx_count;
    while (fx_count > 0) {
        void *cmd_ptr = cur_bytes;
        EgCombatAnimFxCmd *fx_cmd = cmd_ptr;

        fx_count -= 1;
        EgCombat_SampleActorBoneVec(actor, actor->mesh_ctx, fx_cmd->bone_id, &vec_a, &vec_b);
        EgCombat_SpawnActionEffect(
            actor,
            fx_cmd->fx_type,
            fx_cmd->param_a,
            fx_cmd->param_b,
            &vec_a,
            &vec_b,
            0,
            (f32)fx_cmd->scale_tenths * 10.0f);
        cur_bytes += 8;
    }

    hit_count = frame->hit_count;
    while (hit_count > 0) {
        void *cmd_ptr = cur_bytes;
        EgCombatAnimHitCmd *hit_cmd = cmd_ptr;

        hit_count -= 1;
        EgCombat_RegisterActionHitbox(
            hit_cmd->arg_a,
            hit_cmd->arg_b,
            hit_cmd->arg_c,
            &hit_table[hit_cmd->table_idx],
            actor);
        cur_bytes += 8;
    }

    snd_count = frame->snd_count;
    while (snd_count > 0) {
        void *cmd_ptr = cur_bytes;
        EgCombatAnimSndCmd *snd_cmd = cmd_ptr;
        s32 voice_handle;
        s32 voice_result;
        s32 active_id = -1;

        snd_count -= 1;
        if (snd_cmd->bank_raw == 0) {
            voice_handle = actor->mesh_ctx->sound_banks[0];
        } else {
            voice_handle = g_egcombat_menu_voice_table[snd_cmd->bank_raw & 0x0F];
        }

        voice_result = EgCombat_PlayBankSfx(voice_handle, snd_cmd->sfx_id, snd_cmd->param);
        if (actor->voice_active == 0 || voice_result == 0) {
            if (g_egcombat_voice_3d_disabled == 0) {
                active_id = EgCombat_PlayVoice3D(
                    actor,
                    voice_handle,
                    snd_cmd->sfx_id,
                    snd_cmd->param,
                    (s32)snd_cmd->pitch_byte << 6,
                    0x3F,
                    -1,
                    -1,
                    0);
            }
        }

        if (voice_result != 0 && active_id >= 0) {
            actor->active_voice_id = active_id;
            actor->voice_active = 1;
        }

        cur_bytes += 4;
    }

    timeline->cursor = cur_bytes;
}
