#include "util/mc_queue_movie.h"
#include <string.h>

static void egutil_w6_wrap_angle_pair(McQueueMovieEgUtilVec3 *target, McQueueMovieEgUtilVec3 *current) {
    s32 idx;
    f32 target_angle;
    f32 cur_angle;
    f32 delta;

    for (idx = 0; idx < 3; idx++) {
        target_angle = EgUtil_WrapAngle(target->comp[idx]);
        cur_angle = EgUtil_WrapAngle(current->comp[idx]);
        delta = target_angle - cur_angle;
        if (delta <= 0.0f) {
            delta = -delta;
        }
        if (delta > EGUTIL_W6_PI) {
            if (cur_angle < target_angle) {
                target_angle -= EGUTIL_W6_TWO_PI;
            } else {
                target_angle += EGUTIL_W6_TWO_PI;
            }
        }
        target->comp[idx] = target_angle;
        current->comp[idx] = cur_angle;
    }
}

static s32 egutil_w6_copy_split_span(
    u8 *dst_a,
    s32 cap_a,
    u8 *dst_b,
    s32 cap_b,
    const u8 *src_a,
    s32 len_a,
    const u8 *src_b,
    s32 len_b) {
    s32 total_len;
    s32 rem_a;

    total_len = len_a + len_b;
    if ((cap_a + cap_b) < total_len) {
        return 0;
    }
    if (len_a < cap_a) {
        rem_a = cap_a - len_a;
        memcpy(dst_a, src_a, (u32)len_a);
        if (len_b < rem_a) {
            memcpy(dst_a + len_a, src_b, (u32)len_b);
        } else {
            memcpy(dst_a + len_a, src_b, (u32)rem_a);
            memcpy(dst_b, src_b + rem_a, (u32)(len_b - rem_a));
        }
    } else {
        memcpy(dst_a, src_a, (u32)cap_a);
        memcpy(dst_b, src_a + cap_a, (u32)(len_a - cap_a));
        memcpy(dst_b + (len_a - cap_a), src_b, (u32)len_b);
    }
    return total_len;
}

static s32 egutil_w6_mc_check_ready(s32 port, s32 slot) {
    if (g_egutil_card_state.op.active != 0) {
        return EGUTIL_MC_STATUS_BUSY;
    }
    if (((u32)port >= 3U) || ((u32)slot >= 5U)) {
        return EGUTIL_MC_STATUS_BAD_ARG;
    }
    return 0;
}

static s32 egutil_w6_mc_begin(s32 port, s32 slot, s32 active, s32 status_code, const char *path) {
    s32 rc;

    rc = egutil_w6_mc_check_ready(port, slot);
    if (rc != 0) {
        return rc;
    }
    g_egutil_card_state.op.status_code = status_code;
    g_egutil_card_state.op.active = active;
    g_egutil_card_state.op.port = port;
    g_egutil_card_state.op.slot = slot;
    g_egutil_card_state.op.path = path;
    g_egutil_card_state.op.step = 0;
    g_egutil_card_state.op.reserved_90 = 0;
    return 0;
}

s32 EgUtil_StepAngleVec3Linear(McQueueMovieEgUtilVec3 *target, McQueueMovieEgUtilVec3 *current, f32 ratio, f32 min_step) {
    egutil_w6_wrap_angle_pair(target, current);
    return EgWorld_LerpStepVec3Towards(target, current, ratio, min_step);
}

s32 EgUtil_StepAngleVec3Smooth(McQueueMovieEgUtilVec3 *target, McQueueMovieEgUtilVec3 *current, f32 ratio, f32 min_step, f32 max_step) {
    egutil_w6_wrap_angle_pair(target, current);
    return EgWorld_ClampedLerpStepVec3Towards(target, current, ratio, min_step, max_step);
}

u32 EgUtil_MovieHeapAlloc(u32 alloc_size, u32 align) {
    u32 aligned_ptr;

    if (align == 0U) {
        return 0U;
    }
    aligned_ptr = ((g_egutil_movie_mem.heap_cur + align - 1U) / align) * align;
    if (g_egutil_movie_mem.heap_end < aligned_ptr) {
        return 0U;
    }
    g_egutil_movie_mem.heap_cur = aligned_ptr + alloc_size;
    return aligned_ptr;
}

