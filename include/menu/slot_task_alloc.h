#ifndef EG_MENU_SLOT_TASK_ALLOC_H
#define EG_MENU_SLOT_TASK_ALLOC_H

#include "common.h"

#define EG_MENU_DRAW_PACKET_COUNT 128
#define EG_MENU_ENTITY_COUNT 200
#define EG_MENU_TASK_COUNT 350
#define EG_MENU_RENDER_SLOT_COUNT 200

typedef void (*EgMenuTaskCallback)(void);

typedef struct EgMenuDrawPacket {
    s16 active;
    u8 pad_tail[0x3E];
} EgMenuDrawPacket;

typedef struct EgMenuEntityEntry {
    u8 pad_head[0x110];
    s32 active;
    u8 pad_mid[0x32];
    u8 visible;
    u8 pad_tail[0x69];
} EgMenuEntityEntry;

typedef struct EgMenuRenderSlot {
    EgMenuTaskCallback callback;
    s32 reserved_word;
    s16 slot_id;
    u8 pad_header[0x0E];
    s32 state;
    s32 max_count;
    s32 last_index;
    u8 active;
    u8 dirty;
    u8 pad_flag;
    u8 locked;
    u8 pad_tail[0x328];
} EgMenuRenderSlot;

extern EgMenuDrawPacket g_egmenu_draw_packets[EG_MENU_DRAW_PACKET_COUNT];
extern EgMenuEntityEntry g_egmenu_entities[EG_MENU_ENTITY_COUNT];
extern EgMenuRenderSlot g_egmenu_tasks[EG_MENU_TASK_COUNT];
extern EgMenuRenderSlot g_egmenu_render_slots[EG_MENU_RENDER_SLOT_COUNT];
extern s32 g_egmenu_slot_limit;
extern s32 g_egmenu_free_slot_count;

extern void EgMenu_DefaultTaskUpdate(void);
extern void EgMenu_DestroyTask(s32 task_index);
extern s32 EgMenu_AllocRenderSlot(s32 target, s32 mode, s32 param_b, s32 *count_ptr, s32 param_d);

void EgMenu_ResetRenderSlot(u32 slot_index);
void EgMenu_ClearDrawPackets(void);
f32 EgMenu_LagrangeInterpolate(const f32 *x_values, const f32 *y_values, s32 count, f32 target_x);
s32 EgMenu_CountRemainingTaskSlots(s32 target_id, s32 required_count);
void EgMenu_CancelDefaultTask(void);
s32 EgMenu_AllocSlotGroup101(s32 target, s32 param_b, s32 *count_ptr, s32 param_d);
s32 EgMenu_AllocSlotGroup100(s32 target, s32 param_b, s32 *count_ptr, s32 param_d);

#endif /* EG_MENU_SLOT_TASK_ALLOC_H */
