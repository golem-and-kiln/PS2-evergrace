#include "util/sound_movie_slot.h"

s32 EgUtil_SendVoiceCmd(s32 cmd, s32 ch, s32 val) {
    EgUtilW10SoundMgr *mgr = g_egutil_slot_table;
    u32 *cmd_buf;
    u32 pos;
    u8 *out;
    s8 slot_idx;
    EgUtilW10SoundSlot *slot;
    u8 voice_b1;
    u8 voice_b2;

    if (mgr->sound_enabled_4d6 == 0U || (u32)ch >= EGUTIL_W10_VOICE_ENTRY_COUNT) {
        return -1;
    }

    cmd_buf = egutil_w10_uncached_u32_ptr(mgr->cmd_buf_addr);
    pos = cmd_buf[0];
    if (pos + 10U >= EGUTIL_W10_CMD_BUF_LIMIT) {
        return -2;
    }

    out = egutil_w10_uncached_u8_ptr(mgr->cmd_buf_addr + pos + 4U);
    slot_idx = (s8)mgr->voice_bytes[ch][0];
    slot = &mgr->slots[slot_idx];
    voice_b1 = mgr->voice_bytes[ch][1];
    voice_b2 = mgr->voice_bytes[ch][2];

    out[0] = 0xFFU;
    out[1] = (u8)((u16)slot->slot_id & 0xFFU);
    out[2] = 7U;

    if (cmd == 1) {
        if (mgr->voice_ready_4d4 == 0U || slot->use_primary_addr_1c == 0U) {
            val = 0x3F;
        }
        out[3] = 0xFDU;
        out[4] = 1U;
        out[5] = voice_b1;
        out[6] = voice_b2;
        out[7] = (u8)ch;
        out[8] = (u8)val;
        out[9] = 0U;
    } else if (cmd < 2) {
        if (cmd == 0) {
            out[3] = 0xFDU;
            out[4] = 0U;
            out[5] = voice_b1;
            out[6] = voice_b2;
            out[7] = (u8)ch;
            out[8] = (u8)val;
            out[9] = 0U;
        }
    } else if (cmd == 2) {
        s32 fine = ((val >> 7) + 0x40) & 0x7F;
        s32 coarse = val & 0x7F;

        out[3] = 0xFDU;
        out[4] = (u8)cmd;
        out[5] = voice_b1;
        out[6] = voice_b2;
        out[7] = (u8)ch;
        out[8] = (u8)coarse;
        out[9] = (u8)fine;
    }

    cmd_buf[0] = pos + 10U;
    return 0;
}

s32 EgUtil_LoadSoundBankMem(s32 aux_slot, s32 bank_slot, const u8 *src_buf, s32 size) {
    EgUtilW10SoundMgr *mgr = g_egutil_slot_table;
    EgUtilW10AuxSlot *aux;
    EgUtilW10SoundSlot *slot;
    s32 free_idx = -1;
    s32 idx;
    u32 aligned_size;
    u32 iop_addr;
    u32 bank_addr;

    for (idx = 0; idx < (s32)EGUTIL_W10_AUX_SLOT_COUNT; idx++) {
        if (mgr->aux_slots[idx].active == 0U) {
            free_idx = idx;
            break;
        }
    }
    if (free_idx < 0) {
        return -2;
    }

    aux = &mgr->aux_slots[free_idx];
    if (aux_slot == -1) {
        aux_slot = free_idx;
    } else if ((u32)aux_slot >= EGUTIL_W10_AUX_SLOT_COUNT) {
        return -1;
    }

    aux->param_c = aux_slot;
    aux->slot_idx = bank_slot;
    slot = &mgr->slots[bank_slot];

    aligned_size = ((u32)size + 15U) & ~15U;
    aux->alloc_size_04 = aligned_size;
    iop_addr = sceSifAllocIopHeap(aligned_size);
    aux->active = iop_addr;
    if (iop_addr == 0U || iop_addr + aux->alloc_size_04 > EGUTIL_W10_IOP_MEM_LIMIT) {
        EgUtil_FreeAuxSoundSlot(free_idx);
        return -1;
    }

    EgUtil_StartSifTransfer(iop_addr, (u32)(uintptr_t)src_buf, aux->alloc_size_04);
    while (EgUtil_StepIopTransfer() == 0) {
    }

    bank_addr = (slot->use_primary_addr_1c != 0U) ? slot->addr_00 : slot->addr_04;
    if (EgUtil_SendSoundRpcCmd(1, 0x1010, aux->param_c, slot->base_addr, bank_addr, (s32)slot->rpc_bank_flag_1b) != 0) {
        EgUtil_FreeAuxSoundSlot(free_idx);
        return -1;
    }
    if (EgUtil_SendSoundRpcCmd(1, 0x2000, aux->param_c, aux->active) != 0) {
        EgUtil_FreeAuxSoundSlot(free_idx);
        return -1;
    }

    FlushCache(0);
    return free_idx;
}

