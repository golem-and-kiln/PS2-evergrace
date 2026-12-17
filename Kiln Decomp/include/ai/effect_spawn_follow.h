#ifndef EG_AI_EFFECT_SPAWN_FOLLOW_H
#define EG_AI_EFFECT_SPAWN_FOLLOW_H

#include "common.h"
#include <stdint.h>

#define EG_AI_W12_TASK_COUNT 350
#define EG_AI_W12_LOOKUP_COUNT 80
#define EG_AI_W12_EQUIP_SLOT_COUNT 10
#define EG_AI_W12_ASSET_ENTRY_COUNT 8
#define EG_AI_W12_RAND_INV_SCALE 0x1.0p-30f

typedef struct EgAiW12Entity EgAiW12Entity;
typedef struct EgAiW12Task EgAiW12Task;

typedef void (*EgAiW12TaskCallback)(EgAiW12Entity *entity, EgAiW12Task *task);
typedef s32 (*EgAiW12EffectSpawnCallback)(s32 mode, s32 param_b, void *arg_a, EgAiW12Entity *entity);

typedef struct EgAiW12Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgAiW12Vec4;

typedef struct EgAiW12ModelInfo {
    u8 *bone_data;
    u8 kind_byte;
    u8 reserved_05[3];
} EgAiW12ModelInfo;

typedef struct EgAiW12EntityInfo {
    u8 reserved_00[0x80];
    u8 sub_param_80[0x18];
    u8 sub_param_98[0x18];
    u8 sub_param_b0[0x18];
    u8 sub_param_c8[0x18];
} EgAiW12EntityInfo;

typedef struct EgAiW12EntityData {
    u8 header_byte;
    u8 reserved_01[0x23];
    EgAiW12EntityInfo *info;
} EgAiW12EntityData;

struct EgAiW12Entity {
    EgAiW12Vec4 pos;
    u8 reserved_010[0x10];
    EgAiW12Vec4 rot;
    u8 reserved_030[0xDC];
    u32 alpha_raw;
    EgAiW12EntityData *data_ptr;
    u32 reserved_114;
    EgAiW12ModelInfo *model_info;
    u8 reserved_11c[0x20];
    s16 slot_id;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142[0x04];
    u8 first_data_byte;
    u8 reserved_147[0x69];
};

typedef struct EgAiW12SpawnNode {
    EgAiW12Vec4 pos;
    u8 reserved_010[0x2A4];
    f32 height_offset;
    u8 reserved_2b8[0x08];
} EgAiW12SpawnNode;

typedef struct EgAiW12SubSlot {
    u8 reserved_000[0x110];
    EgAiW12EntityData *data_ptr;
    u8 reserved_114[0x3C];
} EgAiW12SubSlot;

typedef struct EgAiW12StaticNode {
    EgAiW12Vec4 pos;
    u8 reserved_010[0x1FC];
    f32 height_offset;
    u8 reserved_210[0x10];
} EgAiW12StaticNode;

typedef struct EgAiW12ModelSpec {
    u8 reserved_00[0x6C];
    s32 active_id;
    u8 reserved_70[0x80];
} EgAiW12ModelSpec;

typedef struct EgAiW12EffectEntry {
    u8 reserved_00[2];
    s16 effect_id;
    u8 reserved_04[0x3C];
} EgAiW12EffectEntry;

typedef struct EgAiW12FollowParam {
    u8 reserved_00[0x14];
    f32 speed_14;
    u8 reserved_18[0x40];
    s32 locked_flag;
    s32 rot_mode;
} EgAiW12FollowParam;

typedef struct EgAiW12ShakeParam {
    f32 min_x;
    f32 min_y;
    s32 duration;
    s32 period;
    f32 max_amp;
    u32 entry_kind;
} EgAiW12ShakeParam;

typedef struct EgAiW12FollowPayload {
    u8 reserved_00[0x10];
    EgAiW12Vec4 target_pos;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    u8 reserved_2c[0x14];
    EgAiW12Vec4 base_rot;
    f32 speed_50;
    f32 height_offset;
    f32 const_58;
    s32 mode_5c;
    s32 host_idx;
    u8 reserved_64[0x2AC];
} EgAiW12FollowPayload;

typedef struct EgAiW12ShakePayload {
    s32 frame;
    f32 amp_x;
    f32 amp_y;
    u8 reserved_0c[0x304];
} EgAiW12ShakePayload;

typedef union EgAiW12TaskPayload {
    EgAiW12FollowPayload follow;
    EgAiW12ShakePayload shake;
    u8 raw[0x310];
} EgAiW12TaskPayload;

