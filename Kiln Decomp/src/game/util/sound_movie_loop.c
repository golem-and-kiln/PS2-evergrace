#include "common.h"
#include "util/sound_movie_loop.h"

static u32 egutil_w7_align16(u32 size) {
    while ((size & 0xFU) != 0U) {
        size += 1U;
    }
    return size;
}

static void egutil_w7_clear_stamp(EgUtilW7MovieStamp *stamp) {
    stamp->size = 0;
    stamp->pts = -1;
    stamp->dts = -1;
    stamp->offset = 0;
}

static void egutil_w7_dec_stream_count(EgUtilW7MovieStream *stream) {
    s32 next_count = stream->count - 1;

    if (next_count < 0) {
        next_count = 0;
    }
    stream->count = next_count;
}

s32 EgUtil_RunMovieLoop(
    EgUtilW7MovieVideoState *video_state,
    EgUtilW7RingBuffer *read_buf,
    s32 file_fd,
    s32 file_size,
    s32 allow_pad_skip) {
    u8 pad_buf[32];
    u32 put_addr;
    u32 get_addr;
    s32 rem_read;
    s32 rem_demux;
    s32 is_eof;
    s32 pad_aborted;
    s32 started;

    rem_read = file_size;
    rem_demux = file_size;
    pad_aborted = 0;
    started = 0;
    is_eof = (file_size < 5) ? 1 : 0;

    while (is_eof == 0 && MovieVideo_GetStatus(video_state) != 3) {
        s32 avail_put;
        s32 avail_get;

        if (allow_pad_skip != 0 && pad_aborted == 0 && video_state->frame_count >= 11) {
            s32 pad_ret = SCE__scePadRead(0, 0, pad_buf);
            u32 buttons;

            if (pad_ret > 0) {
                buttons = (~(((u32)pad_buf[2] << 8) | (u32)pad_buf[3])) & 0xFFFFU;
            } else {
                buttons = (u32)is_eof;
            }
            if ((buttons & 0x800U) != 0U) {
                pad_aborted = 1;
            }
        }

        if (pad_aborted != 0 && video_state->frame_count >= 11) {
            MovieVideo_RequestStop(&g_egutil_movie_video_state);
        }

        avail_put = MovieReadBuf_BeginPut(read_buf, &put_addr);
        if (rem_read > 0 && avail_put > 0xFFFF) {
            s32 bytes_read = SCE__sceRead(file_fd, put_addr, 0x10000);
            rem_read -= bytes_read;
            MovieReadBuf_EndPut(read_buf, bytes_read);
        }

        EgUtil_YieldThread();

        avail_get = MovieReadBuf_BeginGet(read_buf, &get_addr);
        if (avail_get > 0) {
            s32 demuxed = SCE__sceMpegDemuxPssRing(video_state, get_addr, avail_get, read_buf, read_buf->capacity);
            rem_demux -= demuxed;
            MovieReadBuf_EndGet(read_buf, demuxed);
            is_eof = (rem_demux < 5) ? 1 : 0;
        }

        if (started == 0 && MovieOut_IsQueueEmpty(&g_egutil_movie_ring_state) != 0 && EgUtil_IsMovieAudioFlushed() != 0) {
            MovieDisplay_BeginSync(1);
            if (g_egutil_movie_audio_enabled != 0) {
                EgUtil_StartMovieAudio(&g_egutil_movie_audio_state);
            }
            started = 1;
        }
    }

    while (MovieVideo_Flush(video_state) == 0) {
        EgUtil_YieldThread();
    }

    while (MovieVideo_IsFlushed(video_state) == 0) {
        if (MovieVideo_GetStatus(video_state) == 3) {
            break;
        }
        EgUtil_YieldThread();
    }

    MovieDisplay_EndSync();
    if (g_egutil_movie_audio_enabled != 0) {
        EgUtil_StopMovieAudio(&g_egutil_movie_audio_state);
    }

    return 1;
}