s32 MovieStream_Init(EgUtilW10MovieStream *stream, u32 ring_buf_addr, u32 dma_tags_addr, s32 block_count, u32 stamps_addr, s32 capacity) {
    EgUtilW10SemaParam sema_param = {0};
    s32 i;

    stream->dma_tags_addr = (dma_tags_addr & EGUTIL_W10_EE_PHYS_MASK) | EGUTIL_W10_EE_UNCACHED_BIT;
    stream->ring_byte_cap = block_count << 11;
    stream->dma_active = 1;
    stream->ring_buf_addr = ring_buf_addr;
    stream->block_count = block_count;
    stream->read_idx = 0;
    stream->queued_blocks = 0;
    stream->buffered_bytes = 0;
    stream->total_bytes = 0ULL;
    stream->stamps_addr = stamps_addr;
    stream->capacity = capacity;
    stream->count = 0;
    stream->head = 0;

    for (i = 0; i < capacity; i++) {
        EgUtilW10MovieStamp *stamp = egutil_w10_stamp_at(stamps_addr, i);
        stamp->pts = -1;
        stamp->dts = -1;
        stamp->offset = 0;
        stamp->size = 0;
    }

    sema_param.init_count = 1;
    sema_param.max_count = 1;
    stream->sema_id = CreateSema(&sema_param);

    for (i = 0; i < stream->block_count; i++) {
        Movie_SetDmaTag(
            dma_tags_addr + ((u32)i << 4),
            ring_buf_addr + ((u32)i << 11),
            3,
            0x80
        );
    }

    Movie_SetDmaTag(
        dma_tags_addr + ((u32)i << 4),
        dma_tags_addr & EGUTIL_W10_EE_PHYS_MASK,
        2,
        0
    );

    *EGUTIL_W10_D4_MADR = stream->ring_buf_addr & EGUTIL_W10_EE_PHYS_MASK;
    *EGUTIL_W10_D4_TADR = stream->dma_tags_addr & EGUTIL_W10_EE_PHYS_MASK;
    IpuDma_WriteToIpuChcr(5U);
    return 1;
}

