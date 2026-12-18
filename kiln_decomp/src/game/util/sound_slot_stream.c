#include "common.h"
#include "util/sound_slot_stream.h"

void EgUtil_ShutdownMoviePlayer(void) {
    MovieReadBuf_Delete(g_egutil_movie_mem.ctx_buf);
    MovieOut_Delete(&g_egutil_movie_ring_state);
    TerminateThread(g_egutil_movie_video_thread_id);
    DeleteThread(g_egutil_movie_video_thread_id);
    TerminateThread(g_egutil_movie_io_thread_id);
    DeleteThread(g_egutil_movie_io_thread_id);
    SCE__internal_sub_001BEF50(2);
    RemoveDmacHandler(2, g_egutil_movie_video_state.dmac_handler_id);
    SCE__internal_sub_001BEE80(2);
    RemoveIntcHandler(2, g_egutil_movie_video_state.vblank_handler_id);
    MovieVideo_Delete(&g_egutil_movie_video_state);
    MovieAudio_Delete(&g_egutil_movie_audio_state);
    SCE__sceClose(g_egutil_movie_file_fd);
}

s32 Movie_AudioCallback(void *mpeg, EgUtilW11MpegCbData *cb_data, EgUtilW11RingBuffer *read_buf) {
    u32 dst0;
    s32 cap0;
    u32 dst1;
    s32 cap1;
    s32 len_rem;
    u32 src_addr;
    u32 ring_end;
    s32 part0_len;
    s32 part1_len;
    s32 copied;

    (void)mpeg;
    len_rem = cb_data->len - 4;
    src_addr = cb_data->data + 4U;
    ring_end = (u32)(uintptr_t)(read_buf->buffer + (u32)read_buf->capacity);
    if (src_addr >= ring_end) {
        src_addr -= (u32)read_buf->capacity;
    }

    part0_len = (s32)(ring_end - src_addr);
    if (len_rem < part0_len) {
        part0_len = len_rem;
    }
    part1_len = len_rem - part0_len;

    MovieAudio_BeginPut(&g_egutil_movie_audio_state, &dst0, &cap0, &dst1, &cap1);
    copied = EgUtil_CopyVideoRingBuffers(
        egutil_w11_u8_ptr(dst0),
        cap0,
        egutil_w11_u8_ptr(dst1),
        cap1,
        egutil_w11_const_u8_ptr(src_addr),
        part0_len,
        read_buf->buffer,
        part1_len
    );
    MovieAudio_EndPut(&g_egutil_movie_audio_state, copied);
    return (copied > 0) ? 1 : 0;
}

void MovieAudio_BeginPut(
    EgUtilW11MovieAudioState *audio_state,
    u32 *out_addr0,
    s32 *out_size0,
    u32 *out_addr1,
    s32 *out_size1) {
    if (audio_state->mode == 0) {
        u32 header_pos = audio_state->header_pos;

        *out_size0 = 0x28 - (s32)header_pos;
        *out_addr0 = (u32)(uintptr_t)(&audio_state->header_bytes[header_pos]);
        *out_size1 = audio_state->ring_size;
        *out_addr1 = audio_state->ring_base;
    } else {
        s32 space = audio_state->ring_size - audio_state->buffered_bytes;
        s32 tail = audio_state->ring_size - audio_state->write_pos;

        if (tail >= space) {
            *out_size0 = space;
            *out_addr0 = audio_state->ring_base + (u32)audio_state->write_pos;
            *out_size1 = 0;
            *out_addr1 = 0U;
        } else {
            *out_size0 = tail;
            *out_addr0 = audio_state->ring_base + (u32)audio_state->write_pos;
            *out_addr1 = audio_state->ring_base;
            *out_size1 = space - tail;
        }
    }
}

void EgUtil_CalcAudioSpuWriteAreas(
    s32 *out_a0_addr,
    s32 *out_a0_size,
    s32 *out_a1_addr,
    s32 *out_a1_size,
    const EgUtilW11MovieAudioState *audio_state,
    s32 iop_offset) {
    s32 spu_buf_size = audio_state->spu_buf_size;
    s32 spu_write_pos = audio_state->spu_write_pos;
    s32 rem;
    s32 aligned;
    s32 tail;

    rem = (iop_offset + spu_buf_size - spu_write_pos - 0x200) % spu_buf_size;
    aligned = egutil_w11_div512_floor_mul(rem);
    tail = spu_buf_size - spu_write_pos;

    if (tail >= aligned) {
        *out_a0_addr = (s32)audio_state->spu_buf_base + spu_write_pos;
        *out_a0_size = aligned;
        *out_a1_addr = 0;
        *out_a1_size = 0;
    } else {
        *out_a0_addr = (s32)audio_state->spu_buf_base + spu_write_pos;
        *out_a0_size = tail;
        *out_a1_addr = (s32)audio_state->spu_buf_base;
        *out_a1_size = aligned - tail;
    }
}

