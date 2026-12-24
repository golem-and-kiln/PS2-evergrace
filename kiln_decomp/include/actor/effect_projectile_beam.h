#ifndef EG_ACTOR_EFFECT_PROJECTILE_BEAM_H
#define EG_ACTOR_EFFECT_PROJECTILE_BEAM_H

#include "common.h"
#include <math.h>
#include <string.h>

#define EG_ACTOR_W7_ENTITY_COUNT 200
#define EG_ACTOR_W7_TASK_COUNT 200
#define EG_ACTOR_W7_RENDER_SLOT_COUNT 200
#define EG_ACTOR_W7_EQUIP_SLOT_COUNT 10
#define EG_ACTOR_W7_LOOKUP_COUNT 80
#define EG_ACTOR_W7_RAND_INV_SCALE 0x1.0p-30f

typedef struct EffectProjectileBeamEgActorEntity EgActorEntity;
typedef struct EgActorTask EgActorTask;

typedef void (*EgActorTaskCallback)(EgActorEntity *entity, EgActorTask *task);
typedef void (*EgActorHitCallback)(void);

typedef struct EgActorVec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgActorVec4f;

typedef struct EgActorModelInfo {
    u8 reserved_00[0x04];
    u8 kind_byte;
} EgActorModelInfo;

typedef struct EgActorEntityData {
    u8 header_byte;
    u8 reserved_01[0x23];
    u8 *bone_table;
} EgActorEntityData;

typedef struct EgActorPushWork {
    f32 ground_x;
    f32 ground_y;
    f32 ground_z;
    f32 ground_w;
} EgActorPushWork;

struct EffectProjectileBeamEgActorEntity {
    EgActorVec4f pos;
    u8 reserved_010[0x10];
    EgActorVec4f rot;
    EgActorVec4f scale;
    u8 reserved_040[0xC0];
    EgActorVec4f color;
    EgActorEntityData *data_ptr;
    u32 reserved_114;
    EgActorModelInfo *model_info;
    u8 reserved_11c[0x20];
    s16 slot_id;
    u8 reserved_13e[0x03];
    u8 entity_type;
    u8 reserved_142[0x04];
    u8 anim_frame;
    u8 reserved_147[0x19];
    EgActorPushWork push_work;
    u8 reserved_170[0x40];
};

typedef struct EgActorSubSlot {
    u8 reserved_000[0x110];
    EgActorEntityData *data_ptr;
    u8 reserved_114[0x3C];
} EgActorSubSlot;

typedef struct EgActorStaticNode220 {
    EgActorVec4f pos;
    u8 reserved_010[0x100];
    EgActorEntityData *data_ptr;
    u8 reserved_114[0xF8];
    f32 height_offset;
    u8 reserved_210[0x10];
} EgActorStaticNode220;

typedef struct EgActorPlayerSpawnNode {
    EgActorVec4f pos;
    u8 reserved_010[0x2A4];
    f32 height_offset;
    u8 reserved_2b8[0x08];
} EgActorPlayerSpawnNode;

typedef struct EgActorModelSpec {
    u8 reserved_00[0x08];
    u8 header_byte_08;
    u8 reserved_09[0x63];
    s32 active_id;
    u8 reserved_70[0x80];
} EgActorModelSpec;

typedef struct EgActorMenuTask {
    u8 reserved_00[0x1C];
    s32 active_id;
    u8 reserved_20[0x330];
} EgActorMenuTask;

typedef struct EgActorEffectEntry {
    s16 reserved_00;
    s16 effect_id;
    u8 reserved_04[0x3C];
} EgActorEffectEntry;

typedef struct EgActorCameraState {
    u8 reserved_00[0x10];
    EgActorVec4f offset;
} EgActorCameraState;

typedef struct EgActorPartyStatus {
    u32 flags;
    u8 reserved_04[0x30];
    s16 owner_slot_id;
    u8 reserved_36[0x4D];
    u8 member_equip_ids[2][8];
} EgActorPartyStatus;

typedef struct EgActorInvItem {
    u8 reserved_00[0x41];
    u8 param_41;
    u16 reserved_42;
    u16 param_44;
    u8 reserved_46[0x02];
} EgActorInvItem;

typedef struct EgActorHitEntry {
    u8 reserved_00[0x03];
    u8 flags_03;
    u8 reserved_04[0x04];
    EgActorStaticNode220 *owner_node_08;
    u8 reserved_0c[0x04];
    EgActorVec4f pos_10;
    u8 reserved_20[0x15];
    u8 sub_flag_35;
    u8 reserved_36[0x0A];
} EgActorHitEntry;

