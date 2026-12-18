#ifndef EG_UTIL_SOUND_BANK_LOAD_H
#define EG_UTIL_SOUND_BANK_LOAD_H

#include "common.h"
#include <string.h>

#define EGUTIL_W9_IPU_CMD       ((volatile u32 *)(u64)0x10002000U)
#define EGUTIL_W9_IPU_CTRL      ((volatile u32 *)(u64)0x10002010U)
#define EGUTIL_W9_IPU_BP        ((volatile u32 *)(u64)0x10002020U)

#define EGUTIL_W9_GIF_DMAC_CHCR ((volatile u32 *)(u64)0x1000A000U)
#define EGUTIL_W9_GIF_DMAC_MADR ((volatile u32 *)(u64)0x1000A010U)
#define EGUTIL_W9_GIF_DMAC_QWC  ((volatile u32 *)(u64)0x1000A020U)

#define EGUTIL_W9_D3_MADR       ((volatile u32 *)(u64)0x1000B010U)
#define EGUTIL_W9_D3_QWC        ((volatile u32 *)(u64)0x1000B020U)

#define EGUTIL_W9_D4_CHCR       ((volatile u32 *)(u64)0x1000B400U)
#define EGUTIL_W9_D4_MADR       ((volatile u32 *)(u64)0x1000B410U)
#define EGUTIL_W9_D4_QWC        ((volatile u32 *)(u64)0x1000B420U)
#define EGUTIL_W9_D4_TADR       ((volatile u32 *)(u64)0x1000B430U)

#define EGUTIL_W9_DMAC_ADDR_MASK     0x0FFFFFFFU
#define EGUTIL_W9_DMAC_PHYS_LO31     0x7FFFFFFFU
#define EGUTIL_W9_DMAC_CHCR_BUSY     0x100U
#define EGUTIL_W9_DMAC_CHCR_START    0x100U
#define EGUTIL_W9_DMAC_CHCR_TAG_CNT  0x30000000U
#define EGUTIL_W9_SD_ADDR_MASK       0x00FFFFFFU

#define EGUTIL_W9_IOP_SLOT_COUNT     16U
#define EGUTIL_W9_IOP_MEM_LIMIT      0x001FFFFFU
#define EGUTIL_W9_IOP_SPU_LIMIT      0x001E7FBFU
#define EGUTIL_W9_IOP_HEAP_BASE      0x5010U
#define EGUTIL_W9_VOICE_ENTRY_COUNT  0x7EU
#define EGUTIL_W9_AUX_SLOT_COUNT     4U
#define EGUTIL_W9_STREAM_SLOT_COUNT  4U

#define EGUTIL_W9_MC_CMD_NONE        0
#define EGUTIL_W9_MC_STATUS_LOAD_ERR 0x47
#define EGUTIL_W9_MC_STATUS_LOAD_OK  0x48
#define EGUTIL_W9_MC_STATUS_IO_ERR   0x64
#define EGUTIL_W9_MC_STEP_ABORT      0x64

typedef struct EgUtilW9CardState {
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
} EgUtilW9CardState;

typedef struct EgUtilW9SoundSlot {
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
} EgUtilW9SoundSlot;

typedef struct EgUtilW9AuxSlot {
    u32 active;
    u32 alloc_size_04;
    s32 slot_idx;
    s32 param_c;
} EgUtilW9AuxSlot;

typedef struct EgUtilW9StreamSlot {
    s32 state;
    u32 channel_flags_04;
    u16 vol_left_08;
    u16 vol_right_0a;
    u32 rate_mode_0c;
    u32 loop_mode_10;
    u16 bank_left_14;
    u16 bank_right_16;
} EgUtilW9StreamSlot;

typedef struct EgUtilW9SoundMgr {
    EgUtilW9SoundSlot slots[EGUTIL_W9_IOP_SLOT_COUNT];
    EgUtilW9AuxSlot aux_slots[EGUTIL_W9_AUX_SLOT_COUNT];
    u8 voice_bytes[EGUTIL_W9_VOICE_ENTRY_COUNT][4];
    u8 pad_438[8];
    EgUtilW9StreamSlot stream_slots[EGUTIL_W9_STREAM_SLOT_COUNT];
    u8 pad_4a0[0x18];
    u32 iop_heap_attr;
    u32 spu_heap_base;
    u32 iop_heap_top;
    u32 reserved_4c4;
    u32 iop_transfer_buf;
    u32 cmd_buf_addr;
    u32 reserved_4d0;
    u16 stereo_flag_4d4;
    u16 sound_enabled_4d6;
} EgUtilW9SoundMgr;

typedef struct EgUtilW9SifDmaEntry {
    u32 data;
    u32 addr;
    u32 size;
    u32 attr;
} EgUtilW9SifDmaEntry;

