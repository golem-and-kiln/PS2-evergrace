#include "common.h"
#include "util/sound_slot_aux.h"

void EgUtil_EnablePadButtonRepeat(s32 port, s32 slot, u16 mask, u16 initial_delay, u16 repeat_interval) {
    EgUtilW12PadSlot *pad_slot = &g_egutil_channel_slots[port][slot];
    s32 bit;

    pad_slot->enabled_mask |= mask;
    for (bit = 0; bit < 16; bit++) {
        if (((((s32)mask) >> bit) & 1) != 0) {
            pad_slot->repeat_entries[bit].initial_delay = (u8)initial_delay;
            pad_slot->repeat_entries[bit].repeat_interval = (u8)repeat_interval;
            pad_slot->repeat_entries[bit].timer = 0U;
            pad_slot->repeat_entries[bit].stage = 0U;
        }
    }
}

void EgUtil_VPrintfFontText(const char *fmt, void *ap) {
    char fmt_buf[EGUTIL_W12_FONT_FMT_BUF_SIZE];
    s32 copy_len;
    s32 cur_len;

    egutil_w12_vsprintf(fmt_buf, fmt, ap);
    copy_len = (s32)strlen(fmt_buf);
    cur_len = g_egutil_font_ctx.text_len;
    if (copy_len + cur_len > EGUTIL_W12_FONT_TEXT_CAP) {
        copy_len = EGUTIL_W12_FONT_TEXT_CAP - cur_len;
    }

    memcpy(&g_egutil_font_ctx.text_buf[cur_len], fmt_buf, (u32)copy_len);
    g_egutil_font_ctx.text_len = cur_len + copy_len;
}

void MovieOut_PushWriteSlot(EgUtilW12MovieRingState *ring_state) {
    EgUtilW12MovieRingFrame *frame = egutil_w12_ring_frame_at(ring_state->dma_base, ring_state->write_idx);

    frame->state = 2;
    ring_state->queued_count += 1;
    if (ring_state->frame_count != 0) {
        ring_state->write_idx = (ring_state->write_idx + 1) % ring_state->frame_count;
    }
}

s32 EgUtil_StartCdRead(s32 file_idx, void *dst_buf, u32 sector_offset, u32 sector_count) {
    g_egutil_cd_stream.mode = 1U;
    g_egutil_cd_stream.lba_ptr = &g_egutil_cd_files[file_idx].lsn;
    g_egutil_cd_stream.sector_offset = sector_offset;
    g_egutil_cd_stream.sector_count = sector_count;
    g_egutil_cd_stream.dst_buf = dst_buf;
    g_egutil_cd_stream.cd_spindlctrl = 1U;
    g_egutil_cd_stream.cd_pad = 0U;
    g_egutil_cd_stream.step = 0U;
    g_egutil_cd_stream.reserved_08 = 0U;
    g_egutil_cd_stream.cd_trycount = 0U;
    g_egutil_cd_stream.cd_datapattern = 0U;

    if (g_egworld_w6_bgm_active_flag == 1) {
        EgWorld_ClearActiveBgmState();
    }
    return 0;
}

s32 EgUtil_OpenFileWithSize(const char *path, s32 *out_size) {
    s32 fd = SCE__sceOpen(path, 1);
    s32 size;

    if (fd < 0) {
        return fd;
    }

    size = SCE__sceLseek(fd, 0, 2);
    *out_size = size;
    if (size >= 0 && SCE__sceLseek(fd, 0, 0) >= 0) {
        return fd;
    }

    SCE__sceClose(fd);
    return -1;
}

s32 EgUtil_GetCardFreeBlocks(s32 port, s32 slot) {
    s32 free_val;

    if (g_egutil_card_state.card_free[port][slot] == 0 && g_egutil_card_state.card_type[port][slot] == 0) {
        g_egutil_card_state.error_code = 1;
        return -1;
    }

    free_val = g_egutil_card_state.card_free[port][slot] - 2;
    if (free_val > 0) {
        g_egutil_card_state.error_code = 0;
        return free_val;
    }

    g_egutil_card_state.error_code = 0x1E;
    g_egutil_card_state.error_code = 0;
    return 0;
}

s32 EgUtil_InitPadSystem(s32 mode) {
    s32 port;
    s32 slot;

    g_egutil_w8_pad_port_mask[0] = 0U;
    g_egutil_w8_pad_port_mask[1] = 0U;

    for (port = 0; port < 2; port++) {
        for (slot = 0; slot < 4; slot++) {
            EgUtilW12PadSlot *pad_slot = &g_egutil_channel_slots[port][slot];
            pad_slot->pressed_mask = 0U;
            pad_slot->repeat_mask = 0U;
            pad_slot->enabled_mask = 0U;
            pad_slot->step = 0U;
            pad_slot->pad_id = 0U;
            pad_slot->lock_mode = 0xFFU;
            pad_slot->target_mode = 0xFFU;
            pad_slot->main_mode_lock = 0U;
        }
    }

    return SCE__scePadInit(mode);
}

