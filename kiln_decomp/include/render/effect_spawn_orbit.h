#ifndef EG_RENDER_EFFECT_SPAWN_ORBIT_H
#define EG_RENDER_EFFECT_SPAWN_ORBIT_H

#include "common.h"
#include <stdint.h>
#include <string.h>

#define EGRENDER_W10_ENTITY_COUNT 350
#define EGRENDER_W10_RENDER_SLOT_COUNT 80
#define EGRENDER_W10_WORK_BUFFER_COUNT 128
#define EGRENDER_W10_EQUIP_SLOT_COUNT 10
#define EGRENDER_W10_STATIC_NODE_COUNT 32
#define EGRENDER_W10_AMBIENT_SLOT_COUNT 10

struct EgRenderW10Entity;
struct EgRenderW10Task;

typedef void (*EgRenderW10TaskCallback)(struct EgRenderW10Entity *entity, struct EgRenderW10Task *task);
typedef void (*EgRenderW10HitCallback)(void);

typedef struct EgRenderW10Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgRenderW10Vec4;

typedef struct EgRenderW10ModelInfo {
    u8 *bone_table;
    u8 kind_byte;
    u8 reserved_05[0x03];
} EgRenderW10ModelInfo;

typedef struct EgRenderW10StaticSub24 {
    u8 reserved_000[0x134];
    u8 skip_hit_flash_134;
    u8 reserved_135[0x03];
} EgRenderW10StaticSub24;

typedef struct EgRenderW10EntityData {
    u8 header_byte;
    u8 flags_01;
    s16 id_02;
    u8 reserved_04[0x20];
    EgRenderW10StaticSub24 *sub_24;
} EgRenderW10EntityData;

typedef struct EgRenderW10Entity {
    EgRenderW10Vec4 pos;
    u8 reserved_010[0x10];
    EgRenderW10Vec4 rot;
    EgRenderW10Vec4 scale;
    u8 reserved_040[0xC0];
    EgRenderW10Vec4 color;
    EgRenderW10EntityData *data_ptr;
    u32 reserved_114;
    EgRenderW10ModelInfo *model_info;
    u8 reserved_11c[0x20];
    s16 record_index;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142[0x04];
    u8 anim_frame;
    u8 reserved_147[0x19];
    EgRenderW10Vec4 pos_160;
    u8 reserved_170[0x40];
} EgRenderW10Entity;

typedef struct EgRenderW10StaticNode {
    EgRenderW10Vec4 pos;
    u8 reserved_010[0x100];
    EgRenderW10EntityData *data_ptr;
    u8 reserved_114[0x28];
    s16 record_index;
    u8 reserved_13e[0xE2];
} EgRenderW10StaticNode;

typedef struct EgRenderW10EquipSlot {
    u8 reserved_000[0x110];
    EgRenderW10EntityData *data_ptr;
    u8 reserved_114[0x3C];
} EgRenderW10EquipSlot;

typedef struct EgRenderW10RenderSlot {
    u8 reserved_00;
    u8 flags_01;
    s16 slot_id;
    u8 reserved_04[0x3C];
} EgRenderW10RenderSlot;

typedef struct EgRenderW10WorkBuffer {
    u8 data[0x7FF];
    u8 in_use;
} EgRenderW10WorkBuffer;

typedef struct EgRenderW10ModelSpec {
    u8 reserved_00[0x08];
    u8 header_byte_08;
    u8 reserved_09[0x63];
    s32 active_id;
    u8 reserved_70[0x80];
} EgRenderW10ModelSpec;

typedef struct EgRenderW10HitEntry {
    u8 reserved_00[0x03];
    u8 flags_03;
    u8 reserved_04[0x3C];
} EgRenderW10HitEntry;

typedef struct EgRenderW10PhaseParam {
    u8 trigger_flag;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    s32 dur;
    f32 scale_start;
    f32 scale_end;
    f32 alpha_start;
    f32 alpha_step;
    u8 reserved_18[0x08];
} EgRenderW10PhaseParam;

