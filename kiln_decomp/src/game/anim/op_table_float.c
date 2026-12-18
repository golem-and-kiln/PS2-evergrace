#include "anim/op_table_float.h"

s32 EgAnim_OpSetTargetScaleXZ(void *script_ctx, EgAnimW6Vec2Op *node) {
    EgAnimW6TargetBody *target = EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);
    f32 scale_xz = node->val_08;

    node->active = 0;
    target->scale_x = scale_xz;
    target->scale_y = node->val_0c;
    target->scale_z = scale_xz;
    return 0;
}

s32 EgAnim_OpTriggerCameraTrack(void *script_ctx, EgAnimW6CamTrackOp *node) {
    void *target = EgRender_ResolveTarget(node->target_kind, node->target_id, script_ctx);

    g_egfield_stage_work_b.state_01 = 4U;
    g_egfield_stage_work_b.target = target;
    g_egfield_stage_work_b.f60 = node->f08;
    g_egfield_stage_work_b.f64 = node->f0c;
    g_egfield_stage_work_b.f68 = node->f10;
    g_egfield_stage_work_b.f18 = node->f14;
    g_egfield_stage_work_b.f1c = node->f18;
    g_egfield_stage_work_b.f24 = node->f1c;
    g_egfield_stage_work_b.stream_ready_02 = 0U;
    node->active = 0;
    g_egfield_stage_work_b.f28 = node->f20;
    return 0;
}

s32 EgAnim_OpSetFlagIfAreaActive(void *unused_ctx, EgAnimW6WordOp *node) {
    u8 area_idx = g_egequip_global_action_mode;

    (void)unused_ctx;
    if (g_egfield_spawn_slots_e[area_idx] == 1U) {
        g_eganim_w6_area_flag_value = node->value;
    }
    node->active = 0;
    return 0;
}

s32 EgAnim_OpLoadTableWord(EgAnimW6ScriptCtx *script_ctx, EgAnimW6TableOp *node) {
    s32 row = node->row;
    s32 col = node->col;
    s32 dst_reg = node->dst_reg;

    node->active = 0;
    script_ctx->regs[dst_reg] = g_egactor_slot_masks_a[row][col];
    return 0;
}

s32 EgAnim_OpStoreTableWord(void *unused_ctx, EgAnimW6TableStoreOp *node) {
    s32 row = node->row;
    s32 col = node->col;
    s32 val = node->value;

    (void)unused_ctx;
    node->active = 0;
    g_egactor_slot_masks_a[row][col] = val;
    return 0;
}

s32 EgAnim_OpLoadTableFloat(EgAnimW6ScriptCtx *script_ctx, EgAnimW6TableOp *node) {
    s32 row = node->row;
    s32 col = node->col;
    s32 dst_reg = node->dst_reg;

    node->active = 0;
    script_ctx->float_regs[dst_reg] = g_egactor_slot_masks_b[row][col];
    return 0;
}

s32 EgAnim_OpFreeChannelSlot(void *unused_ctx, EgAnimW6SlotIndexOp *node) {
    EgAnimW6ChannelSlot *slot = &g_eganim_w6_channel_slots[node->slot_index];

    (void)unused_ctx;
    slot->active_04 = 0U;
    slot->target_08 = NULL;
    slot->mode_05 = 0U;
    slot->val_06 = -1;
    node->active = 0;
    slot->channel_owner_00 = 0;
    return 0;
}

s32 EgAnim_OpFloatToIntRegister(EgAnimW6ScriptCtx *script_ctx, EgAnimW6FloatRegOp *node) {
    s32 reg_index = node->reg_index;
    s32 truncated = (s32)node->value;

    node->active = 0;
    script_ctx->regs[reg_index] = truncated;
    return 0;
}

s32 EgAnim_OpAbsIntRegister(EgAnimW6ScriptCtx *script_ctx, EgAnimW6IntRegOp *node) {
    s32 reg_index = node->reg_index;
    s32 val = node->value;

    node->active = 0;
    if (val < 0) {
        val = -val;
    }
    script_ctx->regs[reg_index] = val;
    return 0;
}

s32 EgAnim_OpAbsFloatRegister(EgAnimW6ScriptCtx *script_ctx, EgAnimW6FloatRegOp *node) {
    f32 val = node->value;
    s32 reg_index = node->reg_index;

    if (val <= 0.0f) {
        val = -val;
    }
    script_ctx->float_regs[reg_index] = val;
    node->active = 0;
    return 0;
}

