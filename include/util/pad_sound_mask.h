#ifndef EG_UTIL_PAD_SOUND_MASK_H
#define EG_UTIL_PAD_SOUND_MASK_H

#include "common.h"

#define EGUTIL_W13_D4_MADR           ((volatile u32 *)(u64)0x1000B410U)
#define EGUTIL_W13_D4_TADR           ((volatile u32 *)(u64)0x1000B430U)

#define EGUTIL_W13_IOP_SLOT_COUNT    16U
#define EGUTIL_W13_AUX_SLOT_COUNT    4U
#define EGUTIL_W13_AUX_SLOT_LIMIT    5U
#define EGUTIL_W13_STREAM_SLOT_COUNT 4U
#define EGUTIL_W13_VOICE_ENTRY_COUNT 0x7EU
#define EGUTIL_W13_PAD_SLOT_SIZE     0x1C0U
#define EGUTIL_W13_PAD_ACT_BYTES     6U
#define EGUTIL_W13_DISPFB_FBP_MASK   0x1FFU
#define EGUTIL_W13_MOVIE_RING_STRIDE 0x85740U

typedef struct EgUtilW13ButtonRepeat {
    u8 initial_delay;
    u8 repeat_interval;
    u8 timer;
    u8 stage;
} EgUtilW13ButtonRepeat;

typedef struct EgUtilW13PadSlot {
    u8 pad_data[0x102];
    u16 held_mask;
    u8 mid_bytes[0x1C];
    u16 pressed_mask;
    u16 repeat_mask;
    EgUtilW13ButtonRepeat repeat_entries[16];
    u16 enabled_mask;
    u16 reserved_166;
    s32 pad_state;
    s32 req_state;
    s32 act_count;
    u8 act_direct[EGUTIL_W13_PAD_ACT_BYTES];
    u8 step;
    u8 saved_step;
    u8 pad_id;
    u8 capabilities;
    u8 lock_mode;
    u8 target_mode;
    u8 main_mode_lock;
    u8 force_read_flag;
    u8 tail_bytes[0x3E];
} EgUtilW13PadSlot;

typedef struct EgUtilW13FontColor {
    u32 r;
    u32 g;
    u32 b;
} EgUtilW13FontColor;

typedef struct EgUtilW13FontContext {
    void *write_ptr;
    u8 lead_bytes[0x2C];
    u32 color_r;
    u32 color_g;
    u32 color_b;
    u32 reserved_3c;
    s32 tex_base;
    s32 clut_base;
    s32 tex_buf_width;
} EgUtilW13FontContext;

typedef struct EgUtilW13CdStreamState {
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
} EgUtilW13CdStreamState;

typedef struct EgUtilW13SoundSlot {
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
} EgUtilW13SoundSlot;

typedef struct EgUtilW13AuxSlot {
    u32 active;
    u32 field_04;
    s32 slot_idx;
    s32 param_c;
} EgUtilW13AuxSlot;

typedef struct EgUtilW13StreamSlot {
    s32 state;
    u32 field_04;
    s16 field_08;
    s16 field_0a;
    s32 field_0c;
    s32 field_10;
    s16 field_14;
    s16 field_16;
} EgUtilW13StreamSlot;

typedef struct EgUtilW13SoundMgr {
    EgUtilW13SoundSlot slots[EGUTIL_W13_IOP_SLOT_COUNT];
    EgUtilW13AuxSlot aux_slots[EGUTIL_W13_AUX_SLOT_COUNT];
    u8 voice_bytes[EGUTIL_W13_VOICE_ENTRY_COUNT][4];
    u8 pad_438[8];
    EgUtilW13StreamSlot stream_slots[EGUTIL_W13_STREAM_SLOT_COUNT];
    EgUtilW13StreamSlot stream_cmd_buf;
    u32 iop_heap_attr;
    u32 spu_heap_base;
    u32 iop_heap_top;
    u32 reserved_4c4;
    u32 iop_transfer_buf;
    u32 cmd_buf_addr;
    u32 reserved_4d0;
    u16 flag_4d4;
    u16 flag_4d6;
} EgUtilW13SoundMgr;

typedef struct EgUtilW13MovieStream {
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
} EgUtilW13MovieStream;

typedef struct EgUtilW13MovieVideoState {
    u8 header_bytes[0x48];
    EgUtilW13MovieStream stream;
    s32 field_a8;
    u32 field_ac;
    s32 dmac_handler_id;
    s32 vblank_handler_id;
} EgUtilW13MovieVideoState;

typedef struct EgUtilW13MovieAudioState {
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
} EgUtilW13MovieAudioState;

typedef struct EgUtilW13MovieRingState {
    u32 tex_base;
    u32 dma_base;
    s32 write_idx;
    s32 queued_count;
    s32 frame_count;
} EgUtilW13MovieRingState;

typedef struct EgUtilW13MovieRingFrame {
    s32 state;
    u8 pad_04[0x3C];
} EgUtilW13MovieRingFrame;

typedef struct EgUtilW13MovieDisplay {
    u32 gs_disp_cfg[4];
    u32 dispfb_word;
    u32 reserved_14[5];
    u32 field0_fbp;
    u32 field1_fbp;
    s32 disp_x;
    s32 disp_y;
    s32 disp_w;
    s32 disp_h;
    s32 tex_w;
    s32 tex_h;
} EgUtilW13MovieDisplay;

