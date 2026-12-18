#ifndef EG_ACTOR_BEAM_EFFECT_SPAWN_H
#define EG_ACTOR_BEAM_EFFECT_SPAWN_H

#include "common.h"
#include <math.h>
#include <string.h>

#define EG_ACTOR_W10_TASK_COUNT 350
#define EG_ACTOR_W10_LOOKUP_COUNT 80
#define EG_ACTOR_W10_EQUIP_SLOT_COUNT 10
#define EG_ACTOR_W10_WORK_BUFFER_COUNT 128
#define EG_ACTOR_W10_WORK_BUFFER_SIZE 0x800u
#define EG_ACTOR_W10_RAND_INV_SCALE 0x1.0p-30f

typedef struct EgActorW10Entity EgActorW10Entity;
typedef struct EgActorW10Task EgActorW10Task;

typedef void (*EgActorW10TaskCallback)(EgActorW10Entity *entity, EgActorW10Task *task);
typedef void (*EgActorW10HitCallback)(void);

typedef struct EgActorW10Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgActorW10Vec4;

typedef struct EgActorW10ModelInfo {
    u8 *bone_data;
    u8 kind_byte;
    u8 reserved_05[3];
} EgActorW10ModelInfo;

typedef struct EgActorW10EntityData {
    u8 header_byte;
    u8 flags_01;
    s16 id;
    u8 reserved_04[0x20];
    u8 *bone_table;
} EgActorW10EntityData;

struct EgActorW10Entity {
    EgActorW10Vec4 pos;
    u8 reserved_010[0x10];
    EgActorW10Vec4 rot;
    EgActorW10Vec4 scale;
    u8 reserved_040[0xC0];
    EgActorW10Vec4 color;
    EgActorW10EntityData *data_ptr;
    u32 reserved_114;
    EgActorW10ModelInfo *model_info;
    u8 reserved_11c[0x20];
    s16 slot_id;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142[0x04];
    u8 anim_frame;
    u8 reserved_147[0x19];
    EgActorW10Vec4 push_work;
    u8 reserved_170[0x40];
};

typedef struct EgActorW10SpawnNode {
    EgActorW10Vec4 pos;
    u8 reserved_010[0x2A4];
    f32 height_offset;
    u8 reserved_2b8[0x08];
} EgActorW10SpawnNode;

typedef struct EgActorW10SubSlot {
    u8 reserved_000[0x110];
    EgActorW10EntityData *data_ptr;
    u8 reserved_114[0x3C];
} EgActorW10SubSlot;

typedef struct EgActorW10ModelSpec {
    u8 reserved_00[0x08];
    u8 header_byte_08;
    u8 reserved_09[0x63];
    s32 active_id;
    u8 reserved_70[0x80];
} EgActorW10ModelSpec;

typedef struct EgActorW10EffectEntry {
    u8 reserved_00;
    u8 flags_01;
    s16 effect_id;
    u8 reserved_04[0x3C];
} EgActorW10EffectEntry;

typedef struct EgActorW10WorkBuffer {
    u8 data[0x7FF];
    u8 terminator;
} EgActorW10WorkBuffer;

typedef struct EgActorW10HitEntry {
    u8 reserved_00[0x03];
    u8 flags_03;
    u8 reserved_04[0x3C];
} EgActorW10HitEntry;

typedef struct EgActorW10BeamParam {
    u8 reserved_00[0x02];
    u8 flags_02;
    u8 tag_03;
    u8 effect_id_04;
    u8 flags_05;
    u8 lock_pos_flag;
    u8 anim_step_byte;
    u8 phase1_trigger_flag;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    s32 phase1_dur;
    f32 phase1_scale_start;
    f32 phase1_scale_end;
    f32 phase1_alpha_start;
    f32 phase1_alpha_step;
    u8 reserved_20[0x08];
    u8 phase2_trigger_flag;
    u8 reserved_29[0x03];
    s32 phase2_dur;
    f32 phase2_scale_start;
    f32 phase2_scale_end;
    f32 phase2_alpha_start;
    f32 phase2_alpha_step;
    u8 reserved_40[0x08];
    u8 phase3_trigger_flag;
    u8 reserved_49[0x03];
    s32 phase3_dur;
    f32 phase3_scale_start;
    f32 phase3_scale_end;
    f32 phase3_alpha_start;
    f32 phase3_alpha_step;
    u8 reserved_60[0x08];
    f32 speed_68;
    s32 rot_sync_flag;
    u8 reserved_70[0x58];
    u8 hit_flag_c8;
    u8 hit_flag_byte;
    u16 hit_radius;
    u16 hit_param_cc;
    u8 param_ce;
    u8 reserved_cf;
} EgActorW10BeamParam;

