#ifndef EG_UTIL_SOUND_SLOT_STREAM_H
#define EG_UTIL_SOUND_SLOT_STREAM_H

#include "common.h"
#include <string.h>

#define EGUTIL_W11_EE_PHYS_MASK        0x0FFFFFFFU
#define EGUTIL_W11_EE_UNCACHED_BIT     0x20000000U
#define EGUTIL_W11_IOP_SPU_LIMIT       0x001E7FBFU
#define EGUTIL_W11_IOP_HEAP_BASE       0x5010U
#define EGUTIL_W11_IOP_SLOT_COUNT      16U
#define EGUTIL_W11_AUX_SLOT_COUNT      4U
#define EGUTIL_W11_STREAM_SLOT_COUNT   4U
#define EGUTIL_W11_VOICE_ENTRY_COUNT   0x7EU
#define EGUTIL_W11_CMD_BUF_LIMIT       0x3FCU
#define EGUTIL_W11_PAD_SLOT_SIZE       0x1C0U
#define EGUTIL_W11_SND_RPC_BUF_SIZE    0x100U
#define EGUTIL_W11_MPEG_PICTURE_PARAM  0x460

typedef struct EgUtilW11SoundSlot {
    u32 addr_00;
    u32 addr_04;
    u32 addr_08;
    u32 base_addr;
    u32 size_10;
    u32 size_14;
    s16 slot_id;
    s8 reserved_1a;
    s8 rpc_bank_flag_1b;
    u32 pad_1c;
} EgUtilW11SoundSlot;

typedef struct EgUtilW11AuxSlot {
    u32 active;
    u32 pad_04;
    s32 slot_idx;
    s32 param_c;
} EgUtilW11AuxSlot;

typedef struct EgUtilW11StreamSlot {
    s32 state;
    u32 channel_flags_04;
    s16 vol_left_08;
    s16 vol_right_0a;
    s32 rate_mode_0c;
    s32 loop_mode_10;
    s16 bank_left_14;
    s16 bank_right_16;
} EgUtilW11StreamSlot;

typedef struct EgUtilW11SoundMgr {
    EgUtilW11SoundSlot slots[EGUTIL_W11_IOP_SLOT_COUNT];
    EgUtilW11AuxSlot aux_slots[EGUTIL_W11_AUX_SLOT_COUNT];
    u8 voice_bytes[EGUTIL_W11_VOICE_ENTRY_COUNT][4];
    u8 pad_438[8];
    EgUtilW11StreamSlot stream_slots[EGUTIL_W11_STREAM_SLOT_COUNT];
    u8 pad_4a0[0x18];
    u32 iop_heap_attr;
    u32 spu_heap_base;
    u32 iop_heap_top;
    u32 reserved_4c4;
    u32 iop_transfer_buf;
    u32 cmd_buf_addr;
    u32 reserved_4d0;
    u16 pad_4d4;
    u16 sound_enabled_4d6;
} EgUtilW11SoundMgr;

typedef struct EgUtilW11SifDmaEntry {
    u32 data;
    u32 addr;
    u32 size;
    u32 attr;
} EgUtilW11SifDmaEntry;

typedef struct EgUtilW11SifRpcClientData {
    u8 raw_bytes[0x24];
    u32 server;
} EgUtilW11SifRpcClientData;

typedef struct EgUtilW11CardState {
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
} EgUtilW11CardState;

typedef struct EgUtilW11PadSlot {
    u8 pad_prefix[0x100];
    u8 status_bytes[2];
    u16 held_mask;
    u8 pad_payload[0x20];
    u8 mid_bytes[0x58];
    u8 pad_id;
    u8 tail_bytes[0x43];
} EgUtilW11PadSlot;

typedef struct EgUtilW11GsRect {
    s32 x0;
    s32 y0;
    s32 w;
    s32 h;
} EgUtilW11GsRect;

typedef struct EgUtilW11MovieStamp {
    s64 pts;
    s64 dts;
    s32 offset;
    s32 size;
} EgUtilW11MovieStamp;

typedef struct EgUtilW11MovieStream {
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
} EgUtilW11MovieStream;

typedef struct EgUtilW11MovieVideoState {
    u8 header_bytes[0x48];
    EgUtilW11MovieStream stream;
    s32 flush_state_a8;
    u32 pad_ac;
    s32 dmac_handler_id;
    s32 vblank_handler_id;
} EgUtilW11MovieVideoState;

