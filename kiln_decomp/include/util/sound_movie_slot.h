#ifndef EG_UTIL_SOUND_MOVIE_SLOT_H
#define EG_UTIL_SOUND_MOVIE_SLOT_H

#include "common.h"

#define EGUTIL_W10_IPU_CTRL         ((volatile u32 *)(u64)0x10002010U)
#define EGUTIL_W10_IPU_BP           ((volatile u32 *)(u64)0x10002020U)

#define EGUTIL_W10_GIF_D2_CHCR      ((volatile u32 *)(u64)0x1000A000U)
#define EGUTIL_W10_GIF_D2_MADR      ((volatile u32 *)(u64)0x1000A010U)
#define EGUTIL_W10_GIF_D2_QWC       ((volatile u32 *)(u64)0x1000A020U)

#define EGUTIL_W10_D3_CHCR          ((volatile u32 *)(u64)0x1000B000U)
#define EGUTIL_W10_D3_MADR          ((volatile u32 *)(u64)0x1000B010U)
#define EGUTIL_W10_D3_QWC           ((volatile u32 *)(u64)0x1000B020U)

#define EGUTIL_W10_D4_CHCR          ((volatile u32 *)(u64)0x1000B400U)
#define EGUTIL_W10_D4_MADR          ((volatile u32 *)(u64)0x1000B410U)
#define EGUTIL_W10_D4_QWC           ((volatile u32 *)(u64)0x1000B420U)
#define EGUTIL_W10_D4_TADR          ((volatile u32 *)(u64)0x1000B430U)

#define EGUTIL_W10_GS_CSR           ((volatile u64 *)(u64)0x12001000U)

#define EGUTIL_W10_EE_PHYS_MASK     0x0FFFFFFFU
#define EGUTIL_W10_EE_UNCACHED_BIT  0x20000000U
#define EGUTIL_W10_IOP_MEM_LIMIT    0x001FFFFFU

#define EGUTIL_W10_IOP_SLOT_COUNT   16U
#define EGUTIL_W10_AUX_SLOT_COUNT   4U
#define EGUTIL_W10_STREAM_SLOT_COUNT 4U
#define EGUTIL_W10_VOICE_ENTRY_COUNT 0x7EU
#define EGUTIL_W10_CMD_BUF_LIMIT    0x3FCU

#define EGUTIL_W10_MOVIE_FIELD_OFFSET 0x0001AB40U
#define EGUTIL_W10_MOVIE_CLEAR_PKT_OFF 0x140U

typedef struct EgUtilW10SoundSlot {
    u32 addr_00;
    u32 addr_04;
    u32 addr_08;
    u32 base_addr;
    u32 size_10;
    u32 size_14;
    s16 slot_id;
    s8 reserved_1a;
    s8 rpc_bank_flag_1b;
    u32 use_primary_addr_1c;
} EgUtilW10SoundSlot;

typedef struct EgUtilW10AuxSlot {
    u32 active;
    u32 alloc_size_04;
    s32 slot_idx;
    s32 param_c;
} EgUtilW10AuxSlot;

typedef struct EgUtilW10StreamSlot {
    s32 state;
    u32 pad_04;
    u16 pad_08;
    u16 pad_0a;
    u32 pad_0c;
    u32 pad_10;
    u16 pad_14;
    u16 pad_16;
} EgUtilW10StreamSlot;

typedef struct EgUtilW10SoundMgr {
    EgUtilW10SoundSlot slots[EGUTIL_W10_IOP_SLOT_COUNT];
    EgUtilW10AuxSlot aux_slots[EGUTIL_W10_AUX_SLOT_COUNT];
    u8 voice_bytes[EGUTIL_W10_VOICE_ENTRY_COUNT][4];
    u8 pad_438[8];
    EgUtilW10StreamSlot stream_slots[EGUTIL_W10_STREAM_SLOT_COUNT];
    u8 pad_4a0[0x18];
    u32 iop_heap_attr;
    u32 spu_heap_base;
    u32 iop_heap_top;
    u32 reserved_4c4;
    u32 iop_transfer_buf;
    u32 cmd_buf_addr;
    u32 reserved_4d0;
    u16 voice_ready_4d4;
    u16 sound_enabled_4d6;
} EgUtilW10SoundMgr;

