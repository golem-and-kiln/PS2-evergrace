#include "common.h"
#include "util/sound_bank_load.h"

static u32 egutil_w9_align16_u32(u32 value) {
    while ((value & 0xFU) != 0U) {
        value += 1U;
    }
    return value;
}

static s32 egutil_w9_align16_s32(s32 value) {
    while ((value & 0xF) != 0) {
        value += 1;
    }
    return value;
}

static s32 egutil_w9_find_free_sound_slot(EgUtilW9SoundSlot **out_slot) {
    EgUtilW9SoundSlot *slot = &g_egutil_slot_table->slots[0];
    s32 idx = 0;

    while (slot->addr_00 != 0U) {
        idx += 1;
        if (idx >= (s32)EGUTIL_W9_IOP_SLOT_COUNT) {
            return -1;
        }
        slot += 1;
    }
    *out_slot = slot;
    return idx;
}

static s32 egutil_w9_mc_read_probe_step(s32 port, s32 slot) {
    s32 ret;
    s32 err;

    ret = EgUtil_McProbeInfoStep(
        port,
        slot,
        &g_egutil_card_state.card_type[port][slot],
        &g_egutil_card_state.card_free[port][slot],
        &g_egutil_card_state.card_format[port][slot],
        g_egutil_card_state.progress
    );
    g_egutil_card_state.progress = ret;
    if (ret > 0) {
        return 0;
    }

    err = MemCard_MapSyncStatus(ret);
    g_egutil_card_state.error_code = err;
    if (err != 0) {
        g_egutil_card_state.active_cmd = EGUTIL_W9_MC_CMD_NONE;
        return -10;
    }

    if (g_egutil_card_state.card_type[port][slot] != 2) {
        g_egutil_card_state.step = EGUTIL_W9_MC_STEP_ABORT;
        return 0;
    }

    g_egutil_card_state.step += 1;
    return 0;
}

s32 EgUtil_McReadRawStep(void) {
    s32 step = g_egutil_card_state.step;
    s32 port = g_egutil_card_state.port;
    s32 slot = g_egutil_card_state.slot;
    s32 sync_res;
    s32 ret;

    if ((u32)step >= 0x67U) {
        return 0;
    }

    switch (step) {
    case 0:
        g_egutil_w8_mc_fd = 0;
        g_egutil_card_state.retry_count = 0;
        g_egutil_w9_mc_read_offset = 0;
        g_egutil_card_state.step += 1;
        return egutil_w9_mc_read_probe_step(port, slot);

    case 1:
        return egutil_w9_mc_read_probe_step(port, slot);

    case 2:
        if (SCE__sceMcOpen(port, slot, g_egutil_card_state.path, 1) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.step = EGUTIL_W9_MC_STEP_ABORT;
            return 0;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 3:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count != 2) {
                g_egutil_card_state.retry_count += 1;
                g_egutil_card_state.step -= 1;
                return 0;
            }
            MemCard_SetErrorState(sync_res);
            if (g_egutil_card_state.error_code == EGUTIL_W9_MC_STATUS_IO_ERR) {
                g_egutil_card_state.error_code = EGUTIL_W9_MC_STATUS_LOAD_ERR;
            }
            g_egutil_card_state.step = EGUTIL_W9_MC_STEP_ABORT;
            g_egutil_card_state.active_cmd = EGUTIL_W9_MC_CMD_NONE;
            g_egutil_card_state.progress = -1;
            return sync_res;
        }
        g_egutil_w8_mc_fd = sync_res;
        g_egutil_card_state.step += 1;
        return 0;

    case 4:
        memset(g_egutil_w8_mc_work_buf, 0, 0x400U);
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 5:
        if (SCE__sceMcRead(g_egutil_w8_mc_fd, g_egutil_w8_mc_work_buf, 0x400) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.step = EGUTIL_W9_MC_STEP_ABORT;
            return 0;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 6:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count != 2) {
                g_egutil_card_state.retry_count += 1;
                g_egutil_card_state.step -= 1;
                return 0;
            }
            g_egutil_card_state.progress = sync_res;
            g_egutil_card_state.step = EGUTIL_W9_MC_STEP_ABORT;
            return 0;
        }
        g_egutil_card_state.retry_count = 0;
        if ((u32)g_egutil_card_state.data_size < (u32)(g_egutil_w9_mc_read_offset + sync_res)) {
            s32 copy_len = g_egutil_card_state.data_size - g_egutil_w9_mc_read_offset;
            memcpy(&g_egutil_card_state.dst_buf[g_egutil_w9_mc_read_offset], g_egutil_w8_mc_work_buf, (u32)copy_len);
            g_egutil_card_state.step -= 1;
            return 0;
        }
        memcpy(&g_egutil_card_state.dst_buf[g_egutil_w9_mc_read_offset], g_egutil_w8_mc_work_buf, (u32)sync_res);
        g_egutil_card_state.step += 1;
        g_egutil_w9_mc_read_offset += sync_res;
        return 0;

    case 7:
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 8:
        if (SCE__sceMcClose(g_egutil_w8_mc_fd) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.active_cmd = EGUTIL_W9_MC_CMD_NONE;
            g_egutil_card_state.error_code = EGUTIL_W9_MC_STATUS_LOAD_ERR;
            return -1;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 9:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W9_MC_CMD_NONE;
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2) {
                g_egutil_card_state.error_code = EGUTIL_W9_MC_STATUS_LOAD_ERR;
                return sync_res;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        g_egutil_card_state.error_code = EGUTIL_W9_MC_STATUS_LOAD_OK;
        return 1;

    case 100:
        if (g_egutil_w8_mc_fd < 0) {
            g_egutil_card_state.error_code = EGUTIL_W9_MC_STATUS_LOAD_ERR;
            g_egutil_card_state.active_cmd = EGUTIL_W9_MC_CMD_NONE;
            return g_egutil_card_state.progress;
        }
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 101:
        ret = SCE__sceMcClose(g_egutil_w8_mc_fd);
        if (ret == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.active_cmd = EGUTIL_W9_MC_CMD_NONE;
            g_egutil_card_state.error_code = EGUTIL_W9_MC_STATUS_LOAD_ERR;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 102:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        g_egutil_card_state.error_code = EGUTIL_W9_MC_STATUS_LOAD_ERR;
        g_egutil_card_state.active_cmd = EGUTIL_W9_MC_CMD_NONE;
        return -100;

    default:
        return 0;
    }
}