s32 EgUtil_TransferSoundBankToSpu(s32 slot_index, s32 mode) {
    EgUtilW12SoundSlot *slot = &g_egutil_slot_table->slots[slot_index];
    s32 sent;

    slot->reserved_1a = (s8)mode;
    sent = EgUtil_SendSoundRpcCmd(1, 0x90, (s32)(s8)mode, 0, slot->addr_08, slot->base_addr, slot->size_14);
    return ((u32)sent == slot->size_14) ? 0 : -1;
}

void EgUtil_SendSoundStreamSlot(s32 stream_idx) {
    EgUtilW12SoundMgr *mgr;

    if ((u32)stream_idx >= EGUTIL_W12_STREAM_SLOT_LIMIT) {
        return;
    }

    mgr = g_egutil_slot_table;
    if ((u32)stream_idx < EGUTIL_W12_STREAM_SLOT_COUNT) {
        mgr->stream_cmd_buf = mgr->stream_slots[stream_idx];
    }
    EgUtil_SendSoundRpcCmd(1, 0x40070, &mgr->stream_cmd_buf);
}

u32 MovieOut_GetReadSlot(const EgUtilW12MovieRingState *ring_state) {
    s32 read_idx;

    if (MovieOut_IsEmpty(ring_state) != 0) {
        return 0U;
    }

    read_idx = (ring_state->write_idx - ring_state->queued_count + ring_state->frame_count) % ring_state->frame_count;
    return ring_state->dma_base + ((u32)read_idx * EGUTIL_W12_MOVIE_RING_DMA_STRIDE);
}

s32 EgUtil_SetAuxSoundSlotParam(s32 aux_slot, s32 param) {
    EgUtilW12SoundMgr *mgr = g_egutil_slot_table;
    const EgUtilW12AuxSlot *aux;

    if (mgr->sound_enabled_4d6 == 0U || (u32)aux_slot >= EGUTIL_W12_AUX_SLOT_LIMIT) {
        return -1;
    }

    aux = &mgr->aux_slots[aux_slot];
    if (aux->active == 0U) {
        return -1;
    }

    return (EgUtil_SendSoundRpcCmd(1, 0x2030, aux->param_c, param) == 0) ? 0 : -1;
}

s32 EgUtil_InitMemoryCard(void) {
    s32 ret = SCE__sceMcInit();
    s32 i;

    if (ret != 0) {
        return ret;
    }

    g_egutil_card_state.active_cmd = 0;
    g_egutil_card_state.step = 0;
    for (i = 0; i < 4; i++) {
        g_egutil_card_state.card_sync_result[0][i] = 0;
        g_egutil_card_state.card_sync_result[1][i] = 0;
    }
    return ret;
}

s32 MovieAudio_Init(EgUtilW12MovieAudioState *audio_state, u32 audio_buf, s32 buf_size, s32 spu_buf_size) {
    s32 iop_addr;

    audio_state->mode = 0;
    audio_state->header_pos = 0U;
    audio_state->buffered_bytes = 0;
    audio_state->write_pos = 0;
    audio_state->read_pos = 0U;
    audio_state->spu_total_sent = 0;
    audio_state->spu_write_pos = 0;
    audio_state->ring_base = audio_buf;
    audio_state->ring_size = buf_size;
    audio_state->spu_buf_size = spu_buf_size;

    iop_addr = sceSifAllocIopHeap((u32)spu_buf_size);
    audio_state->spu_buf_base = (u32)iop_addr;
    return (iop_addr >= 0) ? 1 : 0;
}

s32 EgUtil_ResumeAuxSoundSlot(s32 aux_slot) {
    EgUtilW12SoundMgr *mgr = g_egutil_slot_table;
    const EgUtilW12AuxSlot *aux;

    if (mgr->sound_enabled_4d6 == 0U || (u32)aux_slot >= EGUTIL_W12_AUX_SLOT_LIMIT) {
        return -1;
    }

    aux = &mgr->aux_slots[aux_slot];
    if (aux->active == 0U) {
        return -1;
    }

    return (EgUtil_SendSoundRpcCmd(1, 0x2060, aux->param_c) == 0) ? 0 : -1;
}

