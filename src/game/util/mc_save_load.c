#include "common.h"
#include "util/mc_save_load.h"
#include <string.h>

static s32 egutil_w8_mc_save_retry_or_fail(s32 ret) {
    if (ret == 0) {
        g_egutil_card_state.step += 1;
        return 0;
    }
    if (g_egutil_card_state.retry_count == 2) {
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
        g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
        return 0;
    }
    g_egutil_card_state.retry_count += 1;
    return 0;
}

static s32 egutil_w8_mc_save_open(s32 port, s32 slot) {
    s32 ret = SCE__sceMcOpen(port, slot, g_egutil_card_state.path, 0x203);

    if (ret == 0) {
        g_egutil_card_state.step += 1;
        return 0;
    }
    if (g_egutil_card_state.retry_count != 2) {
        g_egutil_card_state.retry_count += 1;
        return 0;
    }
    g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
    g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
    return -10;
}

static s32 egutil_w8_mc_save_prepare_space(s32 port, s32 slot) {
    s32 dir_size = g_egutil_mc_dir_entry.file_size;
    s32 free_clusters = g_egutil_card_state.card_free[port][slot];
    s32 data_size = g_egutil_card_state.data_size;
    s32 total_clusters = free_clusters + (s32)(((u32)dir_size + 0x3FFU) >> 10);
    s32 rem;
    s32 hdr_total;
    s32 aligned_total;
    s32 reserve;
    s32 needed_clusters;

    if (dir_size == 0 && total_clusters < 3) {
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_NO_SPACE;
        return -6;
    }

    rem = data_size - 0x3FB;
    hdr_total = data_size + 6;
    g_egutil_w8_mc_save_total = hdr_total;
    if (rem > 0) {
        hdr_total += (rem + 0x3FE) / 0x3FF;
        g_egutil_w8_mc_save_total = hdr_total;
    }

    aligned_total = (hdr_total + 0x1F) & -0x20;
    g_egutil_w8_mc_save_total = aligned_total;
    reserve = (g_egutil_mc_dir_entry.file_size == 0) ? 2 : 0;
    needed_clusters = (s32)(((u32)(aligned_total + 0x3FF)) >> 10);
    if ((total_clusters - reserve) < needed_clusters) {
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_NO_SPACE;
        return -6;
    }

    g_egutil_card_state.step = 9;
    return 0;
}

static void egutil_w8_mc_save_build_chunk(void) {
    s32 save_off = g_egutil_w8_mc_save_offset;
    s32 data_size = g_egutil_card_state.data_size;
    s32 rem;
    s32 chunk_len;
    s32 hdr_len;
    s32 write_pos;
    u32 checksum;
    s32 i;

    if ((u32)data_size < (u32)save_off) {
        g_egutil_card_state.step = 22;
        return;
    }

    memset(g_egutil_w8_mc_work_buf, 0, EGUTIL_W8_MC_WORK_BUF_SIZE);
    save_off = g_egutil_w8_mc_save_offset;
    data_size = g_egutil_card_state.data_size;
    rem = data_size - save_off;

    if (save_off == 0) {
        chunk_len = (rem < 0x3FB) ? rem : 0x3FB;
        egutil_w8_write_le_s32(g_egutil_w8_mc_work_buf, data_size);
        hdr_len = 4;
    } else {
        chunk_len = (rem < 0x3FF) ? rem : 0x3FF;
        hdr_len = 0;
    }

    write_pos = chunk_len + hdr_len;
    checksum = 0U;

    if (chunk_len != 0) {
        memcpy(&g_egutil_w8_mc_work_buf[hdr_len], &g_egutil_card_state.src_buf[save_off], (u32)chunk_len);
        if (chunk_len > 0) {
            for (i = 0; i < chunk_len; i += 1) {
                checksum = (checksum + (~(u32)g_egutil_w8_mc_work_buf[hdr_len + i])) & 0xFFU;
            }
            save_off = g_egutil_w8_mc_save_offset;
        }
        g_egutil_w8_mc_work_buf[write_pos] = (u8)checksum;
        write_pos += 1;
    }

    if (save_off == 0) {
        if (chunk_len < 0x3FB) {
            g_egutil_w8_mc_work_buf[write_pos] = 1U;
            write_pos += 1;
            save_off = 1;
            g_egutil_w8_mc_save_offset = save_off;
        }
    } else {
        if (chunk_len < 0x3FF) {
            g_egutil_w8_mc_work_buf[write_pos] = 1U;
            write_pos += 1;
            save_off += 1;
            g_egutil_w8_mc_save_offset = save_off;
        }
    }

    g_egutil_w8_mc_save_offset = save_off + chunk_len;
    if ((write_pos & 0x1F) != 0) {
        write_pos = (write_pos & -0x20) + 0x20;
    }
    g_egutil_w8_mc_write_len = write_pos;
    g_egutil_card_state.retry_count = 0;
    g_egutil_card_state.step += 1;
}

