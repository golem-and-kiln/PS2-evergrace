#ifndef EG_UTIL_MOVIE_FRAME_PACKET_H
#define EG_UTIL_MOVIE_FRAME_PACKET_H

#include "common.h"
#include "util/mc_dir_search.h"

#define EGUTIL_DMAC_CTRL ((volatile u32 *)(u64)0x1000E000U)
#define EGUTIL_DMAC_STAT ((volatile u32 *)(u64)0x1000E010U)
#define EGUTIL_DMAC_CTRL_ENABLE_MASK 0x3U
#define EGUTIL_DMAC_STAT_VIF1_MASK 0x4U

#define EGUTIL_EE_PHYS_MASK 0x0FFFFFFFU
#define EGUTIL_EE_UNCACHED_BIT 0x20000000U
#define EGUTIL_MOVIE_TILE_BYTES 0x400U
#define EGUTIL_MOVIE_RING_DMA_STRIDE 0x85740U
#define EGUTIL_MOVIE_RING_TEX_STRIDE 0x118000U
#define EGUTIL_MOVIE_FIELD_DMA_OFFSET 0x1AB40U

typedef struct EgUtilMovieDisplay {
    u32 gs_disp_cfg[4];
    u32 dispfb_word;
    u32 reserved_14[5];
    s32 fb_base_addr;
    s32 tag_qwc;
    s32 disp_x;
    s32 disp_y;
    s32 disp_w;
    s32 disp_h;
    s32 tex_w;
    s32 tex_h;
} EgUtilMovieDisplay;

typedef struct EgUtilGsRect {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} EgUtilGsRect;

typedef struct EgUtilMovieMemLayout {
    u32 heap_base;
    u32 heap_cur;
    u32 heap_end;
    u32 heap_reserved;
    u32 thread_stack_a;
    u32 thread_stack_b;
    u32 video_buf;
    u32 audio_buf;
    u32 ring_a;
    u32 ring_b;
    u32 frame_dma_buf;
    u32 frame_tex_buf;
    u32 work_buf;
    u32 reserved_34;
    u32 ctx_buf;
} EgUtilMovieMemLayout;

typedef struct EgUtilMovieVideoState {
    u8 state_bytes[0xB0];
    s32 dmac_handler_id;
    s32 vblank_handler_id;
} EgUtilMovieVideoState;

typedef struct EgUtilMovieAudioState {
    u8 state_bytes[0x40];
} EgUtilMovieAudioState;

typedef struct EgUtilMovieRingState {
    u32 tex_base;
    u32 dma_base;
    u32 reserved_08;
    u32 reserved_0c;
    s32 frame_count;
} EgUtilMovieRingState;

typedef struct EgUtilThreadParam {
    s32 status;
    void (*entry)(void *arg);
    u32 stack;
    s32 stack_size;
    void *gp_reg;
    s32 init_priority;
    s32 current_priority;
    u32 attr;
    u32 option;
    s32 wait_type;
    s32 wait_id;
    s32 wakeup_count;
} EgUtilThreadParam;

_Static_assert(sizeof(EgUtilMovieDisplay) == 0x48, "EgUtilMovieDisplay size");
_Static_assert(sizeof(EgUtilGsRect) == 0x10, "EgUtilGsRect size");
_Static_assert(sizeof(EgUtilMovieMemLayout) == 0x3C, "EgUtilMovieMemLayout size");
_Static_assert(sizeof(EgUtilMovieVideoState) == 0xB8, "EgUtilMovieVideoState size");
_Static_assert(sizeof(EgUtilMovieAudioState) == 0x40, "EgUtilMovieAudioState size");
_Static_assert(sizeof(EgUtilMovieRingState) == 0x14, "EgUtilMovieRingState size");

