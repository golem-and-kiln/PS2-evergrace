#ifndef EG_RENDER_EFFECT_SPAWN_DAMPED_H
#define EG_RENDER_EFFECT_SPAWN_DAMPED_H

#include "common.h"
#include <stdint.h>
#include <string.h>

#define EGRENDER_W9_ENTITY_COUNT 350
#define EGRENDER_W9_RENDER_SLOT_COUNT 80
#define EGRENDER_W9_WORK_BUFFER_COUNT 128
#define EGRENDER_W9_EQUIP_SLOT_COUNT 10

typedef void (*EgRenderW9TaskCallback)(void);
typedef void (*EgRenderW9HitCallback)(void);

typedef struct EgRenderW9Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgRenderW9Vec4;

typedef struct EgRenderW9ModelInfo {
    u8 *bone_table;
    u8 kind_byte;
    u8 reserved_05[0x03];
} EgRenderW9ModelInfo;

typedef struct EgRenderW9EntityData {
    u8 header_byte;
    u8 flags_01;
    s16 id_02;
} EgRenderW9EntityData;

typedef struct EgRenderW9Entity {
    EgRenderW9Vec4 pos;
    u8 reserved_010[0x10];
    EgRenderW9Vec4 rot;
    EgRenderW9Vec4 scale;
    u8 reserved_040[0xC0];
    EgRenderW9Vec4 color;
    EgRenderW9EntityData *data_ptr;
    u32 reserved_114;
    EgRenderW9ModelInfo *model_info;
    u8 reserved_11c[0x20];
    s16 record_index;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142[0x04];
    u8 anim_frame;
    u8 reserved_147[0x19];
    EgRenderW9Vec4 pos_160;
    u8 reserved_170[0x40];
} EgRenderW9Entity;

typedef struct EgRenderW9EquipSlot {
    u8 reserved_000[0x110];
    EgRenderW9EntityData *data_ptr;
    u8 reserved_114[0x3C];
} EgRenderW9EquipSlot;

typedef struct EgRenderW9RenderSlot {
    u8 reserved_00;
    u8 flags_01;
    s16 slot_id;
    u8 reserved_04[0x3C];
} EgRenderW9RenderSlot;

typedef struct EgRenderW9WorkBuffer {
    u8 data[0x7FF];
    u8 in_use;
} EgRenderW9WorkBuffer;

typedef struct EgRenderW9ModelSpec {
    u8 reserved_00[0x08];
    u8 header_byte_08;
    u8 reserved_09[0x63];
    s32 active_id;
    u8 reserved_70[0x80];
} EgRenderW9ModelSpec;

typedef struct EgRenderW9HitEntry {
    u8 reserved_00[0x03];
    u8 flags_03;
    u8 reserved_04[0x3C];
} EgRenderW9HitEntry;

typedef struct EgRenderW9PhaseParam {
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
} EgRenderW9PhaseParam;

typedef struct EgRenderW9EffectParam {
    u8 reserved_00[0x02];
    u8 flags_02;
    u8 target_id_03;
    u8 render_slot_id;
    u8 rot_mode_byte;
    u8 follow_flag_06;
    u8 anim_step_byte;
    EgRenderW9PhaseParam phases[3];
    f32 jitter_68;
    f32 step_6c;
    f32 param_70;
    f32 vel_xz_range;
    f32 vel_y_range_or_step_angle;
    f32 offset_xz_max;
    f32 offset_xz_min;
    f32 offset_y_max;
    f32 offset_y_min;
    u8 reserved_8c[0x3C];
    u8 hit_trigger_mask;
    u8 hit_flag_byte;
    u16 hit_radius;
    u16 hit_param_cc;
    u8 hit_param_ce;
    u8 reserved_cf[0x21];
} EgRenderW9EffectParam;

typedef struct EgRenderW9DampedPayload {
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    u32 frame_counter;
    EgRenderW9Vec4 owner_pos;
    EgRenderW9Vec4 hit_pos;
    EgRenderW9EntityData *data_ptr;
    u32 part_id;
    u32 reserved_38;
    f32 offset_x;
    f32 offset_z;
    f32 offset_y;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    s16 owner_id_54;
    u16 reserved_56;
    u32 hit_param_a;
    u32 hit_param_b;
    EgRenderW9HitEntry *hit_handle;
} EgRenderW9DampedPayload;