s32 EgUtil_LoadSoundBankFile(s32 aux_slot, s32 bank_slot, const char *path) {
    EgUtilW10SoundMgr *mgr = g_egutil_slot_table;
    EgUtilW10AuxSlot *aux;
    EgUtilW10SoundSlot *slot;
    s32 free_idx = -1;
    s32 idx;
    s32 aligned_size;
    u32 iop_addr;
    u32 bank_addr;

    for (idx = 0; idx < (s32)EGUTIL_W10_AUX_SLOT_COUNT; idx++) {
        if (mgr->aux_slots[idx].active == 0U) {
            free_idx = idx;
            break;
        }
    }
    if (free_idx < 0) {
        return -2;
    }

    aux = &mgr->aux_slots[free_idx];
    if (aux_slot == -1) {
        aux_slot = free_idx;
    } else if ((u32)aux_slot >= EGUTIL_W10_AUX_SLOT_COUNT) {
        return -1;
    }

    aux->param_c = aux_slot;
    aux->slot_idx = bank_slot;
    slot = &mgr->slots[bank_slot];

    aligned_size = EgUtil_GetFileAlignedSize(path);
    if (aligned_size < 0) {
        return -1;
    }
    aux->alloc_size_04 = (u32)aligned_size;
    iop_addr = sceSifAllocIopHeap((u32)aligned_size);
    aux->active = iop_addr;
    if (iop_addr == 0U || iop_addr + aux->alloc_size_04 > EGUTIL_W10_IOP_MEM_LIMIT) {
        return -1;
    }

    if (EgUtil_LoadFileToIopHeap(path, iop_addr) != 0) {
        return -1;
    }

    bank_addr = (slot->use_primary_addr_1c != 0U) ? slot->addr_00 : slot->addr_04;
    if (EgUtil_SendSoundRpcCmd(1, 0x1010, aux->param_c, slot->base_addr, bank_addr, (s32)slot->rpc_bank_flag_1b) != 0) {
        return -1;
    }
    if (EgUtil_SendSoundRpcCmd(1, 0x2000, aux->param_c, aux->active) != 0) {
        return -1;
    }

    FlushCache(0);
    return free_idx;
}

s32 MovieAudio_SendTwoAreas(s32 spu_a0, s32 spu_sz0, s32 spu_a1, s32 spu_sz1, u32 ee_a0, s32 ee_sz0, u32 ee_a1, s32 ee_sz1) {
    s32 spu_total = spu_sz0 + spu_sz1;
    s32 ee_total = ee_sz0 + ee_sz1;
    s32 rem0;

    if (spu_total < ee_total) {
        s32 excess = ee_total - spu_total;
        if (excess < ee_sz1) {
            ee_sz1 -= excess;
            ee_total = ee_sz0 + ee_sz1;
        } else {
            ee_sz0 -= (excess - ee_sz1);
            ee_sz1 = 0;
            ee_total = ee_sz0;
        }
    }

    if (ee_sz0 >= spu_sz0) {
        Movie_SendToIop((u32)spu_a0, ee_a0, spu_sz0);
        Movie_SendToIop((u32)spu_a1, ee_a0 + (u32)spu_sz0, ee_sz0 - spu_sz0);
        Movie_SendToIop((u32)(spu_a1 + ee_sz0 - spu_sz0), ee_a1, ee_sz1);
        return ee_total;
    }

    rem0 = spu_sz0 - ee_sz0;
    if (ee_sz1 >= rem0) {
        Movie_SendToIop((u32)spu_a0, ee_a0, ee_sz0);
        Movie_SendToIop((u32)(spu_a0 + ee_sz0), ee_a1, rem0);
        Movie_SendToIop((u32)spu_a1, ee_a1 + (u32)spu_sz0 - (u32)ee_sz0, ee_sz1 - rem0);
        return ee_total;
    }

    Movie_SendToIop((u32)spu_a0, ee_a0, ee_sz0);
    Movie_SendToIop((u32)(spu_a0 + ee_sz0), ee_a1, ee_sz1);
    return ee_total;
}

void EgUtil_StartMovieAudio(EgUtilW10MovieAudioState *audio_state) {
    s32 spu_buf_size;
    s32 aligned_size;

    SCE__sceSdRemote(1, 0x8010, 0xF80, 0x7FFF);
    SCE__sceSdRemote(1, 0x8010, 0x1080, 0x7FFF);
    SCE__sceSdRemote(1, 0x8010, 0xF81, 0x7FFF);
    SCE__sceSdRemote(1, 0x8010, 0x1081, 0x7FFF);
    SCE__sceSdRemote(1, 0x8010, 0xD81, 0x7FFF);
    SCE__sceSdRemote(1, 0x8010, 0xE81, 0x7FFF);
    SCE__sceSdRemote(1, 0x8010, 0x980, 0x3FFF);
    SCE__sceSdRemote(1, 0x8010, 0xA80, 0x3FFF);
    SCE__sceSdRemote(1, 0x8010, 0x981, 0x3FFF);
    SCE__sceSdRemote(1, 0x8010, 0xA81, 0x3FFF);
    SCE__sceSdRemote(1, 0x8010, 0x800, 0xC0);
    SCE__sceSdRemote(1, 0x8010, 0x801, 0xC);

    spu_buf_size = audio_state->spu_buf_size;
    aligned_size = ((spu_buf_size < 0 ? spu_buf_size + 0x1FF : spu_buf_size) >> 9) << 9;
    SCE__sceSdRemote(1, 0x80E0, 0, 0x10, audio_state->spu_buf_base, aligned_size);
    audio_state->mode = 2;
}