s32 EgUtil_LoadSoundBankDirect(s32 slot_index, u32 addr_a, u32 size_a, u32 addr_b, s32 size_b, s8 flag) {
    EgUtilW9SoundSlot *slot;
    s32 found_slot;
    u32 aligned_a;
    s32 aligned_b;
    u32 chunk_cap;
    u32 iop_tmp;
    u32 spu_cursor;
    u32 ee_cursor;
    s32 rem_b;
    u32 bank_addr;

    found_slot = egutil_w9_find_free_sound_slot(&slot);
    if (found_slot < 0) {
        return -2;
    }

    if (slot_index == -1) {
        slot->slot_id = (s16)found_slot;
    } else if ((u32)slot_index < 0x11U) {
        slot->slot_id = (s16)slot_index;
    } else {
        return -1;
    }

    slot->rpc_bank_flag_1b = flag;
    aligned_a = egutil_w9_align16_u32(size_a);
    slot->size_10 = aligned_a;
    slot->addr_00 = sceSifAllocIopHeap(aligned_a);
    slot->addr_04 = sceSifAllocIopHeap(slot->size_10);
    if (slot->addr_00 == 0U || slot->addr_04 == 0U ||
        EGUTIL_W9_IOP_MEM_LIMIT < slot->addr_00 + slot->size_10 ||
        EGUTIL_W9_IOP_MEM_LIMIT < slot->addr_04 + slot->size_10) {
        EgUtil_FreeSoundSlot((u32)found_slot);
        return -1;
    }

    EgUtil_StartSifTransfer(slot->addr_00, addr_a, slot->size_10);
    while (EgUtil_StepIopTransfer() == 0) {
    }

    EgUtil_SendSoundRpcCmd(1, 0x1070, slot->addr_04, slot->addr_00, slot->size_10);

    if ((size_b & 0xF) != 0) {
        size_b = egutil_w9_align16_s32(size_b);
    }
    aligned_b = size_b;
    slot->size_14 = (u32)aligned_b;

    if (slot->base_addr == 0U) {
        slot->base_addr = g_egutil_slot_table->iop_heap_top;
    }
    if (slot->base_addr >= g_egutil_slot_table->iop_heap_top) {
        g_egutil_slot_table->iop_heap_top = slot->base_addr + slot->size_14;
    }

    spu_cursor = slot->base_addr;
    if ((s32)(EGUTIL_W9_IOP_SPU_LIMIT - spu_cursor) < aligned_b) {
        EgUtil_FreeSoundSlot((u32)found_slot);
        return -1;
    }

    chunk_cap = 0x100000U >> 1;
    iop_tmp = sceSifAllocIopHeap(chunk_cap);
    while (iop_tmp == 0U) {
        chunk_cap >>= 1;
        iop_tmp = sceSifAllocIopHeap(chunk_cap);
    }

    ee_cursor = addr_b;
    rem_b = aligned_b;
    if (size_b > 0) {
        while (rem_b > 0) {
            s32 dma_id;
            s32 sent;

            if (chunk_cap < (u32)rem_b) {
                g_egutil_sif_dma_entry.size = chunk_cap;
            } else {
                g_egutil_sif_dma_entry.size = (u32)rem_b;
            }
            g_egutil_sif_dma_entry.data = ee_cursor;
            g_egutil_sif_dma_entry.addr = iop_tmp;
            g_egutil_sif_dma_entry.attr = 0U;

            EgUtil_SendSoundRpcCmd(1, 0x80, (s32)slot->reserved_1a, 1);
            dma_id = sceSifSetDma(&g_egutil_sif_dma_entry, 1);
            if (dma_id == 0) {
                sceSifFreeIopHeap(iop_tmp);
                EgUtil_FreeSoundSlot((u32)found_slot);
                return -1;
            }
            while (sceSifDmaStat(dma_id) >= 0) {
            }

            sent = EgUtil_SendSoundRpcCmd(1, 0x90, (s32)slot->reserved_1a, 0, iop_tmp, spu_cursor, g_egutil_sif_dma_entry.size);
            rem_b -= sent;
            if (sent != (s32)g_egutil_sif_dma_entry.size) {
                sceSifFreeIopHeap(iop_tmp);
                EgUtil_FreeSoundSlot((u32)found_slot);
                return -1;
            }
            ee_cursor += (u32)sent;
            spu_cursor += (u32)sent;
        }
    }

    EgUtil_SendSoundRpcCmd(1, 0x80, (s32)slot->reserved_1a, 1);
    sceSifFreeIopHeap(iop_tmp);

    bank_addr = (slot->use_primary_addr_1c != 0U) ? slot->addr_00 : slot->addr_04;
    if (EgUtil_SendSoundRpcCmd(1, 0x1010, (s32)slot->slot_id, slot->base_addr, bank_addr, (s32)slot->rpc_bank_flag_1b) != 0) {
        EgUtil_FreeSoundSlot((u32)found_slot);
        return -1;
    }

    FlushCache(0);
    return found_slot;
}