typedef struct EgUtilW11MovieAudioState {
    s32 mode;
    u8 header_bytes[0x28];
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
} EgUtilW11MovieAudioState;

typedef struct EgUtilW11MovieRingState {
    u32 tex_base;
    u32 dma_base;
    u32 reserved_08;
    u32 reserved_0c;
    s32 frame_count;
} EgUtilW11MovieRingState;

typedef struct EgUtilW11MovieMemLayout {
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
} EgUtilW11MovieMemLayout;

typedef struct EgUtilW11RingBuffer {
    u8 buffer[0x50000];
    u32 write_offset;
    u32 read_offset;
    s32 capacity;
} EgUtilW11RingBuffer;

typedef struct EgUtilW11MpegCbData {
    u32 reserved_00;
    u32 reserved_04;
    u32 data;
    s32 len;
    s64 pts;
    s64 dts;
} EgUtilW11MpegCbData;

_Static_assert(sizeof(EgUtilW11SoundSlot) == 0x20U, "EgUtilW11SoundSlot size");
_Static_assert(sizeof(EgUtilW11AuxSlot) == 0x10U, "EgUtilW11AuxSlot size");
_Static_assert(sizeof(EgUtilW11StreamSlot) == 0x18U, "EgUtilW11StreamSlot size");
_Static_assert(sizeof(EgUtilW11SoundMgr) == 0x4D8U, "EgUtilW11SoundMgr size");
_Static_assert(sizeof(EgUtilW11SifDmaEntry) == 0x10U, "EgUtilW11SifDmaEntry size");
_Static_assert(sizeof(EgUtilW11SifRpcClientData) == 0x28U, "EgUtilW11SifRpcClientData size");
_Static_assert(sizeof(EgUtilW11PadSlot) == EGUTIL_W11_PAD_SLOT_SIZE, "EgUtilW11PadSlot size");
_Static_assert(sizeof(EgUtilW11GsRect) == 0x10U, "EgUtilW11GsRect size");
_Static_assert(sizeof(EgUtilW11MovieStamp) == 0x18U, "EgUtilW11MovieStamp size");
_Static_assert(sizeof(EgUtilW11MovieStream) == 0x60U, "EgUtilW11MovieStream size");
_Static_assert(sizeof(EgUtilW11MovieVideoState) == 0xB8U, "EgUtilW11MovieVideoState size");
_Static_assert(sizeof(EgUtilW11MovieAudioState) == 0x54U, "EgUtilW11MovieAudioState size");
_Static_assert(sizeof(EgUtilW11MovieRingState) == 0x14U, "EgUtilW11MovieRingState size");
_Static_assert(sizeof(EgUtilW11MovieMemLayout) == 0x3CU, "EgUtilW11MovieMemLayout size");
_Static_assert(sizeof(EgUtilW11RingBuffer) == 0x5000CU, "EgUtilW11RingBuffer size");

extern EgUtilW11SoundMgr *g_egutil_slot_table;
extern EgUtilW11CardState g_egutil_card_state;
extern EgUtilW11SifRpcClientData g_egutil_w9_snd_rpc_client;
extern EgUtilW11MovieAudioState g_egutil_movie_audio_state;
extern EgUtilW11MovieVideoState g_egutil_movie_video_state;
extern EgUtilW11MovieRingState g_egutil_movie_ring_state;
extern EgUtilW11MovieMemLayout g_egutil_movie_mem;
extern s32 g_egutil_movie_video_thread_id;
extern s32 g_egutil_movie_io_thread_id;
extern s32 g_egutil_movie_file_fd;

extern EgUtilW11SifDmaEntry g_egutil_w11_snd_dma_entry;
extern s32 g_egutil_w11_snd_rpc_recv_buf[];
extern char g_egutil_w11_snd_rpc_path_buf[EGUTIL_W11_SND_RPC_BUF_SIZE];
extern u32 g_egutil_w11_mpeg_end_code;
extern const u8 g_egutil_w11_mpeg_decode_err_msg[];