typedef struct EgRenderW9OrbitPayload {
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    u32 frame_counter;
    EgRenderW9Vec4 owner_pos;
    EgRenderW9Vec4 hit_pos;
    EgRenderW9EntityData *data_ptr;
    u32 part_id;
    u32 reserved_38;
    f32 radius;
    f32 y_offset;
    f32 angle_deg;
    u32 reserved_48;
    u32 reserved_4c;
    EgRenderW9Vec4 center_pos;
    s16 owner_id_60;
    u16 reserved_62;
    u32 hit_param_a;
    u32 hit_param_b;
    EgRenderW9HitEntry *hit_handle;
} EgRenderW9OrbitPayload;

typedef struct EgRenderW9EmitterPayload {
    u32 phase1_end;
    u32 phase2_end;
    u32 phase3_end;
    u32 frame_counter;
    EgRenderW9Vec4 owner_pos;
    EgRenderW9Vec4 hit_pos;
    EgRenderW9EntityData *data_ptr;
    u32 part_id;
    u32 reserved_38;
    s16 owner_id_3c;
    u16 reserved_3e;
    u32 hit_param_a;
    u32 hit_param_b;
    EgRenderW9HitEntry *hit_handle;
} EgRenderW9EmitterPayload;

typedef union EgRenderW9TaskPayload {
    EgRenderW9DampedPayload damped;
    EgRenderW9OrbitPayload orbit;
    EgRenderW9EmitterPayload emitter;
    u8 raw[0x310];
} EgRenderW9TaskPayload;

typedef struct EgRenderW9Task {
    EgRenderW9TaskCallback callback;
    u8 reserved_04[0x04];
    s16 slot_id;
    s16 sub_slot_0a;
    s32 work_buf_index;
    EgRenderW9EffectParam *param;
    s32 mode;
    EgRenderW9Entity *owner;
    s32 active_id;
    s32 state_20;
    s8 phase_flag;
    s8 action_done;
    u8 hit_flag;
    u8 reset_flag_27;
    u8 reserved_28[0x04];
    s32 host_mode;
    EgRenderW9TaskPayload payload;
    u8 chained_active_340;
    u8 reset_pending_341;
    u8 reserved_342[0x0E];
} EgRenderW9Task;

STATIC_ASSERT(sizeof(EgRenderW9Vec4) == 0x10, "EgRenderW9Vec4 size mismatch");
STATIC_ASSERT(sizeof(EgRenderW9RenderSlot) == 0x40, "EgRenderW9RenderSlot size mismatch");
STATIC_ASSERT(sizeof(EgRenderW9WorkBuffer) == 0x800, "EgRenderW9WorkBuffer size mismatch");
STATIC_ASSERT(sizeof(EgRenderW9ModelSpec) == 0xF0, "EgRenderW9ModelSpec size mismatch");
STATIC_ASSERT(sizeof(EgRenderW9EffectParam) == 0xF0, "EgRenderW9EffectParam size mismatch");

static inline f32 eg_render_w9_bits_to_f32(u32 bits) {
    f32 out;
    memcpy(&out, &bits, sizeof(out));
    return out;
}

static inline EgRenderW9Vec4 eg_render_w9_vec4_sub_xyz_zero_w(EgRenderW9Vec4 a, EgRenderW9Vec4 b) {
    EgRenderW9Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = 0.0f;
    return out;
}

