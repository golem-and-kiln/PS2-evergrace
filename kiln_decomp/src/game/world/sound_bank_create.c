#include "world/sound_bank_create.h"

EgWorldW13WindowRectTask *EgWorld_CreateWindowRectTask(
    const EgWorldW13BoxRect *rect,
    u32 color_a,
    u32 color_b,
    u32 color_line,
    s32 layer_z) {
    EgWorldW13WindowRectTask *task = PoolAlpha_AllocSlot();

    if (task != NULL) {
        task->header.type_id = 2;
        task->current_rect = *rect;
        task->initial_rect = *rect;
        task->color_a = color_a;
        task->color_b = color_b;
        task->color_line = color_line;
        task->layer_z = layer_z;
        task->header.callback = NULL;
    }

    return task;
}

EgWorldW13ChildWindowTask *EgWorld_CreateListWindowTask(void) {
    EgWorldW13ChildWindowTask *task = PoolAlpha_AllocSlot();
    EgWorldW13WindowRectTask *window_rect;

    if (task == NULL) {
        return NULL;
    }

    task->header.type_id = 0;
    window_rect = EgWorld_CreateWindowRectTask(
        &g_egworld_w13_list_window_preset.rect,
        g_egworld_w13_list_window_preset.color_a,
        g_egworld_w13_list_window_preset.color_b,
        g_egworld_w13_list_window_preset.color_line,
        g_egworld_w13_list_window_preset.layer_z);
    task->body.child = window_rect;
    task->body.reserved_04 = NULL;
    TaskNode_ResetTransform(window_rect);
    task->body.ready_flag = 0;
    eg_w13_set_cb_check_child_started(&task->header);
    return task;
}

s32 EgWorld_HasSlotItemValue(s32 cat_a, s32 cat_b, s32 item_id) {
    s32 first_val = PackedLookup_FindFirstActive(cat_a, cat_b);
    s32 last_val = EgActor_FindSlotResult(cat_a, cat_b);
    s32 cur_val;

    if (first_val == -1) {
        return 0;
    }
    if (item_id == first_val || item_id == last_val) {
        return 1;
    }

    cur_val = first_val;
    for (;;) {
        cur_val = EgScript_StepActiveSlotItemId(cat_a, cat_b, cur_val, 1);
        if (cur_val == last_val) {
            return 0;
        }
        if (cur_val == item_id) {
            return 1;
        }
    }
}

EgWorldW13ConfirmTask *EgWorld_CreateConfirmDialogTask(void) {
    EgWorldW13ConfirmTask *task = PoolAlpha_AllocSlot();
    EgWorldW13WindowRectTask *parent_task;

    if (task == NULL) {
        return NULL;
    }

    task->header.type_id = 0;
    parent_task = EgWorld_CreateWindowRectTask(
        &g_egworld_w13_confirm_box_preset.rect,
        g_egworld_w13_confirm_box_preset.color_a,
        g_egworld_w13_confirm_box_preset.color_b,
        g_egworld_w13_confirm_box_preset.color_line,
        g_egworld_w13_confirm_box_preset.layer_z);
    task->body.parent_task = parent_task;
    TaskNode_ResetTransform(parent_task);
    task->body.init_flag = 0;
    task->body.state = 0;
    eg_w13_set_cb_confirm_dialog(&task->header);
    task->body.yes_box = NULL;
    task->body.no_box = NULL;
    task->body.prompt_box = NULL;
    task->body.arrow_pair = NULL;
    task->body.cursor_choice = 0;
    return task;
}

void EgWorld_StartSortConfirmDialog(EgWorldW13SortTask *task) {
    EgWorldW13SortBody *body = &task->body;

    if (body->confirm_task == NULL) {
        s32 i;
        for (i = 0; i < 5; i++) {
            body->items[i]->visible_flag = 1;
        }
        if (eg_w13_cb_eq_finish_window_b(body->window_task)) {
            EgWorldW13TaskHeader *arrow_pair;
            body->confirm_task = EgWorld_CreateConfirmDialogTask();
            arrow_pair = EgWorld_CreateMenuArrowPairTask(1, 1);
            body->arrow_pair = arrow_pair;
            arrow_pair->visible_flag = 0;
            EgWorld_PlaySoundEffect(g_egfield_warp_sound_handle, 4, 0x3C, 0, 0x40, -1);
        }
    } else if (eg_w13_cb_eq_confirm_dialog(&body->confirm_task->header)) {
        eg_w13_set_cb_sort_dialog(&task->header);
    }
}