typedef struct EgRenderW10EffectParam {
    u8 reserved_00[0x02];
    u8 flags_02;
    u8 target_id_03;
    u8 render_slot_id;
    u8 rot_mode_byte;
    u8 follow_flag_06;
    u8 anim_step_byte;
    EgRenderW10PhaseParam phases[3];
    f32 param_68;
    f32 param_6c;
    f32 param_70;
    f32 param_74;
    f32 param_78;
    u8 reserved_7c[0x4C];
    u8 hit_trigger_mask;
    u8 hit_flag_byte;
    u16 hit_radius;
    u16 hit_param_cc;
    u8 hit_param_ce;
    u8 reserved_cf[0x21];
} EgRenderW10EffectParam;

typedef struct EgRenderW10OrbitPayload {
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    u32 frame_counter;
    EgRenderW10Vec4 owner_pos;
    EgRenderW10Vec4 hit_pos;
    EgRenderW10EntityData *data_ptr;
    u32 part_id;
    u32 reserved_38;
    f32 radius;
    f32 y_offset;
    f32 angle_deg;
    u32 reserved_48;
    u32 reserved_4c;
    EgRenderW10Vec4 center_pos;
    s16 owner_id_60;
    u16 reserved_62;
    u32 hit_param_a;
    u32 hit_param_b;
    EgRenderW10HitEntry *hit_handle;
} EgRenderW10OrbitPayload;

typedef struct EgRenderW10ArcingPayload {
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    u32 frame_counter;
    EgRenderW10Vec4 owner_pos;
    EgRenderW10EntityData *data_ptr;
    u32 part_id;
    u8 reserved_28;
    u8 arc_flag_29;
    u8 reserved_2a[0x0A];
    f32 spread_dist;
    f32 y_offset;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    s16 owner_id_48;
    u16 reserved_4a;
    u32 reserved_4c;
    f32 angle_50;
    u32 hit_param_a;
    u32 hit_param_b;
    EgRenderW10HitEntry *hit_handle;
    EgRenderW10Vec4 angles;
} EgRenderW10ArcingPayload;

typedef struct EgRenderW10AttachedHitPayload {
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    u32 frame_counter;
    EgRenderW10Vec4 owner_pos;
    EgRenderW10Vec4 hit_pos;
    EgRenderW10EntityData *data_ptr;
    u32 part_id;
    u32 reserved_38;
    u32 hit_param_a;
    u32 hit_param_b;
    u32 reserved_44;
    s16 owner_id_48;
    u16 reserved_4a;
    EgRenderW10HitEntry *hit_handle;
} EgRenderW10AttachedHitPayload;

typedef union EgRenderW10TaskPayload {
    EgRenderW10OrbitPayload orbit;
    EgRenderW10ArcingPayload arcing;
    EgRenderW10AttachedHitPayload attached_hit;
    u8 raw[0x310];
} EgRenderW10TaskPayload;

typedef struct EgRenderW10Task {
    EgRenderW10TaskCallback callback;
    u8 reserved_04[0x04];
    s16 slot_id;
    s16 sub_slot_0a;
    s32 work_buf_index;
    EgRenderW10EffectParam *param;
    s32 mode;
    EgRenderW10Entity *owner;
    s32 active_id;
    s32 state_20;
    s8 phase_flag;
    s8 action_done;
    u8 hit_flag;
    u8 reset_flag_27;
    u8 reserved_28[0x04];
    s32 host_mode;
    EgRenderW10TaskPayload payload;
    u8 chained_active_340;
    u8 reset_pending_341;
    u8 reserved_342[0x0E];
} EgRenderW10Task;

typedef struct EgRenderW10SlotEntry {
    u8 active;
    u8 kind;
    u8 sub_mode;
    s8 dir_sign;
    u16 reserved_04;
    u16 timer_06;
    f32 rot_speed;
    u32 alpha_0c;
    EgRenderW10Vec4 pos;
    EgRenderW10Vec4 rot;
} EgRenderW10SlotEntry;