s32 MovieStream_RestartDma(EgUtilW9MovieStream *stream) {
    u32 saved_bp = stream->ipu_bp_saved;
    u32 fb = saved_bp & 0x7FU;
    u32 fifo_qw = ((saved_bp >> 16) & 0x3U) + ((saved_bp >> 8) & 0xFU);
    u32 new_madr = stream->ipu_madr - (fifo_qw << 4);
    u32 new_qwc = stream->ipu_qwc + fifo_qw;
    u32 new_chcr = stream->ipu_chcr | EGUTIL_W9_DMAC_CHCR_START;
    u32 new_tadr = stream->ipu_tadr;
    u32 ring_base;

    WaitSema(stream->sema_id);

    ring_base = stream->ring_buf_addr;
    if (new_madr < ring_base) {
        s32 block_count = stream->block_count;
        u32 ring_bytes = (u32)block_count << 11;
        u32 saved_madr = stream->ipu_madr;
        u32 tag_id;
        s32 rem;

        new_qwc = (ring_base - new_madr) >> 4;
        new_tadr = stream->dma_tags_addr & EGUTIL_W9_DMAC_ADDR_MASK;
        new_madr += ring_bytes;

        if (saved_madr == ring_base || saved_madr == ring_base + ring_bytes) {
            tag_id = 0U;
        } else {
            tag_id = 3U;
        }
        new_chcr = (stream->ipu_chcr & EGUTIL_W9_DMAC_ADDR_MASK) | (tag_id << 28) | EGUTIL_W9_DMAC_CHCR_START;

        rem = (block_count - stream->read_idx) % block_count;
        if (rem < 0 || rem >= stream->queued_blocks) {
            stream->read_idx = block_count - 1;
            stream->queued_blocks += 1;
        }
    } else {
        s32 blk_saved = MovieStream_GetBlockIndex(stream, stream->ipu_madr);
        s32 blk_new = MovieStream_GetBlockIndex(stream, new_madr);

        if (blk_saved != blk_new) {
            s32 block_count = stream->block_count;
            s32 read_idx = stream->read_idx;
            s32 queued = stream->queued_blocks;
            u32 ring_bytes = (u32)block_count << 11;
            u32 rem_end_off = (stream->ipu_madr - ring_base) % ring_bytes;
            s32 mod_q = (read_idx + queued) % block_count;
            s32 mod_end = (blk_new + block_count - read_idx) % block_count;
            u32 tag_id;

            new_qwc = ((ring_base + ((u32)blk_saved << 11)) - new_madr) >> 4;
            new_tadr = (stream->dma_tags_addr + ((u32)blk_saved << 4)) & EGUTIL_W9_DMAC_ADDR_MASK;
            tag_id = ((ring_base + rem_end_off) == (ring_base + ((u32)mod_end << 11))) ? 0U : 3U;
            new_chcr = (stream->ipu_chcr & EGUTIL_W9_DMAC_ADDR_MASK) | (tag_id << 28) | EGUTIL_W9_DMAC_CHCR_START;

            if (mod_q < 0 || mod_q >= queued) {
                stream->read_idx = blk_new;
                stream->queued_blocks = queued + 1;
            }
        }
    }

    if (stream->ipu_from_madr != 0U && stream->ipu_from_qwc != 0U) {
        *EGUTIL_W9_D3_MADR = stream->ipu_from_madr;
        *EGUTIL_W9_D3_QWC = stream->ipu_from_qwc;
        IpuDma_WriteFromIpuChcr(stream->ipu_from_chcr | EGUTIL_W9_DMAC_CHCR_START);
    }

    if (stream->queued_blocks != 0) {
        while ((s32)(*EGUTIL_W9_IPU_CTRL) < 0) {
        }
        *EGUTIL_W9_IPU_CMD = fb;
        while ((s32)(*EGUTIL_W9_IPU_CTRL) < 0) {
        }
    }

    *EGUTIL_W9_D4_MADR = new_madr;
    *EGUTIL_W9_D4_TADR = new_tadr;
    *EGUTIL_W9_D4_QWC = new_qwc;

    if (stream->queued_blocks != 0) {
        IpuDma_WriteToIpuChcr(new_chcr);
    }

    *EGUTIL_W9_IPU_CTRL = stream->ipu_ctrl_val;
    stream->dma_active = 1;
    SignalSema(stream->sema_id);
    return 1;
}