typedef struct EgActorSubParam {
    u8 reserved_00[0x03];
    u8 flags_03;
    u8 reserved_04[0x0A];
    u16 hit_param_0e;
    u8 reserved_10[0x04];
    u8 speed_pct;
    u8 hit_param_15;
    u16 hit_param_16;
} EgActorSubParam;

typedef struct EgActorAimedParam {
    u8 reserved_00[0x0C];
    f32 scale_start;
    f32 scale_mid;
    f32 scale_end;
    u32 phase1_frames;
    u32 phase2_frames;
    u32 phase3_frames;
    f32 alpha_inc;
    f32 alpha_dec;
    f32 speed;
    s32 anim_step_mode;
    s32 rot_mode;
    s32 anim_loop_flag;
} EgActorAimedParam;

typedef struct EgActorAimedPayload {
    u8 reserved_00[0x58];
    f32 yaw;
    u32 frame_counter;
    s32 move_mode;
} EgActorAimedPayload;

typedef struct EgActorOrbitParam {
    u32 reserved_00;
    f32 radius_x;
    f32 offset_y;
    f32 radius_z;
    f32 angle_deg;
    u8 reserved_14[0x0C];
    EgActorVec4f target_pos;
    EgActorVec4f dir_vec;
    u8 reserved_40[0x10];
    EgActorVec4f delta_vec;
    f32 angle_step;
    f32 target_y_offset;
    f32 hit_radius;
    s32 frame_counter;
    s32 target_host_idx;
    s32 chase_timer;
    s32 stopped_flag;
    EgActorHitEntry *hit_handle;
    u32 reserved_80;
    u8 action_mode_match;
    u8 orbit_stopped;
    u16 reserved_86;
    EgActorEntityData *attach_data;
    s32 attach_part_id;
    EgActorVec4f base_pos;
} EgActorOrbitParam;

typedef struct EgActorOrbitPayload {
    u8 reserved_00[0x1C];
    f32 scale_start;
    f32 scale_mid;
    f32 scale_end;
    s32 phase1_frames;
    s32 phase2_frames;
    s32 phase3_frames;
    f32 alpha_inc;
    f32 alpha_dec;
    s32 anim_loop_flag;
    s32 anim_step_mode;
    s32 chase_start_frame;
    s32 chase_duration;
    f32 speed;
    f32 angle_accel;
} EgActorOrbitPayload;

typedef struct EgActorAttachedSpawnParam {
    u32 reserved_00;
    f32 range_x_max;
    f32 range_x_min;
    f32 range_y_max;
    f32 range_y_min;
    f32 range_z_max;
    f32 range_z_min;
    u8 reserved_1c[0x08];
    f32 color_r;
    f32 color_g;
    f32 color_b;
    f32 rot_range_x;
    f32 rot_range_y;
} EgActorAttachedSpawnParam;

typedef struct EgActorAttachedPayload {
    s32 part_id;
    u8 reserved_04[0x1C];
    s32 frame_counter;
    u32 reserved_24;
    f32 pos_off_x;
    f32 pos_off_z;
    f32 pos_off_y;
    f32 rot_off_x;
    f32 rot_off_y;
    f32 rot_off_z;
    EgActorEntityData *data_ptr;
    u8 reserved_44[0x0C];
    EgActorVec4f spawn_pos;
    EgActorVec4f target_pos;
    u8 reserved_70[0x08];
    s32 state_78;
} EgActorAttachedPayload;

typedef struct EgActorHomingParam {
    u8 reserved_00[0x14];
    f32 speed;
    u8 reserved_18[0x08];
    f32 scale_start;
    f32 scale_end;
    s32 phase1_frames;
    s32 phase2_frames;
    s32 phase3_frames;
    f32 alpha_inc;
    f32 alpha_dec;
    u8 reserved_3c[0x0C];
    s32 anim_loop_flag;
    s32 anim_step_mode;
} EgActorHomingParam;

typedef struct EgActorHomingPayload {
    u8 reserved_00[0x10];
    EgActorVec4f target_pos;
    EgActorVec4f dir;
    u8 reserved_30[0x10];
    EgActorVec4f last_target_delta;
    f32 speed_alt;
    f32 target_y_off;
    f32 hit_radius;
    s32 frame_counter;
    s32 target_host_idx;
    u8 reserved_64[0x08];
    EgActorHitEntry *hit_handle;
} EgActorHomingPayload;

