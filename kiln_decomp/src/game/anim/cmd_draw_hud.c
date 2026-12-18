#include "anim/cmd_draw_hud.h"

void EgAnim_DrawHudMenuSlots(void) {
    u32 alpha = g_eganim_hud_menu_layout->cursor_alpha_40020;
    EgAnimW12Rgba colors[2];
    EgAnimW12SpriteQword *pkt_base;
    s32 i;
    s32 j;

    colors[0].r = 0x30U;
    colors[0].g = 0x30U;
    colors[0].b = 0x30U;
    colors[0].a = alpha;
    colors[1].r = 0x7FU;
    colors[1].g = 0x7FU;
    colors[1].b = 0x7FU;
    colors[1].a = alpha;

    EgField_UploadTexAndClut(g_eganim_bg_tex_arena);

    pkt_base = eganim_w12_gif_qword_buf(g_egcore_gif_buffer_index);
    eganim_w12_write_qword_u32(&pkt_base[0], 0x00008005U, 0x10000000U, 0x0000000EU, 0x00000000U);
    eganim_w12_write_qword_u64(&pkt_base[1], 0x00000000FFFFFFFFULL, 0x000000000000003FULL);
    eganim_w12_write_qword_u64(&pkt_base[2], 0x0000000000033001ULL, 0x0000000000000047ULL);
    eganim_w12_write_qword_u64(&pkt_base[3], 0x0000000000000044ULL, 0x0000000000000042ULL);
    eganim_w12_write_qword_u64(&pkt_base[4], 0x0000000000000060ULL, 0x0000000000000014ULL);
    eganim_w12_write_qword_u64(&pkt_base[5], 0x8007D28621411A40ULL, 0x0000000000000006ULL);
    eganim_w12_send_scratchpad(pkt_base, &pkt_base[6]);
    eganim_w12_toggle_gif_buffer();

    for (i = 0; i < 12; i++) {
        const EgAnimW12SpriteDesc *desc = &g_eganim_w9_hud_banner_descs[i];
        for (j = 0; j < 2; j++) {
            EgAnimW12SpriteQword *sprite_base = eganim_w12_gif_qword_buf(g_egcore_gif_buffer_index);
            EgAnimW12SpriteQword *sprite_end;
            s32 pos_x = (s32)g_eganim_hud_menu_layout->x_coords_40044[i].coords[j];
            s32 pos_y = (s32)g_eganim_hud_menu_layout->y_coords_400a4[i].coords[j];
            s32 width = (s32)(f32)desc->width_08;
            s32 half_h = (s32)(f32)(desc->height_0c / 2);

            eganim_w12_write_qword_u32(
                &sprite_base[0],
                0x00008002U,
                0x30AB4000U,
                0x00000513U,
                0x00000000U);
            sprite_end = EgBoot_AppendSpriteGifQuad(
                &sprite_base[1],
                eganim_w12_desc_as_qwords(desc),
                eganim_w12_rgba_as_qword(&colors[j]),
                pos_x,
                pos_y,
                width,
                half_h);
            eganim_w12_send_scratchpad(sprite_base, sprite_end);
            eganim_w12_toggle_gif_buffer();
        }
    }
}

