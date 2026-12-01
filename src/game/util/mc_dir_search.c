#include "common.h"
#include "util/mc_dir_search.h"

s32 EgUtil_SearchCdFiles(void) {
    s32 i;

    for (i = 0; i < EGUTIL_CD_FILE_COUNT; i += 1) {
        while (SCE__sceCdSearchFile(&g_egutil_cd_files[i], g_egutil_cd_file_paths[i]) != 1) {
        }
        while (SCE__sceCdSync(1) != 0) {
        }
    }
    return 0;
}

s32 EgUtil_StartSifTransfer(u32 iop_dst, u32 ee_src, u32 transfer_size) {
    u32 chunk_size;
    s32 dma_id;

    g_egutil_sif_xfer_ctrl.iop_dst = iop_dst;
    g_egutil_sif_xfer_ctrl.ee_src = ee_src;
    g_egutil_sif_xfer_ctrl.remaining = (s32)transfer_size;
    g_egutil_sif_xfer_ctrl.active = 1;

    if (transfer_size > (u32)EGUTIL_SIF_CHUNK_SIZE) {
        g_egutil_sif_xfer_ctrl.last_size = (u32)EGUTIL_SIF_CHUNK_SIZE;
        g_egutil_sif_xfer_ctrl.dma_size = (u32)EGUTIL_SIF_CHUNK_SIZE;
    } else {
        chunk_size = transfer_size;
        g_egutil_sif_xfer_ctrl.last_size = transfer_size;
        while ((chunk_size & EGUTIL_SIF_ALIGN_MASK) != 0U) {
            chunk_size += 1U;
        }
        g_egutil_sif_xfer_ctrl.dma_size = chunk_size;
    }

    g_egutil_sif_dma_entry.data = g_egutil_sif_xfer_ctrl.ee_src;
    g_egutil_sif_dma_entry.addr = g_egutil_slot_table->iop_transfer_buf;
    g_egutil_sif_dma_entry.size = g_egutil_sif_xfer_ctrl.dma_size;
    g_egutil_sif_dma_entry.attr = 0U;

    FlushCache(0);
    dma_id = sceSifSetDma(&g_egutil_sif_dma_entry, 1);
    g_egutil_sif_xfer_ctrl.dma_id = dma_id;
    return (dma_id != 0) ? 0 : -1;
}

s32 EgUtil_GetFileAlignedSize(const char *path) {
    s32 file_desc;
    s32 file_size;

    do {
        do {
            file_desc = SCE__sceOpen(path, 1);
        } while (file_desc < 0);
        file_size = SCE__sceLseek(file_desc, 0, 2);
        SCE__sceClose(file_desc);
    } while (file_size < 0);

    while ((file_size & (s32)EGUTIL_FILE_ALIGN_MASK) != 0) {
        file_size += 1;
    }
    return file_size;
}

s32 EgUtil_McGetDirStep(void) {
    s32 mc_step;
    s32 mc_ret;
    s32 sync_ret;
    s32 mc_result;

    mc_step = g_egutil_card_state.op.step;

    switch (mc_step) {
    case 0:
        g_egutil_card_state.op.step = 1;
        g_egutil_card_state.op.retry_count = 0;
        return 0;

    case 1:
        mc_ret = SCE__sceMcGetDir(
            g_egutil_card_state.op.port,
            g_egutil_card_state.op.slot,
            g_egutil_card_state.op.path,
            g_egutil_card_state.op.dir_mode,
            g_egutil_card_state.op.dir_max_entries,
            g_egutil_card_state.op.dir_table
        );
        if (mc_ret == 0) {
            g_egutil_card_state.op.step += 1;
            return 0;
        }
        if (g_egutil_card_state.op.retry_count == 2) {
            g_egutil_card_state.op.active = 0;
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_IO_ERR;
            return -1;
        }
        g_egutil_card_state.op.retry_count += 1;
        return 0;

    case 2:
        sync_ret = SCE__sceMcSync(1, NULL, &mc_result);
        if (sync_ret == 0) {
            return 0;
        }
        if (mc_result >= 0) {
            g_egutil_card_state.op.dir_entry_count = mc_result;
            g_egutil_card_state.op.active = 0;
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_OK;
            return 1;
        }
        if (g_egutil_card_state.op.retry_count == mc_step) {
            if (mc_result == -2) {
                g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_NO_DIR;
            } else {
                g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_IO_ERR;
            }
            return mc_result;
        }
        g_egutil_card_state.op.retry_count += 1;
        g_egutil_card_state.op.step -= 1;
        return 0;

    default:
        sync_ret = SCE__sceMcSync(1, NULL, &mc_result);
        if (sync_ret == 0) {
            return 0;
        }
        g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_IO_ERR;
        g_egutil_card_state.op.active = 0;
        return -1;
    }
}