extern s32 WaitSema(s32 sid);
extern s32 SignalSema(s32 sid);
extern void FlushCache(s32 mode);
extern s32 TerminateThread(s32 thread_id);
extern s32 DeleteThread(s32 thread_id);
extern s32 RemoveDmacHandler(s32 channel, s32 handler_id);
extern s32 RemoveIntcHandler(s32 cause, s32 handler_id);
extern s32 SCE__internal_sub_001BEF50(s32 channel);
extern s32 SCE__internal_sub_001BEE80(s32 cause);
extern s32 SCE__sceClose(s32 fd);
extern s32 SCE__sceMcGetInfo(s32 port, s32 slot, s32 *card_type, s32 *card_free, s32 *card_format);
extern s32 SCE__sceMcSync(s32 mode, s32 *cmd, s32 *result);
extern s32 SCE__scePadRead(s32 port, s32 slot, u8 *rdata);
extern s32 SCE__sceSifCallRpc(
    EgUtilW11SifRpcClientData *client,
    u32 rpc_number,
    u32 mode,
    void *send,
    s32 ssize,
    void *receive,
    s32 rsize,
    void (*end_function)(void *),
    void *end_param);
extern s32 sceSifSetDma(EgUtilW11SifDmaEntry *sdd, s32 len);
extern s32 sceSifDmaStat(s32 id);
extern s32 SCE__internal_sub_001CA160(EgUtilW11MovieVideoState *video_state);
extern s32 sceMpegGetPicture(EgUtilW11MovieVideoState *video_state, u32 dst, s32 param);
extern s32 sceMpegReset(EgUtilW11MovieVideoState *video_state);

extern s32 MovieStream_TrimStamps(EgUtilW11MovieStream *stream, const EgUtilW11MovieStamp *stamp);
extern s32 MovieStream_Flush(EgUtilW11MovieStream *stream);
extern s32 MovieVideo_Delete(EgUtilW11MovieVideoState *video_state);
extern void MovieAudio_EndPut(EgUtilW11MovieAudioState *audio_state, s32 size);
extern u32 MovieOut_GetWriteSlot(EgUtilW11MovieRingState *ring_state);
extern s32 EgUtil_CopyVideoRingBuffers(
    u8 *dst_a, s32 cap_a, u8 *dst_b, s32 cap_b,
    const u8 *src_a, s32 len_a, const u8 *src_b, s32 len_b);
extern s32 EgUtil_CopyAudioRingBuffers(
    u8 *dst_a, s32 cap_a, u8 *dst_b, s32 cap_b,
    const u8 *src_a, s32 len_a, const u8 *src_b, s32 len_b);
extern s32 EgUtil_FreeSoundSlot(u32 slot_index);

extern u32 GsPacket_AddPrim(u32 pkt_addr, s32 prim, s32 iip, s32 tme, s32 fge, s32 abe, s32 aa1, s32 fst, s32 ctxt, s32 fix);
extern u32 GsPacket_AddUv(u32 pkt_addr, s32 u, s32 v);
extern u32 GsPacket_AddRgbaq(u32 pkt_addr, s32 r, s32 g, s32 b, s32 a, s32 q);
extern u32 GsPacket_AddXyz2(u32 pkt_addr, s32 x, s32 y, s32 z);

extern void MovieReadBuf_Delete(u32 ctx_buf);
extern void MovieOut_Delete(EgUtilW11MovieRingState *ring_state);
extern s32 MovieAudio_Delete(EgUtilW11MovieAudioState *audio_state);
extern void MovieVideo_BeginPut(EgUtilW11MovieVideoState *video_state, u32 *out_a, s32 *out_cap_a, u32 *out_b, s32 *out_cap_b);
extern void MovieVideo_EndPut(EgUtilW11MovieVideoState *video_state, s32 size);
extern void EgUtil_DisableSoundSystem(void);
extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);
extern s32 EgUtil_FreeAuxSoundSlot(s32 aux_slot);
extern s32 EgUtil_YieldThread(void);
extern s32 MovieVideo_GetStatus(EgUtilW11MovieVideoState *video_state);
extern void Movie_DebugPrint(const u8 *msg);
extern void MovieOut_PushWriteSlot(EgUtilW11MovieRingState *ring_state);

static inline u32 *egutil_w11_uncached_u32_ptr(u32 addr) {
    return (u32 *)(u64)(addr | EGUTIL_W11_EE_UNCACHED_BIT);
}

static inline u8 *egutil_w11_uncached_u8_ptr(u32 addr) {
    return (u8 *)(u64)(addr | EGUTIL_W11_EE_UNCACHED_BIT);
}

