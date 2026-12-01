#ifndef EG_ACTOR_EFFECT_BURST_SPAWN_H
#define EG_ACTOR_EFFECT_BURST_SPAWN_H

#include "common.h"
#include <math.h>
#include <string.h>

#define EG_ACTOR_W8_TASK_COUNT 350
#define EG_ACTOR_W8_LOOKUP_COUNT 80
#define EG_ACTOR_W8_EQUIP_SLOT_COUNT 10
#define EG_ACTOR_W8_WORK_BUFFER_COUNT 128
#define EG_ACTOR_W8_WORK_BUFFER_SIZE 0x800u
#define EG_ACTOR_W8_RAND_INV_SCALE 0x1.0p-30f

typedef struct EgActorW8Entity EgActorW8Entity;
typedef struct EgActorW8Task EgActorW8Task;

typedef void (*EgActorW8TaskCallback)(EgActorW8Entity *entity, EgActorW8Task *task);
typedef void (*EgActorW8HitCallback)(void);

typedef struct EgActorW8Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgActorW8Vec4;

typedef struct EgActorW8EntityData {
    u8 header_byte;
    u8 reserved_01;
    s16 id;
    u8 reserved_04[0x20];
    u8 *bone_table;
} EgActorW8EntityData;

struct EgActorW8Entity {
    EgActorW8Vec4 pos;
    u8 reserved_010[0x10];
    EgActorW8Vec4 rot;
    EgActorW8Vec4 scale;
    u8 reserved_040[0xC0];
    EgActorW8Vec4 color;
    EgActorW8EntityData *data_ptr;
    u32 reserved_114;
    void *model_info;
    u8 reserved_11c[0x20];
    s16 slot_id;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142[0x04];
    u8 anim_frame;
    u8 reserved_147[0x69];
};

typedef struct EgActorW8SubSlot {
    u8 reserved_000[0x110];
    EgActorW8EntityData *data_ptr;
    u8 reserved_114[0x3C];
} EgActorW8SubSlot;

typedef struct EgActorW8ModelSpec {
    u8 reserved_00[0x6C];
    s32 active_id;
    u8 reserved_70[0x80];
} EgActorW8ModelSpec;

typedef struct EgActorW8EffectEntry {
    s16 reserved_00;
    s16 effect_id;
    u8 reserved_04[0x3C];
} EgActorW8EffectEntry;

typedef struct EgActorW8CameraState {
    u8 reserved_00[0x10];
    EgActorW8Vec4 offset;
} EgActorW8CameraState;

typedef struct EgActorW8PartySlotPair {
    u8 main_slot;
    u8 reserved_01[0x06];
    u8 alt_slot;
} EgActorW8PartySlotPair;

typedef struct EgActorW8PartyStatus {
    u32 flags;
    u8 reserved_04[0x30];
    s16 owner_slot_id;
    u8 reserved_36[0x46];
    EgActorW8PartySlotPair slots[2];
} EgActorW8PartyStatus;

typedef struct EgActorW8InvItem {
    u8 reserved_00[0x41];
    u8 param_41;
    u16 reserved_42;
    u16 param_44;
    u8 reserved_46[0x02];
} EgActorW8InvItem;

typedef struct EgActorW8HitEntry {
    u8 reserved_00[0x03];
    u8 flags_03;
    u8 reserved_04[0x31];
    u8 sub_flag_35;
    u8 reserved_36[0x0A];
} EgActorW8HitEntry;

typedef struct EgActorW8SubParam {
    u8 reserved_00[0x03];
    u8 flags_03;
    u8 reserved_04[0x0A];
    u16 hit_param_0e;
    u8 reserved_10[0x05];
    u8 hit_param_15;
    u16 hit_param_16;
} EgActorW8SubParam;

typedef struct EgActorW8WorkBuffer {
    u8 data[0x7FF];
    u8 terminator;
} EgActorW8WorkBuffer;

typedef struct EgActorW8BurstParam {
    f32 alpha_inc;
    f32 alpha_dec;
    s32 phase1_frames;
    s32 phase2_frames;
    s32 phase3_frames;
    f32 scale_start;
    f32 scale_mid;
    f32 scale_end;
    u32 reserved_20;
    s32 bob_end_frame;
    u32 reserved_28;
    f32 bob_accel_y;
    u32 reserved_30;
    s32 anim_step_frames;
    s32 anim_loop_flag;
    u8 reserved_3c[0x08];
    s32 rot_mode;
    s32 hit_enable_flag;
} EgActorW8BurstParam;

typedef struct EgActorW8BurstPayload {
    u8 reserved_00[0x10];
    EgActorW8Vec4 dir_angles;
    u8 reserved_20[0x10];
    s32 frame_counter;
    f32 hit_radius;
    f32 speed;
    f32 bob_vel_y;
    EgActorW8HitEntry *hit_entry;
} EgActorW8BurstPayload;