s32 EgUtil_CompactSoundHeap(void) {
    EgUtilW9SoundSlot *ptrs[EGUTIL_W9_IOP_SLOT_COUNT];
    u32 spu_cursor;
    s32 gap;
    s32 i;

    for (i = (s32)EGUTIL_W9_IOP_SLOT_COUNT - 1; i >= 0; i -= 1) {
        ptrs[i] = &g_egutil_slot_table->slots[i];
    }

    gap = 8;
    while (gap > 0) {
        s32 start;

        for (start = 0; start < gap; start += 1) {
            s32 pos;

            for (pos = start + gap; pos < (s32)EGUTIL_W9_IOP_SLOT_COUNT; pos += gap) {
                s32 scan = pos - gap;

                while (scan >= start) {
                    EgUtilW9SoundSlot *left = ptrs[scan];
                    EgUtilW9SoundSlot *right = ptrs[scan + gap];

                    if (right->base_addr >= left->base_addr) {
                        break;
                    }
                    ptrs[scan] = right;
                    ptrs[scan + gap] = left;
                    scan -= gap;
                }
            }
        }
        gap /= 2;
    }

    spu_cursor = g_egutil_slot_table->spu_heap_base;
    for (i = 0; i < (s32)EGUTIL_W9_IOP_SLOT_COUNT; i += 1) {
        EgUtilW9SoundSlot *slot = ptrs[i];

        if (slot->addr_08 != 0U && slot->base_addr != 0U) {
            if (spu_cursor < slot->base_addr) {
                s32 sent;
                u32 bank_addr;

                slot->base_addr = spu_cursor;
                EgUtil_SendSoundRpcCmd(1, 0x80, (s32)slot->reserved_1a, 1);
                sent = EgUtil_SendSoundRpcCmd(1, 0x90, (s32)slot->reserved_1a, 0, slot->addr_08, slot->base_addr, slot->size_14);
                if (sent != (s32)slot->size_14) {
                    return -1;
                }
                spu_cursor += (u32)sent;
                EgUtil_SendSoundRpcCmd(1, 0x80, (s32)slot->reserved_1a, 1);
                bank_addr = (slot->use_primary_addr_1c != 0U) ? slot->addr_00 : slot->addr_04;
                if (EgUtil_SendSoundRpcCmd(1, 0x1010, (s32)slot->slot_id, slot->base_addr, bank_addr, (s32)slot->rpc_bank_flag_1b) != 0) {
                    return -1;
                }
            } else {
                spu_cursor = slot->base_addr + slot->size_14;
            }
        }
    }

    g_egutil_slot_table->iop_heap_top = spu_cursor;

    for (i = 0; i < (s32)EGUTIL_W9_AUX_SLOT_COUNT; i += 1) {
        EgUtilW9AuxSlot *aux = &g_egutil_slot_table->aux_slots[i];

        if (aux->active != 0U && aux->slot_idx != -1) {
            EgUtilW9SoundSlot *slot = &g_egutil_slot_table->slots[aux->slot_idx];
            u32 bank_addr = (slot->use_primary_addr_1c != 0U) ? slot->addr_00 : slot->addr_04;

            if (EgUtil_SendSoundRpcCmd(1, 0x1010, aux->param_c, slot->base_addr, bank_addr, (s32)slot->rpc_bank_flag_1b) != 0) {
                return -1;
            }
        }
    }

    FlushCache(0);
    return 0;
}

