#ifndef EG_UTIL_SOUND_MOVIE_LOOP_H
#define EG_UTIL_SOUND_MOVIE_LOOP_H

#include "common.h"

#define EGUTIL_W7_EE_UNCACHED_BIT 0x20000000U
#define EGUTIL_W7_IOP_SLOT_COUNT 16U
#define EGUTIL_W7_IOP_MEM_LIMIT 0x001FFFFFU
#define EGUTIL_W7_IOP_SPU_LIMIT 0x001E7FBFU
#define EGUTIL_W7_VOICE_COUNT 0x7EU
#define EGUTIL_W7_VOICE_MASK 0x7FU
#define EGUTIL_W7_CMD_BUF_LIMIT 0x3FCU

typedef struct EgUtilW7MovieVideoState {
    u8 lead_bytes[0x08];
    s32 frame_count;
    u8 mid_bytes[0x9C];
    s32 play_state;
    u8 tail_bytes[0x0C];
} EgUtilW7MovieVideoState;

typedef struct EgUtilW7MovieAudioState {
    u8 state_bytes[0x40];
} EgUtilW7MovieAudioState;

typedef struct EgUtilW7MovieRingState {
    u32 tex_base;
    u32 dma_base;
    u32 reserved_08;
    u32 reserved_0c;
    s32 frame_count;
} EgUtilW7MovieRingState;

typedef struct EgUtilW7RingBuffer {
    u8 buffer[0x50000];
    u32 write_offset;
    u32 read_offset;
    u32 capacity;
} EgUtilW7RingBuffer;

typedef struct EgUtilW7MovieStamp {
    s64 pts;
    s64 dts;
    s32 offset;
    s32 size;
} EgUtilW7MovieStamp;

typedef struct EgUtilW7MovieStream {
    u8 lead_bytes[0x08];
    s32 sector_count;
    u8 mid_bytes[0x44];
    u32 stamps_addr;
    s32 capacity;
    s32 count;
    s32 head;
} EgUtilW7MovieStream;

typedef struct EgUtilW7MovieDemuxEntry {
    u8 lead_bytes[0x10];
    s32 offset;
    s32 size;
} EgUtilW7MovieDemuxEntry;

typedef struct EgUtilW7SoundSlot {
    u32 addr_00;
    u32 addr_04;
    u32 addr_08;
    u32 base_addr;
    u32 size_10;
    u32 size_14;
    s16 slot_id;
    u8 reserved_1a;
    s8 rpc_bank_flag_1b;
    u32 use_primary_addr_1c;
} EgUtilW7SoundSlot;

typedef struct EgUtilW7VoiceEntry {
    u8 slot_idx;
    u8 param_a;
    u8 param_c;
    u8 active;
} EgUtilW7VoiceEntry;

typedef struct EgUtilW7SoundMgr {
    EgUtilW7SoundSlot slots[EGUTIL_W7_IOP_SLOT_COUNT];
    u8 pad_200[0x40];
    EgUtilW7VoiceEntry voices[128];
    u8 pad_440[0x80];
    u32 iop_heap_top;
    u32 reserved_4c4;
    u32 iop_transfer_buf;
    u32 cmd_buf_addr;
    u32 reserved_4d0;
    u16 voice_ready_4d4;
    u16 sound_enabled_4d6;
} EgUtilW7SoundMgr;

typedef struct EgUtilW7CardState {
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
} EgUtilW7CardState;

_Static_assert(sizeof(EgUtilW7MovieVideoState) == 0xB8, "EgUtilW7MovieVideoState size");
_Static_assert(sizeof(EgUtilW7MovieAudioState) == 0x40, "EgUtilW7MovieAudioState size");
_Static_assert(sizeof(EgUtilW7MovieRingState) == 0x14, "EgUtilW7MovieRingState size");
_Static_assert(sizeof(EgUtilW7RingBuffer) == 0x5000C, "EgUtilW7RingBuffer size");
_Static_assert(sizeof(EgUtilW7MovieStamp) == 0x18, "EgUtilW7MovieStamp size");
_Static_assert(sizeof(EgUtilW7MovieStream) == 0x60, "EgUtilW7MovieStream size");
_Static_assert(sizeof(EgUtilW7MovieDemuxEntry) == 0x18, "EgUtilW7MovieDemuxEntry size");
_Static_assert(sizeof(EgUtilW7SoundSlot) == 0x20, "EgUtilW7SoundSlot size");
_Static_assert(sizeof(EgUtilW7VoiceEntry) == 0x04, "EgUtilW7VoiceEntry size");
_Static_assert(sizeof(EgUtilW7SoundMgr) == 0x4D8, "EgUtilW7SoundMgr size");
_Static_assert(sizeof(EgUtilW7CardState) == 0xA0, "EgUtilW7CardState size");

