#include "common.h"
#include "anim/create_widget_cmd.h"

EgAnimPromptWidget *EgAnim_CreatePromptWidget(s32 mode, s32 text_id) {
    EgAnimPromptWidget *widget;

    widget = EgAnim_AllocWidgetBlock();
    if (widget == NULL) {
        return NULL;
    }

    widget->active = 0;
    widget->mode = (u8)mode;
    if ((s8)mode == 1) {
        widget->panel = EgAnim_CreateTextPromptBox(0, 2, 0x32, 0x1F, 0x32, 0x1F, 0x2B, 9, text_id);
    } else {
        widget->panel = EgAnim_CreateTextPromptBox(1, 3, 0, 0x1F, -0xB4, 0x1F, 0x1E, 9, text_id);
    }

    widget->panel_flag = 0;
    widget->update_fn = EgAnim_StepPromptWidget;
    return widget;
}

EgAnimListMenuWidget *EgAnim_CreateListMenuWidget(void) {
    EgAnimListMenuWidget *widget;
    void *box_widget;
    s32 i;

    widget = EgAnim_AllocWidgetBlock();
    if (widget == NULL) {
        return NULL;
    }

    widget->active = 0;
    widget->list_state = 0;
    widget->panel = NULL;

    box_widget = EgAnim_CreateListBoxWidget(
        &g_eganim_list_box_spec,
        g_eganim_list_box_spec.pos_x,
        g_eganim_list_box_spec.pos_y,
        g_eganim_list_box_spec.width,
        g_eganim_list_box_spec.height
    );
    widget->box_widget = box_widget;
    EgAnim_AttachBoxWidget(box_widget);

    widget->confirm_flag = 0;
    widget->last_valid = -1;
    widget->scroll_offset = 0;
    widget->res_table = g_eganim_menu_res_table;
    widget->res_entries = g_eganim_menu_res_table->entries;
    widget->first_valid = -1;

    for (i = 0; i < (s32)g_eganim_list_entry_count; i += 1) {
        if (EgAnim_IsListItemUnlocked(g_eganim_list_item_ids[i]) != 0) {
            widget->last_valid = i;
            if (widget->first_valid == -1) {
                widget->first_valid = i;
            }
        }
    }

    widget->selected_idx = widget->first_valid;
    widget->update_fn = EgAnim_StepListMenuWidget;
    return widget;
}

void EgAnim_InitListMenuSprites(EgAnimDetailSpriteWidget *widget) {
    EgAnimQuadColor quad_color;

    quad_color = g_eganim_menu_quad_color;
    if (widget->panel->ready == 0) {
        return;
    }

    widget->sprite_a = EgAnim_CreateMenuSpriteSlot(
        widget->tex_header,
        &quad_color,
        widget->pos_x << 4,
        widget->pos_y << 4,
        0x7F,
        0x808080,
        widget->layer_z + 1
    );

    widget->sprite_b = EgAnim_CreateMenuSpriteSlot(
        g_eganim_list_sprite_templates[0].header,
        g_eganim_list_sprite_templates[0].payload,
        (widget->pos_x - 2) << 4,
        (widget->pos_y - 2) << 4,
        0x7F,
        0x808080,
        widget->layer_z + 2
    );
    widget->sprite_b->alpha = widget->alpha;

    widget->sprite_c = EgAnim_CreateMenuSpriteSlot(
        g_eganim_list_sprite_templates[1].header,
        g_eganim_list_sprite_templates[1].payload,
        (widget->pos_x + 0x34) << 4,
        (widget->pos_y + 0x34) << 4,
        0x7F,
        0x808080,
        widget->layer_z + 2
    );
    widget->sprite_c->alpha = widget->alpha;
    widget->update_fn = EgAnim_StepListSprites;
}

