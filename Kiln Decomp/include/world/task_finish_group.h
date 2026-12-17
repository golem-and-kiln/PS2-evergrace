#ifndef EG_WORLD_TASK_FINISH_GROUP_H
#define EG_WORLD_TASK_FINISH_GROUP_H

#include "common.h"
#include "world/fade_flag_channel.h"

typedef struct EgWorldFadeBank {
    u8 levels[16];
    u8 reserved_10[0x40];
} EgWorldFadeBank;

typedef struct EgWorldWidgetNode {
    u8 reserved_00[6];
    u8 done_flag;
    u8 visible_flag;
    u8 reserved_08[0x0C];
    s32 value_14;
    u8 reserved_18[0x0C];
    s32 value_24;
    u8 reserved_28[4];
    s32 pos_x;
    s32 pos_y;
    s32 value_34;
    u8 reserved_38[0x34];
    s8 group_done_a_6c;
    u8 reserved_6d[0x10];
    s8 group_done_b_7d;
    u8 reserved_7e[2];
} EgWorldWidgetNode;

typedef struct EgWorldWindowBody {
    EgWorldWidgetNode *widget_primary;
    EgWorldWidgetNode *widget_secondary;
    EgWorldWidgetNode *widget_tertiary;
    s32 current_x;
    s32 current_y;
    s32 target_x;
    s32 target_y;
    s32 offset_x;
    s32 offset_y;
    s32 close_flag_b;
    s32 reserved_28[2];
    s32 close_flag_a;
} EgWorldWindowBody;

typedef struct EgWorldWindowTask EgWorldWindowTask;
typedef void (*EgWorldWindowCallback)(EgWorldWindowTask *task);

struct EgWorldWindowTask {
    EgWorldWindowCallback callback;
    u8 reserved_04[2];
    u8 done_flag;
    u8 reserved_07[9];
    EgWorldWindowBody body;
};

typedef struct EgWorldDualFadeBody {
    u8 reserved_00[0x38];
    EgWorldFadeTask *fade_a;
    EgWorldFadeTask *fade_b;
    u8 reserved_40[0x45];
    u8 completed_flag;
    u8 reserved_86[2];
} EgWorldDualFadeBody;

typedef struct EgWorldDualFadeTask EgWorldDualFadeTask;
typedef void (*EgWorldDualFadeCallback)(EgWorldDualFadeTask *task);

struct EgWorldDualFadeTask {
    EgWorldDualFadeCallback callback;
    u8 reserved_04[12];
    EgWorldDualFadeBody body;
};

typedef struct EgWorldPanelPairBody {
    u8 reserved_00[4];
    EgWorldFadeTask *fade_b;
    u8 reserved_08[0x18];
    EgWorldFadeTask *fade_a;
    u8 reserved_24[0x9C];
    u8 completed_flag;
    u8 reserved_c1[3];
} EgWorldPanelPairBody;

typedef struct EgWorldPanelPairTask EgWorldPanelPairTask;
typedef void (*EgWorldPanelPairCallback)(EgWorldPanelPairTask *task);

struct EgWorldPanelPairTask {
    EgWorldPanelPairCallback callback;
    u8 reserved_04[12];
    EgWorldPanelPairBody body;
};

typedef struct EgWorldSubGroupTask EgWorldSubGroupTask;
typedef void (*EgWorldSubGroupCallback)(EgWorldSubGroupTask *task);

struct EgWorldSubGroupTask {
    EgWorldSubGroupCallback callback;
    u8 reserved_04[2];
    u8 done_flag;
    u8 reserved_07[0x0E];
    s8 ready_flag;
    u8 reserved_16[2];
};

typedef struct EgWorldMenuGroupBody {
    EgWorldWidgetNode *node_0;
    EgWorldWidgetNode *node_1;
    EgWorldWidgetNode *node_2;
    EgWorldWidgetNode *node_3;
    EgWorldWidgetNode *node_4;
    EgWorldWidgetNode *node_5;
    EgWorldSubGroupTask *sub_group;
    s8 result_flag;
    s8 mode;
    u8 reserved_1e[2];
} EgWorldMenuGroupBody;

typedef struct EgWorldMenuGroupTask EgWorldMenuGroupTask;
typedef void (*EgWorldMenuGroupCallback)(EgWorldMenuGroupTask *task);

struct EgWorldMenuGroupTask {
    EgWorldMenuGroupCallback callback;
    u8 reserved_04[12];
    EgWorldMenuGroupBody body;
};