s32 EgUtil_McFormatStep(void) {
    s32 mc_step;
    s32 mc_ret;
    s32 sync_ret;
    s32 mc_result;

    mc_step = g_egutil_card_state.op.step;

    switch (mc_step) {
    case 0:
        g_egutil_card_state.op.step = 1;
        g_egutil_card_state.op.retry_count = 0;
        return 0;

    case 1:
        mc_ret = SCE__sceMcFormat(g_egutil_card_state.op.port, g_egutil_card_state.op.slot);
        if (mc_ret == 0) {
            g_egutil_card_state.op.step += 1;
            return 0;
        }
        if (g_egutil_card_state.op.retry_count == 2) {
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_FMT_ERR;
            return -10;
        }
        g_egutil_card_state.op.retry_count += 1;
        return 0;

    case 2:
        sync_ret = SCE__sceMcSync(1, NULL, &mc_result);
        if (sync_ret == 0) {
            return 0;
        }
        if (mc_result == 0) {
            g_egutil_card_state.op.active = 0;
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_FMT_OK;
            return 1;
        }
        if (g_egutil_card_state.op.retry_count == mc_step) {
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_FMT_ERR;
            g_egutil_card_state.op.active = 0;
            return mc_result;
        }
        g_egutil_card_state.op.retry_count += 1;
        g_egutil_card_state.op.step -= 1;
        return 0;

    default:
        return 0;
    }
}

s32 EgUtil_McChdirStep(void) {
    s32 mc_step;
    s32 mc_ret;
    s32 sync_ret;
    s32 mc_result;

    mc_step = g_egutil_card_state.op.step;

    switch (mc_step) {
    case 0:
        g_egutil_card_state.op.step = 1;
        g_egutil_card_state.op.retry_count = 0;
        return 0;

    case 1:
        mc_ret = SCE__sceMcChdir(
            g_egutil_card_state.op.port,
            g_egutil_card_state.op.slot,
            g_egutil_card_state.op.path,
            g_egutil_card_state.op.cur_dir
        );
        if (mc_ret == 0) {
            g_egutil_card_state.op.step += 1;
            return 0;
        }
        if (g_egutil_card_state.op.retry_count == 2) {
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_IO_ERR;
            return -10;
        }
        g_egutil_card_state.op.retry_count += 1;
        return 0;

    case 2:
        sync_ret = SCE__sceMcSync(1, NULL, &mc_result);
        if (sync_ret == 0) {
            return 0;
        }
        if (mc_result == 0) {
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_OK;
            g_egutil_card_state.op.active = 0;
            return 1;
        }
        if (g_egutil_card_state.op.retry_count == mc_step) {
            g_egutil_card_state.op.active = 0;
            if (mc_result == -2) {
                g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_NO_DIR;
            } else {
                g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_IO_ERR;
            }
            return mc_result;
        }
        g_egutil_card_state.op.retry_count += 1;
        g_egutil_card_state.op.step -= 1;
        return 0;

    default:
        return 0;
    }
}

s32 EgUtil_McMkdirStep(void) {
    s32 mc_step;
    s32 mc_ret;
    s32 sync_ret;
    s32 mc_result;

    mc_step = g_egutil_card_state.op.step;

    switch (mc_step) {
    case 0:
        g_egutil_card_state.op.step = 1;
        g_egutil_card_state.op.retry_count = 0;
        return 0;

    case 1:
        mc_ret = sceMcMkdir(g_egutil_card_state.op.port, g_egutil_card_state.op.slot, g_egutil_card_state.op.path);
        if (mc_ret == 0) {
            g_egutil_card_state.op.step += 1;
            return 0;
        }
        if (g_egutil_card_state.op.retry_count == 2) {
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_IO_ERR;
            return -10;
        }
        g_egutil_card_state.op.retry_count += 1;
        return 0;

    case 2:
        sync_ret = SCE__sceMcSync(1, NULL, &mc_result);
        if (sync_ret == 0) {
            return 0;
        }
        if (mc_result == 0) {
            g_egutil_card_state.op.active = 0;
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_OK;
            return 1;
        }
        if (g_egutil_card_state.op.retry_count == mc_step) {
            g_egutil_card_state.op.active = 0;
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_IO_ERR;
            return mc_result;
        }
        g_egutil_card_state.op.retry_count += 1;
        g_egutil_card_state.op.step -= 1;
        return 0;

    default:
        return 0;
    }
}

s32 EgUtil_McCheckDirStep(void) {
    s32 mc_step;
    s32 mc_ret;
    s32 sync_ret;
    s32 mc_result;

    mc_step = g_egutil_card_state.op.step;

    switch (mc_step) {
    case 0:
        g_egutil_card_state.op.step = 1;
        g_egutil_card_state.op.retry_count = 0;
        return 0;

    case 1:
        mc_ret = SCE__sceMcGetDir(
            g_egutil_card_state.op.port,
            g_egutil_card_state.op.slot,
            g_egutil_card_state.op.path,
            0U,
            1,
            &g_egutil_mc_dir_entry
        );
        if (mc_ret == 0) {
            g_egutil_card_state.op.step += 1;
            return 0;
        }
        if (g_egutil_card_state.op.retry_count == 2) {
            g_egutil_card_state.op.active = 0;
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_IO_ERR;
            return -1;
        }
        g_egutil_card_state.op.retry_count += 1;
        return 0;

    case 2:
        sync_ret = SCE__sceMcSync(1, NULL, &mc_result);
        if (sync_ret == 0) {
            return 0;
        }
        if (mc_result < 0) {
            if (g_egutil_card_state.op.retry_count == mc_step) {
                if (mc_result == -2) {
                    g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_NO_DIR;
                } else {
                    g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_IO_ERR;
                }
                return mc_result;
            }
            g_egutil_card_state.op.retry_count += 1;
            g_egutil_card_state.op.step -= 1;
            return 0;
        }
        if (mc_result > 0) {
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_HAS_FILES;
        } else {
            g_egutil_card_state.op.status_code = EGUTIL_MC_STATUS_EMPTY_DIR;
        }
        g_egutil_card_state.op.active = 0;
        return 1;

    default:
        return 0;
    }
}