s32 EgUtil_StepMemoryCard(void) {
    s32 cmd = g_egutil_card_state.active_cmd;
    s32 step_res;

    switch (cmd) {
        case 0:
            return 0;
        case 3:
            step_res = EgUtil_McGetInfoStep();
            break;
        case 4:
            step_res = EgUtil_McGetDirStep();
            break;
        case 5:
            step_res = EgUtil_McSaveStep();
            break;
        case 6:
            step_res = EgUtil_McLoadStep();
            break;
        case 7:
            step_res = EgUtil_McWriteStep();
            break;
        case 8:
            step_res = EgUtil_McCopyFileStep();
            break;
        case 9:
            step_res = EgUtil_McFormatStep();
            break;
        case 10:
            step_res = EgUtil_McChdirStep();
            break;
        case 11:
            step_res = EgUtil_McMkdirStep();
            break;
        case 12:
            step_res = EgUtil_McReadRawStep();
            break;
        case 13:
            step_res = EgUtil_McCheckDirStep();
            break;
        default:
            step_res = -1;
            break;
    }

    if (step_res < 0) {
        s32 neg_cmd = -g_egutil_card_state.active_cmd;
        g_egutil_card_state.step = 0;
        g_egutil_card_state.active_cmd = 0;
        return (neg_cmd != 0) ? neg_cmd : -100;
    }
    if (step_res > 0) {
        g_egutil_card_state.step = 0;
        g_egutil_card_state.active_cmd = 0;
        return 0;
    }
    return g_egutil_card_state.active_cmd;
}

void EgUtil_ResumeSoundSlots(void) {
    EgUtilW10SoundMgr *mgr = g_egutil_slot_table;
    EgUtilW10SoundSlot *slot;
    EgUtilW10AuxSlot *aux;
    s32 i;

    if (mgr->sound_enabled_4d6 != 0U) {
        EgUtil_SendSoundRpcCmd(1, 0x50);
        mgr = g_egutil_slot_table;
    }

    mgr->voice_ready_4d4 = 1U;
    EgUtil_SendSoundRpcCmd(1, 0xC0, 1);

    mgr = g_egutil_slot_table;
    slot = &mgr->slots[0];
    for (i = 0; i < (s32)EGUTIL_W10_IOP_SLOT_COUNT; i++) {
        u32 addr00 = slot->addr_00;
        slot->use_primary_addr_1c = 1U;
        if (addr00 != 0U && slot->base_addr != 0U && slot->addr_04 != 0U) {
            EgUtil_SendSoundRpcCmd(1, 0x1010, (s32)slot->slot_id, slot->base_addr, addr00, (s32)slot->rpc_bank_flag_1b);
            slot++;
        }
    }

    mgr = g_egutil_slot_table;
    aux = &mgr->aux_slots[0];
    for (i = 0; i < (s32)EGUTIL_W10_AUX_SLOT_COUNT; i++) {
        if (aux->active != 0U && aux->slot_idx != -1) {
            EgUtilW10SoundSlot *bound_slot = &mgr->slots[aux->slot_idx];
            EgUtil_SendSoundRpcCmd(
                1,
                0x2070,
                aux->param_c,
                bound_slot->base_addr,
                bound_slot->addr_00,
                (s32)bound_slot->rpc_bank_flag_1b,
                1
            );
            aux++;
            mgr = g_egutil_slot_table;
        }
    }

    if (mgr->sound_enabled_4d6 != 0U) {
        EgUtil_SendSoundRpcCmd(1, 0x40);
    }
}