typedef struct EgUtilW10CardState {
    s32 card_type[2][4];
    s32 card_free[2][4];
    s32 card_format[2][4];
    s32 card_sync_result[2][4];
    s32 port;
    s32 slot;
    s32 active_cmd;
    s32 step;
    s32 progress;
    s32 reserved_94;
    s32 error_code;
    s32 retry_count;
    const char *path;
    const char *host_path;
    s32 data_size;
    s32 host_size;
    u32 reserved_b0;
    u8 *dst_buf;
    const u8 *src_buf;
} EgUtilW10CardState;

typedef struct EgUtilW10SemaParam {
    s32 current_count;
    s32 init_count;
    s32 max_count;
    s32 num_wait_threads;
    u32 attr;
    u32 option;
} EgUtilW10SemaParam;

typedef struct EgUtilW10MovieStamp {
    s64 pts;
    s64 dts;
    s32 offset;
    s32 size;
} EgUtilW10MovieStamp;

typedef struct EgUtilW10MovieStream {
    u32 ring_buf_addr;
    u32 dma_tags_addr;
    s32 block_count;
    s32 read_idx;
    s32 queued_blocks;
    s32 buffered_bytes;
    s32 ring_byte_cap;
    u32 ipu_madr;
    u32 ipu_tadr;
    u32 ipu_qwc;
    u32 ipu_chcr;
    u32 ipu_from_madr;
    u32 ipu_from_qwc;
    u32 ipu_from_chcr;
    u32 ipu_bp_saved;
    u32 ipu_ctrl_val;
    s32 sema_id;
    s32 dma_active;
    u64 total_bytes;
    u32 stamps_addr;
    s32 capacity;
    s32 count;
    s32 head;
} EgUtilW10MovieStream;

typedef struct EgUtilW10MovieVideoState {
    u8 header_bytes[0x48];
    EgUtilW10MovieStream stream;
    s32 pad_a8;
    u32 pad_ac;
    s32 dmac_handler_id;
    s32 vblank_handler_id;
} EgUtilW10MovieVideoState;

typedef struct EgUtilW10MovieAudioState {
    s32 mode;
    u8 pad_04[0x28];
    u32 header_pos;
    u32 ring_base;
    s32 write_pos;
    s32 buffered_bytes;
    s32 ring_size;
    u32 read_pos;
    u32 spu_buf_base;
    s32 spu_buf_size;
    s32 spu_write_pos;
    s32 spu_total_sent;
} EgUtilW10MovieAudioState;

typedef struct EgUtilW10MovieDisplay {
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
} EgUtilW10MovieDisplay;

typedef struct EgUtilW10MovieRingState {
    u32 tex_base;
    u32 dma_base;
    u32 reserved_08;
    u32 reserved_0c;
    s32 frame_count;
} EgUtilW10MovieRingState;

typedef struct EgUtilW10MovieRingFrame {
    s32 state;
    u8 pad_04[0x3C];
    u8 field_dma_bytes[0x1AB00];
} EgUtilW10MovieRingFrame;

typedef struct EgUtilW10GsRect {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} EgUtilW10GsRect;

typedef struct EgUtilW10MovieBufs {
    u8 raw_bytes[0x800];
} EgUtilW10MovieBufs;

typedef struct EgUtilW10RingBuffer {
    u8 buffer[0x50000];
    u32 write_offset;
    u32 read_offset;
    s32 capacity;
} EgUtilW10RingBuffer;

typedef struct EgUtilW10MpegCbData {
    u32 reserved_00;
    u32 reserved_04;
    const u8 *data;
    s32 len;
    s64 pts;
    s64 dts;
} EgUtilW10MpegCbData;

_Static_assert(sizeof(EgUtilW10SoundSlot) == 0x20, "EgUtilW10SoundSlot size");
_Static_assert(sizeof(EgUtilW10AuxSlot) == 0x10, "EgUtilW10AuxSlot size");
_Static_assert(sizeof(EgUtilW10StreamSlot) == 0x18, "EgUtilW10StreamSlot size");
_Static_assert(sizeof(EgUtilW10SoundMgr) == 0x4D8, "EgUtilW10SoundMgr size");
_Static_assert(sizeof(EgUtilW10SemaParam) == 0x18, "EgUtilW10SemaParam size");
_Static_assert(sizeof(EgUtilW10MovieStamp) == 0x18, "EgUtilW10MovieStamp size");
_Static_assert(sizeof(EgUtilW10MovieStream) == 0x60, "EgUtilW10MovieStream size");
_Static_assert(sizeof(EgUtilW10MovieVideoState) == 0xB8, "EgUtilW10MovieVideoState size");
_Static_assert(sizeof(EgUtilW10MovieAudioState) == 0x54, "EgUtilW10MovieAudioState size");
_Static_assert(sizeof(EgUtilW10MovieDisplay) == 0x48, "EgUtilW10MovieDisplay size");
_Static_assert(sizeof(EgUtilW10MovieRingState) == 0x14, "EgUtilW10MovieRingState size");
_Static_assert(sizeof(EgUtilW10GsRect) == 0x10, "EgUtilW10GsRect size");
_Static_assert(sizeof(EgUtilW10MovieBufs) == 0x800, "EgUtilW10MovieBufs size");
_Static_assert(sizeof(EgUtilW10RingBuffer) == 0x5000C, "EgUtilW10RingBuffer size");

