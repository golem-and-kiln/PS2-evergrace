#ifndef EG_UTIL_MC_SAVE_LOAD_H
#define EG_UTIL_MC_SAVE_LOAD_H

#include "common.h"

#define EGUTIL_W8_MC_WORK_BUF_SIZE 0x420U
#define EGUTIL_W8_MC_DIR_ENTRY_SIZE 0x40U
#define EGUTIL_W8_PAD_SLOT_SIZE 0x1C0U

#define EGUTIL_W8_MC_CMD_NONE 0
#define EGUTIL_W8_MC_STATUS_TYPE_ERR 1
#define EGUTIL_W8_MC_STATUS_NO_ENTRY 3
#define EGUTIL_W8_MC_STATUS_NO_SPACE 0x1F
#define EGUTIL_W8_MC_STATUS_SAVE_ERR 0x3D
#define EGUTIL_W8_MC_STATUS_SAVE_OK 0x3E
#define EGUTIL_W8_MC_STATUS_LOAD_ERR 0x47
#define EGUTIL_W8_MC_STATUS_LOAD_OK 0x48
#define EGUTIL_W8_MC_STATUS_IO_ERR 0x64
#define EGUTIL_W8_MC_STEP_ABORT 0x64

typedef struct EgUtilW8McDirEntry {
    u8 lead_bytes[0x10];
    s32 file_size;
    u8 tail_bytes[0x2C];
} EgUtilW8McDirEntry;

typedef struct EgUtilW8CardState {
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
} EgUtilW8CardState;

typedef struct EgUtilW8ButtonRepeat {
    u8 initial_delay;
    u8 repeat_interval;
    u8 timer;
    u8 stage;
} EgUtilW8ButtonRepeat;

typedef struct EgUtilW8PadSlot {
    u8 pad_data[0x102];
    u16 held_mask;
    u8 mid_bytes[0x1C];
    u16 pressed_mask;
    u16 repeat_mask;
    EgUtilW8ButtonRepeat repeat_entries[16];
    u16 enabled_mask;
    u16 reserved_166;
    s32 pad_state;
    s32 req_state;
    s32 act_count;
    u8 act_direct[6];
    u8 step;
    u8 saved_step;
    u8 pad_id;
    u8 capabilities;
    u8 lock_mode;
    u8 target_mode;
    u8 main_mode_lock;
    u8 force_read_flag;
    u8 tail_bytes[0x3E];
} EgUtilW8PadSlot;

_Static_assert(sizeof(EgUtilW8McDirEntry) == EGUTIL_W8_MC_DIR_ENTRY_SIZE, "EgUtilW8McDirEntry size");
_Static_assert(sizeof(EgUtilW8ButtonRepeat) == 4U, "EgUtilW8ButtonRepeat size");
_Static_assert(sizeof(EgUtilW8PadSlot) == EGUTIL_W8_PAD_SLOT_SIZE, "EgUtilW8PadSlot size");

extern EgUtilW8CardState g_egutil_card_state;
extern EgUtilW8McDirEntry g_egutil_mc_dir_entry;
extern EgUtilW8PadSlot g_egutil_channel_slots[][4];

extern u8 g_egutil_w8_mc_work_buf[EGUTIL_W8_MC_WORK_BUF_SIZE];
extern u8 g_egutil_w8_pad_port_mask[2];

extern s32 g_egutil_w8_mc_save_total;
extern s32 g_egutil_w8_mc_save_offset;
extern s32 g_egutil_w8_mc_write_len;
extern s32 g_egutil_w8_mc_load_offset;
extern s32 g_egutil_w8_mc_load_header;
extern s32 g_egutil_w8_mc_load_tail_offset;
extern s32 g_egutil_w8_mc_load_hdr_len;
extern s32 g_egutil_w8_mc_write_offset;
extern s32 g_egutil_w8_mc_write_chunk;
extern s32 g_egutil_w8_host_fd;
extern s32 g_egutil_w8_host_read_len;
extern s32 g_egutil_w8_host_file_size;
extern s32 g_egutil_w8_copy_written;
extern s32 g_egutil_w8_mc_fd;

extern s32 EgUtil_McProbeInfoStep(s32 port, s32 slot, s32 *card_type, s32 *card_free, s32 *card_format, s32 step);
extern s32 MemCard_MapSyncStatus(s32 status_code);
extern void MemCard_SetErrorState(s32 status_code);
extern s32 EgUtil_ReadPadSlot(EgUtilW8PadSlot *pad_slot, s32 port, s32 slot);
extern void EgUtil_UpdateButtonRepeat(EgUtilW8PadSlot *pad_slot);

extern s32 SCE__sceMcGetDir(s32 port, s32 slot, const char *dir_name, u32 mode, s32 max_entries, EgUtilW8McDirEntry *table);
extern s32 SCE__sceMcSync(s32 mode, s32 *cmd, s32 *result);
extern s32 SCE__sceMcOpen(s32 port, s32 slot, const char *name, s32 mode);
extern s32 SCE__sceMcClose(s32 fd);
extern s32 SCE__sceMcSeek(s32 fd, s32 offset, s32 origin);
extern s32 SCE__sceMcRead(s32 fd, void *buffer, s32 size);
extern s32 SCE__sceMcWrite(s32 fd, const void *buffer, s32 size);

extern s32 SCE__sceOpen(const char *path, s32 flags);
extern s32 SCE__sceClose(s32 fd);
extern s32 SCE__sceLseek(s32 fd, s32 offset, s32 whence);
extern s32 SCE__sceRead(s32 fd, void *buf, s32 nbyte);

extern s32 SCE__scePadGetState(s32 port, s32 slot);
extern s32 SCE__scePadGetReqState(s32 port, s32 slot);
extern s32 SCE__scePadInfoAct(s32 port, s32 slot, s32 actno, s32 term);
extern s32 SCE__scePadInfoMode(s32 port, s32 slot, s32 term, s32 offs);
extern s32 SCE__scePadSetMainMode(s32 port, s32 slot, s32 offs, s32 lock);
extern s32 SCE__scePadSetActDirect(s32 port, s32 slot, const u8 *data);
extern s32 SCE__scePadSetActAlign(s32 port, s32 slot, const u8 *data);
extern s32 SCE__scePadInfoPressMode(s32 port, s32 slot);
extern s32 SCE__internal_sub_001C5590(s32 port, s32 slot);
extern s32 SCE__internal_sub_001C55B0(s32 port, s32 slot);

static inline void egutil_w8_write_le_s32(u8 *dst, s32 value) {
    u32 bits = (u32)value;
    dst[0] = (u8)(bits & 0xFFU);
    dst[1] = (u8)((bits >> 8) & 0xFFU);
    dst[2] = (u8)((bits >> 16) & 0xFFU);
    dst[3] = (u8)((bits >> 24) & 0xFFU);
}

s32 EgUtil_McSaveStep(void);
s32 EgUtil_McLoadStep(void);
s32 EgUtil_McWriteStep(void);
s32 EgUtil_McCopyFileStep(void);
void EgUtil_PollPadSlots(void);

#endif /* EG_UTIL_MC_SAVE_LOAD_H */
