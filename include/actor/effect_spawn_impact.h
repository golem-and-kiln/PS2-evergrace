#ifndef EG_ACTOR_EFFECT_SPAWN_IMPACT_H
#define EG_ACTOR_EFFECT_SPAWN_IMPACT_H

#include "common.h"
#include <string.h>

#define EG_ACTOR_ENTITY_COUNT 350
#define EG_ACTOR_TABLE_COUNT 80
#define EG_ACTOR_SUB_COUNT 10
#define EG_ACTOR_ATTACH_SLOT_COUNT 36
#define EG_ACTOR_TRAIL_PALETTE_COUNT 5
#define EG_ACTOR_TRAIL_COLOR_COUNT 120
#define EG_ACTOR_TRAIL_CTRL_COUNT 31
#define EG_ACTOR_RAND_INV_SCALE 0x1.0p-30f

typedef struct EgActorEntity EgActorEntity;
typedef struct EgActorTask EgActorTask;

typedef void (*EgActorTaskCallback)(EgActorEntity *entity, EgActorTask *task);

typedef struct EgActorVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgActorVec4;

typedef struct EgActorEntityData {
    u8 header_byte;
    u8 reserved_01;
    s16 id;
    u8 reserved_04[0x20];
    u8 *bone_table;
} EgActorEntityData;

struct EgActorEntity {
    EgActorVec4 pos;
    u8 reserved_010[0x10];
    EgActorVec4 rot;
    u8 reserved_030[0xDC];
    u32 alpha_raw;
    EgActorEntityData *data_ptr;
    u32 reserved_114;
    u8 *subtype_ptr;
    u8 reserved_11c[0x20];
    s16 slot_id;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142[0x04];
    u8 first_data_byte;
    u8 reserved_147[0x69];
};

typedef struct EgActorSubSlot {
    u8 reserved_000[0x110];
    EgActorEntityData *data_ptr;
    u8 reserved_114[0x3C];
} EgActorSubSlot;

typedef struct EgActorModelSpec {
    u8 reserved_00[0x08];
    u8 header_byte_08;
    u8 reserved_09[0x63];
    s32 active_id;
    u8 reserved_70[0x80];
} EgActorModelSpec;

typedef struct EgActorEffectEntry {
    s16 reserved_00;
    s16 effect_id;
    u8 reserved_04[0x3C];
} EgActorEffectEntry;

typedef struct EgActorAttachedDesc {
    s32 timers[EG_ACTOR_ATTACH_SLOT_COUNT];
    u8 asset_ids[EG_ACTOR_ATTACH_SLOT_COUNT];
    u8 reserved_b4[0x0C];
    u64 mask;
} EgActorAttachedDesc;

typedef struct EgActorAttachedPayload {
    s32 frame_counter;
    s32 effect_id;
    s32 mode_or_idx;
    s32 active_count;
    EgActorAttachedDesc *desc;
    s32 target_id;
    EgActorEntity *spawned_entity;
    u32 reserved_1c;
    s16 child_slots[EG_ACTOR_ATTACH_SLOT_COUNT];
    u8 reserved_68[0x278];
    EgActorVec4 override_rot;
    EgActorVec4 override_pos;
    u8 reserved_300[0x10];
} EgActorAttachedPayload;

typedef struct EgActorOrbitParam {
    u32 reserved_00;
    f32 range_a_max;
    f32 range_a_min;
    f32 range_b_max;
    f32 range_b_min;
    f32 init_angle_step;
    u8 reserved_18[0x34];
    f32 angle_step;
    u8 reserved_50[0x0C];
    s32 lock_mode;
} EgActorOrbitParam;

typedef struct EgActorOrbitPayload {
    u32 reserved_00;
    f32 rand_a;
    f32 rand_b;
    f32 init_a;
    f32 rand_angle;
    u8 reserved_14[0x1C];
    f32 zero_30;
    f32 zero_34;
    f32 zero_38;
    u8 reserved_3c[0x14];
    EgActorVec4 base_rot;
    f32 param_14;
    u32 reserved_64;
    f32 init_scale_128;
    s32 zero_6c;
    u32 reserved_70;
    s32 neg_one_74;
    s32 zero_78;
    s32 zero_7c;
    u32 reserved_80;
    u8 action_mode;
    u8 reserved_85[0x03];
    EgActorEntityData *parent_data_ptr;
    s32 attach_node;
    EgActorVec4 base_pos;
} EgActorOrbitPayload;

