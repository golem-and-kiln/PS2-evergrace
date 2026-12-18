#include "menu/create_slot_node.h"

void EgMenu_StepArmorActionTimeline(
    EgMenuW14ActionActor *actor,
    s32 anim_id,
    s32 target_frame,
    EgMenuW14AnimTimeline *timeline) {
    EgMenuW14AnimScriptStream *script;
    s16 anim_word_off;
    s32 hit_table_word_off;
    u8 *cursor;
    const EgMenuW14AnimFrameHeader *hdr;
    const EgMenuW14AnimFxCmd *fx_cmd;
    const EgMenuW14AnimHitCmd *hit_cmd;
    const EgMenuW14AnimSndCmd *snd_cmd;
    EgMenuW14Vec4f vec_pos;
    EgMenuW14Vec4f vec_rot;
    EgMenuW14ActorMeshCtx *saved_mesh_ctx;
    s32 count;
    u32 part_code;
    u32 equip_param_a;
    u32 bank_val;
    s32 in_range;
    s32 voice_handle;
    s32 sfx_id;

    script = timeline->script;
    anim_word_off = script->header.anim_offsets[anim_id];
    if (anim_word_off == 0) {
        return;
    }

    hit_table_word_off = script->header.hit_table_word_offset;
    if (target_frame == 1) {
        timeline->cursor = egmenu_w14_timeline_offset(timeline, anim_word_off);
    }

    cursor = timeline->cursor;
    hdr = egmenu_w14_frame_header(cursor);
    if (hdr->tag.end_sentinel == -1) {
        return;
    }

    if (hdr->tag.frame_num == 0U) {
        cursor += 8 + ((u32)hdr->fx_count << 3) + ((u32)hdr->hit_count << 3) + ((u32)hdr->snd_count << 2);
        timeline->cursor = cursor;
        hdr = egmenu_w14_frame_header(cursor);
    }

    if ((s32)hdr->tag.frame_num != target_frame) {
        return;
    }

    cursor += 8;

    for (count = (s32)hdr->fx_count - 1; count != -1; count -= 1) {
        fx_cmd = egmenu_w14_fx_cmd(cursor);
        part_code = (u32)fx_cmd->part_code;
        EgCore_EvalEntityPartTransformA(
            actor,
            &g_egfield_player_rigs[part_code / 10U],
            (s32)(part_code % 10U),
            &vec_pos,
            &vec_rot);

        if (g_egfield_player_status.state_73 == 2 &&
            g_egmenu_w14_active_rig_ctx->equip_data[0x40] < 3U &&
            g_egmenu_w14_active_rig_ctx->equip_data[0x40] != 0U) {
            u32 parity = g_egcore_party_status.parity & 1U;
            u8 sub_id = g_egcore_party_status.slots[parity].equipped_sub_id;
            const EgMenuW14InventoryEntry *entry =
                g_egscript_inventory_blocks[(u32)sub_id + EGMENU_W14_INV_EQUIP_BASE].entries[parity];

            equip_param_a = (u32)entry->val_44 | ((u32)g_egcore_party_status.stat_56 & 0xF000U);
        } else {
            equip_param_a = (u32)g_egcore_party_status.stat_56;
        }

        EgActor_AllocDrawPacket(
            actor,
            (s32)fx_cmd->fx_type,
            equip_param_a,
            (u32)fx_cmd->param_b,
            &vec_pos,
            &vec_rot,
            EgField_HandleGuardHit,
            (f32)fx_cmd->scale_tenths * 10.0f);
        cursor += 8;
    }

    for (count = (s32)hdr->hit_count - 1; count != -1; count -= 1) {
        hit_cmd = egmenu_w14_hit_cmd(cursor);
        part_code = (u32)hit_cmd->part_code;
        saved_mesh_ctx = actor->mesh_ctx;
        actor->mesh_ctx = egmenu_w14_rig_as_mesh_ctx(&g_egfield_player_rigs[part_code / 10U]);
        EgRender_DispatchEffectSlot(
            (s32)hit_cmd->arg_a,
            (s32)hit_cmd->arg_b,
            (s32)(part_code % 10U),
            egmenu_w14_timeline_words_at(timeline, hit_table_word_off + hit_cmd->table_idx),
            actor);
        actor->mesh_ctx = saved_mesh_ctx;
        cursor += 8;
    }

    for (count = (s32)hdr->snd_count - 1; count != -1; count -= 1) {
        snd_cmd = egmenu_w14_snd_cmd(cursor);
        if (snd_cmd->bank_raw == 0U) {
            bank_val = actor->mesh_ctx->sound_banks[0];
        } else {
            bank_val = g_egscript_gs_packet_table[snd_cmd->bank_raw & 0x0FU];
        }

        in_range = RangeRule_CheckValue(bank_val, (s32)snd_cmd->sfx_id, (s32)snd_cmd->param);
        voice_handle = -1;

        if (actor->voice_active == 0 || in_range == 0) {
            sfx_id = (s32)snd_cmd->sfx_id;
            if (bank_val == g_egscript_gs_packet_table[4]) {
                EgMenuW14ActionActor *sub_actor = actor->sub_actor;
                if (sub_actor != NULL) {
                    if (actor->alt_sound_flag == 0U) {
                        u8 handler_index = sub_actor->handler_index;
                        u32 sfx_flags;

                        if (handler_index == 1U) {
                            sfx_flags = (u32)g_egequip_env_state.sfx_env_flags_170;
                        } else if (handler_index == 2U) {
                            sfx_flags = (u32)sub_actor->mesh_ctx->equip_data[0x94];
                        } else {
                            /* Original MIPS left $s7 uninitialized when handler_index != 1 && != 2 */
                            sfx_flags = 0U;
                        }

                        if ((sfx_flags & 2U) != 0U) {
                            sfx_id += 2;
                        } else {
                            sfx_id += (s32)(sfx_flags & 4U);
                        }
                    } else {
                        sfx_id += 4;
                    }

                    EgWorld_PushPendingItem(
                        (s16)egmenu_w14_read_u16_at(g_egmenu_w14_rig_actor_1f87f0.mesh_ctx->equip_data, 0x40));
                }
            }

            if (g_egrender_command_pending == 0) {
                voice_handle = EgWorld_PlaySoundEffectAtTarget(
                    actor,
                    bank_val,
                    sfx_id,
                    (s32)snd_cmd->param,
                    ((s32)snd_cmd->pitch_byte) << 6,
                    0x3F,
                    -1,
                    -1,
                    0);
            }
        }

        if (in_range != 0 && voice_handle >= 0) {
            actor->active_voice_id = voice_handle;
            actor->voice_active = 1;
        }
        cursor += 4;
    }

    timeline->cursor = cursor;
}