extern EgUtilW10SoundMgr *g_egutil_slot_table;
extern EgUtilW10CardState g_egutil_card_state;
extern EgUtilW10MovieVideoState g_egutil_movie_video_state;
extern EgUtilW10MovieRingState g_egutil_movie_ring_state;
extern EgUtilW10MovieDisplay g_egutil_movie_display;
extern EgUtilW10MovieBufs g_egutil_movie_gif_pkt_buf;
extern s32 g_egutil_w10_movie_drop_count;
extern s32 g_egutil_movie_disp_zero_0;
extern s32 g_egutil_movie_disp_zero_1;
extern s32 g_egutil_movie_disp_zero_2;
extern s32 g_egutil_movie_disp_zero_3;
extern s32 g_egutil_movie_disp_zero_4;
extern const u8 g_egutil_w10_pts_overflow_msg[];

extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);
extern u32 sceSifAllocIopHeap(u32 size);
extern s32 EgUtil_StartSifTransfer(u32 iop_dst, u32 ee_src, u32 transfer_size);
extern s32 EgUtil_StepIopTransfer(void);
extern s32 EgUtil_FreeAuxSoundSlot(s32 aux_slot);
extern void FlushCache(s32 mode);
extern s32 EgUtil_GetFileAlignedSize(const char *path);
extern s32 EgUtil_LoadFileToIopHeap(const char *path, u32 iop_addr);

extern s32 CreateSema(EgUtilW10SemaParam *param);
extern s32 WaitSema(s32 sid);
extern s32 SignalSema(s32 sid);
extern void Movie_SetDmaTag(u32 tag_addr, u32 data_addr, s32 id, s32 qwc);
extern void IpuDma_WriteToIpuChcr(u32 chcr);
extern void IpuDma_WriteFromIpuChcr(u32 chcr);
extern s32 Movie_SendToIop(u32 iop_addr, u32 ee_addr, s32 size);
extern s32 SCE__sceSdRemote(s32 mode, ...);

extern s32 EgUtil_McGetInfoStep(void);
extern s32 EgUtil_McGetDirStep(void);
extern s32 EgUtil_McSaveStep(void);
extern s32 EgUtil_McLoadStep(void);
extern s32 EgUtil_McWriteStep(void);
extern s32 EgUtil_McCopyFileStep(void);
extern s32 EgUtil_McFormatStep(void);
extern s32 EgUtil_McChdirStep(void);
extern s32 EgUtil_McMkdirStep(void);
extern s32 EgUtil_McReadRawStep(void);
extern s32 EgUtil_McCheckDirStep(void);

extern u32 GsPacket_AddGifTag(u32 pkt_addr, u32 regs, s32 nreg, s32 flg, s32 prim, s32 pre, s32 eop, s32 nloop);
extern u32 GsPacket_AddScissor(u32 pkt_addr, s32 x0, s32 x1, s32 y0, s32 y1);
extern u32 GsPacket_AddColorSprite(u32 pkt_addr, const EgUtilW10GsRect *rect, u32 rgba);
extern s32 sceGsSyncPath(s32 mode, u16 timeout);
extern u32 MovieOut_GetReadSlot(EgUtilW10MovieRingState *ring_state);
extern void MovieDisplay_PutFieldEnv(EgUtilW10MovieDisplay *disp, s32 field_idx);
extern void EgUtil_StartGifDma(u32 addr);