typedef struct EgRenderW10SlotPool {
    EgRenderW10Vec4 target_pos;
    EgRenderW10Vec4 dir_angles;
    f32 weight;
    s32 count;
    u8 reserved_28[0x08];
    EgRenderW10SlotEntry entries[EGRENDER_W10_AMBIENT_SLOT_COUNT];
} EgRenderW10SlotPool;

typedef struct EgRenderW10EnvMatrices {
    u8 reserved_00[0xC0];
    f32 pos_x_c0;
    f32 pos_y_c4;
    f32 pos_z_c8;
    u8 reserved_cc[0x08];
    f32 yaw_d4;
} EgRenderW10EnvMatrices;

STATIC_ASSERT(sizeof(EgRenderW10Vec4) == 0x10, "EgRenderW10Vec4 size mismatch");
STATIC_ASSERT(sizeof(EgRenderW10RenderSlot) == 0x40, "EgRenderW10RenderSlot size mismatch");
STATIC_ASSERT(sizeof(EgRenderW10WorkBuffer) == 0x800, "EgRenderW10WorkBuffer size mismatch");
STATIC_ASSERT(sizeof(EgRenderW10ModelSpec) == 0xF0, "EgRenderW10ModelSpec size mismatch");
STATIC_ASSERT(sizeof(EgRenderW10EffectParam) == 0xF0, "EgRenderW10EffectParam size mismatch");
STATIC_ASSERT(sizeof(EgRenderW10SlotEntry) == 0x30, "EgRenderW10SlotEntry size mismatch");
STATIC_ASSERT(sizeof(EgRenderW10SlotPool) == 0x210, "EgRenderW10SlotPool size mismatch");

