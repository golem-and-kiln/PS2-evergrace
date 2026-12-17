#include "common.h"
#include "world/create_task_digit.h"

EgWorldW16DigitLabelTask *EgWorld_CreateDigitLabelTask(
    s32 pos_x,
    s32 pos_y,
    s32 value,
    s32 digits,
    s32 show_sign,
    s32 alpha,
    u32 tint_rgb,
    s32 layer_z,
    s32 flags) {
    EgWorldW16DigitLabelTask *task = eg_w16_as_digit_label_task(PoolAlpha_AllocSlot());

    if (task == NULL) {
        return NULL;
    }

    task->header.type_id = 4;
    task->pos_x = pos_x;
    task->pos_y = pos_y;
    task->value = value;
    task->digits = digits;
    task->show_sign = show_sign;
    task->alpha = alpha;
    task->tint_rgb = tint_rgb;
    task->layer_z = layer_z;
    task->flags = flags;
    task->header.callback = NULL;
    return task;
}

void EgWorld_ProcessRecordPoolTasks(void) {
    EgWorldW16RecordSlot *slot = g_egworld_record_pool;
    s32 i;

    for (i = 0; i < 1024; i++, slot++) {
        if (slot->active_flag != 1) {
            continue;
        }

        if (slot->done_flag != 0) {
            slot->active_flag = 0;
            continue;
        }

        if (slot->callback != NULL) {
            slot->callback(slot);
        }

        if (slot->visible_flag == 0) {
            continue;
        }

        switch (slot->type_id) {
        case 1U:
            EgWorld_DrawTexturedQuad(
                &slot->body.sprite.header_desc,
                &slot->body.sprite.uv,
                slot->body.sprite.pos_x,
                slot->body.sprite.pos_y,
                slot->body.sprite.alpha,
                slot->body.sprite.tint_rgb,
                slot->body.sprite.layer_z);
            break;

        case 2U:
            EgWorld_DrawMenuBoxBorder(
                &slot->body.box.rect,
                slot->body.box.color_a,
                slot->body.box.color_b,
                slot->body.box.color_line,
                slot->body.box.layer_z);
            break;

        case 3U:
            EgCore_DrawFormattedText(
                eg_w16_u32_to_u8_ptr(slot->body.text.text_addr),
                slot->body.text.x,
                slot->body.text.y,
                slot->body.text.z,
                slot->body.text.flags,
                (s32)slot->body.text.skip_lines,
                slot->body.text.pulse_enable);
            break;

        case 4U:
            if (slot->body.digit.flags == 0) {
                EgWorld_DrawDigitLabel(
                    slot->body.digit.value,
                    slot->body.digit.digits,
                    slot->body.digit.show_sign,
                    slot->body.digit.pos_x + 1,
                    slot->body.digit.pos_y,
                    slot->body.digit.alpha,
                    0x00101010U,
                    slot->body.digit.layer_z - 1,
                    0);
            }
            EgWorld_DrawDigitLabel(
                slot->body.digit.value,
                slot->body.digit.digits,
                slot->body.digit.show_sign,
                slot->body.digit.pos_x,
                slot->body.digit.pos_y - 1,
                slot->body.digit.alpha,
                slot->body.digit.tint_rgb,
                slot->body.digit.layer_z,
                slot->body.digit.flags);
            break;

        case 5U:
            EgWorld_RenderModelPreviewViewport(
                slot->body.preview.mode,
                &slot->body.preview.rect,
                &slot->body.preview.rot_vec,
                &slot->body.preview.bounds,
                &slot->body.preview.cam_pos);
            break;

        default:
            break;
        }
    }
}

