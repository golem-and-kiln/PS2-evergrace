#ifndef EG_RENDER_NODE_SLOT_TARGET_H
#define EG_RENDER_NODE_SLOT_TARGET_H

#include "common.h"
#include <stdint.h>
#include <string.h>

#define EGRENDER_W12_ENTITY_COUNT 350
#define EGRENDER_W12_EQUIP_SLOT_COUNT 10
#define EGRENDER_W12_CHANNEL_SLOT_COUNT 16
#define EGRENDER_W12_LAYER_COUNT 8
#define EGRENDER_W12_STATIC_NODE_COUNT 32
#define EGRENDER_W12_AMBIENT_SLOT_COUNT 10

struct EgRenderW12Entity;
struct EgRenderW12Task;
struct EgRenderW12ScriptSlot;
struct EgRenderW12ScriptNode;

typedef void (*EgRenderW12TaskCallback)(struct EgRenderW12Entity *entity, struct EgRenderW12Task *task);
typedef s32 (*EgRenderW12NodeCallback)(struct EgRenderW12ScriptSlot *slot, struct EgRenderW12ScriptNode *node);

typedef struct EgRenderW12Vec3 {
    f32 x;
    f32 y;
    f32 z;
} EgRenderW12Vec3;

typedef struct EgRenderW12Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgRenderW12Vec4;

typedef struct EgRenderW12EntityData {
    u8 header_byte;
    u8 flags_01;
    s16 id_02;
    u8 reserved_04[0x20];
    void *sub_24;
} EgRenderW12EntityData;

typedef struct EgRenderW12Entity {
    EgRenderW12Vec4 pos;
    u8 reserved_010[0x100];
    EgRenderW12EntityData *data_ptr;
    u8 reserved_114[0x28];
    s16 record_index;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142;
    u8 dead_flag_143;
    u8 reserved_144[0x6C];
} EgRenderW12Entity;

typedef struct EgRenderW12LinkNode {
    u8 reserved_000[0x1F0];
    s16 link_active_1f0;
    u8 reserved_1f2[0x02];
} EgRenderW12LinkNode;

typedef struct EgRenderW12SpecialEntity {
    EgRenderW12Entity base;
    u8 reserved_1b0[0x40];
    u8 state_1f0;
    u8 bone_idx_1f1;
    s16 timer_1f2;
    EgRenderW12LinkNode *link_1f4;
    f32 fall_vel_1f8;
    f32 angle_diff_1fc;
    u8 entry_count_200;
    u8 reserved_201[0x03];
    f32 turn_thresh_204;
    f32 timer_208;
    u32 reserved_20c;
} EgRenderW12SpecialEntity;

typedef struct EgRenderW12StaticNode220 {
    EgRenderW12Vec4 pos;
    u8 reserved_010[0x100];
    EgRenderW12EntityData *data_ptr;
    u8 reserved_114[0xDC];
    u8 id_1f0;
    u8 reserved_1f1[0x2F];
} EgRenderW12StaticNode220;

typedef struct EgRenderW12StaticNode1B0 {
    EgRenderW12Vec4 pos;
    u8 reserved_010[0x100];
    EgRenderW12EntityData *data_ptr;
    u8 reserved_114[0x3C];
    u8 id_150;
    u8 reserved_151[0x5F];
} EgRenderW12StaticNode1B0;

typedef struct EgRenderW12TargetNode {
    EgRenderW12Vec4 pos;
    u8 reserved_010[0x131];
    u8 entity_type;
    u8 reserved_142[0x5E];
    u8 pad_1a0;
    u8 target_param_a_1a1;
    u8 target_param_b_1a2;
    u8 reserved_1a3[0x0E];
    u8 target_param_c_1b1;
    u8 target_param_d_1b2;
    u8 reserved_1b3[0x6D];
} EgRenderW12TargetNode;

typedef struct EgRenderW12EquipSlot {
    u8 reserved_000[0x110];
    EgRenderW12EntityData *data_ptr;
    u8 reserved_114[0x3C];
} EgRenderW12EquipSlot;

typedef struct EgRenderW12DispatchParam {
    s32 asset_index;
} EgRenderW12DispatchParam;

typedef struct EgRenderW12EmitterSlotPayload {
    EgRenderW12Entity *target_entity;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 base_angle;
    f32 jitter;
    s32 max_count;
    s32 cur_count;
    s32 param_20;
} EgRenderW12EmitterSlotPayload;

typedef union EgRenderW12TaskPayload {
    EgRenderW12EmitterSlotPayload emitter_slot;
    u8 raw[0x310];
} EgRenderW12TaskPayload;

typedef struct EgRenderW12Task {
    EgRenderW12TaskCallback callback;
    u32 state_04;
    s16 slot_id;
    s16 sub_slot_0a;
    s32 work_buf_index;
    void *param;
    s32 mode;
    EgRenderW12Entity *owner;
    s32 active_id;
    s32 state_20;
    s8 phase_flag;
    s8 action_done;
    u8 hit_flag;
    u8 pad_27;
    u8 reserved_28[0x04];
    s32 host_mode;
    EgRenderW12TaskPayload payload;
    u8 pad_340;
    u8 emitter_active_341;
    u8 reserved_342[0x0E];
} EgRenderW12Task;

