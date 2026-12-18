#ifndef EG_COMBAT_EFFECT_TASK_CANCEL_H
#define EG_COMBAT_EFFECT_TASK_CANCEL_H

#include "common.h"

#define EGCOMBAT_VRAM_PAGE_OFFSET 0x01100000U
#define EGCOMBAT_SLOT_POOL_COUNT 1024
#define EGCOMBAT_QUEUE_ROW_CAPACITY 40
#define EGCOMBAT_QUEUE_BANK_ROWS 10
#define EGCOMBAT_QUEUE_PAIR_STRIDE 5
#define EGCOMBAT_FADE_STEP 20
#define EGCOMBAT_FADE_STATE_ACTIVE 3
#define EGCOMBAT_FADE_STATE_DONE 4
#define EGCOMBAT_UNIT_STATE_IMMUNE 0x7FU
#define EGCOMBAT_EFFECT_STATE_LOCKED 1
#define EGCOMBAT_EFFECT_STATE_PROTECTED 3

typedef struct EgCombatFadeTask EgCombatFadeTask;
typedef struct EgCombatEffectTask EgCombatEffectTask;
typedef struct EgCombatUnit EgCombatUnit;

typedef void (*EgCombatFadeTaskFn)(EgCombatFadeTask *task);
typedef void (*EgCombatEffectTaskFn)(EgCombatEffectTask *task);
typedef void (*EgCombatUnitHandlerFn)(EgCombatUnit *unit);

typedef struct EgCombatFadeParams {
    u32 reserved_words[3];
    s32 timer;
} EgCombatFadeParams;

struct EgCombatFadeTask {
    EgCombatFadeTaskFn update_fn;
    u32 reserved_words[3];
    EgCombatFadeParams active_params;
    EgCombatFadeParams initial_params;
    u32 tail_words[4];
    s32 state;
};

struct EgCombatEffectTask {
    EgCombatEffectTaskFn update_fn;
    u8 header_bytes[6];
    u8 cancel_flag;
    u8 reserved_bytes[5];
    EgCombatEffectTask *owner;
    u8 body_bytes[44];
    s32 state;
};

typedef struct EgCombatTriggerInfo {
    u32 kind;
    s32 active_flag;
} EgCombatTriggerInfo;

typedef struct EgCombatUnitStatus {
    u32 status_word;
    u8 state_code;
    u8 reserved_pad[3];
} EgCombatUnitStatus;

struct EgCombatUnit {
    u8 lead_bytes[0x118];
    EgCombatUnitStatus *status;
    u8 mid_bytes[0x25];
    u8 handler_index;
};

typedef struct EgCombatScreenMetrics {
    u32 lead_words[4];
    u32 primary_span;
    u32 shifted_offset;
    u32 secondary_span;
} EgCombatScreenMetrics;

typedef struct EgCombatSlotRecord {
    u8 prefix_bytes[9];
    u8 active_flag;
    u8 payload_bytes[246];
} EgCombatSlotRecord;

typedef struct EgCombatQueueRow {
    u8 keys[EGCOMBAT_QUEUE_ROW_CAPACITY];
    u8 attrs[EGCOMBAT_QUEUE_ROW_CAPACITY];
    u32 values[EGCOMBAT_QUEUE_ROW_CAPACITY];
} EgCombatQueueRow;

typedef struct EgCombatQueueBank {
    EgCombatQueueRow rows[EGCOMBAT_QUEUE_BANK_ROWS];
} EgCombatQueueBank;

typedef struct EgCombatQueueOffsetInfo {
    u32 primary_base;
    u32 reserved_offsets[4];
    u32 secondary_base;
} EgCombatQueueOffsetInfo;

extern EgCombatUnitHandlerFn g_egcombat_unit_handlers[];
extern u32 g_egboot_main_heap_ptr;
extern u32 g_egcore_draw_pool_cursor;
extern EgCombatScreenMetrics g_egcombat_screen_metrics;
extern EgCombatSlotRecord *g_egcombat_slot_pool;
extern EgCombatQueueBank g_egcombat_queue_banks[];
extern EgCombatQueueOffsetInfo g_egcombat_queue_offsets;

extern void EgMenu_StepDetailPanelClose(EgCombatEffectTask *task);
extern void EgMenu_UpdateEffectPreviewPanel(EgCombatEffectTask *task);

void EgCombat_InitFadeTask(EgCombatFadeTask *task);
void EgCombat_DispatchUnitEvent(EgCombatUnit *unit, s32 unused_kind, s32 unused_value, const EgCombatTriggerInfo *trigger);
void EgCombat_UpdateScreenMetrics(void);
void EgCombat_ClearSlotPoolFlags(void);
void EgCombat_ResetQueueRow(s32 bank_index, s32 row_index);
void EgCombat_SwapPrimaryQueueRows(void);
void EgCombat_AttachEffectUpdaterA(EgCombatEffectTask *task);
void EgCombat_AttachEffectUpdaterB(EgCombatEffectTask *task);
void EgCombat_StepFadeTimer(EgCombatFadeTask *task);
void EgCombat_CancelEffectTaskA(EgCombatEffectTask *task);
void EgCombat_CancelEffectTaskB(EgCombatEffectTask *task);
void EgCombat_CancelEffectTaskC(EgCombatEffectTask *task);
void EgCombat_CancelEffectTaskD(EgCombatEffectTask *task);
void EgCombat_CancelEffectTaskE(EgCombatEffectTask *task);
void EgCombat_CancelEffectTaskF(EgCombatEffectTask *task);

#endif /* EG_COMBAT_EFFECT_TASK_CANCEL_H */