s32 EgUtil_StartMovieSession(const char *movie_path, u32 heap_base, u32 heap_size, s32 audio_flag, s32 callback_arg) {
    Movie_HeapInit(heap_base, heap_size);
    g_egutil_movie_mem.thread_stack_a = EgUtil_MovieHeapAlloc(0x800U, 0x40U);
    g_egutil_movie_mem.thread_stack_b = EgUtil_MovieHeapAlloc(0x4000U, 0x40U);
    g_egutil_movie_mem.video_buf = EgUtil_MovieHeapAlloc(0x13B800U, 0x40U);
    g_egutil_movie_mem.audio_buf = EgUtil_MovieHeapAlloc(0xC000U, 0x40U);
    g_egutil_movie_mem.ring_a = EgUtil_MovieHeapAlloc(0x40000U, 0x40U);
    g_egutil_movie_mem.ring_b = EgUtil_MovieHeapAlloc(0x810U, 0x40U);
    g_egutil_movie_mem.frame_dma_buf = EgUtil_MovieHeapAlloc(0x578000U, 0x40U);
    g_egutil_movie_mem.frame_tex_buf = EgUtil_MovieHeapAlloc(0x29B440U, 0x40U);
    g_egutil_movie_mem.work_buf = EgUtil_MovieHeapAlloc(0x3C00U, 0x40U);
    g_egutil_movie_mem.reserved_34 = EgUtil_MovieHeapAlloc(0x100U, 0x40U);
    g_egutil_movie_mem.ctx_buf = EgUtil_MovieHeapAlloc(0x5000CU, 0x40U);

    EgUtil_InitMovieDisplay(&g_egutil_movie_display, 0, 0, 640, 448, 640, 448);
    MovieDisplay_Clear(&g_egutil_movie_display, 0);
    EgUtil_StartMoviePlayback(movie_path, audio_flag, callback_arg);
    EgUtil_MovieDisplayNoop(&g_egutil_movie_display);
    return 0;
}

s32 EgUtil_StartMoviePlayback(const char *movie_path, s32 audio_flag, s32 callback_arg) {
    EgUtil_InitMoviePlayer(movie_path);
    EgUtil_RunMovieLoop(
        &g_egutil_movie_video_state,
        g_egutil_movie_mem.ctx_buf,
        g_egutil_movie_file_fd,
        g_egutil_movie_file_size,
        audio_flag,
        callback_arg);
    EgUtil_ShutdownMoviePlayer();
    return g_egutil_movie_playback_status;
}

s32 EgUtil_CopyVideoRingBuffers(
    u8 *dst_a,
    s32 cap_a,
    u8 *dst_b,
    s32 cap_b,
    const u8 *src_a,
    s32 len_a,
    const u8 *src_b,
    s32 len_b) {
    return egutil_w6_copy_split_span(dst_a, cap_a, dst_b, cap_b, src_a, len_a, src_b, len_b);
}

s32 EgUtil_CopyAudioRingBuffers(
    u8 *dst_a,
    s32 cap_a,
    u8 *dst_b,
    s32 cap_b,
    const u8 *src_a,
    s32 len_a,
    const u8 *src_b,
    s32 len_b) {
    return egutil_w6_copy_split_span(dst_a, cap_a, dst_b, cap_b, src_a, len_a, src_b, len_b);
}

s32 EgUtil_InitMovieDisplay(EgUtilMovieDisplay *disp, s32 disp_x, s32 disp_y, s32 disp_w, s32 disp_h, s32 tex_w, s32 tex_h) {
    s32 half_disp_h;
    s32 half_h_blocks;
    s32 disp_w_blocks;
    s32 frame_fbw;
    u32 pkt_phys;
    u32 pkt;

    g_egutil_movie_disp_zero_0 = 0;
    half_disp_h = disp_h / 2;
    g_egutil_movie_disp_zero_1 = 0;
    g_egutil_movie_disp_zero_2 = 0;
    g_egutil_movie_disp_zero_3 = 0;
    g_egutil_movie_disp_zero_4 = 0;

    half_h_blocks = (((half_disp_h + 31) >= 0 ? (half_disp_h + 31) : (half_disp_h + 62)) >> 5) << 11;
    disp_w_blocks = ((disp_w + 63) >= 0 ? (disp_w + 63) : (disp_w + 126)) >> 6;

    disp->disp_x = disp_x;
    disp->disp_y = disp_y;
    disp->disp_w = disp_w;
    disp->disp_h = disp_h;
    disp->tex_w = tex_w;
    disp->tex_h = tex_h;
    disp->fb_base_addr = 0;
    disp->tag_qwc = (s32)(disp_w_blocks * half_h_blocks) >> 11;

    SCE__sceGsResetGraph(0, 1, 2, 1);
    SCE__sceGsSetDefDispEnv(disp, 0, (s16)disp_w, (s16)half_disp_h, 0, 0);

    disp->dispfb_word = (disp->dispfb_word & ~0x7E00U) | (((u32)disp_w_blocks & 0x3FU) << 9);
    sceGsPutDispEnv(disp);

    pkt_phys = EGUTIL_PHYS_ADDR(EGUTIL_MOVIE_GIF_PKT_ADDR);
    pkt = GsPacket_AddGifTag(EGUTIL_UNCACHED_ADDR(EGUTIL_MOVIE_GIF_PKT_ADDR), 0xEU, 1, 0, 0, 0, 1, 5);
    pkt = GsPacket_AddPrmodecont(pkt, 1);
    pkt = GsPacket_AddXyOffset(pkt, 0, 0);
    frame_fbw = ((disp->disp_w + 63) >= 0 ? (disp->disp_w + 63) : (disp->disp_w + 126)) >> 6;
    pkt = GsPacket_AddFrame(pkt, disp->fb_base_addr, frame_fbw, 0, 0);
    pkt = GsPacket_AddTest(pkt, 0, 0, 0, 0, 0, 0, 0, 0);
    GsPacket_AddClamp(pkt, 1, 1, 0, 0, 0, 0);

    *EGUTIL_GIF_D2_MADR = pkt_phys;
    *EGUTIL_GIF_D2_QWC = 6U;
    *EGUTIL_GIF_D2_CHCR = 0x100U;
    return sceGsSyncPath(0, 0);
}