s32 EgUtil_LoadSoundBankFromFile(s32 slot_index, const char *path_a, const char *path_b, s8 flag) {
    EgUtilW9SoundSlot *slot;
    s32 found_slot;
    s32 size_a;
    s32 size_b;
    u32 bank_addr;

    found_slot = egutil_w9_find_free_sound_slot(&slot);
    if (found_slot < 0) {
        return -2;
    }

    slot->rpc_bank_flag_1b = flag;
    if (slot_index == -1) {
        slot_index = found_slot;
    }
    slot->slot_id = (s16)slot_index;

    size_a = EgUtil_GetFileAlignedSize(path_a);
    if (size_a < 0) {
        return -1;
    }

    slot->size_10 = (u32)size_a;
    slot->addr_00 = sceSifAllocIopHeap((u32)size_a);
    slot->addr_04 = sceSifAllocIopHeap((u32)size_a);
    if (slot->addr_00 == 0U || slot->addr_04 == 0U ||
        EGUTIL_W9_IOP_MEM_LIMIT < slot->addr_00 + slot->size_10 ||
        EGUTIL_W9_IOP_MEM_LIMIT < slot->addr_04 + slot->size_10) {
        EgUtil_FreeSoundSlot((u32)found_slot);
        return -1;
    }

    if (EgUtil_LoadFileToIopHeap(path_a, slot->addr_00) != 0) {
        return -1;
    }

    EgUtil_SendSoundRpcCmd(1, 0x1070, slot->addr_04, slot->addr_00, (u32)size_a);

    if (path_b == NULL) {
        return found_slot;
    }

    size_b = EgUtil_GetFileAlignedSize(path_b);
    if (size_b < 0) {
        EgUtil_FreeSoundSlot((u32)found_slot);
        return -1;
    }

    slot->size_14 = (u32)size_b;
    if (slot->base_addr == 0U) {
        slot->base_addr = g_egutil_slot_table->iop_heap_top;
    }
    if (slot->base_addr >= g_egutil_slot_table->iop_heap_top) {
        g_egutil_slot_table->iop_heap_top = slot->base_addr + slot->size_14;
    }

    slot->addr_08 = sceSifAllocIopHeap((u32)size_b);
    if (slot->addr_08 == 0U ||
        EGUTIL_W9_IOP_MEM_LIMIT < slot->addr_08 + slot->size_14 ||
        EgUtil_LoadFileToIopHeap(path_b, slot->addr_08) != 0 ||
        (s32)(EGUTIL_W9_IOP_SPU_LIMIT - slot->base_addr) < (s32)slot->size_14) {
        EgUtil_FreeSoundSlot((u32)found_slot);
        return -1;
    }

    bank_addr = (slot->use_primary_addr_1c != 0U) ? slot->addr_00 : slot->addr_04;
    if (EgUtil_SendSoundRpcCmd(1, 0x1010, (s32)slot->slot_id, slot->base_addr, bank_addr, (s32)slot->rpc_bank_flag_1b) != 0) {
        EgUtil_FreeSoundSlot((u32)found_slot);
        return -1;
    }

    FlushCache(0);
    return found_slot;
}