void EgUtil_PauseSoundSlots(void) {
    EgUtilW10SoundMgr *mgr = g_egutil_slot_table;
    EgUtilW10SoundSlot *slot;
    EgUtilW10AuxSlot *aux;
    s32 i;

    if (mgr->sound_enabled_4d6 != 0U) {
        EgUtil_SendSoundRpcCmd(1, 0x50);
        mgr = g_egutil_slot_table;
    }

    mgr->voice_ready_4d4 = 0U;
    EgUtil_SendSoundRpcCmd(1, 0xC0, 0);

    mgr = g_egutil_slot_table;
    slot = &mgr->slots[0];
    for (i = 0; i < (s32)EGUTIL_W10_IOP_SLOT_COUNT; i++) {
        u32 addr00 = slot->addr_00;
        slot->use_primary_addr_1c = 0U;
        if (addr00 != 0U && slot->base_addr != 0U && slot->addr_04 != 0U) {
            EgUtil_SendSoundRpcCmd(1, 0x1010, (s32)slot->slot_id, slot->base_addr, slot->addr_04, (s32)slot->rpc_bank_flag_1b);
            slot++;
        }
    }

    mgr = g_egutil_slot_table;
    aux = &mgr->aux_slots[0];
    for (i = 0; i < (s32)EGUTIL_W10_AUX_SLOT_COUNT; i++) {
        if (aux->active != 0U && aux->slot_idx != -1) {
            EgUtilW10SoundSlot *bound_slot = &mgr->slots[aux->slot_idx];
            EgUtil_SendSoundRpcCmd(
                1,
                0x2070,
                aux->param_c,
                bound_slot->base_addr,
                bound_slot->addr_04,
                (s32)bound_slot->rpc_bank_flag_1b,
                0
            );
            aux++;
            mgr = g_egutil_slot_table;
        }
    }

    if (mgr->sound_enabled_4d6 != 0U) {
        EgUtil_SendSoundRpcCmd(1, 0x40);
    }
}

void EgUtil_StopMovieAudio(EgUtilW10MovieAudioState *audio_state) {
    SCE__sceSdRemote(1, 0x8010, 0xF80, 0);
    SCE__sceSdRemote(1, 0x8010, 0x1080, 0);
    SCE__sceSdRemote(1, 0x8010, 0xF81, 0);
    SCE__sceSdRemote(1, 0x8010, 0x1081, 0);
    SCE__sceSdRemote(1, 0x8010, 0xD81, 0);
    SCE__sceSdRemote(1, 0x8010, 0xE81, 0);
    SCE__sceSdRemote(1, 0x8010, 0x980, 0);
    SCE__sceSdRemote(1, 0x8010, 0xA80, 0);
    SCE__sceSdRemote(1, 0x8010, 0x981, 0);
    SCE__sceSdRemote(1, 0x8010, 0xA81, 0);
    SCE__sceSdRemote(1, 0x80E0, 0, 2, 0, 0);
    SCE__sceSdRemote(1, 0x80E0, 1, 2, 0, 0);

    audio_state->spu_write_pos = 0;
    audio_state->mode = 0;
    audio_state->header_pos = 0U;
    audio_state->write_pos = 0;
    audio_state->buffered_bytes = 0;
    audio_state->read_pos = 0U;
    audio_state->spu_total_sent = 0;
}