typedef struct EgRenderW12ChannelSlot {
    s32 pad_00;
    u8 active_04;
    u8 mode_05;
    s16 task_id;
    void *entity;
    u8 reserved_0c[0x04];
} EgRenderW12ChannelSlot;

typedef struct EgRenderW12LayerEntry {
    u8 enabled;
    s8 scroll_step;
    s16 tex_id;
    u8 split_mode;
    u8 mode_param;
    u8 width_q;
    u8 height_q;
} EgRenderW12LayerEntry;

typedef struct EgRenderW12EnvState {
    u8 reserved_00[0x40];
    EgRenderW12LayerEntry layers[EGRENDER_W12_LAYER_COUNT];
} EgRenderW12EnvState;

typedef struct EgRenderW12SlotEntry {
    u8 active;
    u8 reserved_01[0x2F];
} EgRenderW12SlotEntry;

typedef struct EgRenderW12SlotPool {
    EgRenderW12Vec4 target_pos;
    EgRenderW12Vec4 dir_angles;
    f32 weight;
    s32 count;
    u8 reserved_28[0x08];
    EgRenderW12SlotEntry entries[EGRENDER_W12_AMBIENT_SLOT_COUNT];
} EgRenderW12SlotPool;

typedef struct EgRenderW12ScriptNode {
    u32 args[16];
    EgRenderW12NodeCallback callback;
} EgRenderW12ScriptNode;

typedef struct EgRenderW12ScriptSlot {
    u8 reserved_00[0x14];
    void *target_14;
    u8 reserved_18[0x08];
    u32 ints_20[16];
    f32 floats_60[16];
    EgRenderW12ScriptNode nodes[16];
} EgRenderW12ScriptSlot;

typedef struct EgRenderW12PlayerStatus {
    u8 reserved_00[0x03];
    u8 mode_03;
} EgRenderW12PlayerStatus;

STATIC_ASSERT(sizeof(EgRenderW12Vec3) == 0x0C, "EgRenderW12Vec3 size mismatch");
STATIC_ASSERT(sizeof(EgRenderW12Vec4) == 0x10, "EgRenderW12Vec4 size mismatch");
STATIC_ASSERT(sizeof(EgRenderW12DispatchParam) == 0x04, "EgRenderW12DispatchParam size mismatch");
STATIC_ASSERT(sizeof(EgRenderW12LayerEntry) == 0x08, "EgRenderW12LayerEntry size mismatch");
STATIC_ASSERT(sizeof(EgRenderW12EnvState) == 0x80, "EgRenderW12EnvState size mismatch");
STATIC_ASSERT(sizeof(EgRenderW12SlotEntry) == 0x30, "EgRenderW12SlotEntry size mismatch");
STATIC_ASSERT(sizeof(EgRenderW12SlotPool) == 0x210, "EgRenderW12SlotPool size mismatch");
STATIC_ASSERT(sizeof(EgRenderW12PlayerStatus) == 0x04, "EgRenderW12PlayerStatus size mismatch");

static inline u32 eg_render_w12_f32_to_u32(f32 val) {
    u32 bits;
    memcpy(&bits, &val, sizeof(bits));
    return bits;
}

static inline f32 eg_render_w12_u32_to_f32(u32 bits) {
    f32 val;
    memcpy(&val, &bits, sizeof(val));
    return val;
}

static inline EgRenderW12Vec3 *eg_render_w12_entity_pos_vec3(EgRenderW12Entity *entity) {
    return (EgRenderW12Vec3 *)(void *)&entity->pos;
}

static inline EgRenderW12Entity *eg_render_w12_ptr_to_entity(void *ptr) {
    return (EgRenderW12Entity *)ptr;
}

static inline EgRenderW12Vec3 *eg_render_w12_ptr_to_vec3(void *ptr) {
    return (EgRenderW12Vec3 *)ptr;
}

static inline EgRenderW12TargetNode *eg_render_w12_ptr_to_target_node(void *ptr) {
    return (EgRenderW12TargetNode *)ptr;
}

static inline const EgRenderW12ScriptSlot *eg_render_w12_ptr_to_script_slot(const void *ptr) {
    return (const EgRenderW12ScriptSlot *)ptr;
}

static inline void *eg_render_w12_entity_b_at(const u8 *base, s32 index) {
    return (void *)(uintptr_t)((uintptr_t)base + ((u32)index << 9));
}

static inline u8 eg_render_w12_entity_b_id(const u8 *base, s32 index) {
    return base[((u32)index << 9) + 0x1E0u];
}