s32 MovieStream_BeginPut(
    EgUtilW11MovieStream *stream,
    u32 *out_addr0,
    s32 *out_size0,
    u32 *out_addr1,
    s32 *out_size1) {
    s32 total_byte_pos;
    s32 ring_byte_cap;
    s32 write_off;
    s32 free_bytes;
    s32 tail;

    WaitSema(stream->sema_id);

    total_byte_pos = ((stream->read_idx + stream->queued_blocks) << 11) + stream->buffered_bytes;
    ring_byte_cap = stream->ring_byte_cap;
    write_off = total_byte_pos % ring_byte_cap;
    free_bytes = ((stream->block_count - (stream->queued_blocks + 2)) << 11) - stream->buffered_bytes;
    tail = ring_byte_cap - write_off;

    if (tail < free_bytes) {
        *out_size0 = tail;
        *out_addr0 = stream->ring_buf_addr + (u32)write_off;
        *out_addr1 = stream->ring_buf_addr;
        *out_size1 = free_bytes - tail;
    } else {
        *out_size0 = free_bytes;
        *out_addr0 = stream->ring_buf_addr + (u32)write_off;
        *out_size1 = 0;
        *out_addr1 = 0U;
    }

    return SignalSema(stream->sema_id);
}

s32 MovieStream_IsStampAt(const EgUtilW11MovieStream *stream, s32 offset) {
    s32 count = stream->count;
    s32 ring_bytes = stream->block_count << 11;
    s32 target;
    s32 capacity;
    s32 base;
    s32 i;

    if (count <= 0) {
        return 0;
    }

    target = offset + ring_bytes;
    capacity = stream->capacity;
    base = stream->head - count;

    for (i = 0; i < count; i++) {
        s32 idx = (base + capacity + i) % capacity;
        const EgUtilW11MovieStamp *stamp = egutil_w11_const_stamp_at(stream->stamps_addr, idx);

        if (((target - stamp->offset) % ring_bytes) < stamp->size) {
            return 1;
        }
    }

    return 0;
}

s32 MovieStream_PutStamp(EgUtilW11MovieStream *stream, const EgUtilW11MovieStamp *stamp) {
    s32 added = 0;

    WaitSema(stream->sema_id);
    if (stream->count < stream->capacity) {
        MovieStream_TrimStamps(stream, stamp);
        added = 1;
        *egutil_w11_stamp_at(stream->stamps_addr, stream->head) = *stamp;
        stream->count += 1;
        stream->head = (stream->head + 1) % stream->capacity;
    }
    SignalSema(stream->sema_id);
    return added;
}

s32 MovieVideo_Flush(EgUtilW11MovieVideoState *video_state) {
    u32 end_code = g_egutil_w11_mpeg_end_code;
    u32 addr0;
    s32 size0;
    u32 addr1;
    s32 size1;
    s32 copied;

    MovieVideo_BeginPut(video_state, &addr0, &size0, &addr1, &size1);
    if (size0 + size1 < 4) {
        return 0;
    }

    copied = EgUtil_CopyAudioRingBuffers(
        egutil_w11_uncached_phys_u8_ptr(addr0),
        size0,
        egutil_w11_uncached_phys_u8_ptr(addr1),
        size1,
        egutil_w11_const_u8_ptr_of_u32(&end_code),
        4,
        NULL,
        0
    );
    MovieVideo_EndPut(&g_egutil_movie_video_state, copied);
    MovieStream_Flush(&video_state->stream);
    if (video_state->flush_state_a8 == 0) {
        video_state->flush_state_a8 = 2;
    }
    return 1;
}