s32 EgAnim_CmdSetOverlayFlag(void *ctx, EgAnimW12FlagOp *op) {
    u32 bit;

    (void)ctx;
    switch (op->cmd) {
        case -1:
            if (op->value == 0) {
                g_egscript_overlay_config = 0U;
            } else {
                g_egscript_overlay_config = 0xFFFFFFFFU;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
            bit = 1U << (u32)op->cmd;
            if (op->value == 0) {
                g_egscript_overlay_config |= bit;
            } else {
                g_egscript_overlay_config &= ~bit;
            }
            break;
        default:
            break;
    }
    op->active = 0;
    return 0;
}

EgAnimW12ItemListWidget *EgAnim_CreateItemListGridWidget(s32 x, s32 y, u32 color) {
    EgAnimW12ItemListWidget *widget = (EgAnimW12ItemListWidget *)PoolAlpha_AllocSlot();
    s32 cur_x;
    s32 cur_y;
    s32 i;

    if (widget == NULL) {
        return NULL;
    }

    widget->header.type_id = 0;
    widget->body.list_state_3c = 0U;
    widget->body.scroll_offset_40 = 0U;
    widget->body.cursor_row_44 = 0U;
    widget->body.cursor_col_48 = 0U;
    widget->body.texture_bank_4c = g_eganim_texture_bank;
    widget->body.base_x_50 = x;
    widget->body.base_y_54 = y;
    widget->body.step_x_58 = 0x72;
    widget->body.step_y_5c = 0x6E;
    widget->body.anim_timer_60 = 0U;
    widget->body.anim_phase_64 = 0U;
    widget->body.color_68 = color;
    widget->body.input_lock_6c = 0U;
    widget->body.ready_state_6d = 0U;

    cur_x = x;
    cur_y = y;
    for (i = 0; i < 15; i++) {
        if ((i % 5) != 0) {
            cur_x += widget->body.step_x_58;
        } else if (i > 0) {
            cur_y += widget->body.step_y_5c;
            cur_x = widget->body.base_x_50;
        }

        if (i < (s32)g_eganim_list_entry_count) {
            widget->body.slots_00[i] = EgAnim_CreateDetailSpriteWidget(
                i,
                cur_x,
                cur_y,
                (i < 1) ? 1 : 0,
                1,
                widget->body.color_68);
        } else {
            widget->body.slots_00[i] = NULL;
        }
    }

    GifDma_SendDefaultChain();
    widget->header.callback = eganim_w12_fn_as_ptr_init_grid();
    return widget;
}

void EgAnim_ApplyStatusTimerMask(u32 flags) {
    u32 masked_flags = flags & 0xFFFFU;
    u32 slot_idx = g_egcore_party_status.flags_00 & 1U;
    s32 i;

    for (i = 3; i >= 0; i--) {
        u32 shift = (u32)(7 - i);
        s32 base_val;
        s32 rate;
        s32 delta;
        u16 cur;

        if (((masked_flags >> shift) & 1U) == 0U) {
            continue;
        }

        if (i == 1) {
            base_val = 0x1C2;
        } else if (i == 0) {
            base_val = 0xE10;
        } else {
            base_val = 0x4650;
        }

        rate = (s32)g_egcore_party_status.rate_72;
        delta = (base_val * (100 - rate)) / 100;
        cur = g_egcore_party_status.timers_60[i][slot_idx];
        if ((0xFFFF - (s32)cur) < delta) {
            g_egcore_party_status.timers_60[i][slot_idx] = 0xFFFFU;
        } else {
            g_egcore_party_status.timers_60[i][slot_idx] = (u16)((s32)cur + delta);
        }

        if (i == 1) {
            s32 max_val = base_val * 2;
            if (max_val < (s32)g_egcore_party_status.timers_60[1][slot_idx]) {
                g_egcore_party_status.timers_60[1][slot_idx] = (u16)max_val;
            }
        } else if (0x8CA0U < (u32)g_egcore_party_status.timers_60[i][slot_idx]) {
            g_egcore_party_status.timers_60[i][slot_idx] = 0x8CA0U;
        }
    }
}

void EgAnim_RenderHudMenu(void) {
    u8 state;

    EgBoot_DrawCenterFadeOverlay(0U, 0U, 0U);
    EgAnim_DrawHudPanels(0x80U);
    state = g_eganim_hud_menu_layout->prev_state_40002;
    switch (state) {
        case 1U:
            if (g_eganim_hud_menu_layout->input_ready_40007 != 0U) {
                EgAnim_DrawEquipSlotIcons(0, 1);
            }
            EgAnim_DrawHudBanner();
            EgAnim_DrawHudGaugeBar();
            EgAnim_DrawHudMenuSlots();
            break;
        case 2U:
            EgAnim_DrawHudBanner();
            EgAnim_DrawHudMenuSlots();
            break;
        case 3U:
            EgAnim_DrawEquipSlotIcons(2, 3);
            EgAnim_RenderDualBgLayerPass();
            EgAnim_DrawHudCounterText();
            break;
        case 4U:
            EgAnim_RenderDualBgLayerPass();
            EgAnim_DrawHudCounterText();
            break;
        default:
            break;
    }
}

s32 EgAnim_CmdDispatchEffectSlot(void *ctx, EgAnimW12EffectSlotOp *op) {
    EgAnimW12RenderActor *target = EgRender_ResolveTarget(op->target_kind, op->target_id, ctx);
    s32 param = op->slot_param;

    g_eganim_w12_effect_slot_pair.slot_param = param;
    g_eganim_w12_effect_slot_pair.slot_id = op->slot_id;
    if ((target->state_141 == 0U) && (param < 0x64)) {
        s32 slot_idx = param / 10;
        s32 rem = param % 10;
        target->rig_110 = g_egfield_equip_slots[slot_idx].rig_110;
        g_eganim_w12_effect_slot_pair.slot_param = rem;
    }

    EgRender_DispatchEffectSlot(
        0,
        0xC,
        g_eganim_w12_effect_slot_pair.slot_param,
        &g_eganim_w12_effect_slot_pair,
        target);
    op->active = 0;
    return 0;
}

void EgAnim_HealPlayerPercent(s32 percent) {
    s32 rate = (s32)g_egcore_party_status.rate_71;
    s32 scaled = (percent * rate) / 100;
    s32 cur_hp = (s32)g_egfield_spawn_pos.stat_2a0;
    s32 heal;
    s32 next_hp;

    if (cur_hp <= 0) {
        return;
    }

    heal = (scaled < 0x65) ? scaled : 0x64;
    if (heal == 0) {
        return;
    }

    next_hp = (s32)(u16)g_egfield_spawn_pos.stat_2a0 + heal;
    g_egfield_spawn_pos.stat_2a0 = (s16)next_hp;
    if ((s32)g_egcore_party_status.stat_24 < (s32)(s16)next_hp) {
        g_egfield_spawn_pos.stat_2a0 = g_egcore_party_status.stat_24;
    }

    EgWorld_PlaySoundEffectAtTarget(
        &g_egfield_spawn_pos,
        g_egfield_warp_sound_handle,
        0x10,
        0x3C,
        0,
        0x40,
        0x7F,
        -1,
        0);
}

s32 EgAnim_CmdVec3Dist(EgAnimW12ScriptCtx *ctx, EgAnimW12Vec3DistOp *op) {
    f32 dx = op->x0 - op->x1;
    f32 dy = op->y0 - op->y1;
    f32 dz = op->z0 - op->z1;
    f32 dist_sq = dx * dx + dy * dy + dz * dz;

    ctx->float_regs[op->dst_reg] = sqrtf(dist_sq);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdAllocDrawPacket(void *ctx, EgAnimW12DrawPacketOp *op) {
    EgAnimW12RenderActor *target = EgRender_ResolveTarget(op->target_kind, op->target_id, ctx);
    EgAnimW12Vec4 pos;
    EgAnimW12Vec4 vel;

    pos.x = op->pos_x;
    pos.y = op->pos_y;
    pos.z = op->pos_z;
    pos.w = 1.0F;
    vel.x = op->vel_x;
    vel.y = op->vel_y;
    vel.z = op->vel_z;
    vel.w = 1.0F;

    EgActor_AllocDrawPacket(
        target,
        op->kind,
        op->flags,
        op->lifetime,
        &pos,
        &vel,
        NULL,
        op->radius);
    op->active = 0;
    return 0;
}

s32 EgAnim_CmdPlaySoundAtPos(void *ctx, EgAnimW12SoundPosOp *op) {
    EgAnimW12Vec4 pos;
    s32 sound_handle;
    s32 result;

    (void)ctx;
    sound_handle = g_egscript_gs_packet_table[op->handle_idx];
    pos.x = op->x;
    pos.y = op->y;
    pos.z = op->z;
    pos.w = 1.0F;

    if (g_egrender_command_pending != 0) {
        op->active = 0;
        return 0;
    }

    result = EgWorld_PlaySoundEffectAtPos(
        &pos,
        sound_handle,
        op->bank_id,
        op->vol,
        op->param_4,
        op->param_5,
        op->param_6,
        -1,
        0);
    op->active = 0;
    return result;
}

s32 EgAnim_CmdPlaySoundOnTarget(void *ctx, EgAnimW12SoundTargetOp *op) {
    EgAnimW12RenderActor *target = EgRender_ResolveTarget(op->target_kind, op->target_id, ctx);
    s32 *handle_ptr;
    s32 sound_handle;
    s32 result;

    if (op->handle_idx == -1) {
        handle_ptr = target->rig_110->sound_handle_ptr_34;
    } else {
        handle_ptr = &g_egscript_gs_packet_table[op->handle_idx];
    }

    sound_handle = *handle_ptr;
    if (g_egrender_command_pending != 0) {
        op->active = 0;
        return 0;
    }

    result = EgWorld_PlaySoundEffectAtTarget(
        target,
        sound_handle,
        op->bank_id,
        op->vol,
        op->param_4,
        op->param_5,
        op->param_6,
        -1,
        0);
    op->active = 0;
    return result;
}

void EgAnim_RenderTexWorkPass(void) {
    EgAnimW12TexWorkBuf *work;
    s32 i;

    EgBoot_DrawCenterFadeOverlay(0U, 0U, 0U);
    work = g_eganim_tex_work_buf;
    for (i = 0; i < 8; i++) {
        if (work->slot_alphas_20[i] != 0) {
            EgAnim_DrawSpriteBufferPass(i);
            work = g_eganim_tex_work_buf;
        }
    }

    if (work->state_01 != 4U) {
        EgAnim_DrawEquipSlotIcons(2, 3);
    }

    EgAnim_RenderHudSlotOverlay();
}

s32 EgAnim_CmdSetOverlayTransform(void *ctx, EgAnimW12OverlayTransformOp *op) {
    u64 packed_flags = eganim_w12_pack_overlay_modes(
        op->mode_30,
        op->mode_34,
        op->mode_38,
        op->mode_3c);

    (void)ctx;
    EgBoot_SetOverlayTransform(
        packed_flags,
        op->f00,
        op->f04,
        op->f08,
        op->f0c,
        op->f10,
        op->f14,
        op->f18,
        op->f1c,
        op->f20,
        op->f24,
        op->f28,
        op->f2c);
    op->active = 0;
    return 0;
}

EgAnimW12CommandWaitWidget *EgAnim_CreateCommandWaitWidget(void) {
    EgAnimW12CommandWaitWidget *widget = (EgAnimW12CommandWaitWidget *)PoolAlpha_AllocSlot();
    void *panel;

    if (widget == NULL) {
        return NULL;
    }

    widget->header.type_id = 0;
    panel = EgWorld_CreateWindowRectTask(
        &g_eganim_w12_wait_box_preset.rect,
        g_eganim_w12_wait_box_preset.color_a,
        g_eganim_w12_wait_box_preset.color_b,
        g_eganim_w12_wait_box_preset.color_c,
        g_eganim_w12_wait_box_preset.layer_z);
    widget->body.panel = panel;
    TaskNode_ResetTransform(panel);
    widget->body.fade_active_08 = 0U;
    widget->body.wait_state_04 = 0U;
    widget->header.callback = eganim_w12_fn_as_ptr_bind_wait();
    return widget;
}