typedef struct EgUtilW9SifTransferCtrl {
    u32 iop_dst;
    u32 ee_src;
    s32 remaining;
    u32 dma_size;
    u32 last_size;
    s32 dma_id;
    s32 active;
} EgUtilW9SifTransferCtrl;

typedef struct EgUtilW9SifRpcClientData {
    u8 raw_bytes[0x24];
    u32 server;
} EgUtilW9SifRpcClientData;

typedef struct EgUtilW9FontQuad {
    u8 raw_bytes[0x60];
} EgUtilW9FontQuad;

typedef struct EgUtilW9FontDmaBuffer {
    u32 giftag_lo;
    u32 giftag_hi;
    u32 regs_lo;
    u32 regs_hi;
    EgUtilW9FontQuad quads[64];
} EgUtilW9FontDmaBuffer;

typedef struct EgUtilW9FontContext {
    EgUtilW9FontQuad *write_ptr;
    u8 pad_04[0x0C];
    s32 start_x;
    s32 start_y;
    s32 box_w;
    s32 box_h;
    s32 pos_z;
    u8 pad_24[0x28];
    s32 text_len;
    s8 text_buf[256];
} EgUtilW9FontContext;

typedef struct EgUtilW9MovieStamp {
    s64 pts;
    s64 dts;
    s32 offset;
    s32 size;
} EgUtilW9MovieStamp;

typedef struct EgUtilW9MovieStampOut {
    s64 pts;
    s64 dts;
} EgUtilW9MovieStampOut;

typedef struct EgUtilW9MovieStream {
    u32 ring_buf_addr;
    u32 dma_tags_addr;
    s32 block_count;
    s32 read_idx;
    s32 queued_blocks;
    s32 buffered_bytes;
    u32 reserved_18;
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
    u32 reserved_48[2];
    u32 stamps_addr;
    s32 capacity;
    s32 count;
    s32 head;
} EgUtilW9MovieStream;

typedef struct EgUtilW9MovieAudioState {
    s32 mode;
    u8 pad_04[0x2C];
    u32 ring_base;
    s32 write_pos;
    s32 buffered_bytes;
    s32 ring_size;
    u32 reserved_40;
    u32 spu_buf_base;
    s32 spu_buf_size;
    s32 spu_write_pos;
    s32 spu_total_sent;
} EgUtilW9MovieAudioState;

_Static_assert(sizeof(EgUtilW9SoundSlot) == 0x20, "EgUtilW9SoundSlot size");
_Static_assert(sizeof(EgUtilW9AuxSlot) == 0x10, "EgUtilW9AuxSlot size");
_Static_assert(sizeof(EgUtilW9StreamSlot) == 0x18, "EgUtilW9StreamSlot size");
_Static_assert(sizeof(EgUtilW9SoundMgr) == 0x4D8, "EgUtilW9SoundMgr size");
_Static_assert(sizeof(EgUtilW9SifDmaEntry) == 0x10, "EgUtilW9SifDmaEntry size");
_Static_assert(sizeof(EgUtilW9SifTransferCtrl) == 0x1C, "EgUtilW9SifTransferCtrl size");
_Static_assert(sizeof(EgUtilW9SifRpcClientData) == 0x28, "EgUtilW9SifRpcClientData size");
_Static_assert(sizeof(EgUtilW9FontQuad) == 0x60, "EgUtilW9FontQuad size");
_Static_assert(sizeof(EgUtilW9MovieStamp) == 0x18, "EgUtilW9MovieStamp size");
_Static_assert(sizeof(EgUtilW9MovieStampOut) == 0x10, "EgUtilW9MovieStampOut size");
_Static_assert(sizeof(EgUtilW9MovieStream) == 0x60, "EgUtilW9MovieStream size");
_Static_assert(sizeof(EgUtilW9MovieAudioState) == 0x54, "EgUtilW9MovieAudioState size");

extern EgUtilW9CardState g_egutil_card_state;
extern s32 g_egutil_w8_mc_fd;
extern s32 g_egutil_w9_mc_read_offset;
extern u8 g_egutil_w8_mc_work_buf[];
extern EgUtilW9SoundMgr *g_egutil_slot_table;
extern EgUtilW9SifDmaEntry g_egutil_sif_dma_entry;
extern EgUtilW9SifTransferCtrl g_egutil_sif_xfer_ctrl;
extern EgUtilW9SifRpcClientData g_egutil_w9_snd_rpc_client;
extern EgUtilW9SoundMgr g_egutil_w9_sound_mgr_buf;
extern u32 g_egutil_w9_iop_xfer_work_buf[];
extern EgUtilW9FontContext g_egutil_font_ctx;
extern EgUtilW9FontDmaBuffer g_egutil_w9_font_dma_buf;
extern const u8 g_egutil_w9_dma_add_inactive_msg[];