extern s32 g_egutil_movie_audio_enabled;
extern EgUtilW7MovieVideoState g_egutil_movie_video_state;
extern EgUtilW7MovieAudioState g_egutil_movie_audio_state;
extern EgUtilW7MovieRingState g_egutil_movie_ring_state;
extern EgUtilW7SoundMgr *g_egutil_slot_table;
extern EgUtilW7CardState g_egutil_card_state;
extern const u8 g_egutil_w7_trim_stamp_msg_a[];
extern const u8 g_egutil_w7_trim_stamp_msg_b[];

extern s32 SCE__scePadRead(s32 port, s32 slot, u8 *rdata);
extern s32 SCE__sceRead(s32 fd, u32 buf, s32 nbyte);
extern s32 SCE__sceMpegDemuxPssRing(EgUtilW7MovieVideoState *video_state, u32 buf, s32 size, EgUtilW7RingBuffer *read_buf, u32 ring_cap);
extern s32 MovieReadBuf_BeginPut(EgUtilW7RingBuffer *read_buf, u32 *out_addr);
extern void MovieReadBuf_EndPut(EgUtilW7RingBuffer *read_buf, s32 size);
extern s32 MovieReadBuf_BeginGet(EgUtilW7RingBuffer *read_buf, u32 *out_addr);
extern void MovieReadBuf_EndGet(EgUtilW7RingBuffer *read_buf, s32 size);
extern s32 MovieOut_IsQueueEmpty(const EgUtilW7MovieRingState *ring_state);
extern s32 MovieVideo_Flush(EgUtilW7MovieVideoState *video_state);
extern s32 MovieVideo_IsFlushed(EgUtilW7MovieVideoState *video_state);
extern s32 EgUtil_YieldThread(void);
extern s32 EgUtil_IsMovieAudioFlushed(void);
extern void EgUtil_StopMovieAudio(EgUtilW7MovieAudioState *audio_state);
extern void EgUtil_StartMovieAudio(EgUtilW7MovieAudioState *audio_state);
extern s32 MovieVideo_RequestStop(EgUtilW7MovieVideoState *video_state);
extern s32 MovieVideo_GetStatus(EgUtilW7MovieVideoState *video_state);
extern void MovieDisplay_BeginSync(s32 mode);
extern void MovieDisplay_EndSync(void);

extern s32 MovieStream_IsStampAt(EgUtilW7MovieStream *stream, s32 offset);
extern void Movie_DebugPrint(const u8 *msg);

extern u32 sceSifAllocIopHeap(u32 size);
extern s32 EgUtil_StartSifTransfer(u32 iop_dst, u32 ee_src, u32 transfer_size);
extern s32 EgUtil_StepIopTransfer(void);
extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);
extern s32 EgUtil_FreeSoundSlot(u32 slot_index);
extern void FlushCache(s32 mode);

extern s32 SCE__sceMcGetInfo(s32 port, s32 slot, s32 *type, s32 *free_clusters, s32 *format);
extern s32 SCE__sceMcSync(s32 mode, s32 *cmd, s32 *result);
extern s32 MemCard_MapSyncStatus(s32 status_code);

static inline EgUtilW7MovieStamp *egutil_w7_stamp_at(u32 stamps_addr, s32 index) {
    EgUtilW7MovieStamp *base = (EgUtilW7MovieStamp *)(u64)stamps_addr;
    return &base[index];
}

static inline u32 *egutil_w7_uncached_u32_ptr(u32 addr) {
    return (u32 *)(u64)(addr | EGUTIL_W7_EE_UNCACHED_BIT);
}

static inline u8 *egutil_w7_uncached_u8_ptr(u32 addr) {
    return (u8 *)(u64)(addr | EGUTIL_W7_EE_UNCACHED_BIT);
}

s32 EgUtil_RunMovieLoop(
    EgUtilW7MovieVideoState *video_state,
    EgUtilW7RingBuffer *read_buf,
    s32 file_fd,
    s32 file_size,
    s32 allow_pad_skip);

s32 MovieStream_TrimStamps(
    EgUtilW7MovieStream *stream,
    EgUtilW7MovieDemuxEntry *entry);

s32 EgUtil_LoadSoundBank(
    s32 slot_index,
    u32 addr_a,
    u32 size_a,
    u32 addr_b,
    s32 size_b,
    s8 flag);

s32 EgUtil_InitSoundVoice(
    u32 voice_idx,
    u32 slot_idx,
    s8 param_a,
    s8 param_b,
    s8 param_c,
    s8 param_d,
    s16 param_e,
    s8 param_f);

s32 EgUtil_McGetInfoStep(void);

#endif /* EG_UTIL_SOUND_MOVIE_LOOP_H */