typedef struct EgActorTrailParam {
    s32 max_step;
} EgActorTrailParam;

typedef struct EgActorTrailPayload {
    s32 step;
    s32 max_step;
} EgActorTrailPayload;

typedef struct EgActorCleanupParam {
    s32 count;
} EgActorCleanupParam;

typedef struct EgActorCleanupPayload {
    u8 reserved_00[0x70];
    s32 arg_70;
} EgActorCleanupPayload;

typedef union EgActorTaskPayload {
    EgActorAttachedPayload attached;
    EgActorOrbitPayload orbit;
    EgActorTrailPayload trail;
    EgActorCleanupPayload cleanup;
    u8 raw_bytes[0x310];
} EgActorTaskPayload;

struct EgActorTask {
    EgActorTaskCallback callback;
    s32 reserved_04;
    s16 slot_id;
    s16 sub_index;
    s32 reserved_0c;
    void *param;
    s32 aux_state;
    EgActorEntity *parent_entity;
    s32 last_active_id;
    s32 alloc_tag;
    s8 active;
    u8 reserved_25;
    u8 sub_byte_26;
    u8 locked;
    u8 *mode_ptr;
    s32 reserved_2c;
    EgActorTaskPayload payload;
    u8 reserved_340;
    u8 flag_cleared;
    u8 reserved_342[0x0E];
};

typedef struct EgActorTrailState {
    u8 reserved_0000[0x40];
    EgActorVec4 colors[EG_ACTOR_TRAIL_COLOR_COUNT];
    u8 reserved_07c0[0x10];
    EgActorVec4 base_rot;
    u8 reserved_07e0[0xF20];
    f32 ctrl_x_a[EG_ACTOR_TRAIL_CTRL_COUNT];
    f32 ctrl_x_b[EG_ACTOR_TRAIL_CTRL_COUNT];
    f32 ctrl_y_a[EG_ACTOR_TRAIL_CTRL_COUNT];
    f32 ctrl_y_b[EG_ACTOR_TRAIL_CTRL_COUNT];
    f32 ctrl_z_a[EG_ACTOR_TRAIL_CTRL_COUNT];
    f32 ctrl_z_b[EG_ACTOR_TRAIL_CTRL_COUNT];
    s32 point_count;
    s32 reserved_19ec;
    s32 active_slot_id;
} EgActorTrailState;

typedef struct EgActorPartySlotPair {
    u8 main_slot;
    u8 reserved_01[6];
    u8 alt_slot;
} EgActorPartySlotPair;

typedef struct EgActorPartyStatus {
    u32 status_word;
    u8 reserved_04[0x78];
    EgActorPartySlotPair slots[2];
} EgActorPartyStatus;

typedef struct EgActorInvItem {
    u8 reserved_00[0x03];
    u8 effect_tier;
    u8 reserved_04[0x40];
    u16 flags;
} EgActorInvItem;

typedef struct EgActorHitInfo {
    u16 flags;
    u8 reserved_02[4];
    u8 sub_kind;
    u8 reserved_07;
} EgActorHitInfo;

typedef struct EgActorCallbackTable {
    u32 reserved_000;
    EgActorTaskCallback cb_04;
    u8 reserved_008[0x1C];
    EgActorTaskCallback cb_24;
    u8 reserved_028[0x1C];
    EgActorTaskCallback cb_44;
    u32 reserved_048;
    EgActorTaskCallback cb_4c;
    u32 reserved_050;
    EgActorTaskCallback cb_54;
    u8 reserved_058[0x24];
    EgActorTaskCallback cb_7c;
    u8 reserved_080[0x2AC];
    EgActorTaskCallback cb_32c;
    u32 reserved_330;
    EgActorTaskCallback cb_334;
} EgActorCallbackTable;