void EgWorld_PlayAreaBgm(s32 entry_id, u32 param_a, u32 param_b) {
    s32 stream_offset;

    if (g_egrender_command_pending != 0) {
        return;
    }
    if (g_egworld_w6_bgm_active_flag != 0) {
        EgWorld_StopBgmStream();
    }

    stream_offset = eg_w13_read_bgm_offset(entry_id);
    if (stream_offset == -1) {
        return;
    }

    EgWorld_StartStreamPlayback(
        g_egworld_w13_bgm_stream_base + (u32)stream_offset,
        param_a & 0xFFFFU,
        param_b & 0xFFFFU);
    g_egworld_w6_bgm_active_flag = 1;
}

void EgWorld_ReloadSoundHandleBank(s32 *handle_out, const u8 *seq_data, s32 bank_param) {
    if (g_egworld_w6_bgm_active_flag != 0) {
        EgWorld_StopBgmStream();
    }
    if (*handle_out != 0x64) {
        EgWorld_StopAndReleaseSoundHandle(handle_out);
    }
    *handle_out = EgWorld_LoadSoundBankSequence(seq_data, bank_param);
}

void EgWorld_StopAndReleaseSoundHandle(s32 *handle) {
    s32 slot;

    if (eg_w13_is_all_handles_sentinel(handle)) {
        EgWorld_ReleaseSoundBank(-1);
        EgWorld_ResetDefaultWeights();
        return;
    }

    slot = *handle;
    if (slot == 0x64) {
        return;
    }
    if (slot != g_egscript_gs_packet_table[0] && slot != g_egscript_gs_packet_table[1]) {
        EgWorld_StopSoundBankChannels(slot);
    }
    EgWorld_ReleaseSoundBank(*handle);
    *handle = 0x64;
}

void EgWorld_ResetChannelSlots(void) {
    s32 i;

    g_egworld_channel_next = 0;
    g_egworld_channel_cursor = 0;

    for (i = 0; i < 64; i++) {
        EgWorldW13ChannelSlot *slot = &g_egworld_channel_slots[i];
        slot->bank_ptr = NULL;
        slot->pos_ptr = NULL;
        slot->pos.w = -1.0f;
        slot->prev_dist = 0;
        slot->phase = 0.0f;
        slot->max_dist = 0x55F0;
        slot->timer = 0;
        slot->base_pitch = 0;
        slot->volume = 0x64;
        slot->flags = 0U;
        slot->mode = 0;
    }

    for (i = 2; i < 16; i++) {
        EgUtil_SendSoundRpcCmd(1, 0x1030, i);
    }

    FlushCache(0);
}

void EgWorld_SetBgmMasterVolume(s32 volume) {
    s32 scaled_vol = (s16)((volume * 127) / 100);
    s32 i;

    g_egworld_w9_bgm_master_vol = (s32)(s8)volume;
    for (i = 2; i < 16; i++) {
        s16 bank_id = g_egworld_sound_banks[i].bank_id_a;
        if (bank_id >= 0) {
            EgUtil_SetSoundSlotVolume((s32)bank_id, scaled_vol);
        }
    }
}

void EgWorld_StopSoundBankChannels(s32 bank_idx) {
    EgWorldW13SoundBank *target_bank;
    s32 i;

    if ((u32)bank_idx >= 17U) {
        return;
    }

    target_bank = &g_egworld_sound_banks[bank_idx];
    for (i = 0; i < 64; i++) {
        EgWorldW13ChannelSlot *slot = &g_egworld_channel_slots[i];
        if (slot->bank_ptr == target_bank) {
            EgUtil_ReleaseSoundVoice(i);
            slot->bank_ptr = NULL;
            slot->pos_ptr = NULL;
            slot->pos.w = -1.0f;
            slot->prev_dist = 0;
            slot->flags = 0U;
            slot->mode = 0;
        }
    }

    EgUtil_FlushSoundCmdBuffer();
}

s32 EgWorld_StopBgmStream(void) {
    s32 state = g_egworld_w7_rpc_state;

    if (state == -1) {
        return -1;
    }

    if (state == 1) {
        EgUtil_SendSoundRpcCmd(1, 0x3050, 1);
        g_egworld_w7_rpc_state = 2;
        return 0;
    }

    if (state == 2) {
        while (EgUtil_SendSoundRpcCmd(1, 0x3090, 1) == 0) {
        }
    }

    EgUtil_SendSoundRpcCmd(1, 0x3030, 1);
    g_egworld_w7_rpc_state = -1;
    return 0;
}