EgMenuW14CursorSlotNode *EgMenu_CreateCursorSlotNode(
    s32 item_id,
    s32 count,
    s32 slot_idx,
    u32 flags,
    s32 x,
    s32 y,
    s32 alpha,
    u32 color,
    s32 priority) {
    EgMenuW14GlyphUv icon_uv;
    EgMenuW14CursorSlotNode *node;

    (void)alpha;
    (void)color;

    icon_uv = g_egmenu_w14_item_icon_uv;
    node = egmenu_w14_alloc_cursor_slot_node();
    if (node == NULL) {
        return NULL;
    }

    node->slot_kind = 1U;
    node->slot_idx = slot_idx;
    node->pos_x = x;
    node->pos_y = y;
    node->item_id = item_id;
    node->priority = priority;
    node->icon_node = NULL;
    node->count_node = NULL;
    node->badge_node = NULL;

    if (item_id >= 0) {
        u32 parity = g_egcore_party_status.parity & 1U;
        const EgMenuW14InventoryEntry *entry = g_egscript_inventory_blocks[item_id].entries[parity];
        u32 icon_idx = (u32)entry->icon_idx;
        u64 icon_tex0 = (u64)(0x19408000U | (0x1A40U + (icon_idx << 3))) |
                        0x8000000000000000ULL |
                        ((u64)(icon_idx + 0x21C0U) << 37) |
                        ((u64)0xB000U << 19);
        u32 tint_color = (flags != 0U) ? 0x00404040U : 0x00808080U;
        u64 badge_tex0;
        EgMenuW14RenderNode *badge;

        if (count > 0) {
            node->icon_node = EgMenu_CreateSpriteNode(
                &icon_tex0,
                &icon_uv,
                x << 4,
                y << 4,
                0x7F,
                tint_color,
                priority);
        }

        if (count >= 2) {
            node->count_node = EgMenu_CreateNumberNode(
                x + 0x1F,
                y + 0x1C,
                count,
                1,
                0,
                0x7F,
                tint_color,
                priority + 1);
        }

        badge_tex0 = 0x8004380599409A40ULL;
        badge = EgMenu_CreateSpriteNode(
            &badge_tex0,
            &icon_uv,
            x << 4,
            y << 4,
            0x7F,
            0x00808080U,
            priority + 2);
        node->badge_node = badge;

        if ((flags & 1U) != 0U) {
            badge->data.sprite.tex0 = badge_tex0;
        } else if ((flags & 4U) != 0U) {
            badge->data.sprite.tex0 = 0x800440C599409C70ULL;
        } else if ((flags & 8U) != 0U) {
            badge->data.sprite.tex0 = 0x800440E599409C78ULL;
        } else {
            badge->tint_alpha = 0U;
        }
    }

    node->count = count;
    node->flags = flags;
    node->callback = EgCombat_UpdateCursorHighlight;
    node->border_a = NULL;
    node->border_b = NULL;
    node->prev_mask = 0U;
    node->cur_mask = 0U;
    node->blink_tick = 0;
    node->active_state = 0;
    return node;
}