s32 MovieVideo_DecodeAll(EgUtilW11MovieVideoState *video_state) {
    s32 ret = 1;

    while (SCE__internal_sub_001CA160(video_state) == 0) {
        u32 dst;

        if (MovieVideo_GetStatus(video_state) == 1) {
            ret = -1;
            break;
        }

        dst = MovieOut_GetWriteSlot(&g_egutil_movie_ring_state);
        while (dst == 0U) {
            EgUtil_YieldThread();
            dst = MovieOut_GetWriteSlot(&g_egutil_movie_ring_state);
        }

        if (sceMpegGetPicture(video_state, dst, EGUTIL_W11_MPEG_PICTURE_PARAM) < 0) {
            Movie_DebugPrint(g_egutil_w11_mpeg_decode_err_msg);
        }

        MovieOut_PushWriteSlot(&g_egutil_movie_ring_state);
        EgUtil_YieldThread();
    }

    sceMpegReset(video_state);
    return ret;
}

u32 GsPacket_AddTexturedSprite(u32 pkt_addr, const EgUtilW11GsRect *dst_rect, const EgUtilW11GsRect *uv_rect) {
    u32 pkt;

    pkt = GsPacket_AddPrim(pkt_addr, 6, 0, 1, 0, 0, 0, 1, 0, 0);
    pkt = GsPacket_AddUv(pkt, uv_rect->x0, uv_rect->y0);
    pkt = GsPacket_AddXyz2(pkt, dst_rect->x0, dst_rect->y0, 0);
    pkt = GsPacket_AddUv(pkt, uv_rect->x0 + uv_rect->w, uv_rect->y0 + uv_rect->h);
    return GsPacket_AddXyz2(pkt, dst_rect->x0 + dst_rect->w, dst_rect->y0 + dst_rect->h, 0);
}

u32 GsPacket_AddColorSprite(u32 pkt_addr, const EgUtilW11GsRect *rect, u32 rgba) {
    u32 pkt;

    pkt = GsPacket_AddPrim(pkt_addr, 6, 0, 0, 0, 0, 0, 1, 0, 0);
    pkt = GsPacket_AddXyz2(pkt, rect->x0, rect->y0, 0);
    pkt = GsPacket_AddRgbaq(
        pkt,
        (s32)(rgba & 0xFFU),
        (s32)((rgba >> 8) & 0xFFU),
        (s32)((rgba >> 16) & 0xFFU),
        (s32)((rgba >> 24) & 0xFFU),
        0
    );
    return GsPacket_AddXyz2(pkt, rect->x0 + rect->w, rect->y0 + rect->h, 0);
}

s32 EgUtil_ReadPadSlot(EgUtilW11PadSlot *pad_slot, s32 port, s32 slot) {
    u8 rdata[36];
    u8 prev_id;
    u8 new_id;

    prev_id = pad_slot->pad_id;
    if (SCE__scePadRead(port, slot, rdata) == 0) {
        return 0;
    }
    if (rdata[0] != 0U) {
        return 1;
    }

    new_id = (u8)(rdata[1] >> 4);
    pad_slot->pad_id = new_id;
    if (prev_id != 0U && new_id != prev_id) {
        return -1;
    }

    egutil_w11_copy_pad_data(pad_slot, rdata);
    pad_slot->held_mask = (u16)(~pad_slot->held_mask);
    return 1;
}

void EgUtil_ShutdownSoundDriver(void) {
    s32 i;
    EgUtilW11SoundMgr *mgr;

    EgUtil_DisableSoundSystem();
    EgUtil_SendSoundRpcCmd(1, 0x3030, 0);
    EgUtil_SendSoundRpcCmd(1, 0x3030, 1);

    mgr = g_egutil_slot_table;
    for (i = 0; i < (s32)EGUTIL_W11_AUX_SLOT_COUNT; i++) {
        if (mgr->aux_slots[i].active != 0U) {
            EgUtil_FreeAuxSoundSlot(i);
        }
    }

    mgr = g_egutil_slot_table;
    for (i = 0; i < (s32)EGUTIL_W11_IOP_SLOT_COUNT; i++) {
        if (mgr->slots[i].addr_00 != 0U) {
            EgUtil_FreeSoundSlot((u32)i);
        }
    }

    EgUtil_SendSoundRpcCmd(1, 0x20);
    FlushCache(0);
}