void EgAnim_MeasureTextLayout(const u8 *text, s32 *out_max_cols, s32 *out_lines) {
    s32 line_count;
    s32 max_cols;
    s32 cur_cols;
    u8 glyph_scratch[16];
    u8 ch;

    line_count = 1;
    max_cols = 0;
    cur_cols = 0;
    ch = *text;

    while (ch != 0) {
        if (ch == '/') {
            cur_cols = 0;
            text += 1;
            line_count += 1;
        } else if (ch == '(' && (u32)(text[2] - '0') < 10U) {
            text += 4;
        } else if (ch == '(' && (u32)(text[1] - '0') < 10U) {
            text += 3;
        } else if (ch == '*') {
            cur_cols += 1;
            g_eganim_text_parser.has_asterisk = 1;
            text += 1;
        } else if (ch == '#') {
            cur_cols += 1;
            text += 1;
        } else {
            cur_cols += 1;
            if ((g_eganim_text_parser.flags & 0x80U) == 0) {
                text = EgAnim_AdvanceStandardGlyph(text, glyph_scratch);
            } else {
                text = EgAnim_AdvanceExtendedGlyph(text, glyph_scratch);
            }
        }

        if (max_cols < cur_cols) {
            max_cols = cur_cols;
        }
        ch = *text;
    }

    *out_max_cols = max_cols;
    *out_lines = line_count;
}

EgAnimGridMenuWidget *EgAnim_CreateGridMenuWidget(s32 mode) {
    EgAnimGridMenuWidget *widget;

    widget = EgAnim_AllocWidgetBlock();
    if (widget == NULL) {
        return NULL;
    }

    widget->active = 0;
    widget->sub_panel = NULL;
    widget->grid_state = 0;

    if (mode == 1) {
        widget->slots[0] = EgAnim_CreateMenuSpriteSlot(
            g_eganim_grid_templates_a[0].header,
            g_eganim_grid_templates_a[0].payload,
            0,
            0,
            0x80,
            0x80,
            0xF42800
        );
        widget->slots[1] = EgAnim_CreateMenuSpriteSlot(
            g_eganim_grid_templates_a[1].header,
            g_eganim_grid_templates_a[1].payload,
            0x1000,
            0,
            0x80,
            0x80,
            0xF42800
        );
        widget->slots[2] = EgAnim_CreateMenuSpriteSlot(
            g_eganim_grid_templates_a[2].header,
            g_eganim_grid_templates_a[2].payload,
            0x1FF0,
            0,
            0x80,
            0x80,
            0xF42800
        );
        widget->slots[3] = EgAnim_CreateMenuSpriteSlot(
            g_eganim_grid_templates_a[3].header,
            g_eganim_grid_templates_a[3].payload,
            0x1FF0,
            0xFF0,
            0x80,
            0x80,
            0xF42800
        );
    } else {
        widget->slots[0] = EgAnim_CreateMenuSpriteSlot(
            g_eganim_grid_templates_b[0].header,
            g_eganim_grid_templates_b[0].payload,
            0,
            0,
            0x80,
            0x80,
            0xF42800
        );
        widget->slots[1] = EgAnim_CreateMenuSpriteSlot(
            g_eganim_grid_templates_b[1].header,
            g_eganim_grid_templates_b[1].payload,
            0x2000,
            0,
            0x80,
            0x80,
            0xF42800
        );
        widget->slots[2] = EgAnim_CreateMenuSpriteSlot(
            g_eganim_grid_templates_b[2].header,
            g_eganim_grid_templates_b[2].payload,
            0x2000,
            0x1000,
            0x80,
            0x80,
            0xF42800
        );
        widget->slots[3] = NULL;
    }

    widget->prompt = EgAnim_CreatePromptWidget(mode, 0xF42C00);
    widget->cursor_index = 0;
    widget->mode = (u8)mode;
    widget->update_fn = EgAnim_StepGridMenuWidget;
    return widget;
}

