#ifndef EG_UTIL_QUEUE_CARD_OP_H
#define EG_UTIL_QUEUE_CARD_OP_H

#include "common.h"

#define EGUTIL_GIF_DMAC_CHCR ((volatile u32 *)(u64)0x1000A000U)
#define EGUTIL_GIF_DMAC_MADR ((volatile u32 *)(u64)0x1000A010U)
#define EGUTIL_GIF_DMAC_QWC  ((volatile u32 *)(u64)0x1000A020U)

#define EGUTIL_SPR_DMAC_CHCR ((volatile u32 *)(u64)0x1000B400U)
#define EGUTIL_SPR_DMAC_SADR ((volatile u32 *)(u64)0x1000B420U)
#define EGUTIL_SPR_DMAC_TADR ((volatile u32 *)(u64)0x1000B430U)

#define EGUTIL_SPR_DMAC_ADDR_MASK 0x0FFFFFFFU
#define EGUTIL_DMAC_CHCR_BUSY 0x100U
#define EGUTIL_DMAC_CHCR_START_NORMAL 0x100U
#define EGUTIL_SPR_DMAC_CHCR_CHAIN 0x105U

#define EGUTIL_SPR_MAX_CHUNK 0xFFF40
#define EGUTIL_TIMER_WRAP_PERIOD 0x400

#define EGUTIL_CARD_PORT_LIMIT 3U
#define EGUTIL_CARD_SLOT_LIMIT 5U
#define EGUTIL_CARD_ERR_PROBE 0x33

typedef struct EgUtilCardCommand {
    s32 port;
    s32 slot;
    s32 active_cmd;
    s32 result;
    s32 progress;
    s32 reserved_14;
    s32 error_code;
    s32 reserved_1c;
    u32 param_0;
} EgUtilCardCommand;

typedef struct EgUtilButtonRepeat {
    u8 initial_delay;
    u8 repeat_interval;
    u8 timer;
    u8 stage;
} EgUtilButtonRepeat;

typedef struct EgUtilInputRepeatState {
    u8 lead_bytes[0x102];
    u16 held_mask;
    u8 mid_bytes[0x1C];
    u16 pressed_mask;
    u16 repeat_mask;
    EgUtilButtonRepeat entries[16];
    u16 enabled_mask;
} EgUtilInputRepeatState;

typedef struct EgUtilDmaTag {
    u64 dma_tag;
    u64 pad_qword;
} EgUtilDmaTag;

typedef struct EgUtilFontVertex {
    u32 tex_u;
    u32 tex_v;
    u32 pad_08[2];
    u32 color_r;
    u32 color_g;
    u32 color_b;
    u32 color_a;
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u32 pad_2c;
} EgUtilFontVertex;

typedef struct EgUtilFontQuad {
    EgUtilFontVertex top_left;
    EgUtilFontVertex bottom_right;
} EgUtilFontQuad;

typedef struct EgUtilFontContext {
    EgUtilFontQuad *write_ptr;
    u8 lead_bytes[0x2C];
    u32 color_r;
    u32 color_g;
    u32 color_b;
    u32 reserved_3c;
    s32 tex_base;
    s32 clut_base;
    s32 tex_buf_width;
} EgUtilFontContext;

typedef struct EgUtilFontGifPacket {
    u32 giftag_lo;
    u32 giftag_hi;
    u32 regs_lo;
    u32 regs_hi;
    u64 tex0_val;
    u64 tex0_reg;
    u64 tex1_val;
    u64 tex1_reg;
    u64 fba_val;
    u64 fba_reg;
    u64 alpha_val;
    u64 alpha_reg;
    u64 dthe_val;
    u64 dthe_reg;
} EgUtilFontGifPacket;

_Static_assert(sizeof(EgUtilCardCommand) == 0x24, "EgUtilCardCommand size");
_Static_assert(sizeof(EgUtilButtonRepeat) == 4, "EgUtilButtonRepeat size");
_Static_assert(sizeof(EgUtilInputRepeatState) == 0x166, "EgUtilInputRepeatState size");
_Static_assert(sizeof(EgUtilDmaTag) == 0x10, "EgUtilDmaTag size");
_Static_assert(sizeof(EgUtilFontVertex) == 0x30, "EgUtilFontVertex size");
_Static_assert(sizeof(EgUtilFontQuad) == 0x60, "EgUtilFontQuad size");
_Static_assert(sizeof(EgUtilFontGifPacket) == 0x60, "EgUtilFontGifPacket size");

extern EgUtilCardCommand g_egutil_card_cmd;
extern s32 g_egutil_timer_mode;
extern s32 g_egutil_timer_sample;
extern s32 g_egutil_timer_wrap_pending;
extern s32 g_egutil_timer_base;
extern s32 g_egutil_timer_prev_sample;
extern s32 g_egutil_timer_reset_flag;
extern s32 g_egutil_timer_total;
extern s32 g_egutil_timer_peak;
extern EgUtilDmaTag g_egutil_spr_dma_tags[];
extern EgUtilFontContext g_egutil_font_ctx;
extern EgUtilFontGifPacket g_egutil_font_gif_packet;

s32 EgUtil_QueueCardOpB(s32 port, s32 slot, u32 param);
s32 EgUtil_QueueCardOpD(s32 port, s32 slot, u32 param);
s32 EgUtil_QueueCardProbe(s32 port, s32 slot);
void EgUtil_UpdateButtonRepeat(EgUtilInputRepeatState *input);
void EgUtil_UpdateTimerCounter(void);
void EgUtil_UploadToScratchpad(u32 src_addr, s32 byte_size);
void EgUtil_EmitFontGlyph(s8 glyph_char, s32 pos_x, s32 pos_y, s32 pos_z);
void EgUtil_FlushFontSetup(void);

#endif /* EG_UTIL_QUEUE_CARD_OP_H */
