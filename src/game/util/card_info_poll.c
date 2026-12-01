#include "common.h"
#include "util/card_info_poll.h"

s32 EgUtil_CheckCardInfo(s32 bank, s32 slot) {
    s32 card_type = g_egutil_card_state.slot_info.card_types[bank][slot];
    s32 raw_result;
    s32 negated_val;

    if (card_type == 1) {
        g_egutil_card_state.slot_info.error_code = 1;
        return -1;
    }

    raw_result = g_egutil_card_state.slot_info.card_results[bank][slot];
    if (raw_result < -2) {
        g_egutil_card_state.slot_info.error_code = 1;
        return -2;
    }

    if (card_type != 2 && card_type != 3) {
        g_egutil_card_state.slot_info.error_code = 1;
        return -5;
    }

    negated_val = -raw_result;
    if (card_type == 3) {
        switch (negated_val) {
            case 3:
                g_egutil_card_state.slot_info.error_code = 0x14;
                break;
            case 4:
                g_egutil_card_state.slot_info.error_code = 0x16;
                break;
            case 5:
                g_egutil_card_state.slot_info.error_code = 0x15;
                break;
            default:
                g_egutil_card_state.slot_info.error_code = 1;
                break;
        }
    } else {
        switch (negated_val) {
            case 0:
                g_egutil_card_state.slot_info.error_code = 0;
                break;
            case 1:
                g_egutil_card_state.slot_info.error_code = 2;
                break;
            case 2:
                g_egutil_card_state.slot_info.error_code = 3;
                break;
            default:
                g_egutil_card_state.slot_info.error_code = 1;
                break;
        }
    }

    if (g_egutil_card_state.slot_info.error_code == 1) {
        return -6;
    }
    return negated_val;
}

s32 EgUtil_PollCdStream(s32 wait_until_done) {
    do {
        u8 mode = g_egutil_cd_stream.mode;

        if (mode == 0U) {
            return 1;
        }
        if (mode == 1U) {
            u8 step = g_egutil_cd_stream.step;

            if (step == 0U) {
                u32 lba = *g_egutil_cd_stream.lba_ptr + g_egutil_cd_stream.sector_offset;

                if (SCE__sceCdRead(lba, g_egutil_cd_stream.sector_count,
                                   g_egutil_cd_stream.dst_buf, &g_egutil_cd_stream.cd_mode) == 1) {
                    g_egutil_cd_stream.step += 1U;
                }
            } else if (step == 1U) {
                if (SCE__sceCdSync(1) == 0) {
                    g_egutil_cd_stream.step += 1U;
                }
            } else if (step == 2U) {
                FlushCache(0);
                return 1;
            }
        } else if (mode == 2U) {
            u8 step = g_egutil_cd_stream.step;

            if (step == 0U) {
                u32 lba = *g_egutil_cd_stream.lba_ptr + g_egutil_cd_stream.sector_offset;

                if (SCE__sceCdSeek(lba) == 1) {
                    g_egutil_cd_stream.step += 1U;
                }
            } else if (step == 1U) {
                if (SCE__sceCdSync(1) == 0) {
                    g_egutil_cd_stream.step += 1U;
                }
            } else if (step == 2U) {
                return 1;
            }
        }
    } while (wait_until_done != 0);

    return 0;
}

void EgUtil_LoadFontTexture(s32 tex_base, s32 clut_base) {
    EgUtilGsLoadImage load_image;

    sceDmaGetChan(2);
    g_egutil_font_tex_info.tex_base = tex_base;
    g_egutil_font_tex_info.tex_buf_width = 4;
    g_egutil_font_tex_info.clut_base = clut_base;

    sceGsSetDefLoadImage(&load_image,
                         (s16)g_egutil_font_tex_info.tex_base,
                         (s16)g_egutil_font_tex_info.tex_buf_width,
                         0x14, 0, 0, 0x100, 0x80);
    FlushCache(0);
    sceGsExecLoadImage(&load_image, g_egutil_font_tex_data);

    while ((*EGUTIL_FONT_DMAC_CHCR & EGUTIL_FONT_DMAC_BUSY) != 0U ||
           (*EGUTIL_FONT_GIF_STAT & EGUTIL_FONT_GIF_FIFO_MASK) != 0U) {
    }

    sceGsSetDefLoadImage(&load_image, (s16)g_egutil_font_tex_info.clut_base, 1, 0, 0, 0, 8, 2);
    FlushCache(0);
    sceGsExecLoadImage(&load_image, g_egutil_font_clut_data);

    while ((*EGUTIL_FONT_DMAC_CHCR & EGUTIL_FONT_DMAC_BUSY) != 0U ||
           (*EGUTIL_FONT_GIF_STAT & EGUTIL_FONT_GIF_FIFO_MASK) != 0U) {
    }

    g_egutil_texflush_packet.giftag_lo = 0x00008001U;
    g_egutil_texflush_packet.giftag_hi = 0x10004000U;
    g_egutil_texflush_packet.regs_lo = 0x0000000EU;
    g_egutil_texflush_packet.regs_hi = 0U;
    g_egutil_texflush_packet.texflush_val_lo = 0xFFFFFFFFU;
    g_egutil_texflush_packet.texflush_val_hi = 0U;
    g_egutil_texflush_packet.texflush_reg_lo = 3U;
    g_egutil_texflush_packet.texflush_reg_hi = 0U;

    while ((*EGUTIL_FONT_DMAC_CHCR & EGUTIL_FONT_DMAC_BUSY) != 0U) {
    }
    *EGUTIL_FONT_DMAC_QWC = 2U;
    *EGUTIL_FONT_DMAC_MADR = (u32)(u64)&g_egutil_texflush_packet;
    *EGUTIL_FONT_DMAC_CHCR = EGUTIL_FONT_DMAC_START;
}

