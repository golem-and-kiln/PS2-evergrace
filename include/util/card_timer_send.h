#ifndef EG_UTIL_CARD_TIMER_SEND_H
#define EG_UTIL_CARD_TIMER_SEND_H

#include "common.h"

#define EGUTIL_W14_T0_COUNT          ((volatile u32 *)(u64)0x10000000U)
#define EGUTIL_W14_TIMER0_MODE       0x1C1U
#define EGUTIL_W14_TIMER0_COMP       0xEA60U

#define EGUTIL_W14_IOP_SLOT_COUNT    16U
#define EGUTIL_W14_AUX_SLOT_COUNT    4U
#define EGUTIL_W14_STREAM_SLOT_COUNT 4U
#define EGUTIL_W14_VOICE_ENTRY_COUNT 0x7EU

#define EGUTIL_W14_SND_CMD_ATTR_A    0x1040
#define EGUTIL_W14_SND_CMD_ATTR_B    0x1050

typedef s32 (*EgUtilW14MpegStrCallback)(void *);

typedef struct EgUtilW14TargetCoords {
    u8 lead_bytes[0x94];
    s32 coord_x;
    s32 coord_y;
    s32 coord_z;
} EgUtilW14TargetCoords;

typedef struct EgUtilW14TargetHolder {
    u8 lead_bytes[0x40];
    EgUtilW14TargetCoords *coords;
} EgUtilW14TargetHolder;

typedef struct EgUtilW14MovieStream {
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
} EgUtilW14MovieStream;

typedef struct EgUtilW14MovieVideoState {
    u8 header_bytes[0x48];
    EgUtilW14MovieStream stream;
    s32 status;
    u32 mode_flags;
    s32 dmac_handler_id;
    s32 vblank_handler_id;
} EgUtilW14MovieVideoState;

typedef struct EgUtilW14MovieAudioState {
    s32 mode;
    u8 header_buf[0x28];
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
} EgUtilW14MovieAudioState;

typedef struct EgUtilW14MovieRingState {
    u32 tex_base;
    u32 dma_base;
    s32 write_idx;
    s32 queued_count;
    s32 frame_count;
} EgUtilW14MovieRingState;

typedef struct EgUtilW14SoundSlot {
    u32 addr_00;
    u32 addr_04;
    u32 addr_08;
    u32 base_addr;
    u32 size_10;
    u32 size_14;
    s16 slot_id;
    s8 reserved_1a;
    s8 flag_1b;
    u32 flag_1c;
} EgUtilW14SoundSlot;

typedef struct EgUtilW14AuxSlot {
    u32 active;
    u32 mode_flags;
    s32 slot_idx;
    s32 handle;
} EgUtilW14AuxSlot;

typedef struct EgUtilW14StreamSlot {
    s32 state;
    u32 mode_flags;
    s16 pan;
    s16 volume;
    s32 iop_addr;
    s32 size_bytes;
    s16 channel_l;
    s16 channel_r;
} EgUtilW14StreamSlot;

typedef struct EgUtilW14SoundMgr {
    EgUtilW14SoundSlot slots[EGUTIL_W14_IOP_SLOT_COUNT];
    EgUtilW14AuxSlot aux_slots[EGUTIL_W14_AUX_SLOT_COUNT];
    u8 voice_bytes[EGUTIL_W14_VOICE_ENTRY_COUNT][4];
    u8 pad_438[8];
    EgUtilW14StreamSlot stream_slots[EGUTIL_W14_STREAM_SLOT_COUNT];
    EgUtilW14StreamSlot stream_cmd_buf;
    u32 iop_heap_attr;
    u32 spu_heap_base;
    u32 iop_heap_top;
    u32 reserved_4c4;
    u32 iop_transfer_buf;
    u32 cmd_buf_addr;
    u32 reserved_4d0;
    u16 flag_4d4;
    u16 flag_4d6;
} EgUtilW14SoundMgr;

typedef struct EgUtilW14CardState {
    s32 card_type[2][4];
    s32 card_free[2][4];
    s32 card_format[2][4];
    s32 card_sync_result[2][4];
    s32 port;
    s32 slot;
    s32 active_cmd;
    s32 step;
    s32 progress;
    s32 dir_entry_count;
    s32 error_code;
    s32 retry_count;
} EgUtilW14CardState;