void EgWorld_DrawDigitLabel(
    s32 value,
    s32 digits,
    s32 show_sign,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    u32 tint_rgb,
    s32 layer_z,
    s32 flags) {
    u64 tex0 = 0x8007FCA5DD40BB00ULL;
    char buf[16];
    const char *p;
    s32 x;
    EgWorldW16QuadUv uv;

    if ((flags & 1) != 0) {
        g_egcore_gif_cursor = g_egcore_gif_buffers[g_egcore_gif_buffer_index];
        EgCore_BeginGifTexPacket(&tex0);
        EgCore_DrawDigitString(value, 0, pos_x, pos_y, alpha, layer_z);
        EgCore_FlushGifPacket(0x10);
        return;
    }

    EgMenu_FormatSignedInt(buf, value, digits, show_sign);
    x = pos_x;
    p = buf;
    while (*p != '\0') {
        s8 ch = (s8)*p;

        if (ch == '-') {
            uv.w = 0xB0;
            uv.h = 0xC0;
            uv.u0 = 0.453125f;
            uv.v0 = 0.6015625f;
            uv.u1 = 0.53125f;
            uv.v1 = 0.6875f;
            EgWorld_DrawTexturedQuad(&tex0, &uv, x << 4, pos_y << 4, alpha, (s32)tint_rgb, layer_z);
            p++;
        } else if (ch == '+') {
            uv.w = 0xB0;
            uv.h = 0xC0;
            uv.u0 = 0.453125f;
            uv.v0 = 0.6875f;
            uv.u1 = 0.53125f;
            uv.v1 = 0.7734375f;
            EgWorld_DrawTexturedQuad(&tex0, &uv, x << 4, pos_y << 4, alpha, (s32)tint_rgb, layer_z);
            p++;
        } else if (ch == ' ') {
            p++;
        } else {
            s32 digit = (s32)ch - 0x30;
            s32 quot = digit / 5;
            s32 rem = digit % 5;
            f32 u0 = (f32)(rem * 10) + 17.0f;
            f32 v0 = (f32)(quot * 13) + 49.0f;
            f32 u1 = u0 + 9.0f;
            f32 v1 = v0 + 12.0f;
            f32 inv128 = 0.0078125f;

            uv.w = 0x90;
            uv.h = 0xC0;
            uv.u0 = u0 * inv128;
            uv.v0 = v0 * inv128;
            uv.u1 = u1 * inv128;
            uv.v1 = v1 * inv128;
            EgWorld_DrawTexturedQuad(&tex0, &uv, x << 4, pos_y << 4, alpha, (s32)tint_rgb, layer_z);
            p++;
        }
        x += 10;
    }
}

EgWorldW16BobbingArrowTask *EgWorld_CreateBobbingArrowTask(
    const u64 *header_desc,
    const s32 *uv_params,
    s32 base_x,
    s32 base_y,
    s32 step_y,
    s32 *row_cursor_ptr,
    s32 dir,
    s32 alpha,
    u32 tint_rgb,
    u32 layer_flags) {
    EgWorldW16BobbingArrowTask *task = eg_w16_as_bobbing_arrow_task(PoolAlpha_AllocSlot());
    s32 init_y;

    if (task == NULL) {
        return NULL;
    }

    task->header.type_id = 0;
    task->dir = dir;
    task->base_x = base_x;
    task->base_y = base_y;
    task->step_y = step_y;
    task->row_cursor_ptr = row_cursor_ptr;
    task->phase = 0;
    task->stop_flag = 0;

    if (row_cursor_ptr != NULL) {
        init_y = (*row_cursor_ptr * step_y) + base_y;
    } else {
        init_y = base_y;
    }

    task->sprite = EgWorld_CreateMenuSpriteTask(
        header_desc,
        uv_params,
        base_x << 4,
        init_y << 4,
        alpha,
        tint_rgb,
        layer_flags);
    task->header.callback = EgWorld_UpdateBobbingArrowTask;
    return task;
}

EgWorldW16WindowTask *EgWorld_CreateWindowMoveTask(
    s32 preset_a_idx,
    s32 preset_b_idx,
    s32 target_x,
    s32 target_y,
    s32 start_x,
    s32 start_y,
    s32 offset_x,
    s32 offset_y,
    s32 base_layer) {
    EgWorldW16WindowTask *task = eg_w16_as_window_task(PoolAlpha_AllocSlot());
    const EgWorldW16SpritePreset *preset_a = &g_egworld_w16_sprite_presets[preset_a_idx];
    const EgWorldW16SpritePreset *preset_b = &g_egworld_w16_sprite_presets[preset_b_idx];
    EgWorldW16TaskHeader *sprite;

    if (task == NULL) {
        return NULL;
    }

    task->header.type_id = 0;

    sprite = EgWorld_CreateMenuSpriteTask(
        &preset_a->tex0,
        eg_w16_quad_uv_as_s32(&preset_a->uv),
        0,
        0,
        0x80,
        0x80U,
        (u32)base_layer);
    task->widget_tertiary = sprite;
    sprite->callback = EgWorld_SetGsTestAlphaEqual;

    sprite = EgWorld_CreateMenuSpriteTask(
        &preset_b->tex0,
        eg_w16_quad_uv_as_s32(&preset_b->uv),
        0,
        0,
        0x7F,
        0x20U,
        (u32)(base_layer + 1));
    sprite->callback = EgWorld_SetGsTestRgbOnly;
    task->widget_primary = sprite;

    task->widget_secondary = EgWorld_CreateMenuSpriteTask(
        &preset_b->tex0,
        eg_w16_quad_uv_as_s32(&preset_b->uv),
        0,
        0,
        0x7F,
        0x80U,
        (u32)(base_layer + 2));

    task->target_x = target_x;
    task->target_y = target_y;
    task->current_x = start_x;
    task->current_y = start_y;
    task->offset_x = offset_x;
    task->offset_y = offset_y;
    task->close_flag_b = 0;
    task->header.callback = EgWorld_StepWindowMoveTask;
    return task;
}

