#ifndef EG_UTIL_MC_DIR_SEARCH_H
#define EG_UTIL_MC_DIR_SEARCH_H

#include "common.h"
#include "util/card_info_poll.h"

#define EGUTIL_CD_FILE_COUNT 11
#define EGUTIL_CD_PATH_LEN 0x80U
#define EGUTIL_FILE_ALIGN_MASK 0x3FU
#define EGUTIL_SIF_ALIGN_MASK 0xFU

#define EGUTIL_MC_STATUS_OK 0
#define EGUTIL_MC_STATUS_NO_DIR 3
#define EGUTIL_MC_STATUS_EMPTY_DIR 0x2D
#define EGUTIL_MC_STATUS_HAS_FILES 0x2E
#define EGUTIL_MC_STATUS_FMT_ERR 0x32
#define EGUTIL_MC_STATUS_FMT_OK 0x34
#define EGUTIL_MC_STATUS_IO_ERR 0x64

typedef struct EgUtilCdFileEntry {
    u32 lsn;
    u32 size;
    u8 info_bytes[0x18];
} EgUtilCdFileEntry;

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

_Static_assert(sizeof(EgUtilCdFileEntry) == 0x20, "EgUtilCdFileEntry size");
_Static_assert(sizeof(EgUtilMcDirEntry) == 0x40, "EgUtilMcDirEntry size");

extern const char g_egutil_cd_file_paths[EGUTIL_CD_FILE_COUNT][EGUTIL_CD_PATH_LEN];
extern EgUtilCdFileEntry g_egutil_cd_files[EGUTIL_CD_FILE_COUNT];
extern EgUtilMcOpState g_egutil_mc_op_state;
extern EgUtilMcDirEntry g_egutil_mc_dir_entry;

extern s32 SCE__sceCdSearchFile(EgUtilCdFileEntry *file_entry, const char *path);
extern s32 SCE__sceOpen(const char *path, s32 flags);
extern s32 SCE__sceLseek(s32 file_desc, s32 offset, s32 whence);
extern s32 SCE__sceClose(s32 file_desc);
extern s32 SCE__sceMcFormat(s32 port, s32 slot);
extern s32 SCE__sceMcSync(s32 mode, s32 *cmd, s32 *result);
extern s32 SCE__sceMcChdir(s32 port, s32 slot, const char *new_dir, char *cur_dir);
extern s32 sceMcMkdir(s32 port, s32 slot, const char *dir_name);
extern s32 SCE__sceMcGetDir(s32 port, s32 slot, const char *dir_name, u32 mode, s32 max_entries, EgUtilMcDirEntry *table);

s32 EgUtil_SearchCdFiles(void);
s32 EgUtil_StartSifTransfer(u32 iop_dst, u32 ee_src, u32 transfer_size);
s32 EgUtil_GetFileAlignedSize(const char *path);
s32 EgUtil_McGetDirStep(void);
s32 EgUtil_McFormatStep(void);
s32 EgUtil_McChdirStep(void);
s32 EgUtil_McMkdirStep(void);
s32 EgUtil_McCheckDirStep(void);

#endif /* EG_UTIL_MC_DIR_SEARCH_H */
