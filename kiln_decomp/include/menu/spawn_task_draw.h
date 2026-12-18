#ifndef EG_MENU_SPAWN_TASK_DRAW_H
#define EG_MENU_SPAWN_TASK_DRAW_H

#include "common.h"
#include "menu/slot_task_alloc.h"

#define EG_MENU_SUB_ENTITY_COUNT 10

typedef struct EgMenuVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgMenuVec4;

typedef union EgMenuDrawTag {
    u64 raw;
    struct {
        u16 half_lo;
        u8 flags_byte;
        u8 attr_byte;
        u16 result_half;
        u8 mode_byte;
        u8 pad_byte;
    } parts;
} EgMenuDrawTag;

typedef struct EgMenuEntityFull {
    EgMenuVec4 pos;
    EgMenuVec4 prev_pos;
    u8 pad_body[0xF0];
    s32 active;
    u8 pad_mid[0x28];
    s16 slot_id;
    u8 pad_slot[0x03];
    u8 kind;
    u8 pad_attr[0x04];
    u8 visible;
    u8 pad_end[0x69];
} EgMenuEntityFull;

typedef struct EgMenuSubEntity {
    u8 pad_head[0x110];
    union {
        s32 active;
        void *rig_part;
    };
    u8 pad_tail[0x3C];
} EgMenuSubEntity;

typedef struct EgMenuRenderCommand {
    EgMenuDrawTag tag;
    u32 last_limit;
    u32 pad_cmd;
    EgMenuVec4 vec_primary;
    EgMenuVec4 vec_secondary;
} EgMenuRenderCommand;

typedef struct EgMenuRootContext {
    union {
        struct {
            f32 x;
            f32 y;
            f32 z;
        };
        EgMenuSubEntity header;
    };
    EgMenuRenderCommand cmd;
    u8 pad_ctx[0x128];
    f32 scale_a;
    f32 scale_b;
} EgMenuRootContext;

struct EgMenuDrawPacketFull;
struct EgMenuTaskFull;

typedef void (*EgMenuPacketCallback)(EgMenuEntityFull *entity, EgMenuRootContext *root_ctx, struct EgMenuDrawPacketFull *packet);
typedef void (*EgMenuTaskUpdateCallback)(EgMenuEntityFull *entity, struct EgMenuTaskFull *task);

typedef struct EgMenuDrawPacketFull {
    EgMenuDrawTag tag;
    EgMenuEntityFull *entity;
    f32 depth;
    EgMenuVec4 vec_primary;
    EgMenuVec4 vec_secondary;
    EgMenuPacketCallback callback;
    u8 pad_alpha;
    u8 mode_attr;
    u8 skip_stage1;
    u8 pad_tail[0x09];
} EgMenuDrawPacketFull;

typedef struct EgMenuTaskFull {
    EgMenuTaskUpdateCallback callback;
    s32 reserved_word;
    s16 slot_id;
    s16 sub_index;
    u8 pad_hdr[0x04];
    s32 param;
    u8 pad_state[0x04];
    EgMenuEntityFull *parent_entity;
    s32 max_count;
    s32 last_index;
    u8 active;
    u8 dirty;
    u8 pad_flag;
    u8 locked;
    u8 pad_pre_mode[0x04];
    s32 render_mode;
    s32 timer_a;
    f32 timer_b;
    f32 timer_c;
    u8 pad_mid_extra[0x64];
    s32 extra_param;
    u8 pad_post_param[0x29D];
    u8 flag_active_ext;
    u8 pad_tail_extra[0x0E];
} EgMenuTaskFull;

typedef struct EgMenuCallbackTable {
    u8 pad_table[0x5C];
    EgMenuTaskUpdateCallback callback_slot;
} EgMenuCallbackTable;

extern EgMenuEntityFull g_egmenu_task_entities[EG_MENU_TASK_COUNT];
extern EgMenuRootContext g_egfield_spawn_pos;
extern EgMenuSubEntity g_egfield_equip_slots[];
extern EgMenuCallbackTable g_egmenu_callback_table;
extern EgMenuTaskUpdateCallback g_egmenu_default_task_cb;
extern s32 g_egcore_overlay_locked;

extern s32 EgActor_ComputeHitDamage(EgMenuDrawPacketFull *packet, EgMenuRootContext *root_ctx);
extern s32 EgEquip_TestCylinderSegment(EgMenuVec4 *vec_in, EgMenuRootContext *root_ctx, EgMenuVec4 *vec_out, EgMenuVec4 *stack_vec, f32 depth, f32 scale_b, f32 scale_a);
extern void EgActor_SpawnImpactEffect(EgMenuEntityFull *entity, EgMenuRootContext *root_ctx, EgMenuDrawPacketFull *packet, EgMenuVec4 *stack_vec);
extern void EgAnim_EnqueueRenderPacket(EgMenuDrawPacketFull *packet);
extern void EgMenu_ProcessDrawPacketStage2(EgMenuDrawPacketFull *packet);
extern void EgMenu_ProcessDrawPacketStage3(EgMenuDrawPacketFull *packet);
extern void EgMenu_ProcessDrawPacketStage4(EgMenuDrawPacketFull *packet);

void EgMenu_UpdateAllTasks(void);
s32 EgMenu_SpawnDefaultTask(s32 unused_a, s32 unused_b, s32 param_c);
s32 EgMenu_SpawnChildTask(s32 param_a, s32 unused_mode, s32 param_c, EgMenuEntityFull *parent_entity);
s32 EgMenu_BuildRenderCommand(EgMenuDrawPacketFull *packet, EgMenuRootContext *root_ctx, EgMenuRenderCommand *dst_cmd);
void EgMenu_ProcessDrawPackets(void);
void EgMenu_ProcessDrawPacketStage1(EgMenuDrawPacketFull *packet);

#endif /* EG_MENU_SPAWN_TASK_DRAW_H */