void MovieDisplay_Clear(EgUtilW10MovieDisplay *disp, s32 color) {
    u32 pkt_phys = egutil_w10_movie_clear_pkt_phys();
    EgUtilW10GsRect rect;
    s32 disp_h = disp->disp_h;
    s32 h_blocks = ((disp_h + 15 < 0) ? (disp_h + 30) : (disp_h + 15)) >> 4;
    u32 pkt;

    rect.x0 = 0;
    rect.y0 = 0;
    rect.x1 = disp->disp_w << 4;
    rect.y1 = h_blocks << 9;

    pkt = GsPacket_AddGifTag(pkt_phys | EGUTIL_W10_EE_UNCACHED_BIT, 0xEU, 1, 0, 0, 0, 1, 6);
    pkt = GsPacket_AddScissor(pkt, 0, disp->disp_w, 0, disp->disp_h << 1);
    pkt = GsPacket_AddColorSprite(pkt, &rect, (u32)color);
    GsPacket_AddScissor(pkt, 0, disp->disp_w - 1, 0, disp->disp_h - 1);

    *EGUTIL_W10_GIF_D2_MADR = pkt_phys;
    *EGUTIL_W10_GIF_D2_QWC = 7U;
    *EGUTIL_W10_GIF_D2_CHCR = 0x101U;
    sceGsSyncPath(0, 0);
}

s32 EgUtil_MovieVblankHandler(s32 cause) {
    u32 frame_addr;
    EgUtilW10MovieRingFrame *frame;
    s32 field_odd;

    (void)cause;

    field_odd = (s32)((*EGUTIL_W10_GS_CSR >> 13) & 1ULL);
    g_egutil_movie_disp_zero_3 = field_odd;
    if (g_egutil_movie_disp_zero_0 == 0) {
        return 0;
    }

    g_egutil_movie_disp_zero_1 += 1;
    g_egutil_movie_disp_zero_4 = sceGsSyncPath(1, 0);
    if (g_egutil_movie_disp_zero_4 != 0) {
        return 0;
    }

    frame_addr = MovieOut_GetReadSlot(&g_egutil_movie_ring_state);
    if (frame_addr == 0U) {
        g_egutil_w10_movie_drop_count += 1;
        return 0;
    }

    frame = egutil_w10_ring_frame_at(frame_addr);
    if (g_egutil_movie_disp_zero_3 == 0 && frame->state == 2) {
        MovieDisplay_PutFieldEnv(&g_egutil_movie_display, 0);
        EgUtil_StartGifDma(frame_addr + EGUTIL_W10_MOVIE_FIELD_OFFSET);
        frame->state = 1;
    } else if (g_egutil_movie_disp_zero_3 != 0) {
        s32 prev_state = frame->state;
        if (prev_state != 1) {
            return 0;
        }
        MovieDisplay_PutFieldEnv(&g_egutil_movie_display, 1);
        EgUtil_StartGifDma(frame_addr + 0x40U);
        frame->state = 0;
        g_egutil_movie_disp_zero_2 = prev_state;
    }

    return 0;
}

s32 Movie_VideoCallback(void *mpeg, EgUtilW10MpegCbData *cb_data, EgUtilW10RingBuffer *read_buf) {
    u32 dst_a_raw;
    s32 cap_a;
    u32 dst_b_raw;
    s32 cap_b;
    u32 avail;
    u32 len0;
    u32 len1;
    s32 copied;

    (void)mpeg;

    avail = (u32)((read_buf->buffer + (u32)read_buf->capacity) - cb_data->data);
    len0 = (u32)cb_data->len;
    if (len0 >= avail) {
        len0 = avail;
    }
    len1 = (u32)cb_data->len - len0;

    MovieVideo_BeginPut(&g_egutil_movie_video_state, &dst_a_raw, &cap_a, &dst_b_raw, &cap_b);
    copied = EgUtil_CopyVideoRingBuffers(
        egutil_w10_uncached_u8_ptr(dst_a_raw),
        cap_a,
        egutil_w10_uncached_u8_ptr(dst_b_raw),
        cap_b,
        cb_data->data,
        (s32)len0,
        read_buf->buffer,
        (s32)len1
    );

    if (copied > 0) {
        if (MovieVideo_PutStamp(&g_egutil_movie_video_state, cb_data->pts, cb_data->dts, dst_a_raw, copied) == 0) {
            Movie_DebugPrint(g_egutil_w10_pts_overflow_msg);
        }
    }

    MovieVideo_EndPut(&g_egutil_movie_video_state, copied);
    return (copied > 0) ? 1 : 0;
}