s32 EgUtil_InitSoundDriver(void) {
    s32 i;
    s32 delay;
    s32 rpc_res;

    do {
        if (SCE__sceSifBindRpc(&g_egutil_w9_snd_rpc_client, 0x1010, 0) < 0) {
            while (1) {
            }
        }
        for (delay = 0x2710; delay != -1; delay -= 1) {
        }
    } while (g_egutil_w9_snd_rpc_client.server == 0U);

    FlushCache(0);
    g_egutil_slot_table = &g_egutil_w9_sound_mgr_buf;

    rpc_res = EgUtil_SendSoundRpcCmd(1, 0x10);
    g_egutil_slot_table->reserved_4d0 = 0x3FFFU;
    g_egutil_slot_table->reserved_4c4 = (u32)rpc_res;

    EgUtil_SendSoundRpcCmd(1, 0x30, 0x3FFF, 0x3FFF);
    g_egutil_slot_table->iop_heap_attr = 0U;

    rpc_res = EgUtil_SendSoundRpcCmd(1, 0xA0);
    g_egutil_slot_table->iop_transfer_buf = (u32)rpc_res;
    g_egutil_slot_table->cmd_buf_addr = (u32)(uintptr_t)g_egutil_w9_iop_xfer_work_buf;
    g_egutil_w9_iop_xfer_work_buf[0] = 0U;
    g_egutil_slot_table->spu_heap_base = EGUTIL_W9_IOP_HEAP_BASE;
    g_egutil_slot_table->stereo_flag_4d4 = 1U;
    g_egutil_slot_table->iop_heap_top = EGUTIL_W9_IOP_HEAP_BASE;
    g_egutil_slot_table->sound_enabled_4d6 = 0U;

    for (i = 0; i < (s32)EGUTIL_W9_IOP_SLOT_COUNT; i += 1) {
        EgUtilW9SoundSlot *slot = &g_egutil_slot_table->slots[i];

        slot->base_addr = 0U;
        slot->addr_08 = 0U;
        slot->addr_04 = 0U;
        slot->addr_00 = 0U;
        slot->rpc_bank_flag_1b = 0;
        slot->slot_id = 0;
        slot->reserved_1a = 0;
        slot->size_14 = 0U;
        slot->use_primary_addr_1c = 1U;
    }

    for (i = 0; i < (s32)EGUTIL_W9_AUX_SLOT_COUNT; i += 1) {
        EgUtilW9AuxSlot *aux = &g_egutil_slot_table->aux_slots[i];

        aux->active = 0U;
        aux->param_c = 0;
        aux->alloc_size_04 = 0U;
    }

    for (i = 0; i < (s32)EGUTIL_W9_VOICE_ENTRY_COUNT; i += 1) {
        g_egutil_slot_table->voice_bytes[i][3] = 0xFFU;
        g_egutil_slot_table->voice_bytes[i][2] = 0xFFU;
        g_egutil_slot_table->voice_bytes[i][1] = 0xFFU;
        g_egutil_slot_table->voice_bytes[i][0] = 0xFFU;
    }

    for (i = 0; i < (s32)EGUTIL_W9_STREAM_SLOT_COUNT; i += 1) {
        EgUtilW9StreamSlot *stream_slot = &g_egutil_slot_table->stream_slots[i];

        stream_slot->state = -1;
        stream_slot->bank_right_16 = 0U;
        stream_slot->bank_left_14 = 0U;
        stream_slot->loop_mode_10 = 0U;
        stream_slot->rate_mode_0c = 0U;
        stream_slot->vol_right_0a = 0U;
        stream_slot->vol_left_08 = 0U;
        stream_slot->channel_flags_04 = 0U;
    }

    g_egutil_sif_xfer_ctrl.active = 0;
    FlushCache(0);
    return 0;
}

s32 MovieStream_AddDma(EgUtilW9MovieStream *stream) {
    s32 did_link = 0;
    u32 d4_chcr;
    u32 d4_madr;
    s32 blk_idx;
    s32 block_count;
    s32 done_blocks;
    s32 new_read_idx;
    s32 queued;
    s32 tail_idx;
    s32 buf_bytes;
    s32 add_blocks;
    s32 i;

    WaitSema(stream->sema_id);

    if (stream->dma_active == 0) {
        Movie_DebugPrint(g_egutil_w9_dma_add_inactive_msg);
        return 0;
    }

    IpuDma_WriteToIpuChcr(5U);
    d4_chcr = *EGUTIL_W9_D4_CHCR;
    d4_madr = *EGUTIL_W9_D4_MADR;
    blk_idx = MovieStream_GetBlockIndex(stream, d4_madr);

    block_count = stream->block_count;
    done_blocks = ((blk_idx + block_count) - stream->read_idx) % block_count;
    queued = stream->queued_blocks - done_blocks;
    stream->queued_blocks = queued;
    new_read_idx = (stream->read_idx + done_blocks) % block_count;
    stream->read_idx = new_read_idx;
    tail_idx = (new_read_idx + queued) % block_count;

    buf_bytes = stream->buffered_bytes;
    add_blocks = buf_bytes / 0x800;
    stream->buffered_bytes = buf_bytes - (add_blocks << 11);

    if (add_blocks > 0) {
        s32 prev_last = ((new_read_idx + queued) + (block_count - 1)) % block_count;

        did_link = 1;
        Movie_SetDmaTag(
            stream->dma_tags_addr + ((u32)prev_last << 4),
            stream->ring_buf_addr + ((u32)prev_last << 11),
            3,
            0x80
        );

        for (i = 0; i < add_blocks; i += 1) {
            s32 tag_id = (i == add_blocks - 1) ? 0 : 3;

            Movie_SetDmaTag(
                stream->dma_tags_addr + ((u32)tail_idx << 4),
                stream->ring_buf_addr + ((u32)tail_idx << 11),
                tag_id,
                0x80
            );
            tail_idx = (tail_idx + 1) % stream->block_count;
        }
    }

    stream->queued_blocks += add_blocks;
    if (stream->queued_blocks != 0) {
        if (did_link != 0) {
            d4_chcr = (d4_chcr & EGUTIL_W9_DMAC_ADDR_MASK) | EGUTIL_W9_DMAC_CHCR_TAG_CNT;
        }
        IpuDma_WriteToIpuChcr(d4_chcr | EGUTIL_W9_DMAC_CHCR_START);
    }

    SignalSema(stream->sema_id);
    return 1;
}