void EgAnim_InitStreamDialogBox(const u8 *text, u8 param_a, u8 param_b, u8 param_c, u32 flag_bit) {
    u32 flags;
    s32 max_cols = 0;
    s32 line_count = 0;
    s32 box_x;
    s32 box_y;
    s32 box_w;
    s32 box_h;

    flags = (g_eganim_stream_monitor.flags & ~3U) | 1U;
    g_eganim_stream_monitor.flags = flags;

    g_eganim_stream_monitor.param_01 = param_c;
    g_eganim_stream_monitor.param_04 = param_a;
    g_eganim_stream_monitor.param_05 = param_b;

    flags = g_eganim_stream_monitor.flags;
    flags = ((flags & ~0x80U) | ((flag_bit & 1U) << 7)) & ~4U;
    g_eganim_stream_monitor.flags = flags;

    g_eganim_stream_monitor.anim_period_0c = 0U;
    g_eganim_stream_monitor.anim_phase_0e = 0U;
    g_eganim_stream_monitor.cursor_mode_07 = 0U;
    g_eganim_stream_monitor.anim_state_02 = 0U;
    g_eganim_stream_monitor.anim_substate_03 = 0U;
    g_eganim_stream_monitor.anim_step_0d = 0U;
    g_eganim_stream_monitor.flags &= ~0x30U;

    Memory_ZeroWords(g_eganim_stream_monitor.zero_words, 3U);

    g_eganim_stream_monitor.current_mode_09 = g_eganim_stream_monitor.pending_mode_08;
    g_eganim_stream_monitor.text_ptr = text;
    g_eganim_stream_monitor.text_scroll_14 = 0;

    EgAnim_MeasureTextLayout(text, &max_cols, &line_count);

    g_eganim_stream_pos_x = max_cols;
    g_eganim_stream_pos_y = line_count;

    box_w = (max_cols * 14) + 20;
    box_h = (line_count << 4) + 10;
    box_y = g_eganim_frame_limit - ((box_h >> 1) - 29);
    box_x = (620 - (max_cols * 14)) >> 1;

    g_eganim_stream_monitor.box_h = (s16)box_h;
    g_eganim_stream_monitor.box_y = (s16)box_y;
    g_eganim_stream_monitor.box_w = (s16)box_w;
    g_eganim_stream_monitor.box_x = (s16)box_x;

    g_eganim_stream_box_x = box_x + 10;
    g_eganim_stream_box_y = box_y + 5;
    g_eganim_w6_dialog_x = box_x;
    g_eganim_w6_dialog_y = box_y;
    g_eganim_w6_dialog_w = box_w;
    g_eganim_w6_dialog_h = box_h;
}

void *EgAnim_InitGridSpritesA(u16 packed_id, EgAnimW6GridA *dst) {
    u32 id_val = packed_id;
    s32 i;

    Memory_ZeroWords(dst->words_10, 16U);
    Memory_ZeroWords(dst->words_160, 16U);

    for (i = 0; i < 18; i++) {
        u32 row = id_val / 56U;
        u32 col = id_val % 56U;
        u32 block_offset = ((row * 18U) + (u32)i) << 9;
        u32 src_offset = block_offset + (col * 9U);
        EgAnimW6GridASlot *slot = eganim_w6_grid_a_slot(dst, i);

        Memory_CopyBytes(slot->payload_02, g_eganim_w6_grid_sprite_bank + src_offset, 9U);
        slot->header_00[0] = 0U;
        slot->header_00[1] = 0U;
        slot->slot_flags_0b = 0U;
        slot->slot_state_0c = 0U;
    }

    return dst;
}

void *EgAnim_InitGridSpritesB(u16 packed_id, void *dst) {
    u32 id_val = packed_id;
    const u8 *src_bank = g_eganim_w6_grid_sprite_bank + 0x40000U;
    s32 i;

    eganim_w6_zero_words(dst, 0x80U);

    for (i = 0; i < 32; i++) {
        u32 row = id_val / 42U;
        u32 col = id_val % 42U;
        u32 src_offset = (((row << 5) + (u32)i) << 9) + (col * 12U);
        EgAnimW6GridBSlot *slot = eganim_w6_grid_b_slot(dst, i);

        Memory_CopyBytes(slot->payload_02, src_bank + src_offset, 12U);
    }

    return dst;
}

