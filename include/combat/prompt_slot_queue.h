#ifndef EG_COMBAT_PROMPT_SLOT_QUEUE_H
#define EG_COMBAT_PROMPT_SLOT_QUEUE_H

#include <string.h>
#include "common.h"
#include "combat/effect_task_cancel.h"

#define EGCOMBAT_RENDER_SLOT_COUNT 16
#define EGCOMBAT_COLOR_SLOT_COUNT 2
#define EGCOMBAT_COLOR_PRIMARY_COUNT 10
#define EGCOMBAT_COLOR_SECONDARY_COUNT 6
#define EGCOMBAT_COLOR_PEAK_LEVEL 0xFFU
#define EGCOMBAT_COLOR_DECAY_STEP 8U
#define EGCOMBAT_DIALOG_LINE_STEP 0x18
#define EGCOMBAT_DIALOG_TINT_RGB 0x00808080U
#define EGCOMBAT_SOUND_NONE (-1)
#define EGCOMBAT_SOUND_PLAYING 1

typedef struct EgCombatMultiEffectTask EgCombatMultiEffectTask;
typedef struct EgCombatPromptTask EgCombatPromptTask;
typedef struct EgCombatDialogTask EgCombatDialogTask;

typedef void (*EgCombatPromptTaskFn)(EgCombatPromptTask *task);
typedef void (*EgCombatDialogTaskFn)(EgCombatDialogTask *task);

typedef struct EgCombatRenderSlot {
    u8 slot_key;
    u8 channel;
    u8 priority;
    s8 free_flag;
    u8 active_mode;
    u8 flag_a;
    u8 flag_b;
    u8 reserved_byte;
    u32 start_x;
    u32 start_y;
    u32 cur_x;
    u32 cur_y;
    u32 end_x;
    u32 end_y;
} EgCombatRenderSlot;

typedef struct EgCombatColorSlot {
    u8 primary_levels[EGCOMBAT_COLOR_PRIMARY_COUNT];
    u8 secondary_levels[EGCOMBAT_COLOR_SECONDARY_COUNT];
    u8 reserved_bytes[64];
} EgCombatColorSlot;

struct EgCombatMultiEffectTask {
    EgCombatEffectTaskFn update_fn;
    u8 header_bytes[6];
    u8 cancel_flag;
    u8 reserved_bytes[5];
    EgCombatEffectTask *primary_task;
    EgCombatEffectTask *secondary_task;
    EgCombatEffectTask *tertiary_task;
    u8 body_bytes[36];
    s32 state;
};

typedef struct EgCombatPromptModeTable {
    u32 values[6];
} EgCombatPromptModeTable;

typedef struct EgCombatPanelContext {
    u32 lead_words[6];
    s32 confirm_state;
} EgCombatPanelContext;

struct EgCombatPromptTask {
    EgCombatPromptTaskFn update_fn;
    u32 header_word;
    u8 active_flag;
    u8 header_bytes[7];
    s32 handle_a;
    s32 handle_b;
    u32 body_words[5];
    EgCombatPanelContext *context;
    u32 mid_words[4];
    s32 mode_param;
    s32 panel_type;
    s32 sub_state;
    s32 sound_handle;
    u32 tail_word;
    s32 extra_state;
};

typedef struct EgCombatDialogOwner {
    u32 lead_words[8];
    s32 base_x;
    s32 base_y;
    u32 mid_words[5];
    s32 base_depth;
    s32 state;
} EgCombatDialogOwner;

struct EgCombatDialogTask {
    EgCombatDialogTaskFn update_fn;
    u32 lead_words[3];
    EgCombatDialogOwner *owner;
    s32 item_handles[5];
    s32 box_handle;
    s32 item_count;
    u8 color_bytes[4];
};

extern u32 g_egcombat_queue_alt_offsets[];
extern u32 g_egcombat_queue_x_offsets[];
extern u32 g_egcombat_queue_alt_x_offsets[];
extern EgCombatRenderSlot g_egcombat_render_slots[];
extern u32 g_egcombat_slot_counters[];
extern EgCombatColorSlot g_egcombat_color_slots[];
extern EgCombatPromptModeTable g_egcombat_prompt_modes;
extern u8 g_egcombat_sound_gate_flag;
extern u32 g_egcombat_story_flags;
extern const char g_egcombat_dialog_title[];
extern const char g_egcombat_dialog_subtitle[];
extern const char g_egcombat_menu_labels[][8];
extern u32 g_egcombat_font_char_width;

extern EgCombatPromptTask *EgCombat_AllocPromptTask(void);
extern s32 EgCombat_CheckFlag(s32 group_id, s32 flag_id);
extern void EgCombat_SetFlag(s32 group_id, s32 flag_id, s32 enabled);
extern void EgCombat_PlaySoundEffect(s32 sound_id);
extern void EgCombat_ResetCursorState(void);
extern s32 EgCombat_CreatePanelHeader(s32 panel_type);
extern s32 EgCombat_CreatePanelBody(s32 panel_type);
extern s32 EgCombat_IsSoundPlaying(s32 sound_handle);
extern s32 EgCombat_QueryInventoryFlag(s32 item_id, s32 mode, s32 count);
extern s32 EgCombat_DrawTextLine(s32 x, s32 y, const char *text, s32 alpha, s32 depth, s32 scale);
extern s32 EgCombat_CreateMenuBox(const char *title, const char *subtitle, s32 x, s32 flag, s32 y, s32 line_step, const u8 *color_bytes, s32 width, u32 tint_rgb, s32 depth);

extern void EgCombat_UpdatePromptType7(EgCombatPromptTask *task);
extern void EgCombat_UpdatePromptType6(EgCombatPromptTask *task);
extern void EgCombat_UpdatePromptDefault(EgCombatPromptTask *task);
extern void EgCombat_UpdatePromptChannel7ADone(EgCombatPromptTask *task);
extern void EgCombat_UpdatePromptChannel6BNext(EgCombatPromptTask *task);
extern void EgCombat_UpdatePromptChannel6BAlt(EgCombatPromptTask *task);
extern void EgCombat_UpdatePromptRewardDone(EgCombatPromptTask *task);
extern void EgCombat_UpdateDialogMenu(EgCombatDialogTask *task);

void EgCombat_SwapQueueBankPair(s32 row_index);
u32 EgCombat_AllocAltRenderSlot(u8 index, u8 channel, u8 priority);
u32 EgCombat_AllocRenderSlot(u8 index, u8 channel, u8 priority);
void EgCombat_DecayColorSlotPeaks(void);
void EgCombat_CancelMultiEffectTask(EgCombatMultiEffectTask *task);
EgCombatPromptTask *EgCombat_CreatePromptTask(s32 panel_type);
void EgCombat_UpdatePromptChannel88(EgCombatPromptTask *task);
void EgCombat_UpdatePromptChannel7A(EgCombatPromptTask *task);
void EgCombat_UpdatePromptChannel6B(EgCombatPromptTask *task);
void EgCombat_UpdatePromptChannel88Done(EgCombatPromptTask *task);
void EgCombat_InitDialogMenu(EgCombatDialogTask *task);

#endif /* EG_COMBAT_PROMPT_SLOT_QUEUE_H */