void EgUtil_FlushFontText(void) {
    s32 remaining = g_egutil_font_ctx.text_len - 1;
    s32 pos_x = g_egutil_font_ctx.start_x;
    s32 pos_y = g_egutil_font_ctx.start_y;
    s32 prim_count = 0;
    s32 idx = 0;

    g_egutil_font_ctx.write_ptr = &g_egutil_w9_font_dma_buf.quads[0];

    while (remaining != -1) {
        s8 ch = g_egutil_font_ctx.text_buf[idx];

        if (ch == 0x0A) {
            pos_y += 8;
            pos_x = g_egutil_font_ctx.start_x;
        } else {
            EgUtil_EmitFontGlyph(ch, pos_x, pos_y, g_egutil_font_ctx.pos_z);
            pos_x += 0x10;
            prim_count += 2;
            if ((g_egutil_font_ctx.start_x + g_egutil_font_ctx.box_w) - 0x10 < pos_x) {
                pos_x = g_egutil_font_ctx.start_x;
                pos_y += 8;
            }
        }

        if ((g_egutil_font_ctx.start_y + g_egutil_font_ctx.box_h) - 8 < pos_y) {
            break;
        }
        remaining -= 1;
        idx += 1;
    }

    if (prim_count != 0) {
        EgUtil_FlushFontSetup();
        g_egutil_w9_font_dma_buf.giftag_lo = (u32)prim_count | 0x8000U;
        g_egutil_w9_font_dma_buf.giftag_hi = 0x30AB4000U;
        g_egutil_w9_font_dma_buf.regs_lo = 0x413U;
        g_egutil_w9_font_dma_buf.regs_hi = 0U;
        FlushCache(0);

        while ((*EGUTIL_W9_GIF_DMAC_CHCR & EGUTIL_W9_DMAC_CHCR_BUSY) != 0U) {
        }

        *EGUTIL_W9_GIF_DMAC_QWC = egutil_w9_font_quad_qwc(g_egutil_font_ctx.write_ptr, &g_egutil_w9_font_dma_buf);
        *EGUTIL_W9_GIF_DMAC_MADR = egutil_w9_phys_addr_lo31(&g_egutil_w9_font_dma_buf);
        *EGUTIL_W9_GIF_DMAC_CHCR = EGUTIL_W9_DMAC_CHCR_START;
    }

    g_egutil_font_ctx.text_len = 0;
}

s32 EgUtil_RegisterSoundBank(s32 slot_index, u32 iop_addr_a, u32 size_a, u32 iop_addr_b, u32 size_b, s8 flag) {
    EgUtilW9SoundSlot *slot;
    s32 found_slot;
    u32 bank_addr;

    found_slot = egutil_w9_find_free_sound_slot(&slot);
    if (found_slot < 0) {
        return -2;
    }

    if (slot_index == -1) {
        slot->slot_id = (s16)found_slot;
    } else if ((u32)slot_index < 0x11U) {
        slot->slot_id = (s16)slot_index;
    } else {
        return -1;
    }

    slot->rpc_bank_flag_1b = flag;
    slot->size_10 = size_a;
    slot->addr_00 = iop_addr_a;
    if (iop_addr_a == 0U) {
        return -1;
    }

    slot->addr_04 = sceSifAllocIopHeap(size_a);
    if (slot->addr_04 == 0U) {
        return -1;
    }
    if (EGUTIL_W9_IOP_MEM_LIMIT < slot->addr_04 + slot->size_10) {
        return -1;
    }

    EgUtil_SendSoundRpcCmd(1, 0x1070, slot->addr_04, slot->addr_00, slot->size_10);

    slot->size_14 = size_b;
    slot->addr_08 = iop_addr_b;
    if (slot->base_addr == 0U) {
        slot->base_addr = g_egutil_slot_table->iop_heap_top;
    }
    if (slot->base_addr >= g_egutil_slot_table->iop_heap_top) {
        g_egutil_slot_table->iop_heap_top = slot->base_addr + slot->size_14;
    }

    if (slot->addr_08 == 0U) {
        return -1;
    }
    if ((s32)(EGUTIL_W9_IOP_SPU_LIMIT - slot->base_addr) < (s32)slot->size_14) {
        return -1;
    }

    bank_addr = (slot->use_primary_addr_1c != 0U) ? slot->addr_00 : slot->addr_04;
    if (EgUtil_SendSoundRpcCmd(1, 0x1010, (s32)slot->slot_id, slot->base_addr, bank_addr, (s32)slot->rpc_bank_flag_1b) != 0) {
        return -1;
    }

    FlushCache(0);
    return found_slot;
}