EgMenuW14StatBarNode *EgMenu_CreateStatBarNode(
    s32 x,
    s32 y,
    s32 bar_width,
    s32 cur_val,
    s32 max_val,
    s32 delta,
    s32 align_right,
    s32 color_mode,
    s32 priority) {
    EgMenuW14StatBarNode *node;
    EgMenuW14StatBarStyle style;
    u64 bar_tex0;
    EgMenuW14GlyphUv bar_uv;
    s32 fill_w;
    s32 clamped_w;
    s32 bar_x;
    s32 delta_x;
    s32 val_x;
    s32 num_y;

    node = egmenu_w14_alloc_stat_bar_node();
    if (node == NULL) {
        return NULL;
    }

    node->x = x;
    node->y = y;
    node->bar_width = bar_width;
    node->cur_val = cur_val;
    node->max_val = max_val;
    node->delta = delta;
    node->slot_kind = 1U;
    node->color_mode = color_mode;
    node->align_right = align_right;
    node->priority = priority;
    node->anim_state = 0;

    if (color_mode == 0) {
        style = g_egmenu_w14_stat_bar_styles[0];
    } else if (color_mode == 1) {
        style = g_egmenu_w14_stat_bar_styles[1];
    } else {
        style = g_egmenu_w14_stat_bar_styles[2];
    }

    bar_tex0 = style.tex0;
    bar_uv = style.glyph;

    fill_w = (bar_width * cur_val) / max_val;
    clamped_w = (bar_width < fill_w) ? bar_width : fill_w;
    bar_uv.dx = (s16)(clamped_w << 4);

    if (align_right == 0) {
        bar_x = (x + bar_width) - clamped_w;
        val_x = x;
        delta_x = (x + bar_width) - 0x28;
    } else {
        bar_x = x;
        delta_x = x;
        val_x = (x + bar_width) - 0x1E;
    }

    node->bar_node = EgMenu_CreateSpriteNode(
        &bar_tex0,
        &bar_uv,
        bar_x << 4,
        y << 4,
        0x80,
        0x00505050U,
        priority);

    num_y = y - 2;
    node->value_node = EgMenu_CreateNumberNode(
        val_x,
        num_y,
        cur_val,
        3,
        0,
        0x7F,
        0x00808080U,
        priority);

    if (delta > 0) {
        node->delta_node = EgMenu_CreateNumberNode(
            delta_x,
            num_y,
            delta,
            4,
            1,
            0x7F,
            0x002080A0U,
            priority);
    } else if (delta < 0) {
        node->delta_node = EgMenu_CreateNumberNode(
            delta_x,
            num_y,
            delta,
            4,
            1,
            0x7F,
            0x00FF2060U,
            priority);
    } else {
        node->delta_node = NULL;
    }

    node->callback = EgCombat_CancelMultiEffectTask;
    return node;
}

