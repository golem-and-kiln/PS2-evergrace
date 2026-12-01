#include "common.h"
#include "util/movie_frame_packet.h"

u32 EgUtil_BuildMovieFramePacket(EgUtilMovieDisplay *disp, u32 dma_buf, u32 tex_buf, s32 field_idx) {
    EgUtilGsRect dst_rect;
    EgUtilGsRect uv_rect;
    u32 pkt_addr;
    s32 disp_w;
    s32 disp_h;
    s32 tex_w;
    s32 tex_h;
    s32 half_h;
    s32 tbw_blocks;
    s32 vram_pages;
    s32 tbp;
    s32 tile_cols;
    s32 tile_rows;
    s32 col;
    s32 row;

    disp_w = disp->disp_w;
    disp_h = disp->disp_h;
    tex_w = disp->tex_w;
    tex_h = disp->tex_h;

    tile_cols = tex_w >> 4;
    tile_rows = tex_h >> 4;
    half_h = disp_h / 2;
    tbw_blocks = (disp_w + 63) / 64;
    vram_pages = (half_h + 31) / 32;
    tbp = vram_pages * (tbw_blocks << 6);
    pkt_addr = (dma_buf & EGUTIL_EE_PHYS_MASK) | EGUTIL_EE_UNCACHED_BIT;

    if (field_idx == 0) {
        dst_rect.x0 = disp->disp_x << 4;
        dst_rect.y0 = (disp->disp_y + (vram_pages << 5)) << 4;
        dst_rect.x1 = disp_w << 4;
        dst_rect.y1 = half_h << 4;
        uv_rect.x0 = 8;
        uv_rect.y0 = 0x18;
        uv_rect.x1 = tex_w << 4;
        uv_rect.y1 = tex_h << 4;

        pkt_addr = GsPacket_AddDmaTag(pkt_addr, 0, 0U, 0, 1, 0, 3);
        pkt_addr = GsPacket_AddGifTag(pkt_addr, 0xEU, 1, 0, 0, 0, 0, 2);
        pkt_addr = GsPacket_AddBitbltbuf(pkt_addr, tbp, tbw_blocks, 0);
        pkt_addr = GsPacket_AddTrxreg(pkt_addr, 0x10, 0x10);

        for (col = 0; col < tile_cols; col += 1) {
            for (row = 0; row < tile_rows; row += 1) {
                pkt_addr = GsPacket_AddDmaTag(pkt_addr, 0, 0U, 0, 1, 0, 4);
                pkt_addr = GsPacket_AddGifTag(pkt_addr, 0xEU, 1, 0, 0, 0, 0, 2);
                pkt_addr = GsPacket_AddTrxpos(pkt_addr, 0, col << 4, row << 4);
                pkt_addr = GsPacket_AddTrxdir(pkt_addr, 0);
                pkt_addr = GsPacket_AddGifTag(pkt_addr, 0U, 0, 2, 0, 0, 0, 0x40);
                pkt_addr = GsPacket_AddDmaTag(pkt_addr, 0, tex_buf & EGUTIL_EE_PHYS_MASK, 0, 3, 0, 0x40);
                tex_buf += EGUTIL_MOVIE_TILE_BYTES;
            }
        }
    } else {
        dst_rect.x0 = disp->disp_x << 4;
        dst_rect.y0 = disp->disp_y << 4;
        dst_rect.x1 = disp_w << 4;
        dst_rect.y1 = half_h << 4;
        uv_rect.x0 = 8;
        uv_rect.y0 = 8;
        uv_rect.x1 = tex_w << 4;
        uv_rect.y1 = tex_h << 4;
    }

    pkt_addr = GsPacket_AddDmaTag(pkt_addr, 0, 0U, 0, 7, 0, 9);
    pkt_addr = GsPacket_AddGifTag(pkt_addr, 0xEU, 1, 0, 0, 0, 1, 8);
    pkt_addr = GsPacket_AddTexflush(pkt_addr);
    pkt_addr = GsPacket_AddTex0(pkt_addr, tbp, tbw_blocks, 0, 10, 10, 0, 1, 0, 0, 0, 0, 0);
    pkt_addr = GsPacket_AddTex1(pkt_addr, 0, 0, 1, 1, 0, 0, 0);
    return GsPacket_AddTexturedSprite(pkt_addr, &dst_rect, &uv_rect);
}