EgWorldW16StatBarTask *EgWorld_CreateStatBarTask(
    s32 flag_mode,
    s32 pos_x,
    s32 pos_y,
    s32 bar_width,
    s32 current_val,
    s32 max_val,
    s32 delta_val,
    s32 align_right,
    s32 style,
    s32 layer_z) {
    EgWorldW16StatBarTask *task = eg_w16_as_stat_bar_task(PoolAlpha_AllocSlot());
    EgWorldW16SpritePreset preset;
    s32 scaled_w;
    s32 clamped_w;
    s32 bar_x;
    s32 val_x;
    s32 delta_x;
    s32 label_y;

    if (task == NULL) {
        return NULL;
    }

    task->header.type_id = 0;
    task->pos_x = pos_x;
    task->pos_y = pos_y;
    task->bar_width = bar_width;
    task->current_val = current_val;
    task->max_val = max_val;
    task->delta_val = delta_val;
    task->align_right = align_right;
    task->style = style;
    task->layer_z = layer_z;
    task->close_flag_a = 0;

    if (style == 0) {
        preset = g_egworld_w16_sprite_presets[9];
    } else if (style == 1) {
        preset = g_egworld_w16_sprite_presets[10];
    } else {
        preset = g_egworld_w16_sprite_presets[11];
    }

    preset.tex0 = (preset.tex0 & ~0x3FFFULL) | ((flag_mode != 0) ? 0x3AD4ULL : 0x3AE4ULL);

    scaled_w = (bar_width * current_val) / max_val;
    clamped_w = (bar_width < scaled_w) ? bar_width : scaled_w;
    preset.uv.w = (s16)(clamped_w << 4);

    if (align_right == 0) {
        s32 right_edge = pos_x + bar_width;
        val_x = pos_x;
        bar_x = right_edge - clamped_w;
        delta_x = right_edge - 0x28;
    } else {
        bar_x = pos_x;
        delta_x = pos_x;
        val_x = (pos_x + bar_width) - 0x1E;
    }

    task->bar_sprite = EgWorld_CreateMenuSpriteTask(
        &preset.tex0,
        eg_w16_quad_uv_as_s32(&preset.uv),
        bar_x << 4,
        pos_y << 4,
        0x80,
        0x00505050U,
        (u32)layer_z);

    label_y = pos_y - 2;
    task->value_label = EgWorld_CreateDigitLabelTask(
        val_x,
        label_y,
        current_val,
        3,
        0,
        0x7F,
        0x00808080U,
        layer_z,
        0);

    if (delta_val > 0) {
        task->delta_label = EgWorld_CreateDigitLabelTask(
            delta_x,
            label_y,
            delta_val,
            4,
            1,
            0x7F,
            0x002080A0U,
            layer_z,
            0);
    } else if (delta_val < 0) {
        task->delta_label = EgWorld_CreateDigitLabelTask(
            delta_x,
            label_y,
            delta_val,
            4,
            1,
            0x7F,
            0x00FF2060U,
            layer_z,
            0);
    } else {
        task->delta_label = NULL;
    }

    task->header.callback = EgWorld_FinishWindowTaskA;
    return task;
}

EgWorldW16SliderTask *EgWorld_CreateSliderBarTask(
    const u64 *header_desc,
    const s32 *uv_params,
    s32 pos_x,
    s32 pos_y,
    s32 min_val,
    s32 target_val,
    u32 tint_rgb,
    u32 layer_flags,
    s32 direction) {
    EgWorldW16SliderTask *task = eg_w16_as_slider_task(PoolAlpha_AllocSlot());
    s32 init_val;

    if (task == NULL) {
        return NULL;
    }

    task->header.type_id = 0;
    task->direction = (s8)direction;
    task->stop_requested = 0;
    init_val = (direction != 0) ? min_val : target_val;
    task->min_val = min_val;
    task->target_val = target_val;
    task->current_val = init_val;
    task->widget = EgWorld_CreateMenuSpriteTask(
        header_desc,
        uv_params,
        pos_x,
        pos_y,
        init_val,
        tint_rgb,
        layer_flags);
    task->header.callback = EgWorld_UpdateSliderBarTask;
    return task;
}