s32 MovieStream_TrimStamps(
    EgUtilW7MovieStream *stream,
    EgUtilW7MovieDemuxEntry *entry) {
    s32 cap = stream->capacity;
    s32 count = stream->count;
    s32 head = stream->head;
    s32 chunk_bytes = stream->sector_count << 11;
    s32 idx = ((head - count) + cap) % cap;
    s32 keep_going = 1;

    if (count <= 0) {
        return 0;
    }

    while (keep_going != 0) {
        EgUtilW7MovieStamp *stamp = egutil_w7_stamp_at(stream->stamps_addr, idx);

        if (stamp->size == 0 || entry->size == 0) {
            break;
        }

        if (MovieStream_IsStampAt(stream, entry->offset) != 0) {
            if (stamp->pts >= 0) {
                Movie_DebugPrint(g_egutil_w7_trim_stamp_msg_a);
            }
            egutil_w7_clear_stamp(stamp);
            egutil_w7_dec_stream_count(stream);
        } else {
            s32 entry_off = entry->offset;
            s32 entry_sz = entry->size;
            s32 stamp_off = stamp->offset;
            s32 delta = ((stamp_off + chunk_bytes) - entry_off) % chunk_bytes;

            if (delta < entry_sz) {
                s32 new_off = entry_off + entry_sz;
                s32 consumed = new_off - stamp_off;
                s32 rem_sz;

                stamp->offset = new_off;
                rem_sz = stamp->size - consumed;
                stamp->size = rem_sz;
                if (rem_sz == 0) {
                    if (stamp->pts >= 0) {
                        Movie_DebugPrint(g_egutil_w7_trim_stamp_msg_b);
                    }
                    egutil_w7_clear_stamp(stamp);
                    egutil_w7_dec_stream_count(stream);
                }
            } else {
                keep_going = 0;
            }
        }

        idx = (idx + 1) % stream->capacity;
    }

    return 0;
}

s32 EgUtil_LoadSoundBank(
    s32 slot_index,
    u32 addr_a,
    u32 size_a,
    u32 addr_b,
    s32 size_b,
    s8 flag) {
    EgUtilW7SoundSlot *slot;
    u32 found_slot;
    u32 aligned_a;
    u32 aligned_b;

    found_slot = 0U;
    slot = &g_egutil_slot_table->slots[0];
    while (slot->addr_00 != 0U) {
        found_slot += 1U;
        slot += 1;
        if (found_slot >= EGUTIL_W7_IOP_SLOT_COUNT) {
            return -2;
        }
    }

    if (slot_index == -1) {
        slot_index = (s32)found_slot;
    } else if ((u32)slot_index >= EGUTIL_W7_IOP_SLOT_COUNT) {
        return -1;
    }
    slot->slot_id = (s16)slot_index;
    slot->rpc_bank_flag_1b = flag;

    aligned_a = egutil_w7_align16(size_a);
    slot->size_10 = aligned_a;
    slot->addr_00 = sceSifAllocIopHeap(aligned_a);
    slot->addr_04 = sceSifAllocIopHeap(slot->size_10);
    if (slot->addr_00 == 0U || slot->addr_04 == 0U ||
        EGUTIL_W7_IOP_MEM_LIMIT < slot->addr_00 + slot->size_10 ||
        EGUTIL_W7_IOP_MEM_LIMIT < slot->addr_04 + slot->size_10) {
        EgUtil_FreeSoundSlot(found_slot);
        return -1;
    }

    EgUtil_StartSifTransfer(slot->addr_04, addr_a, slot->size_10);
    while (EgUtil_StepIopTransfer() == 0) {
    }

    EgUtil_SendSoundRpcCmd(1, 0x1070, slot->addr_04, slot->addr_00, slot->size_10);

    aligned_b = egutil_w7_align16((u32)size_b);
    slot->size_14 = aligned_b;
    if (slot->base_addr == 0U) {
        slot->base_addr = g_egutil_slot_table->iop_heap_top;
    }
    if (slot->base_addr >= g_egutil_slot_table->iop_heap_top) {
        g_egutil_slot_table->iop_heap_top = slot->base_addr + slot->size_14;
    }

    slot->addr_08 = sceSifAllocIopHeap(slot->size_14);
    if (slot->addr_08 == 0U || EGUTIL_W7_IOP_MEM_LIMIT < slot->addr_08 + slot->size_14) {
        EgUtil_FreeSoundSlot(found_slot);
        return -1;
    }

    EgUtil_StartSifTransfer(slot->addr_08, addr_b, slot->size_14);
    while (EgUtil_StepIopTransfer() == 0) {
    }

    if ((s32)(EGUTIL_W7_IOP_SPU_LIMIT - slot->base_addr) < (s32)slot->size_14) {
        EgUtil_FreeSoundSlot(found_slot);
        return -1;
    }

    if (EgUtil_SendSoundRpcCmd(
            1,
            0x1010,
            (s32)slot->slot_id,
            slot->base_addr,
            (slot->use_primary_addr_1c == 0U) ? slot->addr_04 : slot->addr_00,
            (s32)slot->rpc_bank_flag_1b) != 0) {
        EgUtil_FreeSoundSlot(found_slot);
        return -1;
    }

    FlushCache(0);
    return (s32)found_slot;
}