s32 EgUtil_InitMoviePlayer(const char *movie_path) {
    EgUtilThreadParam thread_param;
    u32 step_dma;
    u32 step_tex;
    s32 file_desc;
    s32 i;

    *EGUTIL_DMAC_CTRL |= EGUTIL_DMAC_CTRL_ENABLE_MASK;
    *EGUTIL_DMAC_STAT = EGUTIL_DMAC_STAT_VIF1_MASK;

    EgUtil_ResetRingBuffer(g_egutil_movie_mem.ctx_buf);
    MovieVideo_Init(
        &g_egutil_movie_video_state,
        g_egutil_movie_mem.video_buf,
        0x13B800,
        g_egutil_movie_mem.ring_a,
        g_egutil_movie_mem.ring_b,
        0x80,
        g_egutil_movie_mem.work_buf,
        0x280
    );
    MovieAudio_Init(&g_egutil_movie_audio_state, g_egutil_movie_mem.audio_buf, 0xC000, 0x6000);
    MovieVideo_AddStrCallback(&g_egutil_movie_video_state, 0, 0, Movie_VideoCallback, g_egutil_movie_mem.ctx_buf);

    if (g_egutil_movie_audio_enabled != 0) {
        MovieVideo_AddStrCallback(&g_egutil_movie_video_state, 2, 0, Movie_AudioCallback, g_egutil_movie_mem.ctx_buf);
    }

    MovieOut_Init(
        &g_egutil_movie_ring_state,
        (g_egutil_movie_mem.frame_dma_buf & EGUTIL_EE_PHYS_MASK) | EGUTIL_EE_UNCACHED_BIT,
        g_egutil_movie_mem.frame_tex_buf,
        5
    );

    for (i = 0; i < g_egutil_movie_ring_state.frame_count; i += 1) {
        step_dma = (u32)i * EGUTIL_MOVIE_RING_DMA_STRIDE;
        step_tex = (u32)i * EGUTIL_MOVIE_RING_TEX_STRIDE;
        EgUtil_BuildMovieFramePacket(
            &g_egutil_movie_display,
            g_egutil_movie_ring_state.dma_base + step_dma + 0x40U,
            g_egutil_movie_ring_state.tex_base + step_tex,
            0
        );
        EgUtil_BuildMovieFramePacket(
            &g_egutil_movie_display,
            g_egutil_movie_ring_state.dma_base + step_dma + EGUTIL_MOVIE_FIELD_DMA_OFFSET,
            g_egutil_movie_ring_state.tex_base + step_tex,
            1
        );
    }

    thread_param.entry = Movie_IdleThread;
    thread_param.stack = g_egutil_movie_mem.thread_stack_a;
    thread_param.stack_size = 0x800;
    thread_param.gp_reg = &g_egutil_gp_base;
    thread_param.init_priority = 0;
    thread_param.option = 0U;
    g_egutil_movie_io_thread_id = CreateThread(&thread_param);
    StartThread(g_egutil_movie_io_thread_id, NULL);

    thread_param.entry = MovieVideo_Main;
    thread_param.stack = g_egutil_movie_mem.thread_stack_b;
    thread_param.stack_size = 0x4000;
    thread_param.gp_reg = &g_egutil_gp_base;
    thread_param.init_priority = 0;
    thread_param.option = 0U;
    g_egutil_movie_video_thread_id = CreateThread(&thread_param);
    StartThread(g_egutil_movie_video_thread_id, &g_egutil_movie_video_state);

    file_desc = EgUtil_OpenFileWithSize(movie_path, &g_egutil_movie_file_size);
    if (file_desc < 0) {
        Exit(1);
    }
    g_egutil_movie_file_fd = file_desc;

    g_egutil_movie_video_state.vblank_handler_id = AddIntcHandler(2, EgUtil_MovieVblankHandler, 0);
    SCE__internal_sub_001BEEE8(2);
    g_egutil_movie_video_state.dmac_handler_id = AddDmacHandler(2, EgUtil_MovieDmacHandler, 0);
    return SCE__internal_sub_001BEFB8(2);
}