static s32 egutil_w8_mc_save_abort_status(void) {
    s32 progress = g_egutil_card_state.progress;

    g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
    g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
    return (progress >= 0) ? -999 : progress;
}

s32 EgUtil_McSaveStep(void) {
    s32 step = g_egutil_card_state.step;
    s32 port = g_egutil_card_state.port;
    s32 slot = g_egutil_card_state.slot;
    s32 ret;
    s32 sync_res;
    s32 err;

    if ((u32)step >= 0x67U) {
        return 0;
    }

    switch (step) {
    case 0:
        g_egutil_w8_mc_fd = 0;
        g_egutil_card_state.retry_count = 0;
        g_egutil_w8_mc_save_offset = 0;
        g_egutil_card_state.step += 1;
        g_egutil_w8_mc_write_len = 0;
        return 0;

    case 1:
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
        if (err == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return -1;

    case 2:
        if (g_egutil_card_state.card_type[port][slot] != 2) {
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_TYPE_ERR;
            g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
            return -4;
        }
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 3:
        ret = SCE__sceMcGetDir(port, slot, g_egutil_card_state.path, 0U, 1, &g_egutil_mc_dir_entry);
        if (ret == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count != 2) {
            g_egutil_card_state.retry_count += 1;
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_IO_ERR;
        return -1;

    case 4:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count != 2) {
                g_egutil_card_state.retry_count += 1;
                g_egutil_card_state.step -= 1;
                return 0;
            }
            if (sync_res == -2) {
                g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_NO_ENTRY;
                return sync_res;
            }
            if (sync_res == -4) {
                g_egutil_mc_dir_entry.file_size = 0;
                g_egutil_card_state.step += 1;
                return 0;
            }
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_IO_ERR;
            return sync_res;
        }
        if (sync_res == 0) {
            g_egutil_mc_dir_entry.file_size = 0;
        }
        g_egutil_card_state.step += 1;
        return 0;

    case 5:
        return egutil_w8_mc_save_prepare_space(port, slot);

    case 9:
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return egutil_w8_mc_save_open(port, slot);

    case 10:
        return egutil_w8_mc_save_open(port, slot);

    case 11:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2) {
                MemCard_SetErrorState(sync_res);
                if (g_egutil_card_state.error_code == EGUTIL_W8_MC_STATUS_IO_ERR) {
                    g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
                }
                g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
                return -5;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        g_egutil_w8_mc_fd = sync_res;
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 12:
        return egutil_w8_mc_save_retry_or_fail(
            SCE__sceMcSeek(g_egutil_w8_mc_fd, g_egutil_w8_mc_save_total - 0x20, 0)
        );

    case 13:
    case 18:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res >= 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
            g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
            return 0;
        }
        g_egutil_card_state.retry_count += 1;
        g_egutil_card_state.step -= 1;
        return 0;

    case 14:
        g_egutil_card_state.retry_count = 0;
        memset(g_egutil_w8_mc_work_buf, 0, 0x20U);
        g_egutil_card_state.step += 1;
        return egutil_w8_mc_save_retry_or_fail(
            SCE__sceMcWrite(g_egutil_w8_mc_fd, g_egutil_w8_mc_work_buf, 0x20)
        );

    case 15:
        return egutil_w8_mc_save_retry_or_fail(
            SCE__sceMcWrite(g_egutil_w8_mc_fd, g_egutil_w8_mc_work_buf, 0x20)
        );

    case 16:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2 || sync_res == -8) {
                g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
                g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
                return 0;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 17:
        return egutil_w8_mc_save_retry_or_fail(SCE__sceMcSeek(g_egutil_w8_mc_fd, 0, 0));

    case 19:
        egutil_w8_mc_save_build_chunk();
        return 0;

    case 20:
        return egutil_w8_mc_save_retry_or_fail(
            SCE__sceMcWrite(g_egutil_w8_mc_fd, g_egutil_w8_mc_work_buf, g_egutil_w8_mc_write_len)
        );

    case 21:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2 || sync_res == -8) {
                g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
                g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
                return 0;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        g_egutil_card_state.step = 19;
        g_egutil_card_state.retry_count = 0;
        return 0;

    case 22:
        return egutil_w8_mc_save_retry_or_fail(SCE__sceMcClose(g_egutil_w8_mc_fd));

    case 23:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2) {
                g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
                return -8;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_OK;
        return 1;

    case 100:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (g_egutil_w8_mc_fd < 0) {
            return egutil_w8_mc_save_abort_status();
        }
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 101:
        if (SCE__sceMcClose(g_egutil_w8_mc_fd) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
            return -999;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 102:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        return egutil_w8_mc_save_abort_status();

    default:
        return 0;
    }
}