extern EgRenderW12ChannelSlot g_eganim_w6_channel_slots[EGRENDER_W12_CHANNEL_SLOT_COUNT];
extern EgRenderW12Task g_egmenu_tasks[EGRENDER_W12_ENTITY_COUNT];
extern EgRenderW12Entity g_egmenu_task_entities[EGRENDER_W12_ENTITY_COUNT];
extern s32 g_egequip_default_state_id;
extern EgRenderW12EntityData *g_egmenu_asset_table_b[];
extern EgRenderW12EquipSlot g_egfield_equip_slots[EGRENDER_W12_EQUIP_SLOT_COUNT];
extern u8 g_egactor_w6_dispatch_lut[];
extern EgRenderW12SlotPool g_egrender_slot_pool;
extern EgRenderW12EnvState g_egequip_env_state;
extern u32 g_egrender_layer_handles[EGRENDER_W12_LAYER_COUNT];
extern s32 g_egequip_reward_table;
extern s32 g_egactor_slot_masks_a[40][16];
extern f32 g_egactor_slot_masks_b[40][16];
extern EgRenderW12StaticNode220 g_egfield_spawn_pos;
extern EgRenderW12StaticNode220 g_egboot_root_scene_node;
extern s32 g_egboot_entity_b_count;
extern u8 *g_egboot_entity_b_list;
extern EgRenderW12StaticNode220 g_egboot_static_nodes_220[EGRENDER_W12_STATIC_NODE_COUNT];
extern EgRenderW12StaticNode1B0 g_egboot_static_nodes_1b0[EGRENDER_W12_STATIC_NODE_COUNT];
extern s32 g_egboot_scene_dirty_flag;
extern s32 g_egboot_visibility_mode;
extern EgRenderW12PlayerStatus g_egfield_player_status;
extern u8 g_egequip_w7_player_hit_mode;
extern u8 g_egequip_global_action_mode;

extern s32 EgRender_DispatchEffectSlot(s32 mode, s32 param_a, s32 param_b, void *arg_a, void *arg_b);
extern void EgRender_UpdateEmitterSlot(EgRenderW12Entity *entity, EgRenderW12Task *task);
extern void EgRender_UpdateAmbientParticle(EgRenderW12SlotPool *pool);
extern void EgRender_EmitAmbientSlotPool(EgRenderW12SlotPool *pool);
extern void EgRender_UpdateAmbientSlotPool(EgRenderW12SlotPool *pool);
extern void EgAnim_EnqueueTexUpload(u32 handle, s16 tex_id, s16 x, s16 y, s16 width, s16 height);
extern void EgAnim_EnqueueWaveTexUpload(
    u32 handle,
    s16 tex_id,
    s16 x,
    s16 y,
    s16 width,
    s16 height,
    s16 split_mode,
    s16 mode_param,
    s16 total_height
);
extern s32 EgField_UpdateEntityAnimAlt(EgRenderW12Entity *entity, s32 anim_id, s32 step_param);
extern void EgRender_SpawnEffectParticles(
    EgRenderW12Entity *actor,
    const EgRenderW12Vec3 *pos,
    s32 count,
    s32 effect_idx,
    s32 mode_param,
    f32 scale,
    f32 param
);
extern s32 FlagTable_GetBit(s32 group_index, s32 bit_index);
extern void EgBoot_UpdateSceneNodeVisibility(void);
extern void EgEquip_ApplyDamageAndEffects(EgRenderW12Entity *actor, s32 damage, const EgRenderW12Vec3 *hit_pos);
extern void EgEquip_SpawnActorByTemplateId(s32 spawn_id, f32 pos_x, f32 pos_y, f32 pos_z, f32 angle);

void EgRender_TryDispatchChannelSlot(void);
void EgRender_SpawnEmitterTask(
    EgRenderW12Entity *source_entity,
    s32 param_a,
    s32 param_b,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    f32 base_angle,
    f32 jitter
);
s32 EgRender_DispatchEntityAssetSlot(
    s32 unused0,
    s32 attach_id,
    const EgRenderW12DispatchParam *param,
    EgRenderW12Entity *source_entity
);
void EgRender_TickAmbientSlotPool(void);
void EgRender_EnqueueEnvLayerDraws(void);
void EgRender_UpdateSpecialEntityState(EgRenderW12SpecialEntity *entity);
u8 *EgRender_ReadScriptOperand(const EgRenderW12ScriptSlot *slot, u8 *stream, u32 *out_value);
void *EgRender_ResolveTarget(u32 target_kind, u32 target_id, void *ctx);
s32 EgRender_NodeSetTargetBytes(EgRenderW12ScriptSlot *slot, EgRenderW12ScriptNode *node);
s32 EgRender_NodeSetVisibilityMode(void *unused_ctx, EgRenderW12ScriptNode *node);
s32 EgRender_NodeDestroyTargetActor(EgRenderW12ScriptSlot *slot, EgRenderW12ScriptNode *node);
s32 EgRender_NodeSpawnTemplateActor(void *unused_ctx, EgRenderW12ScriptNode *node);
s32 EgRender_NodeCheckPlayerCondition(void *unused_ctx, EgRenderW12ScriptNode *node);

#endif /* EG_RENDER_NODE_SLOT_TARGET_H */