s32 EgUtil_CommitSoundBankToSpu(s32 slot_index, s32 mode, u32 spu_addr) {
    EgUtilW11SoundSlot *slot = &g_egutil_slot_table->slots[slot_index];
    u32 end_addr;

    slot->reserved_1a = (s8)mode;
    if (spu_addr < EGUTIL_W11_IOP_HEAP_BASE) {
        return -1;
    }

    end_addr = spu_addr + slot->size_14;
    if (end_addr > EGUTIL_W11_IOP_SPU_LIMIT) {
        return -1;
    }

    slot->base_addr = spu_addr;
    if (EgUtil_SendSoundRpcCmd(1, 0x1010, (s32)slot->slot_id, spu_addr, slot->addr_00, (s32)slot->rpc_bank_flag_1b) != 0) {
        return -1;
    }

    if ((u32)EgUtil_SendSoundRpcCmd(1, 0x90, (s32)slot->reserved_1a, 0, slot->addr_08, slot->base_addr, slot->size_14) != slot->size_14) {
        return -1;
    }

    if (g_egutil_slot_table->iop_heap_top < end_addr) {
        g_egutil_slot_table->iop_heap_top = end_addr;
    }

    return 0;
}

s32 EgUtil_ReleaseSoundVoice(s32 voice_idx) {
    EgUtilW11SoundMgr *mgr = g_egutil_slot_table;
    u32 *cmd_buf;
    u32 pos;
    u8 *out;
    s8 slot_idx;
    EgUtilW11SoundSlot *slot;

    if (mgr->sound_enabled_4d6 == 0U || (u32)voice_idx >= EGUTIL_W11_VOICE_ENTRY_COUNT) {
        return -1;
    }

    cmd_buf = egutil_w11_uncached_u32_ptr(mgr->cmd_buf_addr);
    pos = cmd_buf[0];
    if (pos + 10U >= EGUTIL_W11_CMD_BUF_LIMIT) {
        return -2;
    }

    out = egutil_w11_uncached_u8_ptr(mgr->cmd_buf_addr + pos + 4U);
    slot_idx = (s8)mgr->voice_bytes[voice_idx][0];
    slot = &mgr->slots[slot_idx];

    out[0] = 0xFFU;
    out[1] = (u8)((u16)slot->slot_id & 0xFFU);
    out[2] = 7U;
    out[3] = 0xFDU;
    out[4] = 0x10U;
    out[5] = mgr->voice_bytes[voice_idx][1];
    out[6] = mgr->voice_bytes[voice_idx][2];
    out[7] = (u8)voice_idx;
    out[8] = 0U;
    out[9] = 0U;

    cmd_buf[0] = pos + 10U;
    mgr->voice_bytes[voice_idx][3] = 0xFFU;
    return 0;
}

s32 EgUtil_SendSlotPanCmd(s32 slot_index, s8 param1, s8 param2) {
    EgUtilW11SoundMgr *mgr = g_egutil_slot_table;
    u32 *cmd_buf;
    u32 pos;
    u8 *out;

    if (mgr->sound_enabled_4d6 == 0U) {
        return -1;
    }

    cmd_buf = egutil_w11_uncached_u32_ptr(mgr->cmd_buf_addr);
    pos = cmd_buf[0];
    if (pos + 5U >= EGUTIL_W11_CMD_BUF_LIMIT) {
        return -2;
    }

    out = egutil_w11_uncached_u8_ptr(mgr->cmd_buf_addr + pos + 4U);
    out[0] = 0xFFU;
    out[1] = (u8)((u16)mgr->slots[slot_index].slot_id & 0xFFU);
    out[2] = 2U;
    out[3] = (u8)((s32)param1 - 0x40);
    out[4] = (u8)param2;

    cmd_buf[0] = pos + 5U;
    return 0;
}

s32 EgUtil_FlushSoundCmdBuffer(void) {
    EgUtilW11SoundMgr *mgr = g_egutil_slot_table;
    u32 *cmd_buf;
    u32 size;
    s32 dma_id;

    if (mgr->sound_enabled_4d6 == 0U) {
        return -1;
    }

    cmd_buf = egutil_w11_uncached_u32_ptr(mgr->cmd_buf_addr);
    size = cmd_buf[0] + 4U;
    while ((size & 0xFU) != 0U) {
        size += 1U;
    }

    g_egutil_w11_snd_dma_entry.data = mgr->cmd_buf_addr;
    g_egutil_w11_snd_dma_entry.addr = mgr->reserved_4c4;
    g_egutil_w11_snd_dma_entry.size = size;
    g_egutil_w11_snd_dma_entry.attr = 0U;

    dma_id = sceSifSetDma(&g_egutil_w11_snd_dma_entry, 1);
    if (dma_id == 0) {
        return -1;
    }

    while (sceSifDmaStat(dma_id) >= 0) {
    }

    cmd_buf[0] = 0U;
    EgUtil_SendSoundRpcCmd(1, 0x1080);
    return 0;
}