_Static_assert(sizeof(EgUtilW14TargetCoords) == 0xA0U, "EgUtilW14TargetCoords size");
_Static_assert(sizeof(EgUtilW14MovieStream) == 0x60U, "EgUtilW14MovieStream size");
_Static_assert(sizeof(EgUtilW14MovieVideoState) == 0xB8U, "EgUtilW14MovieVideoState size");
_Static_assert(sizeof(EgUtilW14MovieAudioState) == 0x54U, "EgUtilW14MovieAudioState size");
_Static_assert(sizeof(EgUtilW14MovieRingState) == 0x14U, "EgUtilW14MovieRingState size");
_Static_assert(sizeof(EgUtilW14SoundSlot) == 0x20U, "EgUtilW14SoundSlot size");
_Static_assert(sizeof(EgUtilW14AuxSlot) == 0x10U, "EgUtilW14AuxSlot size");
_Static_assert(sizeof(EgUtilW14StreamSlot) == 0x18U, "EgUtilW14StreamSlot size");
_Static_assert(sizeof(EgUtilW14SoundMgr) == 0x4D8U, "EgUtilW14SoundMgr size");
_Static_assert(sizeof(EgUtilW14CardState) == 0xA0U, "EgUtilW14CardState size");

static inline EgUtilW14TargetHolder *egutil_w14_video_target_holder(EgUtilW14MovieVideoState *video_state) {
    return (EgUtilW14TargetHolder *)(void *)video_state;
}

extern u32 g_egutil_w14_timer_overflow_count;
extern EgUtilW14MovieAudioState g_egutil_movie_audio_state;
extern s32 g_egutil_movie_disp_zero_0;
extern s32 g_egutil_w10_movie_drop_count;
extern EgUtilW14SoundMgr *g_egutil_slot_table;
extern EgUtilW14CardState g_egutil_card_state;

extern s32 Timer_CountOverflow(s32 cause);
extern s32 Timer_Setup(s32 timer_id, u32 mode, u32 comp, s32 (*handler)(s32));
extern s32 RotateThreadReadyQueue(s32 priority);
extern s32 sceSifFreeIopHeap(u32 iop_addr);
extern void EgUtil_SetTargetCoords(EgUtilW14TargetHolder *holder, s32 coord_x, s32 coord_y, s32 coord_z);
extern s32 SCE__sceMpegAddStrCallback(EgUtilW14MovieVideoState *video_state, s32 stream_type, s32 stream_id, EgUtilW14MpegStrCallback callback, u32 ctx_buf);
extern s32 MovieStream_BeginPut(EgUtilW14MovieStream *stream, u32 *out_addr0, s32 *out_size0, u32 *out_addr1, s32 *out_size1);
extern s32 MovieStream_EndPut(EgUtilW14MovieStream *stream, s32 size);
extern s32 EgUtil_StepMovieAudio(EgUtilW14MovieAudioState *audio_state);
extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);

void EgUtil_InitTimerStub(void);
s32 EgUtil_StartSystemTimer(void);
void EgUtil_ResetTimerTicks(void);
s32 EgUtil_YieldThread(void);
void Movie_IdleThread(void *arg);
void Movie_DebugPrint(const u8 *msg);
void MovieReadBuf_Delete(u32 ctx_buf);
s32 MovieAudio_Delete(const EgUtilW14MovieAudioState *audio_state);
void MovieVideo_SetTargetCoords(EgUtilW14MovieVideoState *video_state, s32 coord_x, s32 coord_y, s32 coord_z);
s32 MovieVideo_AddStrCallback(EgUtilW14MovieVideoState *video_state, s32 stream_type, s32 stream_id, EgUtilW14MpegStrCallback callback, u32 ctx_buf);
s32 MovieVideo_BeginPut(EgUtilW14MovieVideoState *video_state, u32 *out_addr0, s32 *out_size0, u32 *out_addr1, s32 *out_size1);
s32 MovieVideo_EndPut(EgUtilW14MovieVideoState *video_state, s32 size);
void MovieVideo_ResetStatus(EgUtilW14MovieVideoState *video_state);
s32 MovieVideo_RequestStop(EgUtilW14MovieVideoState *video_state);
s32 MovieVideo_GetStatus(const EgUtilW14MovieVideoState *video_state);
s32 MovieVideo_SwapStatus(EgUtilW14MovieVideoState *video_state, s32 new_status);
s32 Movie_OnMpegDefaultCb(void);
s32 Movie_OnMpegAudioSync(void);
s32 Movie_StepDefaultAudio(void);
void MovieOut_Delete(EgUtilW14MovieRingState *ring_state);
void MovieOut_Reset(EgUtilW14MovieRingState *ring_state);
s32 MovieOut_IsEmpty(const EgUtilW14MovieRingState *ring_state);
void MovieDisplay_EndSync(void);
s32 EgUtil_SendSoundSlotCmd1040(s32 slot_idx, s32 value);
s32 EgUtil_SendSoundSlotCmd1050(s32 slot_idx, s32 value);
s32 EgUtil_GetCardSyncResult(s32 port, s32 slot);
s32 EgUtil_GetCardType(s32 port, s32 slot);
s32 EgUtil_GetCardDirEntryCount(void);
s32 EgUtil_GetCardErrorCode(void);

#endif /* EG_UTIL_CARD_TIMER_SEND_H */