static s32 egutil_w8_mc_load_probe_card(s32 port, s32 slot) {
    s32 res = EgUtil_McProbeInfoStep(
        port,
        slot,
        &g_egutil_card_state.card_type[port][slot],
        &g_egutil_card_state.card_free[port][slot],
        &g_egutil_card_state.card_format[port][slot],
        g_egutil_card_state.progress
    );
    s32 err;

    g_egutil_card_state.progress = res;
    if (res > 0) {
        return 0;
    }
    err = MemCard_MapSyncStatus(res);
    g_egutil_card_state.error_code = err;
    if (err != 0) {
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return -10;
    }
    if (g_egutil_card_state.card_type[port][slot] != 2) {
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_TYPE_ERR;
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return -10;
    }
    g_egutil_card_state.retry_count = 0;
    g_egutil_card_state.step += 1;
    return 0;
}

static s32 egutil_w8_mc_load_retry_or_fail(s32 ret) {
    if (ret == 0) {
        g_egutil_card_state.step += 1;
        return 0;
    }
    if (g_egutil_card_state.retry_count == 2) {
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_LOAD_ERR;
        g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
        return 0;
    }
    g_egutil_card_state.retry_count += 1;
    return 0;
}

static s32 egutil_w8_mc_load_sync_fail(void) {
    if (g_egutil_card_state.retry_count == 2) {
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_LOAD_ERR;
        g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
        return 0;
    }
    g_egutil_card_state.retry_count += 1;
    g_egutil_card_state.step -= 1;
    return 0;
}

static void egutil_w8_mc_load_calc_tail(void) {
    s32 hdr_val = g_egutil_w8_mc_load_header;
    s32 hdr_len = hdr_val + 6;
    s32 rem = hdr_val - 0x3FB;
    s32 unaligned;
    s32 aligned;

    g_egutil_w8_mc_load_hdr_len = hdr_len;
    if (rem > 0) {
        hdr_len += (rem + 0x3FE) / 0x3FF;
        g_egutil_w8_mc_load_hdr_len = hdr_len;
    }
    unaligned = hdr_len + 0x1F;
    aligned = unaligned & -0x20;
    g_egutil_card_state.step += 1;
    g_egutil_w8_mc_load_tail_offset = unaligned - aligned;
    g_egutil_w8_mc_load_hdr_len = aligned;
    g_egutil_card_state.retry_count = 0;
}

static s32 egutil_w8_mc_load_handle_read_sync(s32 sync_res) {
    s32 load_off = g_egutil_w8_mc_load_offset;
    s32 max_chunk;
    s32 hdr_val;
    s32 chunk_len;
    u32 checksum;
    s32 i;
    s32 data_size;
    s32 copy_len;

    if (sync_res < 0) {
        if (g_egutil_card_state.retry_count == 2) {
            s32 err;

            if (sync_res == -2) {
                err = EGUTIL_W8_MC_STATUS_NO_ENTRY;
            } else if (sync_res < -10) {
                err = EGUTIL_W8_MC_STATUS_LOAD_ERR;
            } else {
                err = EGUTIL_W8_MC_STATUS_TYPE_ERR;
            }
            g_egutil_card_state.error_code = err;
            g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
            g_egutil_card_state.progress = sync_res;
            return 0;
        }
        g_egutil_card_state.retry_count += 1;
        g_egutil_card_state.step -= 1;
        return 0;
    }

    max_chunk = (load_off == 0) ? 0x3FB : 0x3FF;
    hdr_val = g_egutil_w8_mc_load_header;
    chunk_len = hdr_val - load_off;
    if (max_chunk < chunk_len) {
        chunk_len = max_chunk;
    }

    if (chunk_len != 0) {
        checksum = 0U;
        if (chunk_len > 0) {
            for (i = 0; i < chunk_len; i += 1) {
                checksum = (checksum + (~(u32)g_egutil_w8_mc_work_buf[i])) & 0xFFU;
            }
        }
        if (checksum != (u32)g_egutil_w8_mc_work_buf[chunk_len]) {
            g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
            g_egutil_card_state.progress = -399;
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_LOAD_ERR;
            return 0;
        }
        data_size = g_egutil_card_state.data_size;
        if ((u32)data_size < (u32)hdr_val) {
            copy_len = data_size - load_off;
        } else {
            copy_len = hdr_val - load_off;
        }
        if (max_chunk < copy_len) {
            copy_len = max_chunk;
        }
        memcpy(&g_egutil_card_state.dst_buf[load_off], g_egutil_w8_mc_work_buf, (u32)copy_len);
        if (copy_len < max_chunk) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        load_off = g_egutil_w8_mc_load_offset;
        chunk_len = copy_len;
    }

    g_egutil_w8_mc_load_offset = load_off + chunk_len;
    g_egutil_card_state.retry_count = 0;
    g_egutil_card_state.step -= 1;
    return 0;
}

