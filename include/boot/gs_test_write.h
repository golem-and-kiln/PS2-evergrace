#ifndef EG_BOOT_GS_TEST_WRITE_H
#define EG_BOOT_GS_TEST_WRITE_H

#include "common.h"

#define EGBOOT_W17_DMAC_CHCR_ACTIVE 0x100U
#define EGBOOT_W17_GIF_STAT_FIFO_MASK 0xC00U
#define EGBOOT_W17_GIF_D2_CHCR ((volatile u32 *)(uintptr_t)0x1000A000U)
#define EGBOOT_W17_GIF_D2_MADR ((volatile u32 *)(uintptr_t)0x1000A010U)
#define EGBOOT_W17_GIF_D2_QWC ((volatile u32 *)(uintptr_t)0x1000A020U)
#define EGBOOT_W17_GIF_STAT ((volatile u32 *)(uintptr_t)0x10003020U)

#define EGBOOT_W17_PKT_TEST_PHYS 0x0177A100U
#define EGBOOT_W17_PKT_TEST_UNCACHED ((volatile EgBootW17GsAdPacket *)(uintptr_t)0x2177A100U)
#define EGBOOT_W17_PKT_PACKED16X4_PHYS 0x0177A260U
#define EGBOOT_W17_PKT_PACKED16X4_UNCACHED ((volatile EgBootW17GsAdPacket *)(uintptr_t)0x2177A260U)

#define EGBOOT_W17_TRX_RING_LEN 32
#define EGBOOT_W17_TRX_PACKET_QWC 5U
#define EGBOOT_W17_GIFTAG_TRX_LO 0x8004U
#define EGBOOT_W17_GIFTAG_TRX_HI 0x10004000U
#define EGBOOT_W17_GS_REG_BITBLTBUF 0x50ULL
#define EGBOOT_W17_GS_REG_TRXPOS 0x51ULL
#define EGBOOT_W17_GS_REG_TRXREG 0x52ULL
#define EGBOOT_W17_GS_REG_TRXDIR 0x53ULL
#define EGBOOT_W17_TRXPOS_DIR_LOCAL 0xC000ULL
#define EGBOOT_W17_TRXDIR_LOCAL_TO_LOCAL 2ULL

typedef struct EgBootW17GsAdPacket {
    u32 gif_lo;
    u32 gif_hi;
    u32 reg_lo;
    u32 reg_hi;
    u64 data;
    u64 addr;
} EgBootW17GsAdPacket;

_Static_assert(sizeof(EgBootW17GsAdPacket) == 0x20, "EgBootW17GsAdPacket must be 32 bytes");

typedef struct EgBootW17TrxPacket {
    u32 gif_lo;
    u32 gif_hi;
    u32 reg_lo;
    u32 reg_hi;
    u64 bitbltbuf_data;
    u64 bitbltbuf_addr;
    u64 trxpos_data;
    u64 trxpos_addr;
    u64 trxreg_data;
    u64 trxreg_addr;
    u64 trxdir_data;
    u64 trxdir_addr;
} EgBootW17TrxPacket;

_Static_assert(sizeof(EgBootW17TrxPacket) == 0x50, "EgBootW17TrxPacket must be 80 bytes");

typedef struct EgBootW17OverlayConfig {
    u32 active_mask;
    u32 reserved_04[3];
    u8 active;
    u8 mode_flag;
    u8 reserved_12[6];
    u64 fade_modes;
    f32 fade_target[4];
    f32 fade_step[4];
    f32 fade_cur[4];
} EgBootW17OverlayConfig;

_Static_assert(sizeof(EgBootW17OverlayConfig) == 0x50, "EgBootW17OverlayConfig must be 80 bytes");

/* Existing canonical globals (from config/symbol_addrs.txt) */
extern EgBootW17OverlayConfig g_egscript_overlay_config;

/* New Wave 17 globals */
extern s32 g_egboot_w17_trx_slot_index;
extern EgBootW17TrxPacket g_egboot_w17_trx_packet_ring[EGBOOT_W17_TRX_RING_LEN];

/* External callees */
extern void EgBoot_StartGifDma(u32 src_addr, u32 qwc, u32 dma_mode, s32 skip_cache_flush);

/* Wave 17 lifted functions */
void EgBoot_SetGsTest(
    s32 reg,
    s32 ate,
    s32 atst,
    s32 aref,
    s32 afail,
    s32 date,
    s32 datm,
    s32 zte,
    s32 ztst);
void EgBoot_WriteGsRegPacked16x4(
    s32 reg,
    s32 nibble_0,
    s32 nibble_1,
    s32 nibble_2,
    s32 nibble_3,
    s32 nibble_4,
    s32 nibble_5,
    s32 nibble_6,
    s32 nibble_7,
    s32 nibble_8,
    s32 nibble_9,
    s32 nibble_10,
    s32 nibble_11,
    s32 nibble_12,
    s32 nibble_13,
    s32 nibble_14,
    s32 nibble_15);
void EgBoot_CopyGsVramImage(
    s32 src_tbp,
    s32 src_x,
    s32 src_y,
    s32 width,
    s32 height,
    s32 dst_tbp,
    s32 dst_x,
    s32 dst_y,
    s32 psm);
void EgBoot_SetOverlayTransform(
    u64 packed_flags,
    f32 target_r,
    f32 target_g,
    f32 target_b,
    f32 target_a,
    f32 cur_r,
    f32 cur_g,
    f32 cur_b,
    f32 cur_a,
    f32 step_r,
    f32 step_g,
    f32 step_b,
    f32 step_a);

/* Static inline helpers to keep .c free of raw pointer casts */
static inline u32 egboot_w17_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

#endif /* EG_BOOT_GS_TEST_WRITE_H */