s32 EgUtil_StartCdSeek(s32 file_idx, u32 sector_offset) {
    g_egutil_cd_stream.mode = 2U;
    g_egutil_cd_stream.sector_offset = sector_offset;
    g_egutil_cd_stream.lba_ptr = &g_egutil_cd_files[file_idx].lsn;
    g_egutil_cd_stream.step = 0U;
    g_egutil_cd_stream.reserved_08 = 0U;

    if (g_egworld_w6_bgm_active_flag == 1) {
        EgWorld_ClearActiveBgmState();
    }
    return 0;
}

s32 EgUtil_FreeAuxSoundSlot(s32 aux_slot) {
    EgUtilW12AuxSlot *aux = &g_egutil_slot_table->aux_slots[aux_slot];

    if (aux->active == 0U) {
        return -1;
    }
    if (sceSifFreeIopHeap(aux->active) != 0) {
        return -1;
    }

    aux->alloc_size_04 = 0U;
    aux->active = 0U;
    FlushCache(0);
    return 0;
}

s32 EgUtil_StopAuxSoundSlot(s32 aux_slot) {
    const EgUtilW12AuxSlot *aux;

    if ((u32)aux_slot >= EGUTIL_W12_AUX_SLOT_LIMIT) {
        return -1;
    }

    aux = &g_egutil_slot_table->aux_slots[aux_slot];
    if (aux->active == 0U) {
        return -1;
    }

    return (EgUtil_SendSoundRpcCmd(1, 0x2040, aux->param_c) == 0) ? 0 : -1;
}

s32 EgUtil_PauseAuxSoundSlot(s32 aux_slot) {
    const EgUtilW12AuxSlot *aux;

    if ((u32)aux_slot >= EGUTIL_W12_AUX_SLOT_LIMIT) {
        return -1;
    }

    aux = &g_egutil_slot_table->aux_slots[aux_slot];
    if (aux->active == 0U) {
        return -1;
    }

    return (EgUtil_SendSoundRpcCmd(1, 0x2050, aux->param_c) == 0) ? 0 : -1;
}

s32 EgUtil_FreeSoundStreamSlot(s32 stream_idx) {
    EgUtilW12StreamSlot *slot;

    if ((u32)stream_idx >= EGUTIL_W12_STREAM_SLOT_LIMIT) {
        return -1;
    }

    slot = &g_egutil_slot_table->stream_slots[stream_idx];
    if (slot->state == -1) {
        return -1;
    }

    slot->state = -1;
    FlushCache(0);
    return 0;
}

f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b) {
    f32 wrapped_a = EgUtil_WrapAngle(angle_a);
    f32 wrapped_b = EgUtil_WrapAngle(angle_b);
    f32 diff = EgUtil_WrapAngle(wrapped_a - wrapped_b);

    if (!(0.0f < diff)) {
        diff = -diff;
    }
    return diff;
}

s32 EgUtil_FreeSoundSlotBuffer(s32 slot_index) {
    EgUtilW12SoundSlot *slot = &g_egutil_slot_table->slots[slot_index];

    if (slot->addr_08 == 0U) {
        return -1;
    }
    if (sceSifFreeIopHeap(slot->addr_08) != 0) {
        return -1;
    }

    slot->addr_08 = 0U;
    FlushCache(0);
    return 0;
}

s32 EgUtil_SetSoundSlotVolume(s32 slot_index, s32 volume) {
    s32 clamped_vol = (s32)(s16)volume;
    const EgUtilW12SoundSlot *slot;

    if ((u32)slot_index >= EGUTIL_W12_IOP_SLOT_LIMIT) {
        return -1;
    }

    slot = &g_egutil_slot_table->slots[slot_index];
    if (slot->addr_00 == 0U) {
        return -1;
    }

    EgUtil_SendSoundRpcCmd(1, 0x1060, (s32)slot->slot_id, clamped_vol);
    return 0;
}

s32 EgUtil_LoadFileToIopHeap(const char *path, u32 iop_addr) {
    EgUtilW12SoundMgr *mgr = g_egutil_slot_table;

    if (mgr->iop_heap_attr == 0U) {
        mgr->iop_heap_attr = iop_addr;
    }

    while (SCE__sceSifLoadIopHeap(path, iop_addr) < 0) {
    }
    return 0;
}

s32 EgUtil_McQueueChdir(s32 port, s32 slot, const char *path, char *cur_dir) {
    if (g_egutil_card_state.active_cmd != 0) {
        return 1;
    }
    if ((u32)port >= 3U || (u32)slot >= 5U) {
        return -1;
    }

    g_egutil_card_state.port = port;
    g_egutil_card_state.slot = slot;
    g_egutil_card_state.active_cmd = 10;
    g_egutil_card_state.step = 0;
    g_egutil_card_state.path = path;
    g_egutil_card_state.cur_dir = cur_dir;
    return 0;
}