struct EgAiW12Task {
    EgAiW12TaskCallback callback;
    u32 reserved_04;
    s16 slot_id;
    s16 sub_index;
    s32 work_buf_id;
    void *param;
    s32 state_id;
    EgAiW12Entity *parent_entity;
    s32 last_active_id;
    s32 alloc_tag;
    s8 active;
    u8 reserved_25;
    u8 sub_byte_26;
    u8 locked;
    u8 *sub_param;
    s32 host_mode;
    EgAiW12TaskPayload payload;
    u8 pad_340;
    u8 reset_pending_341;
    u8 reserved_342[0x0E];
};

typedef struct EgAiW12CallbackEntry {
    EgAiW12EffectSpawnCallback spawn_cb;
    EgAiW12TaskCallback update_cb;
} EgAiW12CallbackEntry;

typedef struct EgAiW12AssetEntry {
    s32 mode;
    s32 callback_idx;
    s32 param_b;
    u8 payload[0x64];
} EgAiW12AssetEntry;

typedef struct EgAiW12AssetDescList {
    u32 reserved_00;
    u32 count;
    u32 reserved_08[3];
    EgAiW12AssetEntry entries[EG_AI_W12_ASSET_ENTRY_COUNT];
} EgAiW12AssetDescList;

extern s32 g_egequip_default_state_id;
extern EgAiW12Vec4 g_egmenu_fx_default_scale;
extern EgAiW12Vec4 g_egmenu_fx_zero_vec;
extern EgAiW12Vec4 g_egmenu_fx_target_pos;
extern f32 g_egboot_screen_offset_x;
extern f32 g_egboot_screen_offset_y;
extern EgAiW12Entity g_egmenu_task_entities[EG_AI_W12_TASK_COUNT];
extern EgAiW12Task g_egmenu_tasks[EG_AI_W12_TASK_COUNT];
extern EgAiW12SpawnNode g_egfield_spawn_pos;
extern EgAiW12SubSlot g_egfield_equip_slots[EG_AI_W12_EQUIP_SLOT_COUNT];
extern EgAiW12StaticNode g_egboot_static_nodes_220[];
extern EgAiW12ModelSpec g_egcore_model_specs[];
extern s8 g_egactor_lookup_table_b[EG_AI_W12_LOOKUP_COUNT];
extern EgAiW12EffectEntry *g_egscript_render_slot_pool;
extern EgAiW12CallbackEntry g_egmenu_callback_table[];
extern EgAiW12AssetDescList *g_egmenu_asset_table_a[];
extern void *g_egmenu_state_counter;
extern EgAiW12TaskCallback g_egai_w12_callback_2ebe0c;

extern s32 rand(void);
extern void Entity_ResetSlot(u32 slot_index);
extern void EgCore_InitEntitySlot(
    EgAiW12Entity *entity,
    EgAiW12EffectEntry *draw_slot,
    s32 kind,
    const EgAiW12Vec4 *pos,
    const EgAiW12Vec4 *rot,
    const EgAiW12Vec4 *scale
);
extern void EgCore_EvalEntityPartTransformA(
    const EgAiW12Entity *entity,
    const EgAiW12EntityData *holder,
    s32 part_id,
    EgAiW12Vec4 *out_pos,
    EgAiW12Vec4 *out_dir_angles
);
extern s32 EgRender_FindNthNearestStaticHost(EgAiW12Vec4 *origin, s32 rank_index);
extern void EgWorld_EnqueuePendingEntry(u8 kind, s16 param);

static inline EgAiW12Entity *eg_ai_w12_spawn_pos_as_entity(void) {
    return (EgAiW12Entity *)(void *)&g_egfield_spawn_pos;
}

static inline EgAiW12Entity *eg_ai_w12_entity_from_void(void *ptr) {
    return (EgAiW12Entity *)ptr;
}

static inline const EgAiW12Vec4 *eg_ai_w12_vec4_from_s32(s32 addr) {
    return (const EgAiW12Vec4 *)(uintptr_t)addr;
}

static inline EgAiW12ShakeParam *eg_ai_w12_shake_param(const EgAiW12Task *task) {
    return (EgAiW12ShakeParam *)task->param;
}

s32 EgAi_SpawnFollowEffect(s32 effect_id, s32 part_id, EgAiW12FollowParam *param, EgAiW12Entity *parent_entity);
void EgAi_UpdateScreenShakeEffect(EgAiW12Entity *entity, EgAiW12Task *task);
s32 EgRender_DispatchEffectSlot(s32 mode, s32 param_a, s32 param_b, void *arg_a, void *arg_b);

#endif /* EG_AI_EFFECT_SPAWN_FOLLOW_H */