typedef struct EgActorW8ScatterParam {
    u32 reserved_00;
    f32 range_a_max;
    f32 range_a_min;
    f32 range_b_max;
    f32 range_b_min;
    u8 reserved_14[0x08];
    f32 scale_start;
    f32 scale_mid;
    f32 scale_end;
    s32 phase1_frames;
    s32 phase2_frames;
    s32 phase3_frames;
    f32 alpha_inc;
    f32 alpha_dec;
    s32 anim_loop_flag;
    u8 reserved_40[0x0C];
    f32 yaw_step;
    u32 reserved_50;
    s32 lock_mode;
    u32 reserved_58;
    s32 locked_flag;
} EgActorW8ScatterParam;

typedef struct EgActorW8ScatterPayload {
    u32 reserved_00;
    EgActorW8EntityData *owner_data_ptr;
    s32 part_id;
    u8 reserved_0c[0x14];
    s32 frame_counter;
    u32 reserved_24;
    f32 rand_a;
    f32 rand_b;
    f32 rand_c;
    u8 reserved_34[0x0C];
    EgActorW8Vec4 base_pos;
    f32 yaw;
    u8 reserved_54[0x08];
    s32 anim_step_frames;
    EgActorW8Vec4 anchor_pos;
} EgActorW8ScatterPayload;

typedef struct EgActorW8LinearTrailParam {
    u8 reserved_00[0x1C];
    f32 decel;
    f32 gravity_y;
    u8 reserved_24[0x14];
    s32 phase1_frames;
    f32 scale_mid;
    s32 phase2_frames;
    f32 scale_end;
    s32 phase3_frames;
    f32 alpha_inc;
    f32 alpha_dec;
    s32 anim_step_frames;
    u32 reserved_58;
    s32 anim_loop_flag;
} EgActorW8LinearTrailParam;

typedef struct EgActorW8LinearTrailPayload {
    u8 reserved_00[0x20];
    s32 frame_counter;
    u8 reserved_24[0x10];
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
} EgActorW8LinearTrailPayload;

typedef struct EgActorW8EffectParam {
    s32 phase1_frames;
    f32 scale_mid;
    s32 phase2_frames;
    f32 scale_end;
    s32 phase3_frames;
    f32 alpha_inc;
    f32 alpha_dec;
    s32 anim_step_frames;
    s32 lock_mode;
    s32 rot_mode;
} EgActorW8EffectParam;

typedef struct EgActorW8EffectPayload {
    u32 reserved_00;
    s32 part_id;
    u8 reserved_08[0x18];
    s32 frame_counter;
    EgActorW8EntityData *owner_data_ptr;
    u8 reserved_28[0x08];
    EgActorW8Vec4 base_pos;
    EgActorW8Vec4 target_pos;
} EgActorW8EffectPayload;

typedef union EgActorW8TaskPayload {
    EgActorW8BurstPayload burst;
    EgActorW8ScatterPayload scatter;
    EgActorW8LinearTrailPayload linear_trail;
    EgActorW8EffectPayload effect;
    u8 raw[0x310];
} EgActorW8TaskPayload;

struct EgActorW8Task {
    EgActorW8TaskCallback callback;
    s32 reserved_04;
    s16 slot_id;
    s16 sub_index;
    s32 aux_state;
    void *param;
    s32 aux_mode;
    EgActorW8Entity *parent_entity;
    s32 active_id;
    s32 alloc_tag;
    s8 active;
    u8 reserved_25;
    u8 sub_byte_26;
    u8 locked;
    EgActorW8SubParam *sub_param;
    s32 reserved_2c;
    EgActorW8TaskPayload payload;
    u8 reserved_340;
    u8 flag_cleared;
    u8 reserved_342[0x0E];
};

extern s32 g_egequip_default_state_id;
extern EgActorW8Vec4 g_egmenu_fx_default_scale;
extern EgActorW8Vec4 g_egactor_w7_default_rot_vec;
extern EgActorW8Vec4 g_egmenu_fx_zero_vec;
extern EgActorW8Vec4 g_egmenu_fx_target_pos;
extern EgActorW8WorkBuffer g_egmenu_work_buffers[EG_ACTOR_W8_WORK_BUFFER_COUNT];
extern EgActorW8CameraState *g_egmenu_state_counter;
extern u8 *g_egcore_draw_slice_cursor;
extern EgActorW8EffectEntry *g_egscript_render_slot_pool;
extern s8 g_egactor_lookup_table_b[EG_ACTOR_W8_LOOKUP_COUNT];
extern EgActorW8Entity g_egmenu_task_entities[EG_ACTOR_W8_TASK_COUNT];
extern EgActorW8Task g_egmenu_tasks[EG_ACTOR_W8_TASK_COUNT];
extern EgActorW8Entity g_egfield_spawn_pos;
extern EgActorW8SubSlot g_egfield_equip_slots[EG_ACTOR_W8_EQUIP_SLOT_COUNT];
extern EgActorW8ModelSpec g_egcore_model_specs[];
extern EgActorW8PartyStatus g_egcore_party_status;
extern EgActorW8InvItem *g_egscript_inventory_blocks[];
extern EgActorW8TaskCallback g_egmenu_fx_burst_callback;
extern EgActorW8TaskCallback g_egactor_w8_callback_2ebddc;
extern f32 g_egactor_w8_deg_to_rad;