s32 EgUtil_StepIopTransfer(void) {
    s32 remaining;

    if (g_egutil_sif_xfer_ctrl.active == 0) {
        return 1;
    }
    if (sceSifDmaStat(g_egutil_sif_xfer_ctrl.dma_id) >= 0) {
        return 0;
    }

    EgUtil_SendSoundRpcCmd(1, 0xB0, g_egutil_sif_xfer_ctrl.iop_dst, g_egutil_sif_xfer_ctrl.last_size, 0U, 0U, 0U, 0U, 0U, 0U);

    remaining = g_egutil_sif_xfer_ctrl.remaining - (s32)g_egutil_sif_xfer_ctrl.last_size;
    g_egutil_sif_xfer_ctrl.remaining = remaining;
    if (remaining <= 0) {
        g_egutil_sif_xfer_ctrl.active = 0;
        return 1;
    }

    g_egutil_sif_xfer_ctrl.ee_src += EGUTIL_SIF_CHUNK_SIZE;
    g_egutil_sif_xfer_ctrl.iop_dst += EGUTIL_SIF_CHUNK_SIZE;
    if (remaining > EGUTIL_SIF_CHUNK_SIZE) {
        g_egutil_sif_xfer_ctrl.last_size = EGUTIL_SIF_CHUNK_SIZE;
        g_egutil_sif_xfer_ctrl.dma_size = EGUTIL_SIF_CHUNK_SIZE;
    } else {
        g_egutil_sif_xfer_ctrl.last_size = (u32)remaining;
        g_egutil_sif_xfer_ctrl.dma_size = (u32)remaining;
        while ((g_egutil_sif_xfer_ctrl.dma_size & 0xFU) != 0U) {
            g_egutil_sif_xfer_ctrl.dma_size += 1U;
        }
    }

    g_egutil_sif_dma_entry.data = g_egutil_sif_xfer_ctrl.ee_src;
    g_egutil_sif_dma_entry.addr = g_egutil_slot_table->iop_transfer_buf;
    g_egutil_sif_dma_entry.size = g_egutil_sif_xfer_ctrl.dma_size;
    g_egutil_sif_dma_entry.attr = 0U;
    FlushCache(0);
    g_egutil_sif_xfer_ctrl.dma_id = sceSifSetDma(&g_egutil_sif_dma_entry, 1);
    return 0;
}

s32 EgUtil_FreeSoundSlot(u32 slot_index) {
    EgUtilIopSlot *slot;
    u32 i;

    if (slot_index >= EGUTIL_IOP_SLOT_COUNT) {
        return -1;
    }

    slot = &g_egutil_slot_table->slots[slot_index];
    if (g_egutil_slot_table->iop_heap_top == slot->base_addr + slot->size) {
        g_egutil_slot_table->iop_heap_top = slot->base_addr;
    }
    slot->base_addr = 0U;

    if (slot->addr_08 != 0U) {
        if (sceSifFreeIopHeap(slot->addr_08) != 0) {
            return -1;
        }
        slot->addr_08 = 0U;
    }
    if (slot->addr_00 != 0U) {
        if (sceSifFreeIopHeap(slot->addr_00) != 0) {
            return -1;
        }
        slot->addr_00 = 0U;
    }
    if (slot->addr_04 != 0U) {
        if (sceSifFreeIopHeap(slot->addr_04) != 0) {
            return -1;
        }
        slot->addr_04 = 0U;
    }

    g_egutil_slot_table->iop_heap_top = EGUTIL_IOP_HEAP_BASE;
    for (i = 0U; i < EGUTIL_IOP_SLOT_COUNT; i++) {
        EgUtilIopSlot *current = &g_egutil_slot_table->slots[i];

        if (current->base_addr >= g_egutil_slot_table->iop_heap_top) {
            g_egutil_slot_table->iop_heap_top = current->base_addr + current->size;
        }
    }

    FlushCache(0);
    return 0;
}