typedef struct EgWorldGroupEntry {
    u8 reserved_00[0x10];
    EgWorldFadeTask *fade_child;
    u8 reserved_14[0x25];
    u8 finished_flag;
    u8 reserved_3a[2];
} EgWorldGroupEntry;

typedef struct EgWorldGroupWaitBody {
    EgWorldGroupEntry *entries[15];
    u8 reserved_3c[0x31];
    u8 completed_flag_6d;
    u8 reserved_6e[7];
    u8 completed_flag_75;
    u8 reserved_76[2];
} EgWorldGroupWaitBody;

typedef struct EgWorldGroupWaitTask EgWorldGroupWaitTask;
typedef void (*EgWorldGroupWaitCallback)(EgWorldGroupWaitTask *task);

struct EgWorldGroupWaitTask {
    EgWorldGroupWaitCallback callback;
    u8 reserved_04[12];
    EgWorldGroupWaitBody body;
};

typedef struct EgWorldSliderBody {
    EgWorldWidgetNode *widget;
    s32 target_val;
    s32 min_val;
    s32 current_val;
    s8 direction;
    s8 stop_requested;
    u8 reserved_12[2];
} EgWorldSliderBody;

typedef struct EgWorldSliderTask EgWorldSliderTask;
typedef void (*EgWorldSliderCallback)(EgWorldSliderTask *task);

struct EgWorldSliderTask {
    EgWorldSliderCallback callback;
    u8 reserved_04[2];
    u8 done_flag;
    u8 sub_flag;
    u8 reserved_08[8];
    EgWorldSliderBody body;
};

typedef struct EgWorldLayoutBody {
    EgWorldWidgetNode *widget_0;
    EgWorldWidgetNode *widget_1;
    EgWorldWidgetNode *widget_2;
    EgWorldWidgetNode *widget_3;
    u8 reserved_10[0x10];
    s32 base_y;
    u8 reserved_24[4];
    s8 visible_flag;
    s8 stop_flag;
    u8 reserved_2a[2];
} EgWorldLayoutBody;

typedef struct EgWorldLayoutTask EgWorldLayoutTask;
typedef void (*EgWorldLayoutCallback)(EgWorldLayoutTask *task);

struct EgWorldLayoutTask {
    EgWorldLayoutCallback callback;
    u8 reserved_04[2];
    u8 done_flag;
    u8 reserved_07[9];
    EgWorldLayoutBody body;
};

typedef struct EgWorldCdArchiveEntry {
    char path[0x80];
    u8 mode;
} EgWorldCdArchiveEntry;

typedef void (*EgWorldCdReadCallback)(void);

extern s32 g_egworld_channel_cursor;
extern s32 g_egworld_channel_next;
extern EgWorldFadeBank g_egcombat_color_slots[2];
extern EgWorldCdArchiveEntry g_egworld_cd_archives[64];
extern const char g_egworld_cdrom_format[];

extern s32 sprintf(char *buffer, const char *format, ...);
extern void EgAnim_DismissHudWidget(EgWorldSubGroupTask *task);
extern void EgUtil_PollPadSlots(void);
extern void EgUtil_StartMovieSession(const char *path, void *buffer, s32 buffer_size, u8 mode, EgWorldCdReadCallback callback);
extern void EgBoot_FlushRenderPasses(s32 param_a, s32 param_b, s32 param_c);
extern void EgWorld_InitSpuEffects(void);
extern void EgWorld_PlayUiSfxId(u32 mask);

s32 EgWorld_AllocChannelSlot(void);
void EgWorld_AdjustFadeBanks(void);
void EgWorld_FinishWindowTaskA(EgWorldWindowTask *task);
void EgWorld_FinishWindowTaskB(EgWorldWindowTask *task);
void EgWorld_FinishDualFadeTask(EgWorldDualFadeTask *task);
void EgWorld_FinishPanelPairTask(EgWorldPanelPairTask *task);
void EgWorld_CheckMenuGroupDone(EgWorldMenuGroupTask *task);
void EgWorld_FinishGroupWait6D(EgWorldGroupWaitTask *task);
void EgWorld_FinishGroupWait75(EgWorldGroupWaitTask *task);
void EgWorld_CloseMenuGroupChildren(EgWorldMenuGroupTask *task);
void EgWorld_UpdateSliderBarTask(EgWorldSliderTask *task);
void EgWorld_UpdateHeaderLayoutTask(EgWorldLayoutTask *task);
void EgWorld_StepWindowMoveTask(EgWorldWindowTask *task);
void EgWorld_LoadCdArchive(s32 entry_index, void *buffer, s32 buffer_size);

#endif /* EG_WORLD_TASK_FINISH_GROUP_H */