void EgWorld_InitSoundSystem(void) {
    s32 i;

    EgUtil_InitSoundDriver();
    EgUtil_SendSoundRpcCmd(1, 0x100, 0xA, 0x800);
    g_egworld_w7_rpc_state = -1;
    g_egworld_w9_active_voice_slot = -1;

    for (i = 0; i < 16; i++) {
        EgWorldW13SoundBank *bank = &g_egworld_sound_banks[i];
        bank->bank_id_b = -1;
        bank->bank_id_a = -1;
        bank->entry_count = -1;
        bank->fade_state_0c = -1;
        bank->slot_occupied_0f = 0U;
        bank->bank_volume_0e = 0x7FU;
        bank->sub_entries = NULL;
    }

    EgWorld_ResetChannelSlots();
    g_egworld_w9_bgm_master_vol = 0x64;
    EgUtil_EnableSoundSystem();
    FlushCache(0);
}

s32 EgWorld_PollAndReleaseActiveVoice(s32 wait_flag) {
    s32 slot;

    if (wait_flag == 1) {
        while (EgUtil_QuerySoundTransferStatus(0) == 0) {
        }
    } else if (EgUtil_QuerySoundTransferStatus(0) != 1) {
        return 0;
    }

    slot = g_egworld_w9_active_voice_slot;
    if (slot >= 0) {
        EgUtil_FreeSoundSlotBuffer(slot);
        g_egworld_w9_active_voice_slot = -1;
    }
    return 1;
}

void EgWorld_SetMainSoundBanksVolume(s32 volume) {
    s32 i;

    if ((u32)volume >= 0x80U) {
        return;
    }

    for (i = 0; i < 2; i++) {
        EgWorldW13SoundBank *bank = &g_egworld_sound_banks[i];
        if (bank->fade_state_0c != -1) {
            bank->bank_volume_0e = (u8)volume;
            EgUtil_SetAuxSoundSlotVolume((s32)bank->bank_id_b, (s16)volume);
        }
    }
}

void EgWorld_StepSoundBankFadeStates(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        EgWorldW13SoundBank *bank = &g_egworld_sound_banks[i];
        s16 state = bank->fade_state_0c;
        if (state == 1) {
            EgUtil_PauseAuxSoundSlot((s32)bank->bank_id_b);
            bank->fade_state_0c = 2;
        } else if (state == 2) {
            EgUtil_ResumeAuxSoundSlot((s32)bank->bank_id_b);
            bank->fade_state_0c = 1;
        }
    }
}

void EgWorld_RestoreSoundBankFadeStates(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        EgWorldW13SoundBank *bank = &g_egworld_sound_banks[i];
        s16 state = bank->fade_state_0c;
        if (state > 0 && state < 3) {
            EgUtil_StopAuxSoundSlot((s32)bank->bank_id_b);
            bank->fade_state_0c = 0;
        }
    }
}

void EgWorld_InitPadPortsAndSync(void) {
    s32 i;

    EgUtil_InitPadSystem();
    EgUtil_OpenPadPort(0, 0);
    EgWorld_ApplyRemappedTables(0);

    for (i = 0; i < 30; i++) {
        EgWorld_PollPadInputsAndSyncSlots();
        sceGsSyncV(0);
    }

    for (i = 0; i < 90; i++) {
        EgWorld_PollPadInputsAndSyncSlots();
        sceGsSyncV(0);
    }
}

void EgWorld_UpdatePadActuator(EgWorldW13PadSlot *pad_slot) {
    s32 max_intensity = 0;
    s32 i;

    if (pad_slot->active_flag != 0U) {
        pad_slot->active_flag = 0U;
        EgUtil_SetChannelMode(0, 0, 0U);
        return;
    }

    for (i = 0; i < 32; i++) {
        EgWorldW13PendingEntry *entry = &g_egworld_pending_entries[i];
        if (entry->value > 0) {
            s32 kind = (s32)entry->kind;
            entry->value = (s16)(entry->value - 2);
            if (max_intensity < kind) {
                max_intensity = kind;
            }
        }
    }

    if (max_intensity > 0) {
        EgUtil_SetChannelMode(0, 0, (u32)max_intensity & 0xFFU);
        pad_slot->active_flag = 1U;
    }
}

void EgWorld_EnsurePartyArchiveLoaded(void) {
    u32 active_char = g_egcore_party_status.flags & 1U;
    u32 bit = active_char + 0x1CU;

    if (((g_egcore_hud_overlay.loaded_flags >> bit) & 1U) == 0U) {
        EgWorld_LoadCdArchive((s32)active_char + 1, g_egcore_draw_pool_cursor, 0x00A00000);
        bit = (g_egcore_party_status.flags & 1U) + 0x1CU;
        g_egcore_hud_overlay.loaded_flags |= (1U << bit);
    }
}