static inline u8 *egutil_w11_uncached_phys_u8_ptr(u32 addr) {
    return (u8 *)(u64)((addr & EGUTIL_W11_EE_PHYS_MASK) | EGUTIL_W11_EE_UNCACHED_BIT);
}

static inline u8 *egutil_w11_u8_ptr(u32 addr) {
    return (u8 *)(u64)addr;
}

static inline const u8 *egutil_w11_const_u8_ptr(u32 addr) {
    return (const u8 *)(u64)addr;
}

static inline const u8 *egutil_w11_const_u8_ptr_of_u32(const u32 *word_ptr) {
    return (const u8 *)word_ptr;
}

static inline EgUtilW11MovieStamp *egutil_w11_stamp_at(u32 stamps_addr, s32 index) {
    EgUtilW11MovieStamp *base = (EgUtilW11MovieStamp *)(u64)stamps_addr;
    return &base[index];
}

static inline const EgUtilW11MovieStamp *egutil_w11_const_stamp_at(u32 stamps_addr, s32 index) {
    const EgUtilW11MovieStamp *base = (const EgUtilW11MovieStamp *)(u64)stamps_addr;
    return &base[index];
}

static inline void egutil_w11_copy_pad_data(EgUtilW11PadSlot *pad_slot, const u8 *rdata) {
    memcpy(pad_slot->status_bytes, rdata, 0x24U);
}

static inline s32 egutil_w11_div512_floor_mul(s32 val) {
    s32 adjusted = (val >= 0) ? val : (val + 0x1FF);
    s32 shifted = adjusted >> 9;
    return (s32)((u32)shifted << 9);
}

void EgUtil_ShutdownMoviePlayer(void);
s32 Movie_AudioCallback(void *mpeg, EgUtilW11MpegCbData *cb_data, EgUtilW11RingBuffer *read_buf);
void MovieAudio_BeginPut(EgUtilW11MovieAudioState *audio_state, u32 *out_addr0, s32 *out_size0, u32 *out_addr1, s32 *out_size1);
void EgUtil_CalcAudioSpuWriteAreas(
    s32 *out_a0_addr,
    s32 *out_a0_size,
    s32 *out_a1_addr,
    s32 *out_a1_size,
    const EgUtilW11MovieAudioState *audio_state,
    s32 iop_offset);
s32 MovieStream_BeginPut(EgUtilW11MovieStream *stream, u32 *out_addr0, s32 *out_size0, u32 *out_addr1, s32 *out_size1);
s32 MovieStream_IsStampAt(const EgUtilW11MovieStream *stream, s32 offset);
s32 MovieStream_PutStamp(EgUtilW11MovieStream *stream, const EgUtilW11MovieStamp *stamp);
s32 MovieVideo_Flush(EgUtilW11MovieVideoState *video_state);
s32 MovieVideo_DecodeAll(EgUtilW11MovieVideoState *video_state);
u32 GsPacket_AddTexturedSprite(u32 pkt_addr, const EgUtilW11GsRect *dst_rect, const EgUtilW11GsRect *uv_rect);
u32 GsPacket_AddColorSprite(u32 pkt_addr, const EgUtilW11GsRect *rect, u32 rgba);
s32 EgUtil_ReadPadSlot(EgUtilW11PadSlot *pad_slot, s32 port, s32 slot);
void EgUtil_ShutdownSoundDriver(void);
s32 EgUtil_CommitSoundBankToSpu(s32 slot_index, s32 mode, u32 spu_addr);
s32 EgUtil_ReleaseSoundVoice(s32 voice_idx);
s32 EgUtil_SendSlotPanCmd(s32 slot_index, s8 param1, s8 param2);
s32 EgUtil_FlushSoundCmdBuffer(void);
s32 EgUtil_OpenSoundStream(s32 channel, const char *path, s32 param2);
s32 EgUtil_OpenSoundBankStream(s32 channel, const char *path, s32 param2);
s32 EgUtil_AllocSoundStreamSlot(
    s32 channel_flags,
    s16 vol_left,
    s16 vol_right,
    s16 rate_mode,
    s16 loop_mode,
    s16 bank_left,
    s16 bank_right);
s32 EgUtil_McProbeInfoStep(s32 port, s32 slot, s32 *card_type, s32 *card_free, s32 *card_format, s32 step);

#endif /* EG_UTIL_SOUND_SLOT_STREAM_H */