s32 EgUtil_McLoadStep(void) {
    s32 step = g_egutil_card_state.step;
    s32 port = g_egutil_card_state.port;
    s32 slot = g_egutil_card_state.slot;
    s32 ret;
    s32 sync_res;

    if ((u32)step >= 0x67U) {
        return 0;
    }

    switch (step) {
    case 0:
        g_egutil_w8_mc_fd = -1;
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        g_egutil_w8_mc_load_offset = 0;
        return egutil_w8_mc_load_probe_card(port, slot);

    case 1:
        return egutil_w8_mc_load_probe_card(port, slot);

    case 2:
        ret = SCE__sceMcOpen(port, slot, g_egutil_card_state.path, 1);
        if (ret == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count != 2) {
            g_egutil_card_state.retry_count += 1;
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_LOAD_ERR;
        return -10;

    case 3:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2) {
                MemCard_SetErrorState(sync_res);
                if (g_egutil_card_state.error_code == EGUTIL_W8_MC_STATUS_IO_ERR) {
                    g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_LOAD_ERR;
                }
                g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
                return sync_res;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        g_egutil_w8_mc_fd = sync_res;
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 4:
        return egutil_w8_mc_load_retry_or_fail(
            SCE__sceMcRead(g_egutil_w8_mc_fd, &g_egutil_w8_mc_load_header, 4)
        );

    case 5:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res >= 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        return egutil_w8_mc_load_sync_fail();

    case 6:
        egutil_w8_mc_load_calc_tail();
        return 0;

    case 7:
        return egutil_w8_mc_load_retry_or_fail(
            SCE__sceMcSeek(g_egutil_w8_mc_fd, g_egutil_w8_mc_load_hdr_len - 0x20, 0)
        );

    case 8:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            return egutil_w8_mc_load_sync_fail();
        }
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 9:
        return egutil_w8_mc_load_retry_or_fail(
            SCE__sceMcRead(g_egutil_w8_mc_fd, g_egutil_w8_mc_work_buf, 0x20)
        );

    case 10:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            return egutil_w8_mc_load_sync_fail();
        }
        if (g_egutil_w8_mc_work_buf[g_egutil_w8_mc_load_tail_offset] != 1U) {
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_LOAD_ERR;
            g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
            return 0;
        }
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 11:
        return egutil_w8_mc_load_retry_or_fail(SCE__sceMcSeek(g_egutil_w8_mc_fd, 4, 0));

    case 12:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            return egutil_w8_mc_load_sync_fail();
        }
        g_egutil_card_state.step += 1;
        memset(g_egutil_w8_mc_work_buf, 0, 0x400U);
        g_egutil_card_state.retry_count = 0;
        return 0;

    case 13:
        return egutil_w8_mc_load_retry_or_fail(
            SCE__sceMcRead(
                g_egutil_w8_mc_fd,
                g_egutil_w8_mc_work_buf,
                (g_egutil_w8_mc_load_offset != 0) ? 0x400 : 0x3FC
            )
        );

    case 14:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        return egutil_w8_mc_load_handle_read_sync(sync_res);

    case 15:
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 16:
        if (SCE__sceMcClose(g_egutil_w8_mc_fd) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_LOAD_ERR;
            return -100;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 17:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2) {
                g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_LOAD_ERR;
                g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
                return sync_res;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_LOAD_OK;
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return 1;

    case 100:
        if (g_egutil_w8_mc_fd < 0) {
            g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
            return -100;
        }
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 101:
        if (SCE__sceMcClose(g_egutil_w8_mc_fd) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_LOAD_ERR;
            return -1;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 102:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return -200;

    default:
        return 0;
    }
}

static s32 egutil_w8_mc_write_check_space(s32 port, s32 slot) {
    s32 dir_size = g_egutil_mc_dir_entry.file_size;
    s32 free_clusters = g_egutil_card_state.card_free[port][slot];
    s32 total_clusters = free_clusters + (s32)(((u32)dir_size + 0x3FFU) >> 10);
    u32 reserve;
    u32 needed_clusters;

    if (dir_size == 0 && total_clusters < 3) {
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_NO_SPACE;
        return -6;
    }

    reserve = (g_egutil_mc_dir_entry.file_size == 0) ? 2U : 0U;
    needed_clusters = ((u32)g_egutil_card_state.data_size + 0x3FFU) >> 10;
    if ((u32)(total_clusters - (s32)reserve) < needed_clusters) {
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
        return -101;
    }

    g_egutil_card_state.retry_count = 0;
    g_egutil_card_state.step = 8;
    return 0;
}

