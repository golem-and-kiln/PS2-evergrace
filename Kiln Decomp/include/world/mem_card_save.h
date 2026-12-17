#ifndef EG_WORLD_MEM_CARD_SAVE_H
#define EG_WORLD_MEM_CARD_SAVE_H

#include "common.h"
#include <string.h>

typedef struct EgWorldW10McTask {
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
    u8 reserved_0c[2];
    u8 retry_count;
    u8 step_state;
    u8 anim_phase;
    u8 scroll_top;
    u8 extra_count;
    u8 delete_flag;
    u8 validate_flag;
    u8 saved_flag;
    u8 reserved_16[2];
} EgWorldW10McTask;

typedef struct EgWorldW10OverlayCtrl {
    u8 state;
    u8 sub_01;
    s16 cursor_index_02;
    s16 scroll_offset_04;
    s16 timer_06;
    u8 reserved_08[2];
    u8 fade_byte;
    u8 reserved_0b;
    void *target_ptr;
} EgWorldW10OverlayCtrl;

typedef struct EgWorldW10McPortInfo {
    u8 slot_info;
    u8 reserved_01;
    char title[0x36];
} EgWorldW10McPortInfo;

typedef struct EgWorldW10PartyStatus {
    u32 flags;
} EgWorldW10PartyStatus;

typedef struct EgWorldW10HudOverlay {
    u8 reserved_00[0x34];
    s16 slot_a;
    s16 slot_b;
} EgWorldW10HudOverlay;

