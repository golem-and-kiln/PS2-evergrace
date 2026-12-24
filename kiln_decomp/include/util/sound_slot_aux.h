#ifndef EG_UTIL_SOUND_SLOT_AUX_H
#define EG_UTIL_SOUND_SLOT_AUX_H

#include "common.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define EGUTIL_W12_IOP_SLOT_COUNT        16U
#define EGUTIL_W12_IOP_SLOT_LIMIT        17U
#define EGUTIL_W12_AUX_SLOT_COUNT        4U
#define EGUTIL_W12_AUX_SLOT_LIMIT        5U
#define EGUTIL_W12_STREAM_SLOT_COUNT     4U
#define EGUTIL_W12_STREAM_SLOT_LIMIT     5U
#define EGUTIL_W12_VOICE_ENTRY_COUNT     0x7EU
#define EGUTIL_W12_PAD_SLOT_SIZE         0x1C0U
#define EGUTIL_W12_FONT_TEXT_CAP         0x800
#define EGUTIL_W12_FONT_FMT_BUF_SIZE     0x400U
#define EGUTIL_W12_MOVIE_RING_DMA_STRIDE 0x85740U

typedef struct EgUtilW12ButtonRepeat {
    u8 initial_delay;
    u8 repeat_interval;
    u8 timer;
    u8 stage;
} EgUtilW12ButtonRepeat;

typedef struct EgUtilW12PadSlot {
    u8 pad_data[0x120];
    u16 pressed_mask;
    u16 repeat_mask;
    EgUtilW12ButtonRepeat repeat_entries[16];
    u16 enabled_mask;
    u8 pad_166[0x14];
    u8 step;
    u8 saved_step;
    u8 pad_id;
    u8 capabilities;
    u8 lock_mode;
    u8 target_mode;
    u8 main_mode_lock;
    u8 tail_bytes[0x3F];
} EgUtilW12PadSlot;

typedef struct EgUtilW12FontContext {
    u8 header_bytes[0x4C];
    s32 text_len;
    s8 text_buf[EGUTIL_W12_FONT_TEXT_CAP];
} EgUtilW12FontContext;

typedef struct EgUtilW12CdFileEntry {
    u32 lsn;
    u32 size;
    u8 info_bytes[0x18];
} EgUtilW12CdFileEntry;

typedef struct EgUtilW12CdStreamState {
    u8 mode;
    u8 pad_01[3];
    u8 step;
    u8 pad_05[3];
    u32 reserved_08;
    u32 reserved_0c;
    u8 cd_trycount;
    u8 cd_spindlctrl;
    u8 cd_datapattern;
    u8 cd_pad;
    u32 *lba_ptr;
    u32 sector_offset;
    u32 sector_count;
    void *dst_buf;
} EgUtilW12CdStreamState;

typedef struct EgUtilW12CardState {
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
    char *cur_dir;
    s32 data_size;
    s32 host_size;
    u32 reserved_b0;
    u8 *dst_buf;
    const u8 *src_buf;
} EgUtilW12CardState;

typedef struct EgUtilW12SoundSlot {
    u32 addr_00;
    u32 addr_04;
    u32 addr_08;
    u32 base_addr;
    u32 size_10;
    u32 size_14;
    s16 slot_id;
    s8 reserved_1a;
    s8 pad_1b;
    u32 pad_1c;
} EgUtilW12SoundSlot;

typedef struct EgUtilW12AuxSlot {
    u32 active;
    u32 alloc_size_04;
    s32 slot_idx;
    s32 param_c;
} EgUtilW12AuxSlot;

typedef struct EgUtilW12StreamSlot {
    s32 state;
    u32 pad_04;
    s16 pad_08;
    s16 pad_0a;
    s32 pad_0c;
    s32 pad_10;
    s16 pad_14;
    s16 pad_16;
} EgUtilW12StreamSlot;

typedef struct EgUtilW12SoundMgr {
    EgUtilW12SoundSlot slots[EGUTIL_W12_IOP_SLOT_COUNT];
    EgUtilW12AuxSlot aux_slots[EGUTIL_W12_AUX_SLOT_COUNT];
    u8 voice_bytes[EGUTIL_W12_VOICE_ENTRY_COUNT][4];
    u8 pad_438[8];
    EgUtilW12StreamSlot stream_slots[EGUTIL_W12_STREAM_SLOT_COUNT];
    EgUtilW12StreamSlot stream_cmd_buf;
    u32 iop_heap_attr;
    u32 spu_heap_base;
    u32 iop_heap_top;
    u32 reserved_4c4;
    u32 iop_transfer_buf;
    u32 cmd_buf_addr;
    u32 reserved_4d0;
    u16 pad_4d4;
    u16 sound_enabled_4d6;
} EgUtilW12SoundMgr;

typedef struct EgUtilW12MovieRingState {
    u32 tex_base;
    u32 dma_base;
    s32 write_idx;
    s32 queued_count;
    s32 frame_count;
} EgUtilW12MovieRingState;

typedef struct EgUtilW12MovieRingFrame {
    s32 state;
    u8 pad_04[0x3C];
} EgUtilW12MovieRingFrame;

typedef struct EgUtilW12MovieAudioState {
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
} EgUtilW12MovieAudioState;