void EgMenu_UpdateAndDrawSlotPool(void) {
    s32 i;

    for (i = 0; i < EGMENU_W14_SLOT_POOL_COUNT; i += 1) {
        EgMenuW14SlotRecord *slot = &g_egcombat_slot_pool[i];

        if (slot->active_flag != 1) {
            continue;
        }
        if (slot->close_flag != 0) {
            slot->active_flag = 0;
            continue;
        }

        if (slot->callback != NULL) {
            slot->callback(slot);
        }

        switch ((s32)(s8)(slot->slot_kind - 1U)) {
            case 0:
                break;
            case 1:
                if (slot->visible_flag != 0) {
                    EgCombat_DrawFramedBox(
                        &slot->payload.box.rect,
                        slot->payload.box.color_a,
                        slot->payload.box.color_b,
                        slot->payload.box.color_c,
                        slot->payload.box.priority);
                }
                break;
            case 2:
                if (slot->visible_flag != 0 && slot->payload.text.str != NULL) {
                    EgCore_DrawFormattedText(
                        slot->payload.text.str,
                        slot->payload.text.x,
                        slot->payload.text.y,
                        slot->payload.text.alpha,
                        slot->payload.text.priority,
                        (s32)slot->payload.text.flags,
                        0);
                }
                break;
            case 3:
                if (slot->visible_flag != 0) {
                    EgCombat_DrawFormattedNumber(
                        slot->payload.num.value,
                        slot->payload.num.digits,
                        slot->payload.num.zero_pad,
                        slot->payload.num.x + 2,
                        slot->payload.num.y + 2,
                        slot->payload.num.alpha,
                        0x00101010,
                        slot->payload.num.priority - 1);
                    EgCombat_DrawFormattedNumber(
                        slot->payload.num.value,
                        slot->payload.num.digits,
                        slot->payload.num.zero_pad,
                        slot->payload.num.x,
                        slot->payload.num.y,
                        slot->payload.num.alpha,
                        (s32)slot->payload.num.color,
                        slot->payload.num.priority);
                }
                break;
            case 4:
                if (slot->visible_flag != 0) {
                    EgCombat_EmitSpriteQuadPair(
                        &slot->payload.sprite.tex0,
                        &slot->payload.sprite.glyph,
                        slot->payload.sprite.pos_x,
                        slot->payload.sprite.pos_y,
                        slot->payload.sprite.alpha,
                        (s32)slot->payload.sprite.color,
                        slot->payload.sprite.priority);
                }
                break;
            case 5:
                if (slot->visible_flag != 0) {
                    EgMenu_RenderModelPreview(
                        slot->payload.model.type_id,
                        slot->payload.model.rect,
                        &slot->payload.model.rot_vec,
                        slot->payload.model.bounds);
                }
                break;
            default:
                break;
        }
    }
}

EgMenuW14SlideTask *EgMenu_CreateSlideTask(
    const u64 *tex_a,
    const EgMenuW14GlyphUv *tex_b,
    s32 base_x,
    s32 slide_dir,
    s32 base_y,
    s32 row_stride,
    s32 *row_idx_ptr,
    s32 alpha,
    u32 color,
    s32 priority) {
    EgMenuW14SlideTask *task;

    task = egmenu_w14_alloc_slide_task();
    if (task == NULL) {
        return NULL;
    }

    task->slide_dir = slide_dir;
    task->slot_kind = 1U;
    task->base_x = base_x;
    task->base_y = base_y;
    task->row_stride = row_stride;
    task->row_idx_ptr = row_idx_ptr;
    task->child_node = EgMenu_CreateSpriteNode(
        tex_a,
        tex_b,
        base_x << 4,
        ((*row_idx_ptr * row_stride) + base_y) << 4,
        alpha,
        color,
        priority);
    task->callback = EgMenu_StepSlideTask;
    task->anim_step = 0;
    task->close_request = 0;
    return task;
}