extern s32 g_egequip_default_state_id;
extern EgActorEntity g_egfield_spawn_pos;
extern EgActorSubSlot g_egfield_equip_slots[EG_ACTOR_SUB_COUNT];
extern EgActorSubSlot g_egmenu_alt_sub_entities[EG_ACTOR_SUB_COUNT];
extern EgActorModelSpec g_egcore_model_specs[];
extern EgActorTask g_egmenu_tasks[EG_ACTOR_ENTITY_COUNT];
extern u8 *g_egmenu_asset_table_b[256];
extern u8 g_egactor_w6_dispatch_lut[256];
extern EgActorEntity g_egmenu_task_entities[EG_ACTOR_ENTITY_COUNT];
extern EgActorVec4 g_egmenu_fx_default_scale;
extern u8 g_egequip_global_action_mode;
extern EgActorVec4 g_egmenu_fx_zero_vec;
extern EgActorEffectEntry *g_egscript_render_slot_pool;
extern s8 g_egactor_lookup_table_b[EG_ACTOR_TABLE_COUNT];
extern EgActorCallbackTable g_egmenu_callback_table;
extern EgActorVec4 g_egactor_w6_trail_palette_vecs[EG_ACTOR_TRAIL_PALETTE_COUNT];
extern EgActorTrailState g_egmenu_fx_trail_state;
extern s8 g_egequip_equip_match_mode;
extern EgActorPartyStatus g_egcore_party_status;
extern EgActorInvItem *g_egscript_inventory_blocks[];
extern s32 g_egmenu_free_slot_count;

extern s32 rand(void);
extern void Entity_ResetSlot(u32 slot_index);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern s32 EgRender_DispatchEffectSlot(s32 mode, s32 param_a, s32 param_b, void *arg_a, void *arg_b);
extern void EgMenu_UpdateTrailEffect(EgActorEntity *entity, EgActorTask *task);
extern void EgCore_InitEntitySlot(EgActorEntity *slot, EgActorEffectEntry *entry, s32 mode, EgActorVec4 *pos, EgActorVec4 *rot, EgActorVec4 *scale);
extern void EgCore_EvalEntityPartTransformA(EgActorEntity *entity, EgActorEntityData *data_ptr, s32 attach_node, EgActorVec4 *out_pos, EgActorVec4 *out_rot);
extern void EgCore_EvalEntityPartTransformB(EgActorSubSlot *sub_slot, EgActorEntityData *data_ptr, s32 node_id, EgActorVec4 *out_pos, EgActorVec4 *out_rot);

static inline void eg_actor_zero_trail_state(void) {
    Memory_ZeroWords((u32 *)(void *)&g_egmenu_fx_trail_state, 0x680u);
}

static inline u8 *eg_actor_entity_data_offset(EgActorEntityData *data_ptr, u32 offset) {
    return ((u8 *)data_ptr) + offset;
}

static inline s32 eg_actor_dispatch_effect_host(s32 mode, EgActorEntity *host, s32 param_b, void *arg_a, EgActorEntity *entity) {
    return EgRender_DispatchEffectSlot(mode, (s32)(uintptr_t)host, param_b, arg_a, entity);
}

void EgActor_SpawnImpactEffect(EgActorEntity *attacker, EgActorEntity *defender, EgActorHitInfo *hit_info, EgActorEntity *effect_host);
s32 EgActor_SpawnOrbitEffect(s32 effect_id, s32 attach_node, EgActorOrbitParam *param, EgActorEntity *parent_entity);
void EgActor_ResetMatchingEquipEffects(EgActorEntity *entity, EgActorTask *task);
s32 EgActor_SpawnTrailEffect(s32 unused_a, s32 unused_b, EgActorTrailParam *param, EgActorEntity *parent_entity);
void EgActor_UpdateAttachedEffect(EgActorEntity *entity, EgActorTask *task);

#endif /* EG_ACTOR_EFFECT_SPAWN_IMPACT_H */