extern void MovieVideo_BeginPut(EgUtilW10MovieVideoState *video_state, u32 *out_a, s32 *out_cap_a, u32 *out_b, s32 *out_cap_b);
extern s32 EgUtil_CopyVideoRingBuffers(u8 *dst_a, s32 cap_a, u8 *dst_b, s32 cap_b, const u8 *src_a, s32 len_a, const u8 *src_b, s32 len_b);
extern s32 MovieVideo_PutStamp(EgUtilW10MovieVideoState *video_state, s64 pts, s64 dts, u32 offset, s32 size);
extern void Movie_DebugPrint(const u8 *msg);
extern void MovieVideo_EndPut(EgUtilW10MovieVideoState *video_state, s32 size);

extern s32 sceMpegCreate(EgUtilW10MovieVideoState *video_state, u32 video_buf, s32 video_size);
extern s32 sceMpegAddCallback(EgUtilW10MovieVideoState *video_state, s32 type, s32 (*callback)(void), s32 arg);
extern s32 Movie_OnMpegDefaultCb(void);
extern s32 Movie_OnMpegNoData(void);
extern s32 Movie_OnMpegDmaStop(void);
extern s32 Movie_OnMpegDmaRestart(void);
extern s32 Movie_OnMpegAudioSync(void);
extern s32 Movie_OnMpegTimeStamp(void);
extern void MovieVideo_ResetStatus(EgUtilW10MovieVideoState *video_state);

static inline u32 *egutil_w10_uncached_u32_ptr(u32 addr) {
    return (u32 *)(u64)(addr | EGUTIL_W10_EE_UNCACHED_BIT);
}

static inline u8 *egutil_w10_uncached_u8_ptr(u32 addr) {
    return (u8 *)(u64)(addr | EGUTIL_W10_EE_UNCACHED_BIT);
}

static inline EgUtilW10MovieStamp *egutil_w10_stamp_at(u32 stamps_addr, s32 index) {
    EgUtilW10MovieStamp *base = (EgUtilW10MovieStamp *)(u64)stamps_addr;
    return &base[index];
}

static inline EgUtilW10MovieRingFrame *egutil_w10_ring_frame_at(u32 frame_addr) {
    return (EgUtilW10MovieRingFrame *)(u64)frame_addr;
}

static inline u32 egutil_w10_movie_clear_pkt_phys(void) {
    return (u32)(u64)&g_egutil_movie_gif_pkt_buf.raw_bytes[EGUTIL_W10_MOVIE_CLEAR_PKT_OFF] & EGUTIL_W10_EE_PHYS_MASK;
}

s32 EgUtil_SendVoiceCmd(s32 cmd, s32 ch, s32 val);
s32 EgUtil_LoadSoundBankMem(s32 aux_slot, s32 bank_slot, const u8 *src_buf, s32 size);
s32 MovieStream_Init(EgUtilW10MovieStream *stream, u32 ring_buf_addr, u32 dma_tags_addr, s32 block_count, u32 stamps_addr, s32 capacity);
s32 EgUtil_LoadSoundBankFile(s32 aux_slot, s32 bank_slot, const char *path);
s32 MovieAudio_SendTwoAreas(s32 spu_a0, s32 spu_sz0, s32 spu_a1, s32 spu_sz1, u32 ee_a0, s32 ee_sz0, u32 ee_a1, s32 ee_sz1);
void EgUtil_StartMovieAudio(EgUtilW10MovieAudioState *audio_state);
s32 EgUtil_StepMemoryCard(void);
void EgUtil_ResumeSoundSlots(void);
void EgUtil_PauseSoundSlots(void);
void EgUtil_StopMovieAudio(EgUtilW10MovieAudioState *audio_state);
void MovieDisplay_Clear(EgUtilW10MovieDisplay *disp, s32 color);
s32 EgUtil_MovieVblankHandler(s32 cause);
s32 Movie_VideoCallback(void *mpeg, EgUtilW10MpegCbData *cb_data, EgUtilW10RingBuffer *read_buf);
s32 MovieVideo_Init(EgUtilW10MovieVideoState *video_state, u32 video_buf, s32 video_size, u32 ring_a, u32 ring_b, s32 ring_count, u32 work_buf, s32 work_size);
s32 EgUtil_RegisterAuxSoundSlot(s32 aux_slot, s32 bank_slot, u32 iop_addr, u32 size);
s32 EgUtil_ActivateSoundSlot(s32 slot_index);
s32 EgUtil_DeactivateSoundSlot(s32 slot_index);
s32 MovieStream_StopDma(EgUtilW10MovieStream *stream);
s32 EgUtil_ResetMovieStream(EgUtilW10MovieStream *stream);

#endif /* EG_UTIL_SOUND_MOVIE_SLOT_H */