typedef struct EgActorW10AttachedBeamPayload {
    u32 phase1_end_frame;
    u32 phase2_end_frame;
    u32 phase3_end_frame;
    u32 frame_counter;
    EgActorW10EntityData *data_ptr;
    s32 part_id;
    u32 hit_param_18;
    u32 hit_mask_1c;
    EgActorW10HitEntry *hit_handle;
    s32 data_id;
    s32 color_override_flag;
    u32 reserved_2c;
    EgActorW10Vec4 base_pos;
    EgActorW10Vec4 hit_pos;
    u8 reserved_50[0x2C0];
} EgActorW10AttachedBeamPayload;

typedef struct EgActorW10BeamSweepPayload {
    u32 phase1_end_frame;
    u32 phase2_end_frame;
    u32 phase3_end_frame;
    u32 reserved_0c;
    u32 zero_10;
    u8 reserved_14[0x0C];
    EgActorW10Vec4 base_pos;
    u8 reserved_30[0x10];
    EgActorW10Vec4 hit_pos;
    s32 part_id;
    EgActorW10EntityData *data_ptr;
    f32 yaw;
    u32 frame_counter;
    s32 move_mode;
    EgActorW10HitEntry *hit_handle;
    u32 reserved_68;
    s16 data_id;
    u16 reserved_6e;
    u32 hit_param_70;
    u32 hit_param_74;
    u8 reserved_78[0x298];
} EgActorW10BeamSweepPayload;

typedef struct EgActorW10ChainedBeamPayload {
    u32 phase1_end_frame;
    u32 phase2_end_frame;
    u32 phase3_end_frame;
    u32 reserved_0c;
    EgActorW10Vec4 target_pos;
    EgActorW10Vec4 dir;
    u8 reserved_30[0x10];
    EgActorW10Vec4 hit_pos;
    f32 speed_alt;
    f32 target_y_off;
    s32 target_host_idx;
    EgActorW10HitEntry *hit_handle;
    u32 frame_counter;
    u8 reserved_64[0x0C];
    EgActorW10Vec4 base_pos;
    EgActorW10EntityData *data_ptr;
    s32 part_id;
    f32 hit_radius_f;
    u32 reserved_8c;
    u32 hit_param_90;
    s16 data_id;
    u16 reserved_96;
    u32 hit_param_98;
    u32 hit_param_9c;
    u8 reserved_a0[0x270];
} EgActorW10ChainedBeamPayload;

typedef union EgActorW10TaskPayload {
    EgActorW10AttachedBeamPayload attached_beam;
    EgActorW10BeamSweepPayload beam_sweep;
    EgActorW10ChainedBeamPayload chained_beam;
    u8 raw[0x310];
} EgActorW10TaskPayload;

struct EgActorW10Task {
    EgActorW10TaskCallback callback;
    u32 reserved_04;
    s16 slot_id;
    s16 target_id;
    s32 work_buf_id;
    void *param;
    s32 state_id;
    EgActorW10Entity *owner;
    s32 active_id;
    s32 alloc_tag;
    s8 phase_flag;
    s8 action_done;
    u8 hit_flag;
    u8 locked;
    u8 *sub_param;
    s32 host_mode;
    EgActorW10TaskPayload payload;
    u8 chained_active_340;
    u8 reset_pending_341;
    u8 reserved_342[0x0E];
};

extern s32 g_egequip_default_state_id;
extern s32 g_egequip_reward_table;
extern EgActorW10Vec4 g_egrender_w7_default_scale_vec;
extern EgActorW10Vec4 g_egmenu_fx_zero_vec;
extern EgActorW10Entity g_egmenu_task_entities[EG_ACTOR_W10_TASK_COUNT];
extern EgActorW10Task g_egmenu_tasks[EG_ACTOR_W10_TASK_COUNT];
extern EgActorW10SpawnNode g_egfield_spawn_pos;
extern EgActorW10SubSlot g_egfield_equip_slots[EG_ACTOR_W10_EQUIP_SLOT_COUNT];
extern EgActorW10SubSlot g_egmenu_alt_sub_entities[EG_ACTOR_W10_EQUIP_SLOT_COUNT];
extern EgActorW10ModelSpec g_egcore_model_specs[];
extern s8 g_egactor_lookup_table_b[EG_ACTOR_W10_LOOKUP_COUNT];
extern EgActorW10EffectEntry *g_egscript_render_slot_pool;
extern EgActorW10WorkBuffer g_egmenu_work_buffers[EG_ACTOR_W10_WORK_BUFFER_COUNT];
extern u8 *g_egcore_draw_slice_cursor;
extern EgActorW10TaskCallback g_egactor_w10_callback_2ebe44;
extern EgActorW10TaskCallback g_egactor_w10_callback_2ebe54;