void EgUtil_MovieDisplayNoop(EgUtilMovieDisplay *disp) {
    (void)disp;
}

s32 EgUtil_McQueueGetDir(s32 port, s32 slot, const char *path, u32 dir_mode, s32 max_entries, EgUtilMcDirEntry *dir_table) {
    s32 rc;

    rc = egutil_w6_mc_check_ready(port, slot);
    if (rc != 0) {
        return rc;
    }
    g_egutil_card_state.op.dir_table = dir_table;
    g_egutil_card_state.op.active = EGUTIL_MC_CMD_GETDIR;
    g_egutil_card_state.op.port = port;
    g_egutil_card_state.op.slot = slot;
    g_egutil_card_state.op.path = path;
    g_egutil_card_state.op.dir_mode = dir_mode;
    g_egutil_card_state.op.dir_max_entries = max_entries;
    g_egutil_card_state.op.step = 0;
    return 0;
}

s32 EgUtil_McQueueCmd5(s32 port, s32 slot, const char *path, void *data_ptr, u32 mode) {
    s32 rc;

    rc = egutil_w6_mc_begin(port, slot, EGUTIL_MC_CMD_OP5, EGUTIL_MC_STATUS_ACTIVE, path);
    if (rc != 0) {
        return rc;
    }
    g_egutil_card_state.op.data_ptr = data_ptr;
    g_egutil_card_state.op.dir_mode = mode;
    return 0;
}

s32 EgUtil_McQueueCmd6(s32 port, s32 slot, const char *path, u32 param_b4, u32 mode) {
    s32 rc;

    rc = egutil_w6_mc_begin(port, slot, EGUTIL_MC_CMD_OP6, EGUTIL_MC_STATUS_ALT, path);
    if (rc != 0) {
        return rc;
    }
    g_egutil_card_state.op.extra_b4 = param_b4;
    g_egutil_card_state.op.dir_mode = mode;
    return 0;
}

s32 EgUtil_McQueueCmd7(s32 port, s32 slot, const char *path, void *data_ptr, u32 mode) {
    s32 rc;

    rc = egutil_w6_mc_begin(port, slot, EGUTIL_MC_CMD_OP7, EGUTIL_MC_STATUS_ACTIVE, path);
    if (rc != 0) {
        return rc;
    }
    g_egutil_card_state.op.data_ptr = data_ptr;
    g_egutil_card_state.op.dir_mode = mode;
    return 0;
}

s32 EgUtil_McQueueCmd8(s32 port, s32 slot, const char *path, char *cur_dir, s32 max_entries) {
    s32 rc;

    rc = egutil_w6_mc_begin(port, slot, EGUTIL_MC_CMD_OP8, EGUTIL_MC_STATUS_ACTIVE, path);
    if (rc != 0) {
        return rc;
    }
    g_egutil_card_state.op.cur_dir = cur_dir;
    g_egutil_card_state.op.dir_max_entries = max_entries;
    return 0;
}

s32 EgUtil_McQueueCmd12(s32 port, s32 slot, const char *path, u32 param_b4, u32 mode) {
    s32 rc;

    rc = egutil_w6_mc_begin(port, slot, EGUTIL_MC_CMD_OP12, EGUTIL_MC_STATUS_ALT, path);
    if (rc != 0) {
        return rc;
    }
    g_egutil_card_state.op.extra_b4 = param_b4;
    g_egutil_card_state.op.dir_mode = mode;
    return 0;
}