_Static_assert(sizeof(EgUtilW13ButtonRepeat) == 4U, "EgUtilW13ButtonRepeat size");
_Static_assert(sizeof(EgUtilW13PadSlot) == EGUTIL_W13_PAD_SLOT_SIZE, "EgUtilW13PadSlot size");
_Static_assert(sizeof(EgUtilW13FontColor) == 0xCU, "EgUtilW13FontColor size");
_Static_assert(sizeof(EgUtilW13SoundSlot) == 0x20U, "EgUtilW13SoundSlot size");
_Static_assert(sizeof(EgUtilW13AuxSlot) == 0x10U, "EgUtilW13AuxSlot size");
_Static_assert(sizeof(EgUtilW13StreamSlot) == 0x18U, "EgUtilW13StreamSlot size");
_Static_assert(sizeof(EgUtilW13SoundMgr) == 0x4D8U, "EgUtilW13SoundMgr size");
_Static_assert(sizeof(EgUtilW13MovieStream) == 0x60U, "EgUtilW13MovieStream size");
_Static_assert(sizeof(EgUtilW13MovieVideoState) == 0xB8U, "EgUtilW13MovieVideoState size");
_Static_assert(sizeof(EgUtilW13MovieAudioState) == 0x54U, "EgUtilW13MovieAudioState size");
_Static_assert(sizeof(EgUtilW13MovieRingState) == 0x14U, "EgUtilW13MovieRingState size");
_Static_assert(sizeof(EgUtilW13MovieRingFrame) == 0x40U, "EgUtilW13MovieRingFrame size");
_Static_assert(sizeof(EgUtilW13MovieDisplay) == 0x48U, "EgUtilW13MovieDisplay size");

extern EgUtilW13PadSlot g_egutil_channel_slots[][4];
extern u8 g_egutil_w8_pad_port_mask[2];
extern EgUtilW13FontContext g_egutil_font_ctx;
extern EgUtilW13CdStreamState g_egutil_cd_stream;
extern EgUtilW13SoundMgr *g_egutil_slot_table;
extern EgUtilW13MovieVideoState g_egutil_movie_video_state;
extern EgUtilW13MovieAudioState g_egutil_movie_audio_state;
extern EgUtilW13MovieRingState g_egutil_movie_ring_state;
extern s32 g_egutil_movie_audio_enabled;
extern s32 g_egutil_w10_movie_drop_count;
extern s32 g_egutil_movie_disp_zero_0;
extern s32 g_egutil_movie_disp_zero_1;
extern s32 g_egutil_movie_disp_zero_2;

extern f32 EgUtil_WrapAngle(f32 angle);
extern s32 EgUtil_SearchCdFiles(void);
extern s32 EgUtil_IsThresholdReached(const EgUtilW13MovieAudioState *state);
extern void IpuDma_WriteToIpuChcr(u32 chcr_value);
extern s32 MovieStream_StopDma(EgUtilW13MovieStream *stream);
extern s32 MovieStream_RestartDma(EgUtilW13MovieStream *stream);
extern void MovieOut_DropOldest(EgUtilW13MovieRingState *ring_state);
extern void sceGsPutDispEnv(const EgUtilW13MovieDisplay *disp);
extern s32 sceGsSyncV(s32 mode);
extern s32 DeleteSema(s32 sema_id);
extern s32 SCE__scePadPortOpen(s32 port, s32 slot, EgUtilW13PadSlot *pad_buf);
extern s32 EgUtil_SendSoundRpcCmd(s32 mode, s32 cmd, ...);

static inline EgUtilW13MovieRingFrame *egutil_w13_ring_frame_at(u32 dma_base, s32 index) {
    u32 addr = dma_base + ((u32)index * EGUTIL_W13_MOVIE_RING_STRIDE);
    return (EgUtilW13MovieRingFrame *)(u64)addr;
}

f32 EgUtil_AngleSignedDiff(f32 angle_a, f32 angle_b);
void EgUtil_CopyHalfwords(u16 *dst, const u16 *src, u32 count);
void EgUtil_SwapBytes(u8 *buf_a, u8 *buf_b, u32 count);
void EgUtil_InitCdStream(void);
s32 EgUtil_IsMovieAudioFlushed(void);
s32 MovieStream_Delete(EgUtilW13MovieStream *stream);
s32 Movie_OnMpegDmaStop(void);
s32 Movie_OnMpegDmaRestart(void);
void MovieOut_Init(EgUtilW13MovieRingState *ring_state, u32 tex_base, u32 dma_base, s32 frame_count);
void MovieDisplay_PutFieldEnv(EgUtilW13MovieDisplay *disp, s32 field_odd);
s32 EgUtil_MovieDmacHandler(s32 channel);
void MovieDisplay_BeginSync(s32 target_field);
s32 EgUtil_OpenPadPort(s32 port, s32 slot);
s32 EgUtil_GetPadState(s32 port, s32 slot);
s32 EgUtil_GetPadReqState(s32 port, s32 slot);
u16 EgUtil_GetPadHeldMask(s32 port, s32 slot);
u16 EgUtil_GetPadPressedMask(s32 port, s32 slot);
u16 EgUtil_GetPadRepeatMask(s32 port, s32 slot);
void EgUtil_DisablePadButtonRepeat(s32 port, s32 slot, u16 mask);
void EgUtil_SetPadActDirect(s32 port, s32 slot, const u8 *act_data);
void EgUtil_SetPadMainModeLock(s32 port, s32 slot, u8 main_mode_lock);
void EgUtil_SetFontColor(const EgUtilW13FontColor *color);
void EgUtil_EnableSoundSystem(void);
void EgUtil_DisableSoundSystem(void);
s32 EgUtil_FindFreeSoundSlot(void);
s32 EgUtil_QuerySoundTransferStatus(s32 mode);
s32 EgUtil_StartAuxSoundSlot(s32 aux_slot);
s32 EgUtil_SetAuxSoundSlotVolume(s32 aux_slot, s32 volume);
s32 EgUtil_StartSoundStreamEx(s32 handle, s32 param_a, s32 param_b);

#endif /* EG_UTIL_PAD_SOUND_MASK_H */
