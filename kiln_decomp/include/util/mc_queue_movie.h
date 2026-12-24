#ifndef EG_UTIL_MC_QUEUE_MOVIE_H
#define EG_UTIL_MC_QUEUE_MOVIE_H

#include "common.h"
#include "util/movie_frame_packet.h"

#define EGUTIL_W6_PI 3.14159274f
#define EGUTIL_W6_TWO_PI 6.28318548f

#define EGUTIL_GIF_D2_CHCR ((volatile u32 *)(u64)0x1000A000U)
#define EGUTIL_GIF_D2_MADR ((volatile u32 *)(u64)0x1000A010U)
#define EGUTIL_GIF_D2_QWC ((volatile u32 *)(u64)0x1000A020U)

#define EGUTIL_MOVIE_GIF_PKT_ADDR 0x01C84A80U
#define EGUTIL_UNCACHED_ADDR(addr) (((u32)(addr) & EGUTIL_EE_PHYS_MASK) | EGUTIL_EE_UNCACHED_BIT)
#define EGUTIL_PHYS_ADDR(addr) ((u32)(addr) & EGUTIL_EE_PHYS_MASK)

#define EGUTIL_MC_STATUS_BUSY 1
#define EGUTIL_MC_STATUS_BAD_ARG -1
#define EGUTIL_MC_STATUS_QUEUED 4
#define EGUTIL_MC_STATUS_ACTIVE 0x3C
#define EGUTIL_MC_STATUS_ALT 0x46

#define EGUTIL_MC_CMD_GETDIR 4
#define EGUTIL_MC_CMD_OP5 5
#define EGUTIL_MC_CMD_OP6 6
#define EGUTIL_MC_CMD_OP7 7
#define EGUTIL_MC_CMD_OP8 8
#define EGUTIL_MC_CMD_OP12 12

typedef struct McQueueMovieEgUtilVec3 {
    f32 comp[3];
} McQueueMovieEgUtilVec3;

typedef struct EgUtilMovieBufs {
    u8 raw_bytes[0x800];
} EgUtilMovieBufs;

extern s32 g_egutil_movie_playback_status;
extern s32 g_egutil_movie_disp_zero_0;
extern s32 g_egutil_movie_disp_zero_1;
extern s32 g_egutil_movie_disp_zero_2;
extern s32 g_egutil_movie_disp_zero_3;
extern s32 g_egutil_movie_disp_zero_4;
extern EgUtilMovieBufs g_egutil_movie_gif_pkt_buf;

extern s32 EgWorld_LerpStepVec3Towards(const McQueueMovieEgUtilVec3 *target, McQueueMovieEgUtilVec3 *current, f32 ratio, f32 min_step);
extern s32 EgWorld_ClampedLerpStepVec3Towards(const McQueueMovieEgUtilVec3 *target, McQueueMovieEgUtilVec3 *current, f32 ratio, f32 min_step, f32 max_step);
extern f32 EgUtil_WrapAngle(f32 angle);

extern void Movie_HeapInit(u32 heap_base, u32 heap_size);
extern void MovieDisplay_Clear(EgUtilMovieDisplay *disp, s32 mode);
extern s32 EgUtil_RunMovieLoop(EgUtilMovieVideoState *video_state, u32 ctx_buf, s32 param_a, s32 param_b, s32 audio_flag, s32 callback_arg);
extern void EgUtil_ShutdownMoviePlayer(void);

extern void SCE__sceGsResetGraph(s32 mode, s32 interlace, s32 omode, s32 ffmode);
extern void SCE__sceGsSetDefDispEnv(EgUtilMovieDisplay *disp, s32 psm, s32 width, s32 height, s32 dx, s32 dy);
extern void sceGsPutDispEnv(const EgUtilMovieDisplay *disp);
extern s32 sceGsSyncPath(s32 mode, u16 timeout);

extern u32 GsPacket_AddPrmodecont(u32 pkt_addr, s32 ac);
extern u32 GsPacket_AddXyOffset(u32 pkt_addr, s32 ofx, s32 ofy);
extern u32 GsPacket_AddFrame(u32 pkt_addr, s32 fbp, s32 fbw, s32 psm, s32 fbmsk);
extern u32 GsPacket_AddTest(u32 pkt_addr, s32 ate, s32 atst, s32 aref, s32 afail, s32 date, s32 datm, s32 zte, s32 ztst);
extern u32 GsPacket_AddClamp(u32 pkt_addr, s32 wms, s32 wmt, s32 minu, s32 maxu, s32 minv, s32 maxv);

s32 EgUtil_StepAngleVec3Linear(McQueueMovieEgUtilVec3 *target, McQueueMovieEgUtilVec3 *current, f32 ratio, f32 min_step);
s32 EgUtil_StepAngleVec3Smooth(McQueueMovieEgUtilVec3 *target, McQueueMovieEgUtilVec3 *current, f32 ratio, f32 min_step, f32 max_step);
u32 EgUtil_MovieHeapAlloc(u32 alloc_size, u32 align);
s32 EgUtil_StartMovieSession(const char *movie_path, u32 heap_base, u32 heap_size, s32 audio_flag, s32 callback_arg);
s32 EgUtil_StartMoviePlayback(const char *movie_path, s32 audio_flag, s32 callback_arg);
s32 EgUtil_CopyVideoRingBuffers(u8 *dst_a, s32 cap_a, u8 *dst_b, s32 cap_b, const u8 *src_a, s32 len_a, const u8 *src_b, s32 len_b);
s32 EgUtil_CopyAudioRingBuffers(u8 *dst_a, s32 cap_a, u8 *dst_b, s32 cap_b, const u8 *src_a, s32 len_a, const u8 *src_b, s32 len_b);
s32 EgUtil_InitMovieDisplay(EgUtilMovieDisplay *disp, s32 disp_x, s32 disp_y, s32 disp_w, s32 disp_h, s32 tex_w, s32 tex_h);
void EgUtil_MovieDisplayNoop(EgUtilMovieDisplay *disp);

s32 EgUtil_McQueueGetDir(s32 port, s32 slot, const char *path, u32 dir_mode, s32 max_entries, EgUtilMcDirEntry *dir_table);
s32 EgUtil_McQueueCmd5(s32 port, s32 slot, const char *path, void *data_ptr, u32 mode);
s32 EgUtil_McQueueCmd6(s32 port, s32 slot, const char *path, u32 param_b4, u32 mode);
s32 EgUtil_McQueueCmd7(s32 port, s32 slot, const char *path, void *data_ptr, u32 mode);
s32 EgUtil_McQueueCmd8(s32 port, s32 slot, const char *path, char *cur_dir, s32 max_entries);
s32 EgUtil_McQueueCmd12(s32 port, s32 slot, const char *path, u32 param_b4, u32 mode);

#endif /* EG_UTIL_MC_QUEUE_MOVIE_H */