static s32 egutil_w8_mc_write_handle_sync(s32 sync_res) {
    u32 new_off;

    if (sync_res < 0) {
        if (g_egutil_card_state.retry_count == 2 || sync_res == -8) {
            g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
            g_egutil_card_state.progress = -1;
            return 0;
        }
        g_egutil_card_state.retry_count += 1;
        g_egutil_card_state.step -= 1;
        return 0;
    }

    new_off = (u32)(g_egutil_w8_mc_write_offset + sync_res);
    g_egutil_card_state.retry_count = 0;
    g_egutil_w8_mc_write_offset = (s32)new_off;
    if (new_off < (u32)g_egutil_card_state.data_size) {
        g_egutil_card_state.step = 10;
    } else {
        g_egutil_card_state.step += 1;
    }
    return 0;
}

s32 EgUtil_McWriteStep(void) {
    s32 step = g_egutil_card_state.step;
    s32 port = g_egutil_card_state.port;
    s32 slot = g_egutil_card_state.slot;
    s32 ret;
    s32 sync_res;
    s32 err;
    s32 rem;

    if ((u32)step >= 0x67U) {
        return 0;
    }

    switch (step) {
    case 0:
        g_egutil_w8_mc_fd = 0;
        g_egutil_w8_mc_write_offset = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 1:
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
        if (err == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (err == EGUTIL_W8_MC_STATUS_IO_ERR) {
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return -10;

    case 2:
        if (g_egutil_card_state.card_type[port][slot] != 2) {
            g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
            return -4;
        }
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 3:
        if (SCE__sceMcGetDir(port, slot, g_egutil_card_state.path, 0U, 1, &g_egutil_mc_dir_entry) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count != 2) {
            g_egutil_card_state.retry_count += 1;
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_IO_ERR;
        return -1;

    case 4:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count != 2) {
                g_egutil_card_state.retry_count += 1;
                g_egutil_card_state.step -= 1;
                return 0;
            }
            if (sync_res == -2) {
                g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_NO_ENTRY;
                return sync_res;
            }
            if (sync_res == -4) {
                g_egutil_mc_dir_entry.file_size = 0;
                g_egutil_card_state.step += 1;
                return 0;
            }
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_IO_ERR;
            return sync_res;
        }
        if (sync_res == 0) {
            g_egutil_mc_dir_entry.file_size = 0;
        }
        g_egutil_card_state.step += 1;
        return 0;

    case 5:
        return egutil_w8_mc_write_check_space(port, slot);

    case 8:
        if (SCE__sceMcOpen(port, slot, g_egutil_card_state.path, 0x203) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count != 2) {
            g_egutil_card_state.retry_count += 1;
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
        return -11;

    case 9:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2) {
                MemCard_SetErrorState(sync_res);
                if (g_egutil_card_state.error_code == EGUTIL_W8_MC_STATUS_IO_ERR) {
                    g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
                }
                g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
                g_egutil_card_state.progress = -1;
                return 0;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        g_egutil_w8_mc_fd = sync_res;
        g_egutil_card_state.step += 1;
        return 0;

    case 10:
        rem = g_egutil_card_state.data_size - g_egutil_w8_mc_write_offset;
        g_egutil_w8_mc_write_chunk = (rem < 0x401) ? rem : 0x400;
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 11:
        if (SCE__sceMcWrite(
                g_egutil_w8_mc_fd,
                &g_egutil_card_state.src_buf[g_egutil_w8_mc_write_offset],
                g_egutil_w8_mc_write_chunk
            ) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
            g_egutil_card_state.progress = -1;
            return 0;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 12:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        return egutil_w8_mc_write_handle_sync(sync_res);

    case 13:
        if (SCE__sceMcClose(g_egutil_w8_mc_fd) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
            g_egutil_card_state.progress = -1;
            return 0;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 14:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2) {
                g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
                return sync_res;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_OK;
        return 1;

    case 100:
        if (g_egutil_w8_mc_fd < 0) {
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
            g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
            return -999;
        }
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 101:
        if (SCE__sceMcClose(g_egutil_w8_mc_fd) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
            return -999;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 102:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return -999;

    default:
        return 0;
    }
}

static s32 egutil_w8_mc_copy_open_host(s32 port, s32 slot) {
    s32 dir_size = g_egutil_mc_dir_entry.file_size;
    s32 free_clusters = g_egutil_card_state.card_free[port][slot];
    s32 total_clusters = free_clusters + (s32)(((u32)dir_size + 0x3FFU) >> 10);
    char host_path_buf[0x40];
    s32 host_fd;
    s32 file_size;
    s32 needed_clusters;
    s32 reserve;

    if (dir_size == 0 && total_clusters < 3) {
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_NO_SPACE;
        return -6;
    }

    strcpy(host_path_buf, g_egutil_card_state.host_path);
    host_fd = SCE__sceOpen(host_path_buf, 1);
    g_egutil_w8_host_fd = host_fd;
    if (host_fd < 0) {
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return host_fd;
    }

    if (g_egutil_card_state.host_size != 0) {
        g_egutil_w8_host_file_size = g_egutil_card_state.host_size;
    } else {
        g_egutil_w8_host_file_size = SCE__sceLseek(host_fd, 0, 2);
        SCE__sceLseek(g_egutil_w8_host_fd, 0, 0);
    }

    file_size = g_egutil_w8_host_file_size;
    needed_clusters = ((file_size + 0x3FF < 0) ? (file_size + 0x7FE) : (file_size + 0x3FF)) >> 10;
    reserve = (g_egutil_mc_dir_entry.file_size == 0) ? 2 : 0;
    if ((total_clusters - reserve) < needed_clusters) {
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return -101;
    }

    g_egutil_card_state.step = 8;
    g_egutil_card_state.retry_count = 0;
    return 0;
}

s32 EgUtil_McCopyFileStep(void) {
    s32 step = g_egutil_card_state.step;
    s32 port = g_egutil_card_state.port;
    s32 slot = g_egutil_card_state.slot;
    s32 ret;
    s32 sync_res;
    s32 err;
    s32 read_len;
    s32 new_written;

    if ((u32)step >= 0x67U) {
        return 0;
    }

    switch (step) {
    case 0:
        g_egutil_w8_mc_fd = 0;
        g_egutil_card_state.retry_count = 0;
        g_egutil_w8_host_file_size = 0;
        g_egutil_card_state.step += 1;
        g_egutil_w8_copy_written = 0;
        return 0;

    case 1:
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
        if (err == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return -10;

    case 2:
        if (g_egutil_card_state.card_type[port][slot] != 2) {
            g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
            return -4;
        }
        g_egutil_card_state.step += 1;
        return 0;

    case 3:
        if (SCE__sceMcGetDir(port, slot, g_egutil_card_state.path, 0U, 1, &g_egutil_mc_dir_entry) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count != 2) {
            g_egutil_card_state.retry_count += 1;
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_IO_ERR;
        return -1;

    case 4:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count != 2) {
                g_egutil_card_state.retry_count += 1;
                g_egutil_card_state.step -= 1;
                return 0;
            }
            if (sync_res == -2) {
                g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_NO_ENTRY;
                return sync_res;
            }
            if (sync_res == -4) {
                g_egutil_mc_dir_entry.file_size = 0;
                g_egutil_card_state.step += 1;
                return 0;
            }
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_IO_ERR;
            return sync_res;
        }
        if (sync_res == 0) {
            g_egutil_mc_dir_entry.file_size = 0;
        }
        g_egutil_card_state.step += 1;
        return 0;

    case 5:
        return egutil_w8_mc_copy_open_host(port, slot);

    case 8:
        if (SCE__sceMcOpen(port, slot, g_egutil_card_state.path, 0x203) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count != 2) {
            g_egutil_card_state.retry_count += 1;
            return 0;
        }
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
        return -11;

    case 9:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2) {
                MemCard_SetErrorState(sync_res);
                if (g_egutil_card_state.error_code == EGUTIL_W8_MC_STATUS_IO_ERR) {
                    g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
                }
                g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
                g_egutil_card_state.progress = -1;
                return 0;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        g_egutil_w8_mc_fd = sync_res;
        g_egutil_card_state.step += 1;
        return 0;

    case 10:
        read_len = SCE__sceRead(g_egutil_w8_host_fd, g_egutil_w8_mc_work_buf, 0x400);
        g_egutil_w8_host_read_len = read_len;
        if (read_len <= 0) {
            g_egutil_card_state.step = 13;
            return 0;
        }
        g_egutil_card_state.retry_count = 0;
        g_egutil_card_state.step += 1;
        return 0;

    case 11:
        if (SCE__sceMcWrite(g_egutil_w8_mc_fd, g_egutil_w8_mc_work_buf, g_egutil_w8_host_read_len) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
            g_egutil_card_state.progress = -1;
            return 0;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 12:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2 || sync_res == -8) {
                g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
                g_egutil_card_state.progress = -1;
                return 0;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        new_written = g_egutil_w8_copy_written + g_egutil_w8_host_read_len;
        g_egutil_card_state.retry_count = 0;
        g_egutil_w8_copy_written = new_written;
        if (new_written < g_egutil_w8_host_file_size) {
            g_egutil_card_state.step -= 2;
        } else {
            g_egutil_card_state.step += 1;
        }
        return 0;

    case 13:
        SCE__sceClose(g_egutil_w8_host_fd);
        g_egutil_card_state.step += 1;
        return 0;

    case 14:
        if (SCE__sceMcClose(g_egutil_w8_mc_fd) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.step = EGUTIL_W8_MC_STEP_ABORT;
            g_egutil_card_state.progress = -1;
            return 0;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 15:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        if (sync_res < 0) {
            if (g_egutil_card_state.retry_count == 2) {
                g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
                g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
                return sync_res;
            }
            g_egutil_card_state.retry_count += 1;
            g_egutil_card_state.step -= 1;
            return 0;
        }
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_OK;
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return 1;

    case 100:
        if (g_egutil_w8_host_fd != 0) {
            SCE__sceClose(g_egutil_w8_host_fd);
        }
        if (g_egutil_w8_mc_fd < 0) {
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
            g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
            return -999;
        }
        g_egutil_card_state.retry_count = 0;
        return 0;

    case 101:
        if (SCE__sceMcClose(g_egutil_w8_mc_fd) == 0) {
            g_egutil_card_state.step += 1;
            return 0;
        }
        if (g_egutil_card_state.retry_count == 2) {
            g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
            g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
            return -999;
        }
        g_egutil_card_state.retry_count += 1;
        return 0;

    case 102:
        if (SCE__sceMcSync(1, NULL, &sync_res) == 0) {
            return 0;
        }
        g_egutil_card_state.error_code = EGUTIL_W8_MC_STATUS_SAVE_ERR;
        g_egutil_card_state.active_cmd = EGUTIL_W8_MC_CMD_NONE;
        return -999;

    default:
        return 0;
    }
}

static void egutil_w8_pad_probe_mode(EgUtilW8PadSlot *pad_slot, s32 port, s32 slot) {
    s32 mode;
    s32 sub_mode;

    pad_slot->lock_mode = 0xFFU;
    if (pad_slot->pad_state == 0) {
        return;
    }
    mode = SCE__scePadInfoMode(port, slot, 1, 0);
    if (mode == 0) {
        return;
    }
    sub_mode = SCE__scePadInfoMode(port, slot, 2, 0);
    pad_slot->capabilities = 0U;
    pad_slot->force_read_flag = 0U;
    if (sub_mode > 0) {
        mode = sub_mode;
    }
    if (mode < 7) {
        if (mode == 2 || mode == 3) {
            pad_slot->step = 0x28U;
        }
        return;
    }
    if (mode == 7) {
        pad_slot->step = 0x46U;
    }
}

static void egutil_w8_pad_configure_caps(EgUtilW8PadSlot *pad_slot, s32 port, s32 slot, u8 cur_step) {
    s32 act_count;
    u8 target;

    if (cur_step == 0x28U) {
        if (SCE__scePadInfoMode(port, slot, 4, -1) != 0) {
            pad_slot->capabilities |= 1U;
        }
    } else {
        pad_slot->capabilities |= 1U;
    }

    act_count = SCE__scePadInfoAct(port, slot, -1, 0);
    pad_slot->act_count = act_count;
    if (act_count != 0) {
        pad_slot->capabilities |= 2U;
    }
    if (SCE__scePadInfoPressMode(port, slot) == 1) {
        pad_slot->capabilities |= 4U;
    }

    target = pad_slot->target_mode;
    if ((pad_slot->capabilities & 1U) != 0U && (target == 1U || target == 2U)) {
        pad_slot->step = 0x6EU;
        return;
    }
    if (target != 0U) {
        pad_slot->step = (cur_step != 0x28U) ? 0xFEU : 0xFDU;
        return;
    }
    pad_slot->step = 0x64U;
}

static void egutil_w8_pad_send_act_align(EgUtilW8PadSlot *pad_slot, s32 port, s32 slot) {
    u8 align_buf[6];
    s32 i;

    for (i = 0; i < 6; i += 1) {
        align_buf[i] = 0xFFU;
        pad_slot->act_direct[i] = 0U;
    }
    for (i = 0; i < pad_slot->act_count; i += 1) {
        align_buf[i] = (u8)i;
    }
    if (SCE__scePadSetActAlign(port, slot, align_buf) == 1) {
        pad_slot->step += 1U;
    }
}

static void egutil_w8_pad_read_and_update(EgUtilW8PadSlot *pad_slot, s32 port, s32 slot) {
    u16 prev_held;
    s32 read_ret;

    if (pad_slot->force_read_flag == 0U && (pad_slot->capabilities & 2U) != 0U) {
        pad_slot->saved_step = pad_slot->step;
        pad_slot->step = 0xC8U;
        return;
    }

    prev_held = pad_slot->held_mask;
    read_ret = EgUtil_ReadPadSlot(pad_slot, port, slot);
    if (read_ret == 0) {
        return;
    }
    if (read_ret == -1) {
        pad_slot->step = 0U;
    }
    pad_slot->pressed_mask = (u16)(pad_slot->held_mask & (u16)(~prev_held));
    EgUtil_UpdateButtonRepeat(pad_slot);
    if ((pad_slot->capabilities & 2U) != 0U && pad_slot->pad_state == 6) {
        SCE__scePadSetActDirect(port, slot, pad_slot->act_direct);
    }
}

static void egutil_w8_pad_step_slot(s32 port, s32 slot) {
    EgUtilW8PadSlot *pad_slot = &g_egutil_channel_slots[port][slot];
    s32 pad_state;
    s32 req_state;
    u8 cur_step;
    u8 target;

    pad_state = SCE__scePadGetState(port, slot);
    pad_slot->pad_state = pad_state;
    if (pad_state == 0) {
        pad_slot->step = 0U;
    }

    req_state = SCE__scePadGetReqState(port, slot);
    pad_slot->req_state = req_state;
    cur_step = pad_slot->step;

    switch (cur_step) {
    case 0x00U:
        egutil_w8_pad_probe_mode(pad_slot, port, slot);
        break;

    case 0x28U:
    case 0x46U:
        egutil_w8_pad_configure_caps(pad_slot, port, slot, cur_step);
        break;

    case 0x64U:
        if (SCE__scePadSetMainMode(port, slot, 0, (s32)pad_slot->main_mode_lock) == 1) {
            pad_slot->step = 0x65U;
        }
        break;

    case 0x65U:
        if (req_state == 1) {
            pad_slot->step = 0x64U;
        }
        if (pad_slot->req_state == 0 && (pad_slot->pad_state == 6 || pad_slot->pad_state == 2)) {
            pad_slot->step = 0xFDU;
            pad_slot->force_read_flag = 0U;
        }
        break;

    case 0x6EU:
        if (SCE__scePadSetMainMode(port, slot, 1, (s32)pad_slot->main_mode_lock) == 1) {
            pad_slot->step = 0x6FU;
        }
        break;

    case 0x6FU:
        if (req_state == 1) {
            pad_slot->step = 0x6EU;
        }
        if (pad_slot->req_state == 0 && (pad_slot->pad_state == 6 || pad_slot->pad_state == 2)) {
            pad_slot->force_read_flag = 0U;
            if (SCE__scePadInfoPressMode(port, slot) == 1) {
                pad_slot->capabilities |= 4U;
            }
            pad_slot->step = 0xFEU;
        }
        break;

    case 0x78U:
        if (SCE__internal_sub_001C5590(port, slot) == 1) {
            pad_slot->step = 0x79U;
        }
        break;

    case 0x79U:
        if (req_state == 1) {
            pad_slot->step = 0x78U;
        }
        if (pad_slot->req_state == 0 && (pad_slot->pad_state == 6 || pad_slot->pad_state == 2)) {
            pad_slot->step = 0xFFU;
        }
        break;

    case 0x82U:
        if (SCE__internal_sub_001C55B0(port, slot) == 1) {
            pad_slot->step = 0x83U;
        }
        break;

    case 0x83U:
        if (req_state == 1) {
            pad_slot->step = 0x82U;
        }
        if (pad_slot->req_state == 0 && (pad_slot->pad_state == 6 || pad_slot->pad_state == 2)) {
            pad_slot->step = 0xFEU;
        }
        break;

    case 0xC8U:
        egutil_w8_pad_send_act_align(pad_slot, port, slot);
        break;

    case 0xC9U:
        if (req_state == 1) {
            pad_slot->step = 0xC8U;
        }
        if (pad_slot->req_state == 0) {
            pad_slot->force_read_flag = 1U;
            pad_slot->step = pad_slot->saved_step;
        }
        break;

    case 0xFDU:
        target = pad_slot->target_mode;
        if (target == 0U) {
            pad_slot->target_mode = 0xFFU;
            target = 0xFFU;
        }
        if (target == 1U || target == 2U) {
            pad_slot->step = 0U;
            pad_slot->lock_mode = 0xFFU;
            break;
        }
        pad_slot->lock_mode = 0U;
        egutil_w8_pad_read_and_update(pad_slot, port, slot);
        break;

    case 0xFEU:
        target = pad_slot->target_mode;
        if (target == 1U) {
            pad_slot->target_mode = 0xFFU;
            target = 0xFFU;
        }
        if (target == 0U) {
            pad_slot->step = 0U;
            pad_slot->lock_mode = 0xFFU;
            break;
        }
        if (target == 2U) {
            pad_slot->step = 0x78U;
            pad_slot->lock_mode = 0xFFU;
            break;
        }
        pad_slot->lock_mode = 1U;
        egutil_w8_pad_read_and_update(pad_slot, port, slot);
        break;

    case 0xFFU:
        target = pad_slot->target_mode;
        if (target == 2U) {
            pad_slot->target_mode = 0xFFU;
            target = 0xFFU;
        }
        if (target < 2U) {
            pad_slot->step = 0x82U;
            pad_slot->lock_mode = 0xFFU;
            break;
        }
        pad_slot->lock_mode = 2U;
        egutil_w8_pad_read_and_update(pad_slot, port, slot);
        break;

    default:
        break;
    }
}

void EgUtil_PollPadSlots(void) {
    s32 port;
    s32 slot;

    for (port = 0; port < 2; port += 1) {
        for (slot = 0; slot < 4; slot += 1) {
            if (((g_egutil_w8_pad_port_mask[port] >> slot) & 1) != 0) {
                egutil_w8_pad_step_slot(port, slot);
            }
        }
    }
}