typedef struct EgActorBeamParam {
    u8 reserved_00[0x02];
    u8 action_flags;
    u8 reserved_03[0x02];
    u8 rot_mode_byte;
    u8 reserved_06;
    u8 anim_step_byte;
    u8 phase1_trigger_flag;
    u8 color1_r;
    u8 color1_g;
    u8 color1_b;
    s32 phase1_dur;
    f32 phase1_scale_start;
    f32 phase1_scale_end;
    f32 phase1_alpha_start;
    f32 phase1_alpha_step;
    u8 reserved_20[0x08];
    u8 phase2_trigger_flag;
    u8 color2_r;
    u8 color2_g;
    u8 color2_b;
    s32 phase2_dur;
    f32 phase2_scale_start;
    f32 phase2_scale_end;
    f32 phase2_alpha_start;
    f32 phase2_alpha_step;
    u8 reserved_40[0x08];
    u8 phase3_trigger_flag;
    u8 color3_r;
    u8 color3_g;
    u8 color3_b;
    s32 phase3_dur;
    f32 phase3_scale_start;
    f32 phase3_scale_end;
    f32 phase3_alpha_start;
    f32 phase3_alpha_step;
    u8 reserved_60[0x08];
    f32 speed_68;
    u32 reserved_6c;
    f32 speed_70;
    u8 reserved_74[0x54];
    u8 hit_trigger_mask;
    u8 hit_flag_byte;
    u16 hit_radius;
    u16 hit_param_cc;
} EgActorBeamParam;

typedef struct EgActorBeamSweepPayload {
    u32 phase1_end_frame;
    u32 phase2_end_frame;
    u32 phase3_end_frame;
    u8 reserved_0c[0x34];
    EgActorVec4f hit_pos;
    u8 reserved_50[0x08];
    f32 yaw;
    u32 frame_counter;
    s32 move_mode;
    EgActorHitEntry *hit_handle;
    u8 reserved_68[0x08];
    u32 hit_param_70;
    u32 hit_param_74;
} EgActorBeamSweepPayload;

typedef struct EgActorChainedBeamPayload {
    u32 phase1_end_frame;
    u32 phase2_end_frame;
    u32 phase3_end_frame;
    u32 reserved_0c;
    EgActorVec4f target_pos;
    EgActorVec4f dir;
    u8 reserved_30[0x10];
    EgActorVec4f hit_pos;
    f32 speed_alt;
    f32 target_y_off;
    s32 target_host_idx;
    EgActorHitEntry *hit_handle;
    u32 frame_counter;
    u8 reserved_64[0x34];
    u32 hit_param_98;
    u32 hit_param_9c;
} EgActorChainedBeamPayload;

typedef union EgActorTaskPayload {
    EgActorAimedPayload aimed;
    EgActorOrbitPayload orbit;
    EgActorAttachedPayload attached;
    EgActorHomingPayload homing;
    EgActorBeamSweepPayload beam_sweep;
    EgActorChainedBeamPayload chained_beam;
    u8 raw[0x310];
} EgActorTaskPayload;

struct EgActorTask {
    EgActorTaskCallback callback;
    u32 reserved_04;
    s16 slot_id;
    s16 target_id;
    u32 reserved_0c;
    void *param;
    s32 mode;
    EgActorEntity *owner;
    u32 reserved_1c;
    s32 state_id;
    s8 phase_flag;
    s8 action_done;
    u8 hit_flag;
    u8 locked;
    EgActorSubParam *sub_param;
    s32 host_mode;
    EgActorTaskPayload payload;
    u8 reserved_340;
    u8 reset_pending_341;
    u8 reserved_342[0x0E];
};

extern EgActorVec4f g_egmenu_fx_default_scale;
extern EgActorVec4f g_egactor_w7_default_rot_vec;
extern EgActorVec4f g_egrender_w7_default_scale_vec;
extern EgActorVec4f g_egmenu_fx_zero_vec;
extern EgActorVec4f g_egmenu_fx_target_pos;
extern EgActorCameraState *g_egmenu_state_counter;
extern EgActorEntity g_egmenu_entities[EG_ACTOR_W7_ENTITY_COUNT];
extern EgActorMenuTask g_egmenu_tasks[EG_ACTOR_W7_TASK_COUNT];
extern EgActorTask g_egmenu_render_slots[EG_ACTOR_W7_RENDER_SLOT_COUNT];
extern EgActorSubSlot g_egfield_equip_slots[EG_ACTOR_W7_EQUIP_SLOT_COUNT];
extern EgActorStaticNode220 g_egboot_static_nodes_220[];
extern EgActorPlayerSpawnNode g_egfield_spawn_pos;
extern EgActorModelSpec g_egcore_model_specs[];
extern EgActorPartyStatus g_egcore_party_status;
extern EgActorInvItem *g_egscript_inventory_blocks[];
extern EgActorEffectEntry *g_egscript_render_slot_pool;
extern s8 g_egactor_lookup_table_b[EG_ACTOR_W7_LOOKUP_COUNT];
extern EgActorTaskCallback g_egactor_w7_callback_2ebdec;
extern s32 g_egequip_default_state_id;
extern u8 g_egequip_global_action_mode;

