#ifndef EG_UTIL_CARD_INFO_POLL_H
#define EG_UTIL_CARD_INFO_POLL_H

#include "common.h"

#define EGUTIL_FONT_DMAC_CHCR ((volatile u32 *)(u64)0x1000A000U)
#define EGUTIL_FONT_DMAC_MADR ((volatile u32 *)(u64)0x1000A010U)
#define EGUTIL_FONT_DMAC_QWC  ((volatile u32 *)(u64)0x1000A020U)
#define EGUTIL_FONT_GIF_STAT  ((volatile u32 *)(u64)0x10003020U)

#define EGUTIL_FONT_DMAC_BUSY 0x100U
#define EGUTIL_FONT_DMAC_START 0x100U
#define EGUTIL_FONT_GIF_FIFO_MASK 0xC00U

#define EGUTIL_SIF_CHUNK_SIZE 0x4000
#define EGUTIL_IOP_SLOT_COUNT 0x10U
#define EGUTIL_IOP_HEAP_BASE  0x5010U

typedef struct EgUtilCardSlotInfo {
    s32 card_types[6][4];
    s32 card_results[6][4];
    u8 status_bytes[0x18];
    s32 error_code;
} EgUtilCardSlotInfo;

typedef struct EgUtilMcDirEntry {
    u8 raw_bytes[0x40];
} EgUtilMcDirEntry;

typedef struct EgUtilMcOpState {
    u8 header_bytes[0x80];
    s32 port;
    s32 slot;
    s32 active;
    s32 step;
    s32 reserved_90;
    s32 dir_entry_count;
    s32 status_code;
    s32 retry_count;
    const char *path;
    char *cur_dir;
    u32 dir_mode;
    s32 dir_max_entries;
    EgUtilMcDirEntry *dir_table;
    u32 extra_b4;
    void *data_ptr;
} EgUtilMcOpState;

typedef union EgUtilCardState {
    EgUtilCardSlotInfo slot_info;
    EgUtilMcOpState op;
} EgUtilCardState;

typedef struct EgUtilCdStreamState {
    u8 mode;
    u8 pad_01[3];
    u8 step;
    u8 pad_05[11];
    u32 cd_mode;
    u32 *lba_ptr;
    u32 sector_offset;
    u32 sector_count;
    void *dst_buf;
} EgUtilCdStreamState;

typedef struct EgUtilFontTexInfo {
    s32 tex_base;
    s32 clut_base;
    s32 tex_buf_width;
} EgUtilFontTexInfo;

typedef struct EgUtilGsLoadImage {
    u64 qwords[12];
} EgUtilGsLoadImage;

typedef struct EgUtilTexFlushPacket {
    u32 giftag_lo;
    u32 giftag_hi;
    u32 regs_lo;
    u32 regs_hi;
    u32 texflush_val_lo;
    u32 texflush_val_hi;
    u32 texflush_reg_lo;
    u32 texflush_reg_hi;
} EgUtilTexFlushPacket;

typedef struct EgUtilSifDmaEntry {
    u32 data;
    u32 addr;
    u32 size;
    u32 attr;
} EgUtilSifDmaEntry;

typedef struct EgUtilSifTransferCtrl {
    u32 iop_dst;
    u32 ee_src;
    s32 remaining;
    u32 dma_size;
    u32 last_size;
    s32 dma_id;
    s32 active;
} EgUtilSifTransferCtrl;

typedef struct EgUtilIopSlot {
    u32 addr_00;
    u32 addr_04;
    u32 addr_08;
    u32 base_addr;
    u32 reserved_10;
    u32 size;
    u8 tail_bytes[8];
} EgUtilIopSlot;

typedef struct EgUtilIopSoundMgr {
    EgUtilIopSlot slots[16];
    u8 mid_bytes[0x2C0];
    u32 iop_heap_top;
    u32 reserved_4c4;
    u32 iop_transfer_buf;
} EgUtilIopSoundMgr;

_Static_assert(sizeof(EgUtilCardSlotInfo) == 0xDC, "EgUtilCardSlotInfo size");
_Static_assert(sizeof(EgUtilFontTexInfo) == 0xC, "EgUtilFontTexInfo size");
_Static_assert(sizeof(EgUtilGsLoadImage) == 0x60, "EgUtilGsLoadImage size");
_Static_assert(sizeof(EgUtilTexFlushPacket) == 0x20, "EgUtilTexFlushPacket size");
_Static_assert(sizeof(EgUtilSifDmaEntry) == 0x10, "EgUtilSifDmaEntry size");
_Static_assert(sizeof(EgUtilSifTransferCtrl) == 0x1C, "EgUtilSifTransferCtrl size");
_Static_assert(sizeof(EgUtilIopSlot) == 0x20, "EgUtilIopSlot size");
_Static_assert(sizeof(EgUtilIopSoundMgr) == 0x4CC, "EgUtilIopSoundMgr size");

extern EgUtilCardState g_egutil_card_state;
extern EgUtilCdStreamState g_egutil_cd_stream;
extern EgUtilFontTexInfo g_egutil_font_tex_info;
extern EgUtilTexFlushPacket g_egutil_texflush_packet;
extern const u32 g_egutil_font_tex_data[];
extern const u32 g_egutil_font_clut_data[];
extern EgUtilSifDmaEntry g_egutil_sif_dma_entry;
extern EgUtilSifTransferCtrl g_egutil_sif_xfer_ctrl;
extern EgUtilIopSoundMgr *g_egutil_slot_table;

extern s32 SCE__sceCdRead(u32 lbn, u32 sectors, void *buf, u32 *mode);
extern s32 SCE__sceCdSeek(u32 lbn);
extern s32 SCE__sceCdSync(s32 mode);
extern void FlushCache(s32 mode);
extern void *sceDmaGetChan(s32 id);
extern void sceGsSetDefLoadImage(EgUtilGsLoadImage *gs_img, s32 dbp, s32 dbw, s32 dpsm, s32 x, s32 y, s32 w, s32 h);
extern void sceGsExecLoadImage(EgUtilGsLoadImage *gs_img, const u32 *src_addr);
extern s32 sceSifDmaStat(s32 id);
extern s32 sceSifSetDma(EgUtilSifDmaEntry *sdd, s32 len);
extern s32 sceSifFreeIopHeap(u32 addr);
extern s32 EgUtil_SendSoundRpcCmd(s32 sync_mode, s32 rpc_cmd, u32 p0, u32 p1, u32 p2, u32 p3, u32 p4, u32 p5, u32 p6, u32 p7);

s32 EgUtil_CheckCardInfo(s32 bank, s32 slot);
s32 EgUtil_PollCdStream(s32 wait_until_done);
void EgUtil_LoadFontTexture(s32 tex_base, s32 clut_base);
s32 EgUtil_StepIopTransfer(void);
s32 EgUtil_FreeSoundSlot(u32 slot_index);

#endif /* EG_UTIL_CARD_INFO_POLL_H */