_Static_assert(sizeof(EgUtilW12ButtonRepeat) == 4U, "EgUtilW12ButtonRepeat size");
_Static_assert(sizeof(EgUtilW12PadSlot) == EGUTIL_W12_PAD_SLOT_SIZE, "EgUtilW12PadSlot size");
_Static_assert(sizeof(EgUtilW12FontContext) == 0x850U, "EgUtilW12FontContext size");
_Static_assert(sizeof(EgUtilW12CdFileEntry) == 0x20U, "EgUtilW12CdFileEntry size");
_Static_assert(sizeof(EgUtilW12SoundSlot) == 0x20U, "EgUtilW12SoundSlot size");
_Static_assert(sizeof(EgUtilW12AuxSlot) == 0x10U, "EgUtilW12AuxSlot size");
_Static_assert(sizeof(EgUtilW12StreamSlot) == 0x18U, "EgUtilW12StreamSlot size");
_Static_assert(sizeof(EgUtilW12SoundMgr) == 0x4D8U, "EgUtilW12SoundMgr size");
_Static_assert(sizeof(EgUtilW12MovieRingState) == 0x14U, "EgUtilW12MovieRingState size");
_Static_assert(sizeof(EgUtilW12MovieRingFrame) == 0x40U, "EgUtilW12MovieRingFrame size");
_Static_assert(sizeof(EgUtilW12MovieAudioState) == 0x54U, "EgUtilW12MovieAudioState size");

extern EgUtilW12PadSlot g_egutil_channel_slots[][4];
extern u8 g_egutil_w8_pad_port_mask[2];
extern EgUtilW12FontContext g_egutil_font_ctx;
extern EgUtilW12CdFileEntry g_egutil_cd_files[];
extern EgUtilW12CdStreamState g_egutil_cd_stream;
extern s32 g_egworld_w6_bgm_active_flag;
extern EgUtilW12CardState g_egutil_card_state;
extern EgUtilW12SoundMgr *g_egutil_slot_table;

extern f32 EgUtil_WrapAngle(f32 angle);
extern void EgWorld_ClearActiveBgmState(void);
extern void FlushCache(s32 mode);
extern s32 SCE__sceOpen(const char *path, s32 flags);
extern s32 SCE__sceLseek(s32 fd, s32 offset, s32 whence);
extern s32 SCE__sceClose(s32 fd);
extern s32 SCE__scePadInit(s32 mode);
extern s32 SCE__sceMcInit(void);
extern s32 sceSifAllocIopHeap(u32 size);
extern s32 sceSifFreeIopHeap(u32 addr);
extern s32 SCE__sceSifLoadIopHeap(const char *path, u32 iop_addr);

extern s32 MovieOut_IsEmpty(const EgUtilW12MovieRingState *ring_state);
extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);

static inline EgUtilW12MovieRingFrame *egutil_w12_ring_frame_at(u32 dma_base, s32 index) {
    u32 addr = dma_base + ((u32)index * EGUTIL_W12_MOVIE_RING_DMA_STRIDE);
    return (EgUtilW12MovieRingFrame *)(u64)addr;
}

static inline s32 egutil_w12_vsprintf(char *dst, const char *fmt, void *ap) {
#if defined(_WIN32)
    va_list args = (va_list)ap;
    return vsprintf(dst, fmt, args);
#else
    if (ap == NULL) {
        return sprintf(dst, "%s", fmt != NULL ? fmt : "");
    }
    va_list args;
    va_copy(args, *(va_list *)ap);
    s32 n = vsprintf(dst, fmt, args);
    va_end(args);
    return n;
#endif
}

void EgUtil_EnablePadButtonRepeat(s32 port, s32 slot, u16 mask, u16 initial_delay, u16 repeat_interval);
void EgUtil_VPrintfFontText(const char *fmt, void *ap);
void MovieOut_PushWriteSlot(EgUtilW12MovieRingState *ring_state);
s32 EgUtil_StartCdRead(s32 file_idx, void *dst_buf, u32 sector_offset, u32 sector_count);
s32 EgUtil_OpenFileWithSize(const char *path, s32 *out_size);
s32 EgUtil_GetCardFreeBlocks(s32 port, s32 slot);
s32 EgUtil_InitPadSystem(s32 mode);
s32 EgUtil_TransferSoundBankToSpu(s32 slot_index, s32 mode);
void EgUtil_SendSoundStreamSlot(s32 stream_idx);
u32 MovieOut_GetReadSlot(const EgUtilW12MovieRingState *ring_state);
s32 EgUtil_SetAuxSoundSlotParam(s32 aux_slot, s32 param);
s32 EgUtil_InitMemoryCard(void);
s32 MovieAudio_Init(EgUtilW12MovieAudioState *audio_state, u32 audio_buf, s32 buf_size, s32 spu_buf_size);
s32 EgUtil_ResumeAuxSoundSlot(s32 aux_slot);
s32 EgUtil_StartCdSeek(s32 file_idx, u32 sector_offset);
s32 EgUtil_FreeAuxSoundSlot(s32 aux_slot);
s32 EgUtil_StopAuxSoundSlot(s32 aux_slot);
s32 EgUtil_PauseAuxSoundSlot(s32 aux_slot);
s32 EgUtil_FreeSoundStreamSlot(s32 stream_idx);
f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);
s32 EgUtil_FreeSoundSlotBuffer(s32 slot_index);
s32 EgUtil_SetSoundSlotVolume(s32 slot_index, s32 volume);
s32 EgUtil_LoadFileToIopHeap(const char *path, u32 iop_addr);
s32 EgUtil_McQueueChdir(s32 port, s32 slot, const char *path, char *cur_dir);

#endif /* EG_UTIL_SOUND_SLOT_AUX_H */