s32 EgUtil_StepMovieAudio(EgUtilW9MovieAudioState *audio_state) {
    s32 area0_addr = 0;
    s32 area0_size = 0;
    s32 area1_addr = 0;
    s32 area1_size = 0;
    s32 sent_bytes = 0;
    s32 mode = audio_state->mode;
    s32 buffered;
    s32 aligned_avail;
    s32 read_pos;
    s32 chunk0;
    s32 chunk1;

    if (mode == 0) {
        return 0;
    }

    if (mode == 1) {
        s32 spu_buf_size = audio_state->spu_buf_size;
        s32 spu_total_sent = audio_state->spu_total_sent;

        area0_addr = (s32)audio_state->spu_buf_base + (spu_total_sent % spu_buf_size);
        area0_size = spu_buf_size - spu_total_sent;
        area1_addr = 0;
        area1_size = 0;
    } else if (mode == 2) {
        u32 sd_ret = (u32)SCE__sceSdRemote(1, 0x8100, 0, 0) & EGUTIL_W9_SD_ADDR_MASK;
        s32 iop_offset = (s32)(sd_ret - audio_state->spu_buf_base);

        EgUtil_CalcAudioSpuWriteAreas(&area0_addr, &area0_size, &area1_addr, &area1_size, audio_state, iop_offset);
    }

    buffered = audio_state->buffered_bytes;
    aligned_avail = (buffered / 0x200) << 9;
    read_pos = ((audio_state->write_pos - buffered) + audio_state->ring_size) % audio_state->ring_size;
    chunk0 = audio_state->ring_size - read_pos;
    if (aligned_avail < chunk0) {
        chunk0 = aligned_avail;
    }
    chunk1 = aligned_avail - chunk0;

    if (area0_size + area1_size >= 0x200 && chunk0 + chunk1 >= 0x200) {
        sent_bytes = MovieAudio_SendTwoAreas(
            area0_addr,
            area0_size,
            area1_addr,
            area1_size,
            audio_state->ring_base + (u32)read_pos,
            chunk0,
            audio_state->ring_base,
            chunk1
        );
    }

    audio_state->buffered_bytes -= sent_bytes;
    audio_state->spu_total_sent += sent_bytes;
    audio_state->spu_write_pos = (audio_state->spu_write_pos + sent_bytes) % audio_state->spu_buf_size;
    return sent_bytes;
}

s32 MovieStream_GetStamp(EgUtilW9MovieStream *stream, EgUtilW9MovieStampOut *out_stamp) {
    u32 d4_madr = *EGUTIL_W9_D4_MADR;
    u32 ipu_bp = *EGUTIL_W9_IPU_BP;
    u32 fifo_bytes = (((ipu_bp >> 16) & 0x3U) + ((ipu_bp >> 8) & 0xFU)) << 4;
    u32 cur_madr = d4_madr - fifo_bytes;
    s32 bp_bytes = (s32)(stream->ipu_bp_saved & 0x7FU) >> 3;
    u32 ring_bytes = (u32)stream->block_count << 11;
    u32 cur_offset;
    s32 count;

    WaitSema(stream->sema_id);

    out_stamp->dts = -1;
    out_stamp->pts = -1;
    cur_offset = ((cur_madr + (u32)bp_bytes + ring_bytes) - stream->ring_buf_addr) % ring_bytes;
    count = stream->count;

    if (count > 0) {
        s32 head = stream->head;
        s32 cap = stream->capacity;
        s32 base_idx = (head - count) + cap;
        s32 cur_wrapped = (s32)(cur_offset + ring_bytes);
        s32 expired = 0;
        s32 found = 0;
        s32 t = 0;

        while (t < count && found == 0) {
            s32 idx = (base_idx + t) % cap;
            EgUtilW9MovieStamp *stamp = egutil_w9_stamp_at(stream->stamps_addr, idx);
            s32 delta = (cur_wrapped - stamp->offset) % (s32)ring_bytes;

            if (delta < stamp->size) {
                if (stamp->pts >= 0) {
                    out_stamp->pts = stamp->pts;
                    out_stamp->dts = stamp->dts;
                    stamp->dts = -1;
                    stamp->pts = -1;
                }
                found = 1;
            } else {
                expired += 1;
            }
            t += 1;
        }

        if (count < expired) {
            expired = count;
        }
        stream->count = count - expired;
    }

    SignalSema(stream->sema_id);
    return 1;
}