typedef struct EgWorldW10QuadBox {
    s16 w;
    s16 h;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgWorldW10QuadBox;

typedef struct EgWorldW10IconSys {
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
} EgWorldW10IconSys;

STATIC_ASSERT(sizeof(EgWorldW10McTask) == 0x18, "EgWorldW10McTask size");
STATIC_ASSERT(sizeof(EgWorldW10McPortInfo) == 0x38, "EgWorldW10McPortInfo size");
STATIC_ASSERT(sizeof(EgWorldW10QuadBox) == 0x14, "EgWorldW10QuadBox size");
STATIC_ASSERT(sizeof(EgWorldW10IconSys) == 0x3C4, "EgWorldW10IconSys size");

extern u32 g_egequip_default_state_id;
extern s32 g_egequip_reward_table;
extern u32 g_egutil_counter;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u32 *g_egcore_gif_cursor;
extern EgWorldW10PartyStatus g_egcore_party_status;
extern EgWorldW10HudOverlay g_egcore_hud_overlay;
extern EgWorldW10McPortInfo g_egworld_mc_port_info[16];
extern u8 g_egworld_save_buffer[0x2448];
extern void *g_egai_w7_stage_table_a_ptr;
extern void *g_egai_w7_stage_table_b_ptr;
extern const char g_egworld_mc_format[];
extern const char g_egworld_mc_product[];

extern s32 g_egworld_w10_save_existing_flag;
extern char g_egworld_w10_mc_slot_str[8];
extern const char g_egworld_w10_fmt_ss[];
extern const char g_egworld_w10_fmt_sss[];
extern const char g_egworld_w10_magic_ps2d[];
extern s32 g_egworld_w10_list_x;
extern s32 g_egworld_w10_list_y;
extern u8 g_egworld_w10_overlay_data[8];
extern const u8 g_egworld_w10_str_no_d[];
extern const u8 g_egworld_w10_str_no_y[];
extern const char g_egworld_w10_fmt_sel[];
extern const char g_egworld_w10_fmt_unsel[];
extern const u8 g_egworld_w10_str_bad_state[];

extern char g_egworld_w10_mc_save_path[0xD8];
extern EgWorldW10IconSys g_egworld_w10_icon_sys;
extern const u64 g_egworld_w10_arrow_tex0;
extern const EgWorldW10QuadBox g_egworld_w10_up_arrow_box;
extern const EgWorldW10QuadBox g_egworld_w10_down_arrow_box;

extern const u8 g_egworld_w10_icon_invalid_title[0x1D];
extern const char g_egworld_w10_fmt_icon_sys[];
extern const char g_egworld_w10_ever_ico_str[];
extern const u8 g_egworld_w10_icon_default_title[0x35];
extern const u8 g_egworld_w10_icon_sharline_title[0x11];
extern const u8 g_egworld_w10_icon_time_template[0x0D];
extern const s32 g_egworld_w10_icon_bg_colors[4][4];
extern const f32 g_egworld_w10_icon_light_dirs[3][4];
extern const f32 g_egworld_w10_icon_light_colors[3][4];
extern const f32 g_egworld_w10_icon_ambient[4];
extern const char g_egworld_w10_fmt_ever2_ico[];
extern const char g_egworld_w10_fmt_ever3_ico[];

extern const u8 g_egworld_w10_str_checking[];
extern const u8 g_egworld_w10_str_slot1_y[];
extern const u8 g_egworld_w10_str_slot1_d[];
extern const u8 g_egworld_w10_str_slot2_y[];
extern const u8 g_egworld_w10_str_slot2_d[];
extern const u8 g_egworld_w10_str_no_card[];
extern const u8 g_egworld_w10_str_card_removed[];
extern const u8 g_egworld_w10_str_card_switched[];
extern const u8 g_egworld_w10_str_load_failed[];
extern const u8 g_egworld_w10_str_save_failed[];
extern const u8 g_egworld_w10_str_validity_not_guaranteed[];
extern const u8 g_egworld_w10_str_check_failed[];
extern const u8 g_egworld_w10_str_no_evergrace_data[];
extern const u8 g_egworld_w10_str_unformatted[];
extern const u8 g_egworld_w10_str_format_q[];
extern const u8 g_egworld_w10_str_yes_y[];
extern const u8 g_egworld_w10_str_yes_d[];
extern const u8 g_egworld_w10_str_formatting[];
extern const u8 g_egworld_w10_str_dont_remove[];
extern const u8 g_egworld_w10_str_format_complete[];
extern const u8 g_egworld_w10_str_format_failed[];
extern const u8 g_egworld_w10_str_no_space[];
extern const u8 g_egworld_w10_str_to_save[];
extern const u8 g_egworld_w10_str_min_100kb[];
extern const u8 g_egworld_w10_str_slot1[];
extern const u8 g_egworld_w10_str_slot2[];
extern const u8 g_egworld_w10_str_new_file_y[];
extern const u8 g_egworld_w10_str_new_file_d[];
extern const u8 g_egworld_w10_str_to_create_new[];
extern const u8 g_egworld_w10_str_overwrite_q[];
extern const u8 g_egworld_w10_str_save_q[];
extern const u8 g_egworld_w10_str_load_q[];
extern const u8 g_egworld_w10_str_saving[];
extern const u8 g_egworld_w10_str_loading[];
extern const u8 g_egworld_w10_str_save_complete[];
extern const u8 g_egworld_w10_str_load_complete[];

extern s32 EgUtil_StepMemoryCard(void);
extern s32 EgUtil_GetCardErrorCode(void);
extern s32 AsyncRequest_Submit(u32 mode, u32 sub_mode);
extern s32 sprintf(char *dst, const char *fmt, ...);
extern s32 EgUtil_QueueCardOpB(s32 port, s32 slot, u32 param);
extern void EgWorld_SnapshotSaveState(void *save_buffer);
extern s32 EgUtil_McQueueCmd5(s32 port, s32 slot, const char *path, void *data_ptr, u32 mode);
extern s32 EgUtil_McQueueCmd7(s32 port, s32 slot, const char *path, void *data_ptr, u32 mode);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern s32 FlagTable_GetBit(s32 group_index, s32 bit_index);

extern void EgWorld_StepMemCardPresenceCheck(EgWorldW10McTask *task);
extern void EgWorld_RefreshMemCardSlotFlags(EgWorldW10McTask *task);
extern void EgWorld_ScanMemCardSaves(EgWorldW10McTask *task, u8 slot_index);
extern void EgWorld_StepMcPollState(void *task);
extern void EgWorld_StepMcSlotDelete(EgWorldW10McTask *task, u8 slot_index);
extern s32 EgWorld_StepMemCardLoad(EgWorldW10McTask *task, u8 slot_index, u8 port_index);
extern void EgWorld_UpdateShopMenuState(EgWorldW10McTask *menu);
extern s32 EgUtil_ValidateCardIndex(s32 bank, s32 slot, u32 index);
extern void EgCore_DrawFormattedText(const u8 *text, s32 x, s32 y, s32 z, s32 flags, s32 skip_lines, s32 pulse_enable);
extern void EgWorld_SpawnSavePromptSprites(s32 show_left, s32 show_right);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void EgCore_EmitDmaTexSprite(const u64 *tex0, const EgWorldW10QuadBox *box, s32 x, s32 y, s32 z, s32 color, s32 flags);

static inline u32 eg_w10_read_save_buf_flags(const u8 *save_buf) {
    u32 val;
    memcpy(&val, save_buf + 0x1240, sizeof(val));
    return val;
}

static inline s32 eg_w10_read_hud_slot_pair(const EgWorldW10HudOverlay *hud) {
    s32 val;
    memcpy(&val, &hud->slot_a, sizeof(val));
    return val;
}

static inline const u8 *eg_w10_cstr_as_u8(const char *str) {
    return (const u8 *)str;
}

static inline u32 *eg_w10_icon_sys_words(EgWorldW10IconSys *sys) {
    return (u32 *)(void *)sys;
}

s32 EgWorld_StepMemCardSave(EgWorldW10McTask *task, u8 slot_index, u8 port_index);
s32 EgWorld_UpdateMemCardMenu(EgWorldW10McTask *task, EgWorldW10OverlayCtrl *overlay, u8 mode);

#endif /* EG_WORLD_MEM_CARD_SAVE_H */