static inline f32 eg_render_w10_bits_to_f32(u32 bits) {
    f32 out;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline EgRenderW10Vec4 eg_render_w10_vec4_sub_xyz_zero_w(
    EgRenderW10Vec4 a,
    EgRenderW10Vec4 b
) {
    EgRenderW10Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = 0.0f;
    return out;
}

static inline EgRenderW10Vec4 eg_render_w10_vec4_add_xyz(
    EgRenderW10Vec4 a,
    EgRenderW10Vec4 b
) {
    EgRenderW10Vec4 out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

static inline EgRenderW10Vec4 eg_render_w10_vec4_sq_xyz(EgRenderW10Vec4 v) {
    EgRenderW10Vec4 out;
    out.x = v.x * v.x;
    out.y = v.y * v.y;
    out.z = v.z * v.z;
    out.w = v.w;
    return out;
}

static inline u8 *eg_render_w10_bone_ptr(const EgRenderW10Entity *entity, u32 part_id) {
    return entity->model_info->bone_table + (part_id * 0xC0u);
}

static inline s32 eg_render_w10_work_buf_in_bounds(
    const void *cursor,
    const EgRenderW10WorkBuffer *buf
) {
    uintptr_t base = (uintptr_t)(const void *)buf;
    uintptr_t cur = (uintptr_t)cursor;
    return (cur - base) < 0x800u;
}

extern EgRenderW10Entity g_egmenu_task_entities[EGRENDER_W10_ENTITY_COUNT];
extern EgRenderW10Task g_egmenu_tasks[EGRENDER_W10_ENTITY_COUNT];
extern EgRenderW10Entity g_egfield_spawn_pos;
extern EgRenderW10EquipSlot g_egfield_equip_slots[EGRENDER_W10_EQUIP_SLOT_COUNT];
extern s8 g_egactor_lookup_table_b[EGRENDER_W10_RENDER_SLOT_COUNT];
extern EgRenderW10RenderSlot *g_egscript_render_slot_pool;
extern EgRenderW10WorkBuffer g_egmenu_work_buffers[EGRENDER_W10_WORK_BUFFER_COUNT];
extern EgRenderW10ModelSpec g_egcore_model_specs[];
extern EgRenderW10StaticNode g_egboot_static_nodes_220[EGRENDER_W10_STATIC_NODE_COUNT];
extern EgRenderW10EnvMatrices g_egfield_env_matrices;
extern EgRenderW10Vec4 g_egmenu_fx_zero_vec;
extern EgRenderW10Vec4 g_egrender_w7_default_scale_vec;

extern void *g_egcore_draw_slice_cursor;
extern s32 g_egequip_default_state_id;

extern f32 g_egrender_w10_pi_a;
extern f32 g_egrender_w10_two_pi_a;
extern f32 g_egrender_w10_pi_b;
extern f32 g_egrender_w10_pi_c;
extern f32 g_egrender_w10_two_pi_b;
extern f32 g_egrender_w10_two_pi_c;
extern f32 g_egrender_w10_deg_to_rad;
extern f32 g_egrender_w10_ambient_fall_speed;
extern f32 g_egrender_w10_ambient_turn_step_a;
extern f32 g_egrender_w10_ambient_chase_dist;
extern f32 g_egrender_w10_ambient_pitch_step;
extern f32 g_egrender_w10_ambient_turn_step_b;

extern s32 rand(void);
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern f32 atan2f(f32 y, f32 x);
extern f32 sqrtf(f32 x);
extern f64 sqrt(f64 x);
extern f32 EgUtil_WrapAngle(f32 angle);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern void Entity_ResetSlot(u32 slot_index);
extern void EgCore_UpdateModelMatrixAndQuad(EgRenderW10Entity *model_unit);
extern void EgEquip_SetEntityRecordFlags(EgRenderW10StaticNode *entity, u8 primary_flag, u8 secondary_flag);
extern void EgCore_InitEntitySlot(
    EgRenderW10Entity *slot,
    EgRenderW10RenderSlot *entry,
    s32 mode,
    EgRenderW10Vec4 *pos,
    EgRenderW10Vec4 *rot,
    EgRenderW10Vec4 *scale
);
extern void EgField_ComputeBoneWorldTransform(
    EgRenderW10Entity *entity,
    u8 *bone_ptr,
    EgRenderW10Vec4 *out_pos,
    EgRenderW10Vec4 *out_rot
);
extern void EgCore_EvalEntityPartTransformA(
    const EgRenderW10Entity *entity,
    const EgRenderW10EntityData *data_ptr,
    s32 part_id,
    EgRenderW10Vec4 *out_pos,
    EgRenderW10Vec4 *out_rot
);
extern void EgField_HandleGuardHit(void);
extern void EgEquip_HandleAttackHitReaction(void);
extern void EgRender_UpdateOrbitEffect(EgRenderW10Entity *entity, EgRenderW10Task *task);
extern void EgRender_UpdateArcingScatterEffect(EgRenderW10Entity *entity, EgRenderW10Task *task);
extern EgRenderW10HitEntry *EgActor_AllocDrawPacket(
    EgRenderW10Entity *entity,
    u32 param_1,
    u16 param_2,
    u16 param_3,
    EgRenderW10Vec4 *pos_a,
    EgRenderW10Vec4 *pos_b,
    EgRenderW10HitCallback hit_cb,
    f32 radius
);

s32 EgRender_SpawnOrbitEffect(
    s32 unused0,
    s32 attach_id,
    EgRenderW10EffectParam *param,
    EgRenderW10Entity *source_entity
);
s32 EgRender_SpawnArcingScatterEffect(
    s32 unused0,
    s32 attach_id,
    EgRenderW10EffectParam *param,
    EgRenderW10Entity *source_entity
);
void EgRender_UpdateAttachedHitEffect(EgRenderW10Entity *entity, EgRenderW10Task *task);
void EgRender_UpdateAmbientSlotPool(EgRenderW10SlotPool *pool);

#endif /* EG_RENDER_EFFECT_SPAWN_ORBIT_H */