static inline EgRenderW9Vec4 eg_render_w9_vec4_add_xyz(EgRenderW9Vec4 a, EgRenderW9Vec4 b) {
    EgRenderW9Vec4 out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

static inline EgRenderW9Vec4 eg_render_w9_vec4_scale_xyz(EgRenderW9Vec4 v, f32 s) {
    EgRenderW9Vec4 out;
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
    out.w = v.w;
    return out;
}

static inline u8 *eg_render_w9_bone_ptr(const EgRenderW9Entity *entity, u32 part_id) {
    return entity->model_info->bone_table + (part_id * 0xC0u);
}

static inline s32 eg_render_w9_work_buf_in_bounds(const void *cursor, const EgRenderW9WorkBuffer *buf) {
    uintptr_t base = (uintptr_t)(const void *)buf;
    uintptr_t cur = (uintptr_t)cursor;
    return (cur - base) < 0x800u;
}

extern EgRenderW9Entity g_egmenu_task_entities[EGRENDER_W9_ENTITY_COUNT];
extern EgRenderW9Task g_egmenu_tasks[EGRENDER_W9_ENTITY_COUNT];
extern EgRenderW9Entity g_egfield_spawn_pos;
extern EgRenderW9EquipSlot g_egfield_equip_slots[EGRENDER_W9_EQUIP_SLOT_COUNT];
extern s8 g_egactor_lookup_table_b[EGRENDER_W9_RENDER_SLOT_COUNT];
extern EgRenderW9RenderSlot *g_egscript_render_slot_pool;
extern EgRenderW9WorkBuffer g_egmenu_work_buffers[EGRENDER_W9_WORK_BUFFER_COUNT];
extern EgRenderW9ModelSpec g_egcore_model_specs[];
extern EgRenderW9Vec4 g_egmenu_fx_zero_vec;
extern EgRenderW9Vec4 g_egrender_w7_default_scale_vec;

extern void *g_egcore_draw_slice_cursor;
extern s32 g_egequip_default_state_id;

extern f32 g_egrender_w9_pi_a;
extern f32 g_egrender_w9_two_pi_a;
extern f32 g_egrender_w9_pi_b;
extern f32 g_egrender_w9_pi_c;
extern f32 g_egrender_w9_two_pi_b;
extern f32 g_egrender_w9_two_pi_c;
extern f32 g_egrender_w9_deg_to_rad;

extern s32 rand(void);
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern void Entity_ResetSlot(u32 slot_index);
extern void EgCore_UpdateModelMatrixAndQuad(EgRenderW9Entity *model_unit);
extern void EgCore_InitEntitySlot(
    EgRenderW9Entity *slot,
    EgRenderW9RenderSlot *entry,
    s32 mode,
    EgRenderW9Vec4 *pos,
    EgRenderW9Vec4 *rot,
    EgRenderW9Vec4 *scale
);
extern void EgField_ComputeBoneWorldTransform(
    EgRenderW9Entity *entity,
    u8 *bone_ptr,
    EgRenderW9Vec4 *out_pos,
    EgRenderW9Vec4 *out_rot
);
extern void EgCore_EvalEntityPartTransformA(
    const EgRenderW9Entity *entity,
    const EgRenderW9EntityData *data_ptr,
    s32 part_id,
    EgRenderW9Vec4 *out_pos,
    EgRenderW9Vec4 *out_rot
);
extern s32 EgField_CancelActiveEntityAction(EgRenderW9Entity *entity, s32 mode);
extern u32 EgBoot_SelectNodeMaterialFrame(EgRenderW9Entity *entity, u32 anim_frame);
extern void EgField_HandleGuardHit(void);
extern void EgEquip_HandleAttackHitReaction(void);
extern void EgRender_UpdateDampedVelocityEffect(void);
extern EgRenderW9HitEntry *EgActor_AllocDrawPacket(
    EgRenderW9Entity *entity,
    u32 param_1,
    u16 param_2,
    u16 param_3,
    EgRenderW9Vec4 *pos_a,
    EgRenderW9Vec4 *pos_b,
    EgRenderW9HitCallback hit_cb,
    f32 radius
);
extern void *EgCore_AllocTaskSlot64(
    EgRenderW9Entity *param_0c,
    const EgRenderW9Vec4 *vec_a,
    const EgRenderW9Vec4 *vec_c,
    const EgRenderW9Vec4 *vec_b,
    u8 kind,
    u8 slot_flags,
    f32 val_04
);
extern void EgRender_SpawnEmitterTask(
    EgRenderW9Entity *entity,
    s32 param_a,
    s32 param_b,
    f32 color_r,
    f32 color_g,
    f32 color_b,
    f32 scale,
    f32 jitter
);

s32 EgRender_SpawnDampedVelocityEffect(
    s32 unused0,
    s32 attach_id,
    EgRenderW9EffectParam *param,
    EgRenderW9Entity *source_entity
);
void EgRender_UpdateOrbitEffect(EgRenderW9Entity *entity, EgRenderW9Task *task);
void EgRender_UpdateEmitterEffect(EgRenderW9Entity *entity, EgRenderW9Task *task);

#endif /* EG_RENDER_EFFECT_SPAWN_DAMPED_H */