extern EgUtilMovieMemLayout g_egutil_movie_mem;
extern EgUtilMovieVideoState g_egutil_movie_video_state;
extern EgUtilMovieAudioState g_egutil_movie_audio_state;
extern s32 g_egutil_movie_audio_enabled;
extern EgUtilMovieRingState g_egutil_movie_ring_state;
extern EgUtilMovieDisplay g_egutil_movie_display;
extern u32 g_egutil_gp_base;
extern s32 g_egutil_movie_io_thread_id;
extern s32 g_egutil_movie_video_thread_id;
extern s32 g_egutil_movie_file_size;
extern s32 g_egutil_movie_file_fd;

extern u32 GsPacket_AddDmaTag(u32 pkt_addr, s32 unused_a, u32 next_addr, s32 pce, s32 id, s32 irq, s32 qwc);
extern u32 GsPacket_AddGifTag(u32 pkt_addr, u32 regs, s32 nreg, s32 flg, s32 prim, s32 pre, s32 eop, s32 nloop);
extern u32 GsPacket_AddBitbltbuf(u32 pkt_addr, s32 dbp, s32 dbw, s32 dpsm);
extern u32 GsPacket_AddTrxreg(u32 pkt_addr, s32 rrw, s32 rrh);
extern u32 GsPacket_AddTrxpos(u32 pkt_addr, s32 dir, s32 dsax, s32 dsay);
extern u32 GsPacket_AddTrxdir(u32 pkt_addr, s32 xdir);
extern u32 GsPacket_AddTexflush(u32 pkt_addr);
extern u32 GsPacket_AddTex0(u32 pkt_addr, s32 tbp, s32 tbw, s32 psm, s32 tw, s32 th, s32 tcc, s32 tfx, s32 cbp, s32 cpsm, s32 csm, s32 csa, s32 cld);
extern u32 GsPacket_AddTex1(u32 pkt_addr, s32 lcm, s32 mxl, s32 mmag, s32 mmin, s32 mtba, s32 l, s32 k);
extern u32 GsPacket_AddTexturedSprite(u32 pkt_addr, const EgUtilGsRect *dst_rect, const EgUtilGsRect *uv_rect);

extern void EgUtil_ResetRingBuffer(u32 ctx_buf);
extern void MovieVideo_Init(EgUtilMovieVideoState *video_state, u32 video_buf, s32 video_size, u32 ring_a, u32 ring_b, s32 ring_count, u32 work_buf, s32 work_size);
extern void MovieAudio_Init(EgUtilMovieAudioState *audio_state, u32 audio_buf, s32 buf_size, s32 chunk_size);
extern void MovieVideo_AddStrCallback(EgUtilMovieVideoState *video_state, s32 stream_type, s32 stream_id, s32 (*callback)(void *), u32 ctx_buf);
extern s32 Movie_VideoCallback(void *arg);
extern s32 Movie_AudioCallback(void *arg);
extern void MovieOut_Init(EgUtilMovieRingState *ring_state, u32 dma_buf, u32 tex_buf, s32 frame_count);
extern void Movie_IdleThread(void *arg);
extern void MovieVideo_Main(void *arg);
extern s32 CreateThread(EgUtilThreadParam *param);
extern s32 StartThread(s32 thread_id, void *arg);
extern s32 EgUtil_OpenFileWithSize(const char *path, s32 *out_size);
extern void Exit(s32 code);
extern s32 AddIntcHandler(s32 cause, s32 (*handler)(s32), s32 next);
extern s32 EgUtil_MovieVblankHandler(s32 cause);
extern s32 SCE__internal_sub_001BEEE8(s32 cause);
extern s32 AddDmacHandler(s32 channel, s32 (*handler)(s32), s32 next);
extern s32 EgUtil_MovieDmacHandler(s32 channel);
extern s32 SCE__internal_sub_001BEFB8(s32 channel);

u32 EgUtil_BuildMovieFramePacket(EgUtilMovieDisplay *disp, u32 dma_buf, u32 tex_buf, s32 field_idx);
s32 EgUtil_InitMoviePlayer(const char *movie_path);

#endif /* EG_UTIL_MOVIE_FRAME_PACKET_H */