extern s32 rand(void);
extern f32 sinf(f32 x);
extern f32 CRT__cosf(f32 x);
extern void Entity_ResetSlot(u32 slot_index);
extern void EgMenu_ResetRenderSlot(u32 slot_index);
extern void EgField_HandleGuardHit(void);
extern void EgEquip_HandleAttackHitReaction(void);
extern void EgCore_EvalEntityPartTransformA(const EgActorW8Entity *entity, const EgActorW8EntityData *data_ptr, s32 part_id, EgActorW8Vec4 *out_pos, EgActorW8Vec4 *out_rot);
extern void EgCore_UpdateModelMatrixAndQuad(EgActorW8Entity *entity);
extern u32 EgBoot_SelectNodeMaterialFrame(EgActorW8Entity *entity, u32 anim_frame);
extern void EgCore_InitEntitySlot(EgActorW8Entity *entity, EgActorW8EffectEntry *entry, s32 mode, EgActorW8Vec4 *pos, EgActorW8Vec4 *rot, EgActorW8Vec4 *scale);
extern EgActorW8HitEntry *EgActor_AllocDrawPacket(EgActorW8Entity *entity, u32 param_1, u16 param_2, u16 param_3, EgActorW8Vec4 *pos_a, EgActorW8Vec4 *pos_b, EgActorW8HitCallback hit_cb, f32 radius);

static inline EgActorW8Vec4 eg_actor_w8_vec4_scale_xyz(EgActorW8Vec4 v, f32 s) {
    EgActorW8Vec4 out;
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
    out.w = v.w;
    return out;
}

static inline EgActorW8Vec4 eg_actor_w8_vec4_add_xyz(EgActorW8Vec4 a, EgActorW8Vec4 b) {
    EgActorW8Vec4 out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

static inline EgActorW8Vec4 eg_actor_w8_vec4_sub_xyz(EgActorW8Vec4 a, EgActorW8Vec4 b) {
    EgActorW8Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline void eg_actor_w8_clear_vec4(EgActorW8Vec4 *dst) {
    memset(dst, 0, sizeof(*dst));
}

static inline EgActorW8BurstParam *eg_actor_w8_task_burst_param(EgActorW8Task *task) {
    return (EgActorW8BurstParam *)task->param;
}

static inline EgActorW8ScatterParam *eg_actor_w8_task_scatter_param(EgActorW8Task *task) {
    return (EgActorW8ScatterParam *)task->param;
}

static inline EgActorW8LinearTrailParam *eg_actor_w8_task_linear_trail_param(EgActorW8Task *task) {
    return (EgActorW8LinearTrailParam *)task->param;
}

static inline EgActorW8EffectParam *eg_actor_w8_task_effect_param(EgActorW8Task *task) {
    return (EgActorW8EffectParam *)task->param;
}

static inline s32 eg_actor_w8_cursor_within_work_buf(const u8 *cursor, s32 work_idx) {
    uintptr_t diff = (uintptr_t)cursor - (uintptr_t)&g_egmenu_work_buffers[work_idx];
    return diff < (uintptr_t)EG_ACTOR_W8_WORK_BUFFER_SIZE;
}

void EgActor_UpdateBurstEffect(EgActorW8Entity *entity, EgActorW8Task *task);
s32 EgActor_SpawnScatterEffect(s32 effect_id, s32 part_id, EgActorW8ScatterParam *param, EgActorW8Entity *entity);
void EgActor_UpdateOrbitingBurstEffect(EgActorW8Entity *entity, EgActorW8Task *task);
void EgActor_UpdateLinearTrailEffect(EgActorW8Entity *entity, EgActorW8Task *task);
void EgActor_UpdateAttachedOrbitEffect(EgActorW8Entity *entity, EgActorW8Task *task);
s32 EgActor_SpawnEntityEffectTask(s32 effect_id, s32 part_id, EgActorW8EffectParam *param, EgActorW8Entity *entity);

#endif /* EG_ACTOR_EFFECT_BURST_SPAWN_H */