s32 MovieVideo_Init(EgUtilW10MovieVideoState *video_state, u32 video_buf, s32 video_size, u32 ring_a, u32 ring_b, s32 ring_count, u32 work_buf, s32 work_size) {
    sceMpegCreate(video_state, video_buf, video_size);
    sceMpegAddCallback(video_state, 0, Movie_OnMpegDefaultCb, 0);
    sceMpegAddCallback(video_state, 1, Movie_OnMpegNoData, 0);
    sceMpegAddCallback(video_state, 2, Movie_OnMpegDmaStop, 0);
    sceMpegAddCallback(video_state, 3, Movie_OnMpegDmaRestart, 0);
    sceMpegAddCallback(video_state, 4, Movie_OnMpegAudioSync, 0);
    sceMpegAddCallback(video_state, 5, Movie_OnMpegTimeStamp, 0);
    MovieVideo_ResetStatus(video_state);
    MovieStream_Init(&video_state->stream, ring_a, ring_b, ring_count, work_buf, work_size);
    return 1;
}

s32 EgUtil_RegisterAuxSoundSlot(s32 aux_slot, s32 bank_slot, u32 iop_addr, u32 size) {
    EgUtilW10SoundMgr *mgr = g_egutil_slot_table;
    EgUtilW10AuxSlot *aux;
    EgUtilW10SoundSlot *slot;
    s32 free_idx = -1;
    s32 idx;
    u32 bank_addr;

    for (idx = 0; idx < (s32)EGUTIL_W10_AUX_SLOT_COUNT; idx++) {
        if (mgr->aux_slots[idx].active == 0U) {
            free_idx = idx;
            break;
        }
    }
    if (free_idx < 0) {
        return -2;
    }

    aux = &mgr->aux_slots[free_idx];
    if (aux_slot == -1) {
        aux_slot = free_idx;
    } else if ((u32)aux_slot >= EGUTIL_W10_AUX_SLOT_COUNT) {
        return -1;
    }

    aux->param_c = aux_slot;
    aux->alloc_size_04 = size;
    aux->slot_idx = bank_slot;
    aux->active = iop_addr;
    if (iop_addr == 0U) {
        return -1;
    }

    slot = &mgr->slots[bank_slot];
    bank_addr = (slot->use_primary_addr_1c != 0U) ? slot->addr_00 : slot->addr_04;
    if (EgUtil_SendSoundRpcCmd(1, 0x1010, aux->param_c, slot->base_addr, bank_addr, (s32)slot->rpc_bank_flag_1b) != 0) {
        return -1;
    }
    if (EgUtil_SendSoundRpcCmd(1, 0x2000, aux->param_c, aux->active) != 0) {
        return -1;
    }

    FlushCache(0);
    return free_idx;
}

s32 EgUtil_ActivateSoundSlot(s32 slot_index) {
    EgUtilW10SoundMgr *mgr = g_egutil_slot_table;
    EgUtilW10SoundSlot *slot = &mgr->slots[slot_index];
    EgUtilW10AuxSlot *aux = &mgr->aux_slots[0];
    s32 result = 0;
    s32 i;

    slot->use_primary_addr_1c = 1U;
    if (mgr->sound_enabled_4d6 != 0U) {
        EgUtil_SendSoundRpcCmd(1, 0x50);
    }

    if (EgUtil_SendSoundRpcCmd(1, 0x1010, (s32)slot->slot_id, slot->base_addr, slot->addr_00, (s32)slot->rpc_bank_flag_1b) != 0) {
        result = -1;
    }

    for (i = 0; i < (s32)EGUTIL_W10_AUX_SLOT_COUNT; i++) {
        if (aux->slot_idx != slot_index) {
            aux++;
            continue;
        }
        if (EgUtil_SendSoundRpcCmd(1, 0x2070, aux->param_c, slot->base_addr, slot->addr_00, (s32)slot->rpc_bank_flag_1b, 1) != 0) {
            result = -1;
            break;
        }
        aux++;
    }

    mgr = g_egutil_slot_table;
    if (mgr->sound_enabled_4d6 != 0U) {
        EgUtil_SendSoundRpcCmd(1, 0x40);
    }
    return result;
}