extern s32 EgUtil_McProbeInfoStep(s32 port, s32 slot, s32 *card_type, s32 *card_free, s32 *card_format, s32 step);
extern s32 MemCard_MapSyncStatus(s32 status_code);
extern void MemCard_SetErrorState(s32 status_code);
extern s32 SCE__sceMcOpen(s32 port, s32 slot, const char *name, s32 mode);
extern s32 SCE__sceMcClose(s32 fd);
extern s32 SCE__sceMcRead(s32 fd, void *buffer, s32 size);
extern s32 SCE__sceMcSync(s32 mode, s32 *cmd, s32 *result);

extern u32 sceSifAllocIopHeap(u32 size);
extern s32 sceSifFreeIopHeap(u32 addr);
extern s32 sceSifSetDma(EgUtilW9SifDmaEntry *sdd, s32 len);
extern s32 sceSifDmaStat(s32 id);
extern s32 SCE__sceSifBindRpc(EgUtilW9SifRpcClientData *client, s32 rpc_number, s32 mode);
extern void FlushCache(s32 mode);
extern s32 EgUtil_StartSifTransfer(u32 iop_dst, u32 ee_src, u32 transfer_size);
extern s32 EgUtil_StepIopTransfer(void);
extern s32 EgUtil_FreeSoundSlot(u32 slot_index);
extern s32 EgUtil_GetFileAlignedSize(const char *path);
extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);
extern s32 EgUtil_LoadFileToIopHeap(const char *path, u32 iop_addr);

extern void EgUtil_EmitFontGlyph(s8 glyph_char, s32 pos_x, s32 pos_y, s32 pos_z);
extern void EgUtil_FlushFontSetup(void);

extern s32 WaitSema(s32 sid);
extern s32 SignalSema(s32 sid);
extern void Movie_DebugPrint(const u8 *msg);
extern void IpuDma_WriteToIpuChcr(u32 chcr);
extern void IpuDma_WriteFromIpuChcr(u32 chcr);
extern s32 MovieStream_GetBlockIndex(const EgUtilW9MovieStream *stream, u32 madr);
extern void Movie_SetDmaTag(u32 tag_addr, u32 data_addr, s32 id, s32 qwc);
extern s32 SCE__sceSdRemote(s32 mode, ...);
extern void EgUtil_CalcAudioSpuWriteAreas(s32 *out_a0_addr, s32 *out_a0_size, s32 *out_a1_addr, s32 *out_a1_size, EgUtilW9MovieAudioState *audio_state, s32 iop_offset);
extern s32 MovieAudio_SendTwoAreas(s32 spu_a0, s32 spu_sz0, s32 spu_a1, s32 spu_sz1, u32 ee_a0, s32 ee_sz0, u32 ee_a1, s32 ee_sz1);

static inline EgUtilW9MovieStamp *egutil_w9_stamp_at(u32 stamps_addr, s32 index) {
    EgUtilW9MovieStamp *base = (EgUtilW9MovieStamp *)(u64)stamps_addr;
    return &base[index];
}

static inline u32 egutil_w9_phys_addr_lo31(const void *ptr) {
    return (u32)(u64)ptr & EGUTIL_W9_DMAC_PHYS_LO31;
}

static inline u32 egutil_w9_font_quad_qwc(const EgUtilW9FontQuad *write_ptr, const EgUtilW9FontDmaBuffer *dma_buf) {
    s32 byte_diff = (s32)((const u8 *)write_ptr - (const u8 *)dma_buf);
    return (u32)(byte_diff >> 4);
}

s32 EgUtil_McReadRawStep(void);
s32 EgUtil_LoadSoundBankDirect(s32 slot_index, u32 addr_a, u32 size_a, u32 addr_b, s32 size_b, s8 flag);
s32 MovieStream_RestartDma(EgUtilW9MovieStream *stream);
s32 EgUtil_CompactSoundHeap(void);
s32 EgUtil_LoadSoundBankFromFile(s32 slot_index, const char *path_a, const char *path_b, s8 flag);
s32 EgUtil_InitSoundDriver(void);
s32 MovieStream_AddDma(EgUtilW9MovieStream *stream);
void EgUtil_FlushFontText(void);
s32 EgUtil_RegisterSoundBank(s32 slot_index, u32 iop_addr_a, u32 size_a, u32 iop_addr_b, u32 size_b, s8 flag);
s32 EgUtil_StepMovieAudio(EgUtilW9MovieAudioState *audio_state);
s32 MovieStream_GetStamp(EgUtilW9MovieStream *stream, EgUtilW9MovieStampOut *out_stamp);

#endif /* EG_UTIL_SOUND_BANK_LOAD_H */