s32 EgUtil_OpenSoundStream(s32 channel, const char *path, s32 param2) {
    s32 ch;

    strcpy(g_egutil_w11_snd_rpc_path_buf, path);
    ch = channel & 1;

    SCE__sceSifCallRpc(
        &g_egutil_w9_snd_rpc_client,
        (u32)ch | 0x3000U,
        0U,
        g_egutil_w11_snd_rpc_path_buf,
        (s32)EGUTIL_W11_SND_RPC_BUF_SIZE,
        g_egutil_w11_snd_rpc_recv_buf,
        1,
        NULL,
        NULL
    );

    if (g_egutil_w11_snd_rpc_recv_buf[0] != 0) {
        return -1;
    }

    if (EgUtil_SendSoundRpcCmd(1, 0x3040, ch, param2) != 0) {
        EgUtil_SendSoundRpcCmd(1, 0x3030, ch);
        return -1;
    }

    return ch;
}

s32 EgUtil_OpenSoundBankStream(s32 channel, const char *path, s32 param2) {
    if (EgUtil_SendSoundRpcCmd(1, 0x3040, channel, param2) != 0) {
        EgUtil_SendSoundRpcCmd(1, 0x3030, channel);
        return -1;
    }

    strcpy(g_egutil_w11_snd_rpc_path_buf, path);
    SCE__sceSifCallRpc(
        &g_egutil_w9_snd_rpc_client,
        (u32)channel | 0x30A0U,
        0U,
        g_egutil_w11_snd_rpc_path_buf,
        (s32)EGUTIL_W11_SND_RPC_BUF_SIZE,
        g_egutil_w11_snd_rpc_recv_buf,
        1,
        NULL,
        NULL
    );

    if (g_egutil_w11_snd_rpc_recv_buf[0] != 0) {
        EgUtil_SendSoundRpcCmd(1, 0x3030, channel);
        return -1;
    }

    return channel;
}

s32 EgUtil_AllocSoundStreamSlot(
    s32 channel_flags,
    s16 vol_left,
    s16 vol_right,
    s16 rate_mode,
    s16 loop_mode,
    s16 bank_left,
    s16 bank_right) {
    EgUtilW11SoundMgr *mgr = g_egutil_slot_table;
    s32 idx;
    EgUtilW11StreamSlot *slot;

    for (idx = 0; idx < (s32)EGUTIL_W11_STREAM_SLOT_COUNT; idx++) {
        if (mgr->stream_slots[idx].state == -1) {
            break;
        }
    }

    if (idx >= (s32)EGUTIL_W11_STREAM_SLOT_COUNT) {
        return -2;
    }

    slot = &mgr->stream_slots[idx];
    slot->state = 1;
    slot->channel_flags_04 = (u32)channel_flags | 0x100U;
    slot->vol_left_08 = vol_left;
    slot->vol_right_0a = vol_right;
    slot->rate_mode_0c = (s32)rate_mode;
    slot->loop_mode_10 = (s32)loop_mode;
    slot->bank_left_14 = bank_left;
    slot->bank_right_16 = bank_right;
    FlushCache(0);
    return idx;
}

s32 EgUtil_McProbeInfoStep(s32 port, s32 slot, s32 *card_type, s32 *card_free, s32 *card_format, s32 step) {
    s32 sync_result;

    switch (step) {
    case 0:
    case 2:
    case 4:
        if (SCE__sceMcGetInfo(port, slot, card_type, card_free, card_format) == 0) {
            return step + 1;
        }
        if (step == 4) {
            return -100;
        }
        return step + 2;

    case 1:
    case 3:
        if (SCE__sceMcSync(1, NULL, &sync_result) == 0) {
            return step;
        }
        if (sync_result != 0) {
            return sync_result;
        }
        return step + 1;

    case 5:
        if (SCE__sceMcSync(1, NULL, &sync_result) == 0) {
            return step;
        }
        g_egutil_card_state.card_sync_result[port][slot] = sync_result;
        return sync_result;

    default:
        return step;
    }
}