void EgAnim_DrawSpriteBufferPass(s32 slot_index) {
    EgAnimRgbaColor color;
    EgAnimGifQuad *packet;
    EgAnimGifQuad *end_packet;
    s32 half_index;

    color.r = 0x80;
    color.g = 0x80;
    color.b = 0x80;
    color.a = g_eganim_tex_work_buf->alpha_table[slot_index];

    half_index = slot_index / 2;
    EgAnim_PrepareTextureUpload(&g_eganim_tex_slots[half_index]);

    packet = g_eganim_dma_buffers[g_eganim_active_buffer];
    packet[0].u32x4[0] = 5;
    packet[0].u32x4[1] = 0x10000000;
    packet[0].u32x4[2] = 0xE;
    packet[0].u32x4[3] = 0;

    packet[1].u64x2[0] = 0xFFFFFFFFULL;
    packet[1].u64x2[1] = 0x3FULL;
    packet[2].u64x2[0] = 0x33001ULL;
    packet[2].u64x2[1] = 0x47ULL;
    packet[3].u64x2[0] = 0x44ULL;
    packet[3].u64x2[1] = 0x42ULL;
    packet[4].u64x2[0] = 0x60ULL;
    packet[4].u64x2[1] = 0x14ULL;
    packet[5].u64x2[0] = (((u64)((half_index * 4) + 0x3E80)) << 37) | 0x8000000665321A40ULL;
    packet[5].u64x2[1] = 0x6ULL;

    packet[6].u32x4[0] = 0x8002;
    packet[6].u32x4[1] = 0x30AB4000;
    packet[6].u32x4[2] = 0x513;
    packet[6].u32x4[3] = 0;

    end_packet = EgAnim_AppendGifSpritePacket(
        &packet[7],
        &g_eganim_fullscreen_sprite_desc,
        &color,
        0,
        0,
        640,
        224
    );

    EgAnim_SubmitGifPacket(
        g_eganim_dma_buffers[g_eganim_active_buffer],
        (s32)(end_packet - g_eganim_dma_buffers[g_eganim_active_buffer])
    );

    g_eganim_active_buffer = (g_eganim_active_buffer == 0) ? 1 : 0;
}

s32 EgAnim_CmdSpawnEffect(EgAnimScriptContext *script_ctx, EgAnimEffectCommand *effect_cmd) {
    EgAnimTargetEntity *target;
    s32 i;

    target = EgAnim_ResolveScriptTarget(effect_cmd->target_kind, effect_cmd->target_id, script_ctx);
    effect_cmd->pending = 0;

    for (i = 0; i < effect_cmd->count; i += 1) {
        if ((g_eganim_effect_budget - 1) <= 0) {
            break;
        }
        EgAnim_SpawnTargetEffect(effect_cmd->effect_id, 100, effect_cmd->effect_param, &g_eganim_default_effect_param, target);
        g_eganim_effect_budget -= 1;
    }

    return 0;
}

s32 EgAnim_CmdReadTargetStatus(EgAnimScriptContext *script_ctx, EgAnimStatusCommand *status_cmd) {
    EgAnimTargetEntity *target;
    u64 packed_status;

    target = EgAnim_ResolveScriptTarget(status_cmd->target_kind, status_cmd->target_id, script_ctx);
    if (target->state == 2 || target->state == 3) {
        packed_status = target->status_bits;
        script_ctx->registers[status_cmd->dst_reg_a] = (s32)((packed_status >> 17) & 0x7FU);
        script_ctx->registers[status_cmd->dst_reg_b] = (s32)(packed_status & 0xFFFFU);
        script_ctx->registers[status_cmd->dst_reg_c] = (s16)(u16)(packed_status >> 32);
    }

    status_cmd->pending = 0;
    return 0;
}

s32 EgAnim_CmdTriggerCameraEvent(EgAnimScriptContext *script_ctx, EgAnimCameraCommand *camera_cmd) {
    EgAnimTargetEntity *target;

    target = EgAnim_ResolveScriptTarget(camera_cmd->target_kind, camera_cmd->target_id, script_ctx);
    g_eganim_camera_request.param_30 = camera_cmd->param_08;
    g_eganim_camera_request.target = target;
    g_eganim_camera_request.param_34 = camera_cmd->param_0c;
    g_eganim_camera_request.param_38 = camera_cmd->param_10;
    g_eganim_camera_request.param_14 = camera_cmd->param_14;
    g_eganim_camera_request.param_40 = camera_cmd->param_18;
    g_eganim_camera_request.param_44 = camera_cmd->param_1c;
    g_eganim_camera_request.param_48 = camera_cmd->param_20;
    g_eganim_camera_request.param_18 = camera_cmd->param_24;
    g_eganim_camera_request.param_1c = camera_cmd->param_28;
    g_eganim_camera_request.param_24 = camera_cmd->param_2c;
    g_eganim_camera_request.param_28 = camera_cmd->param_30;
    g_eganim_camera_request.active_state = 2;
    g_eganim_camera_request.mode_flag = camera_cmd->mode_byte;
    g_eganim_camera_request.reset_flag = 0;
    camera_cmd->pending = 0;

    return 0;
}