void EgAnim_AllocAndDownloadGsTexture(u32 **out_ptr, s32 sbp, s32 ssax, s32 ssay, s32 width, s32 height) {
    u32 *aligned_cursor = eganim_w6_align_u32_ptr16(g_egcore_draw_pool_cursor);
    s32 word_count;

    g_egcore_draw_pool_cursor = aligned_cursor;
    *out_ptr = aligned_cursor;

    word_count = EgBoot_DownloadGsTexture(aligned_cursor, sbp, ssax, ssay, width, height, 0x13);
    g_egcore_draw_pool_cursor += word_count;
}

void EgAnim_UploadFontTexturePages(void) {
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[3], 0x1E40, 0, 0, 0x700, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[5], 0x1A40, 0, 0, 0x800, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[6], 0x2240, 0, 0, 0x200, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[0], 0x2740, 0, 0, 0x400, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[1], 0x2940, 0, 0, 0x400, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[2], 0x2B40, 0, 0, 0x400, 0x20, 0);
    EgBoot_UploadGsTexture(g_egscript_vram_texture_handles[4], 0x2D40, 0, 0, 0x100, 0x20, 0);
}

void EgAnim_InitHudTexWorkAndClear(void) {
    u32 *aligned_cursor = eganim_w6_align_u32_ptr16(g_egcore_draw_pool_cursor);
    u8 *work_base;
    s32 i;

    g_eganim_tex_slots = aligned_cursor;
    work_base = eganim_w6_offset_bytes(aligned_cursor, 0x208000U);
    g_eganim_tex_work_buf = work_base;
    g_eganim_w6_tex_pool_base = eganim_w6_offset_bytes(work_base, 0x40040U);

    eganim_w6_zero_words(work_base, 0x10010U);

    work_base[0x40000] = 0U;
    for (i = 7; i >= 0; i--) {
        eganim_w6_write_s32_at(work_base, 0x40020U + ((u32)i * 4U), 0);
    }

    work_base[0x40002] = 1U;
    eganim_w6_write_s32_at(work_base, 0x40014U, 0);
    work_base[0x40004] = 8U;
    work_base[0x40001] = 1U;

    EgBoot_DownloadGsTexture(work_base, 0x1A40, 0, 0, 0x100, 0x100, 0);
    sceGsSyncPath(0, 0);
}

void EgAnim_InitHudMenuArena(void) {
    u32 *arena_base = eganim_w6_align_u32_ptr16(g_egcore_draw_pool_cursor);
    u32 *layout_ptr;
    u8 *layout_bytes;

    g_eganim_w6_arena_cursor = arena_base;
    g_eganim_bg_tex_arena = arena_base;

    layout_ptr = eganim_w6_align_u32_ptr16(eganim_w6_offset_u32(arena_base, 0x150000U));
    g_eganim_w6_arena_cursor = eganim_w6_offset_bytes(layout_ptr, 0x40104U);
    g_eganim_hud_menu_layout = layout_ptr;

    Memory_ZeroWords(layout_ptr, 0x10041U);

    layout_bytes = eganim_w6_offset_bytes(layout_ptr, 0x40000U);
    layout_bytes[0] = 0U;
    layout_bytes[1] = 1U;
    layout_bytes[3] = 0U;
    eganim_w6_write_f32_at(layout_bytes, 0x1CU, 16.0f);
    eganim_w6_write_f32_at(layout_bytes, 0x18U, -256.0f);

    EgAnim_LayoutHudMenuGrid();
    EgBoot_DownloadGsTexture(g_eganim_hud_menu_layout, 0x1A40, 0, 0, 0x100, 0x100, 0);
    sceGsSyncPath(0, 0);
}

void EgAnim_DismissLinkedWidgets(EgAnimW6WidgetLink *widget) {
    EgAnimW6WidgetHeader *panel = widget->panel;

    if (panel->state_40 == 2) {
        return;
    }

    if (panel != NULL) {
        panel->dismiss_06 = 1U;
    }
    if (widget != NULL) {
        widget->dismiss_06 = 1U;
    }
}