s32 EgUtil_DeactivateSoundSlot(s32 slot_index) {
    EgUtilW10SoundMgr *mgr = g_egutil_slot_table;
    EgUtilW10SoundSlot *slot = &mgr->slots[slot_index];
    EgUtilW10AuxSlot *aux = &mgr->aux_slots[0];
    s32 result = 0;
    s32 i;

    slot->use_primary_addr_1c = 0U;
    if (mgr->sound_enabled_4d6 != 0U) {
        EgUtil_SendSoundRpcCmd(1, 0x50);
    }

    if (EgUtil_SendSoundRpcCmd(1, 0x1010, (s32)slot->slot_id, slot->base_addr, slot->addr_04, (s32)slot->rpc_bank_flag_1b) != 0) {
        result = -1;
    }

    for (i = 0; i < (s32)EGUTIL_W10_AUX_SLOT_COUNT; i++) {
        if (aux->slot_idx != slot_index) {
            aux++;
            continue;
        }
        if (EgUtil_SendSoundRpcCmd(1, 0x2070, aux->param_c, slot->base_addr, slot->addr_04, (s32)slot->rpc_bank_flag_1b, 0) != 0) {
            result = -1;
            break;
        }
        aux++;
    }

    mgr = g_egutil_slot_table;
    if (mgr->sound_enabled_4d6 != 0U) {
        EgUtil_SendSoundRpcCmd(1, 0x40);
    }
    return result;
}

s32 MovieStream_StopDma(EgUtilW10MovieStream *stream) {
    WaitSema(stream->sema_id);
    stream->dma_active = 0;
    IpuDma_WriteToIpuChcr(5U);

    stream->ipu_madr = *EGUTIL_W10_D4_MADR;
    stream->ipu_tadr = *EGUTIL_W10_D4_TADR;
    stream->ipu_qwc = *EGUTIL_W10_D4_QWC;
    stream->ipu_chcr = *EGUTIL_W10_D4_CHCR;

    while ((*EGUTIL_W10_IPU_CTRL & 0xF0U) != 0U) {
    }

    IpuDma_WriteFromIpuChcr(0U);

    stream->ipu_from_madr = *EGUTIL_W10_D3_MADR;
    stream->ipu_from_qwc = *EGUTIL_W10_D3_QWC;
    stream->ipu_from_chcr = *EGUTIL_W10_D3_CHCR;
    stream->ipu_bp_saved = *EGUTIL_W10_IPU_BP;
    stream->ipu_ctrl_val = *EGUTIL_W10_IPU_CTRL;

    SignalSema(stream->sema_id);
    return 1;
}

s32 EgUtil_ResetMovieStream(EgUtilW10MovieStream *stream) {
    s32 i;

    stream->dma_active = 1;
    stream->read_idx = 0;
    stream->queued_blocks = 0;
    stream->buffered_bytes = 0;
    stream->total_bytes = 0ULL;
    stream->ipu_madr = 0U;
    stream->ipu_tadr = 0U;
    stream->ipu_qwc = 0U;
    stream->ipu_chcr = 0U;

    for (i = 0; i < stream->block_count; i++) {
        Movie_SetDmaTag(
            stream->dma_tags_addr + ((u32)i << 4),
            stream->ring_buf_addr + ((u32)i << 11),
            3,
            0x80
        );
    }

    Movie_SetDmaTag(
        stream->dma_tags_addr + ((u32)i << 4),
        stream->dma_tags_addr & EGUTIL_W10_EE_PHYS_MASK,
        2,
        0
    );

    *EGUTIL_W10_D4_MADR = stream->ring_buf_addr & EGUTIL_W10_EE_PHYS_MASK;
    *EGUTIL_W10_D4_TADR = stream->dma_tags_addr & EGUTIL_W10_EE_PHYS_MASK;
    IpuDma_WriteToIpuChcr(5U);
    return 1;
}