extern f32 g_egactor_w7_angle_wrap_step;
extern f32 g_egactor_w7_aim_angle_limit;
extern f32 g_egactor_w7_turn_rate_default;
extern f32 g_egactor_w7_turn_rate_scale;
extern f32 g_egactor_w7_deg_to_rad;
extern f32 g_egactor_w7_homing_turn_default;
extern f32 g_egactor_w7_homing_turn_scale;
extern f32 g_egactor_w7_beam_turn_default;
extern f32 g_egactor_w7_beam_turn_scale;

extern s32 rand(void);
extern f32 sinf(f32 x);
extern f32 CRT__cosf(f32 x);
extern f32 atan2f(f32 y, f32 x);
extern f32 sqrtf(f32 x);

extern void EgField_HandleGuardHit(void);
extern void EgEquip_HandleAttackHitReaction(void);
extern void Entity_ResetSlot(u32 slot_index);
extern u32 EgBoot_SelectNodeMaterialFrame(EgActorEntity *entity, u32 anim_frame);
extern void EgCore_InitEntitySlot(EgActorEntity *entity, EgActorEffectEntry *entry, s32 mode, EgActorVec4f *pos, EgActorVec4f *rot, EgActorVec4f *scale);
extern void EgCore_EvalEntityPartTransformA(const EgActorEntity *entity, const EgActorEntityData *data_ptr, s32 part_id, EgActorVec4f *out_pos, EgActorVec4f *out_rot);
extern s32 EgField_CancelActiveEntityAction(EgActorEntity *entity, s32 mode);
extern void EgField_UpdateAndResolveCollisions(EgActorEntity *entity, EgActorPushWork *push_work, f32 diameter, f32 step_height);
extern void EgField_ResolveActorCollisions(EgActorEntity *entity, EgActorPushWork *push_work, f32 diameter, f32 step_height);
extern EgActorHitEntry *EgActor_AllocDrawPacket(EgActorEntity *entity, u32 param_1, u16 param_2, u16 param_3, EgActorVec4f *pos_a, EgActorVec4f *pos_b, EgActorHitCallback hit_cb, f32 radius);
extern s32 EgRender_FindNthNearestStaticHost(EgActorVec4f *origin, s32 rank_index);

static inline EgActorVec4f eg_actor_vec4_scale_xyz(EgActorVec4f v, f32 s) {
    EgActorVec4f out;
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
    out.w = v.w;
    return out;
}

static inline EgActorVec4f eg_actor_vec4_sub_xyz(EgActorVec4f a, EgActorVec4f b) {
    EgActorVec4f out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w;
    return out;
}

static inline EgActorVec4f eg_actor_vec4_add_xyz(EgActorVec4f a, EgActorVec4f b) {
    EgActorVec4f out;
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w;
    return out;
}

static inline EgActorAimedParam *eg_actor_task_aimed_param(EgActorTask *task) {
    return (EgActorAimedParam *)task->param;
}

static inline EgActorOrbitParam *eg_actor_task_orbit_param(EgActorTask *task) {
    return (EgActorOrbitParam *)task->param;
}

static inline EgActorHomingParam *eg_actor_task_homing_param(EgActorTask *task) {
    return (EgActorHomingParam *)task->param;
}

static inline EgActorBeamParam *eg_actor_task_beam_param(EgActorTask *task) {
    return (EgActorBeamParam *)task->param;
}

static inline f32 eg_actor_get_alpha(const EgActorEntity *entity) {
    return entity->color.w;
}

static inline void eg_actor_set_alpha(EgActorEntity *entity, f32 alpha) {
    entity->color.w = alpha;
}

static inline void eg_actor_clear_vec4(EgActorVec4f *dst) {
    memset(dst, 0, sizeof(*dst));
}

static inline EgActorEntity *eg_actor_spawn_pos_as_entity(void) {
    return (EgActorEntity *)(void *)&g_egfield_spawn_pos;
}

void EgActor_UpdateAimedProjectileEffect(EgActorEntity *entity, EgActorTask *task);
void EgActor_UpdateOrbitingProjectileEffect(EgActorEntity *entity, EgActorTask *task);
s32 EgActor_SpawnAttachedEffect(s32 owner_slot_id, s32 part_id, EgActorAttachedSpawnParam *param, EgActorEntity *entity);
void EgActor_UpdateHomingProjectileEffect(EgActorEntity *entity, EgActorTask *task);
void EgActor_UpdateBeamSweepEffect(EgActorEntity *entity, EgActorTask *task);
void EgActor_UpdateChainedBeamEffect(EgActorEntity *entity, EgActorTask *task);

#endif /* EG_ACTOR_EFFECT_PROJECTILE_BEAM_H */