extern s32 rand(void);
extern f32 sqrtf(f32 x);
extern f32 atan2f(f32 y, f32 x);
extern void Entity_ResetSlot(u32 slot_index);
extern void EgField_HandleGuardHit(void);
extern void EgEquip_HandleAttackHitReaction(void);
extern u32 EgBoot_SelectNodeMaterialFrame(EgActorW10Entity *entity, u32 anim_frame);
extern void EgCore_InitEntitySlot(EgActorW10Entity *entity, EgActorW10EffectEntry *entry, s32 mode, EgActorW10Vec4 *pos, EgActorW10Vec4 *rot, EgActorW10Vec4 *scale);
extern void EgCore_EvalEntityPartTransformA(EgActorW10Entity *entity, EgActorW10EntityData *data_ptr, s32 part_id, EgActorW10Vec4 *out_pos, EgActorW10Vec4 *out_rot);
extern void EgCore_UpdateModelMatrixAndQuad(EgActorW10Entity *entity);
extern s32 EgField_CancelActiveEntityAction(EgActorW10Entity *entity, s32 mode);
extern void EgField_ComputeBoneWorldTransform(EgActorW10Entity *entity, u8 *bone_ptr, EgActorW10Vec4 *out_pos, EgActorW10Vec4 *out_rot);
extern EgActorW10HitEntry *EgActor_AllocDrawPacket(EgActorW10Entity *entity, u32 param_1, u16 param_2, u16 param_3, EgActorW10Vec4 *pos_a, EgActorW10Vec4 *pos_b, EgActorW10HitCallback hit_cb, f32 radius);
extern s32 EgRender_FindNthNearestStaticHost(EgActorW10Vec4 *origin, s32 rank_index);
extern void EgActor_UpdateChainedBeamEffect(EgActorW10Entity *entity, EgActorW10Task *task);

static inline EgActorW10BeamParam *eg_actor_w10_task_beam_param(EgActorW10Task *task) {
    return (EgActorW10BeamParam *)task->param;
}

static inline EgActorW10Entity *eg_actor_w10_spawn_pos_as_entity(void) {
    return (EgActorW10Entity *)(void *)&g_egfield_spawn_pos;
}

static inline s32 eg_actor_w10_cursor_within_work_buf(const u8 *cursor, s32 work_idx) {
    uintptr_t diff = (uintptr_t)cursor - (uintptr_t)&g_egmenu_work_buffers[work_idx];
    return diff < (uintptr_t)EG_ACTOR_W10_WORK_BUFFER_SIZE;
}

static inline u8 *eg_actor_w10_work_buf_ptr(s32 work_idx) {
    return g_egmenu_work_buffers[work_idx].data;
}

static inline s32 eg_actor_w10_param_word_68(const EgActorW10BeamParam *param) {
    s32 val;
    memcpy(&val, &param->speed_68, sizeof(val));
    return val;
}

static inline EgActorW10Vec4 eg_actor_w10_vec4_scale_xyz(EgActorW10Vec4 v, f32 s) {
    EgActorW10Vec4 out;
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
    out.w = v.w;
    return out;
}

static inline EgActorW10Vec4 eg_actor_w10_vec4_sub_xyz(EgActorW10Vec4 a, EgActorW10Vec4 b) {
    EgActorW10Vec4 out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline EgActorW10Vec4 eg_actor_w10_vec4_add_xyz(EgActorW10Vec4 a, EgActorW10Vec4 b) {
    EgActorW10Vec4 out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

s32 EgActor_SpawnAttachedBeamEffect(s32 unused_id, s32 part_id, EgActorW10BeamParam *param, EgActorW10Entity *parent_entity);
void EgActor_UpdateAttachedBeamEffect(EgActorW10Entity *entity, EgActorW10Task *task);
s32 EgActor_SpawnBeamSweepEffect(s32 unused_id, s32 part_id, EgActorW10BeamParam *param, EgActorW10Entity *parent_entity);
s32 EgActor_SpawnChainedBeamEffect(s32 unused_id, s32 part_id, EgActorW10BeamParam *param, EgActorW10Entity *parent_entity);

#endif /* EG_ACTOR_BEAM_EFFECT_SPAWN_H */