s32 EgWorld_PlaySoundEffectAtTarget(
    void *pos_ptr,
    s32 bank_idx,
    s32 sub_idx,
    s32 note,
    s32 base_pitch,
    s32 pan,
    s32 volume,
    s32 max_dist,
    s32 long_timer) {
    s32 ch;
    EgWorldW16SoundBank *bank;
    EgWorldW16ChannelSlot *slot;
    EgWorldW16SoundSubEntry *sub;
    const EgWorldW16SoundSubItem *item;
    s32 resolved_vol;
    s32 resolved_note;
    s32 resolved_dist;
    s32 i;

    (void)pan;

    if (bank_idx == 100) {
        return -1;
    }

    ch = EgWorld_AllocChannelSlot();
    if (ch == -1) {
        return -1;
    }

    bank = &g_egworld_sound_banks[bank_idx];
    slot = &g_egworld_channel_slots[ch];
    resolved_vol = (volume == -1) ? 100 : volume;
    resolved_dist = (max_dist != -1) ? max_dist : 0x55F0;
    resolved_note = (note == -1) ? 60 : note;

    sub = &bank->sub_entries[sub_idx];
    slot->volume = (s8)resolved_vol;
    slot->mode = 2;
    slot->program = (s8)sub_idx;
    slot->note = (s8)resolved_note;
    slot->max_dist = resolved_dist;
    slot->prev_dist = 0;
    slot->pos_ptr = pos_ptr;
    slot->pos.w = -1.0f;
    slot->base_pitch = (u16)base_pitch;
    slot->bank_ptr = bank;
    slot->phase = 0.0f;

    item = sub->entries;
    for (i = 0; i < sub->count; i++, item++) {
        if (resolved_note >= (s32)item->min_note && resolved_note <= (s32)item->max_note) {
            slot->flags = (u32)(s32)item->flags;
            break;
        }
    }

    if (long_timer != 0) {
        slot->timer = 0x168;
        slot->flags |= 0x20U;
    } else {
        slot->timer = 0xB4;
    }

    slot->flags |= 0x80U;
    SCE__internal_sub_001BECB8(slot, slot + 1);
    return ch;
}

s32 EgWorld_PlaySoundEffectAtPos(
    const EgWorldW16Vec4 *pos,
    s32 bank_idx,
    s32 sub_idx,
    s32 note,
    s32 base_pitch,
    s32 pan,
    s32 volume,
    s32 max_dist,
    s32 long_timer) {
    s32 ch;
    EgWorldW16SoundBank *bank;
    EgWorldW16ChannelSlot *slot;
    EgWorldW16SoundSubEntry *sub;
    const EgWorldW16SoundSubItem *item;
    s32 resolved_vol;
    s32 resolved_note;
    s32 resolved_dist;
    s32 i;

    (void)pan;

    if (bank_idx == 100) {
        return -1;
    }

    ch = EgWorld_AllocChannelSlot();
    if (ch == -1) {
        return -1;
    }

    bank = &g_egworld_sound_banks[bank_idx];
    slot = &g_egworld_channel_slots[ch];
    resolved_note = (note == -1) ? 60 : note;
    resolved_vol = (volume == -1) ? 100 : volume;
    resolved_dist = (max_dist != -1) ? max_dist : 0x55F0;

    slot->bank_ptr = bank;
    slot->pos_ptr = NULL;
    slot->pos = *pos;

    sub = &bank->sub_entries[sub_idx];
    slot->volume = (s8)resolved_vol;
    slot->mode = 3;
    slot->program = (s8)sub_idx;
    slot->note = (s8)resolved_note;
    slot->max_dist = resolved_dist;
    slot->prev_dist = 0;
    slot->base_pitch = (u16)base_pitch;
    slot->phase = 0.0f;

    item = sub->entries;
    for (i = 0; i < sub->count; i++, item++) {
        if (resolved_note >= (s32)item->min_note && resolved_note <= (s32)item->max_note) {
            slot->flags = (u32)(s32)item->flags;
            break;
        }
    }

    if (long_timer != 0) {
        slot->timer = 0x168;
        slot->flags |= 0x20U;
    } else {
        slot->timer = 0xB4;
    }

    slot->flags |= 0x80U;
    SCE__internal_sub_001BECB8(slot, slot + 1);
    return ch;
}
