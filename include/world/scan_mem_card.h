#ifndef EG_WORLD_SCAN_MEM_CARD_H
#define EG_WORLD_SCAN_MEM_CARD_H

#include "common.h"
#include <string.h>

typedef struct EgWorldW11McTask {
    u8 state;
    u8 mode_flag;
    u8 card_flag;
    u8 cursor;
    u8 mc_result;
    u8 sub_state;
    u8 confirm_choice;
    u8 yes_no_cursor;
    u8 format_timer;
    u8 item_count;
    u8 next_slot_letter;
    u8 extra_slot;
    u8 reserved_0c;
    u8 reset_byte_0d;
    u8 retry_count;
    u8 step_state;
    u8 anim_phase;
    u8 scroll_top;
    u8 extra_count;
    u8 delete_flag;
    u8 validate_flag;
    u8 saved_flag;
    u8 reserved_16[2];
} EgWorldW11McTask;

typedef struct EgWorldW11McPortInfo {
    u8 slot_info;
    u8 reserved_01;
    char title[0x36];
} EgWorldW11McPortInfo;

typedef struct EgWorldW11McDirEntry {
    u64 create_time;
    u64 modify_time;
    u32 file_size;
    u32 attr_flags;
    u8 reserved_18[8];
    char entry_name[0x20];
} EgWorldW11McDirEntry;

typedef struct EgWorldW11IconSys {
    char magic[5];
    u8 pad_05;
    s16 ofs_title;
    u32 reserved_08;
    s32 bg_trans;
    s32 bg_colors[4][4];
    f32 light_dirs[3][4];
    f32 light_colors[3][4];
    f32 ambient[4];
    u8 title[0x44];
    char icon_list[64];
    char icon_copy[64];
    char icon_del[64];
    u8 reserved_1c4[0x200];
} EgWorldW11IconSys;

STATIC_ASSERT(sizeof(EgWorldW11McTask) == 0x18, "EgWorldW11McTask size");
STATIC_ASSERT(sizeof(EgWorldW11McPortInfo) == 0x38, "EgWorldW11McPortInfo size");
STATIC_ASSERT(sizeof(EgWorldW11McDirEntry) == 0x40, "EgWorldW11McDirEntry size");
STATIC_ASSERT(sizeof(EgWorldW11IconSys) == 0x3C4, "EgWorldW11IconSys size");

extern EgWorldW11McPortInfo g_egworld_mc_port_info[16];
extern u8 g_egworld_save_buffer[0x2448];
extern const char g_egworld_mc_format[];
extern const char g_egworld_mc_product[];
extern const char g_egworld_w10_fmt_icon_sys[];
extern EgWorldW11IconSys g_egworld_w10_icon_sys;

extern const char g_egworld_w11_mc_drive_template[];
extern const char g_egworld_w11_mc_dir_pattern[];
extern const u8 g_egworld_w11_mc_broken_title[0x1A];
extern const char g_egworld_w11_fmt_dir_entry[];
extern char g_egworld_w11_mc_icon_path[0xC0];
extern EgWorldW11McDirEntry g_egworld_w11_mc_dir_entries[16];
extern s32 g_egworld_w11_mc_scan_idx;
extern char g_egworld_w11_mc_slot1_path[0x40];
extern char g_egworld_w11_mc_slot0_path[0x40];
extern s32 g_egworld_w11_autoload_idx;
extern s32 g_egworld_w11_newest_slot_idx;
extern u64 g_egworld_w11_slot0_mtime;
extern u64 g_egworld_w11_slot1_mtime;

extern s32 sprintf(char *dst, const char *fmt, ...);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern s32 AsyncRequest_Submit(u32 mode, u32 sub_mode);
extern s32 EgUtil_McQueueGetDir(s32 port, s32 slot, const char *path, u32 dir_mode, s32 max_entries, EgWorldW11McDirEntry *dir_table);
extern s32 EgUtil_McQueueCmd6(s32 port, s32 slot, const char *path, u32 param_b4, u32 mode);
extern s32 EgUtil_McQueueCmd12(s32 port, s32 slot, const char *path, u32 param_b4, u32 mode);
extern s32 EgUtil_QueueCardOpD(s32 port, s32 slot, u32 param);
extern s32 func_001BBD20(void);
extern s32 func_001BC0B8(void);
extern s32 func_001BC0C8(void);
extern void func_001AE118(u8 *save_buffer);

static inline u32 eg_w11_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline u32 eg_w11_mc_port_get_flags(const EgWorldW11McPortInfo *info) {
    u32 val;
    memcpy(&val, info, sizeof(val));
    return val;
}

static inline void eg_w11_mc_port_set_flags(EgWorldW11McPortInfo *info, u32 val) {
    memcpy(info, &val, sizeof(val));
}

static inline u32 *eg_w11_icon_sys_words(EgWorldW11IconSys *sys) {
    return (u32 *)(void *)sys;
}

static inline const char *eg_w11_u8_as_cstr(const u8 *bytes) {
    return (const char *)bytes;
}

s32 EgWorld_ScanMemCardSaves(EgWorldW11McTask *task, u8 slot_index);
s32 EgWorld_AutoLoadNewestSave(EgWorldW11McTask *task);

#endif /* EG_WORLD_SCAN_MEM_CARD_H */