s32 EgUtil_InitSoundVoice(
    u32 voice_idx,
    u32 slot_idx,
    s8 param_a,
    s8 param_b,
    s8 param_c,
    s8 param_d,
    s16 param_e,
    s8 param_f) {
    EgUtilW7SoundMgr *mgr = g_egutil_slot_table;
    EgUtilW7SoundSlot *slot;
    EgUtilW7VoiceEntry *voice;
    u32 *cmd_len_ptr;
    u8 *cmd_ptr;
    u32 cmd_len;
    u32 cmd_size;

    if (mgr->sound_enabled_4d6 == 0U) {
        return -1;
    }

    cmd_len_ptr = egutil_w7_uncached_u32_ptr(mgr->cmd_buf_addr);
    cmd_len = *cmd_len_ptr;
    cmd_size = (param_b != -1) ? 0x1BU : 0x19U;
    if ((cmd_len + cmd_size) >= EGUTIL_W7_CMD_BUF_LIMIT) {
        return -2;
    }

    if (voice_idx >= EGUTIL_W7_VOICE_COUNT) {
        return -1;
    }

    slot = &mgr->slots[slot_idx];
    cmd_ptr = egutil_w7_uncached_u8_ptr(mgr->cmd_buf_addr + cmd_len + 4U);

    voice = &mgr->voices[voice_idx & EGUTIL_W7_VOICE_MASK];
    voice->slot_idx = (u8)slot_idx;
    voice->param_a = (u8)param_a;
    voice->param_c = (u8)param_c;
    voice->active = 1U;

    *cmd_ptr++ = 0xFFU;
    *cmd_ptr++ = (u8)slot->slot_id;
    *cmd_ptr++ = (u8)(cmd_size - 3U);

    if (param_b != -1) {
        *cmd_ptr++ = (u8)((s32)param_a - 0x40);
        *cmd_ptr++ = (u8)param_b;
    }

    if (g_egutil_slot_table->voice_ready_4d4 == 0U || slot->use_primary_addr_1c == 0U) {
        param_f = 0x3F;
    }

    *cmd_ptr++ = 0xF9U;
    *cmd_ptr++ = 1U;
    *cmd_ptr++ = (u8)param_a;
    *cmd_ptr++ = (u8)param_f;
    *cmd_ptr++ = 0U;

    *cmd_ptr++ = 0xF9U;
    *cmd_ptr++ = 2U;
    *cmd_ptr++ = (u8)param_a;
    *cmd_ptr++ = (u8)((s32)param_e & 0x7F);
    *cmd_ptr++ = (u8)((((s32)param_e >> 7) + 0x40) & 0x7F);

    *cmd_ptr++ = 0xF9U;
    *cmd_ptr++ = 0U;
    *cmd_ptr++ = (u8)param_a;
    *cmd_ptr++ = (u8)param_d;
    *cmd_ptr++ = 0U;

    *cmd_ptr++ = 0xFDU;
    *cmd_ptr++ = 0x10U;
    *cmd_ptr++ = (u8)param_a;
    *cmd_ptr++ = (u8)param_c;
    *cmd_ptr++ = (u8)voice_idx;
    cmd_ptr[0] = 0x7FU;
    cmd_ptr[1] = 0U;

    *cmd_len_ptr += cmd_size;
    return (s32)voice_idx;
}

s32 EgUtil_McGetInfoStep(void) {
    s32 step = g_egutil_card_state.step;
    s32 port = g_egutil_card_state.port;
    s32 slot = g_egutil_card_state.slot;
    s32 mc_ret;
    s32 sync_ret;
    s32 mc_result;
    s32 mapped_err;

    switch (step) {
    case 0:
        g_egutil_card_state.step = 1;
        g_egutil_card_state.retry_count = 0;
        return 0;

    case 1:
        mc_ret = SCE__sceMcGetInfo(
            port,
            slot,
            &g_egutil_card_state.card_type[port][slot],
            &g_egutil_card_state.card_free[port][slot],
            &g_egutil_card_state.card_format[port][slot]);
        if (mc_ret == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.error_code = 0x64;
            return -10;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 2:
        sync_ret = SCE__sceMcSync(1, NULL, &mc_result);
        if (sync_ret == 0) {
            return 0;
        }
        g_egutil_card_state.card_sync_result[port][slot] = mc_result;
        if (mc_result >= 0) {
            g_egutil_card_state.active_cmd = 0;
            mapped_err = MemCard_MapSyncStatus(mc_result);
            g_egutil_card_state.error_code = mapped_err;
            return (mapped_err == 0) ? 1 : -10;
        }
        if (g_egutil_card_state.retry_count == step) {
            g_egutil_card_state.error_code = MemCard_MapSyncStatus(mc_result);
            return -10;
        }
        g_egutil_card_state.retry_count += 1;
        g_egutil_card_state.step -= 1;
        return 0;

    default:
        sync_ret = SCE__sceMcSync(1, NULL, &mc_result);
        if (sync_ret == 0) {
            return 0;
        }
        g_egutil_card_state.error_code = 0x64;
        g_egutil_card_state.active_cmd = 0;
        return -10;
    }
}
