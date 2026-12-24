#ifndef EG_ACTOR_ATTACK_MOTION_WEIGHT_H
#define EG_ACTOR_ATTACK_MOTION_WEIGHT_H

#include "common.h"
#include "actor/motion_calc_weight.h"

#define EG_ACTOR_SPAWN_SLOT_COUNT 32
#define EG_ACTOR_TEMPLATE_COUNT 8

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgActorVec4;

typedef struct {
    u8 action_id;
    u8 pad_01[3];
    f32 max_range;
    f32 min_range;
    u16 cooldown;
    u8 pad_0e[0x0A];
} EgActorAttackEntry;

typedef struct {
    u8 pad_00[0x74];
    f32 action_rate;
    f32 turn_rate;
    u8 pad_7c[0x04];
    EgActorAttackEntry attacks[4];
} EgActorStatsW3;

typedef struct {
    u8 pad_00[0x02];
    s16 actor_id;
    u8 pad_04[0x20];
    EgActorStatsW3 *stats;
} EgActorProfileW3;

typedef struct {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_0c[0x18];
    f32 yaw;
    u8 pad_28[0x08];
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    u8 pad_3c[0xD4];
    EgActorProfileW3 *profile;
    u32 pad_114;
    MotionCalcWeightEgActorMotionCtrl *motion_ctrl;
    u8 pad_11c[0x88];
    f32 ground_y;
    u8 pad_1a8[0x08];
} EgActorBodyW3;

typedef struct {
    u8 pad_00[0x08];
    u8 state_mode;
    u8 action_id;
    u8 pad_0a[0x0A];
    f32 target_yaw;
    f32 distance;
    u8 pad_1c[0x4A];
    u8 sub_state;
    u8 phase_active;
    u8 pad_68[0x02];
    u8 cooldown_timer;
    u8 pad_6b[0x11];
    f32 base_scale;
    u8 pad_80[0x34];
    u16 warp_timer;
    u8 attack_slot;
    u8 pad_b7;
    f32 flank_yaw;
    f32 flank_duration;
    u8 pad_c0[0x10];
    s16 preferred_attack_slot;
    u8 pad_d2[0x0A];
    s32 aggression;
    u8 pad_e0[0x04];
    f32 vel_x;
    u8 pad_e8[0x08];
} EgActorAiExt;

typedef struct {
    u16 pad_00;
    u16 model_id;
    f32 color_r;
    f32 color_g;
    f32 color_b;
    f32 base_scale;
} EgActorModelRes;

typedef struct {
    u16 pad_00;
    s16 kind_id;
    u8 pad_04[0x20];
    EgActorModelRes *model_res;
    u8 pad_28[0x18];
} EgActorTemplateSlot;

typedef struct {
    EgActorVec4 pos;
    EgActorVec4 prev_pos;
    f32 rot_x;
    f32 yaw;
    f32 rot_z;
    f32 rot_w;
    EgActorVec4 scale;
    u8 pad_40[0xD0];
    EgActorProfileDetail *profile;
    u8 pad_114[0x28];
    s16 slot_index;
    u8 pad_13e[0x05];
    u8 inactive;
    u8 pad_144[0x04];
    u32 entity_flags;
    u8 pad_14c[0x58];
    f32 ground_y;
    u8 pad_1a8[0x48];
    EgActorVec4 spawn_offset;
    u16 model_id;
    u16 pad_202;
    f32 color_r;
    f32 color_g;
    f32 color_b;
    u8 pad_210;
    u8 active_flag;
    u8 state_flag;
    u8 pad_213[0x0D];
} EgActorSpawnSlot;

typedef struct {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_0c[0x18];
    f32 yaw;
    u8 pad_28[0x28C];
    f32 height_offset;
} EgActorPlayerFull;

extern f32 g_egactor_flank_duration;
extern f32 g_egactor_flank_probe_dist;
extern f32 g_egactor_warp_dist_scale;
extern f32 g_egactor_attack_rand_scale_a;
extern f32 g_egactor_attack_angle_limit_a;
extern f32 g_egactor_attack_angle_rand_a;
extern f32 g_egactor_attack_far_bias_a;
extern f32 g_egactor_attack_near_bias_a;
extern f32 g_egactor_arena_x_limit;
extern f32 g_egactor_attack_rand_scale_b;
extern f32 g_egactor_attack_angle_limit_b;
extern f32 g_egactor_attack_angle_rand_b;
extern f32 g_egactor_attack_far_bias_b;
extern f32 g_egactor_attack_near_bias_b;
extern f32 g_egactor_special_rand_scale_solo;
extern f32 g_egactor_special_rand_scale_loop;
extern f32 g_egactor_special_angle_limit;
extern f32 g_egactor_special_angle_rand;
extern f32 g_egactor_special_far_bias;
extern f32 g_egactor_special_near_bias;
extern EgActorTemplateSlot g_egactor_spawn_templates[EG_ACTOR_TEMPLATE_COUNT];
extern void *g_egcore_draw_slice_cursor;
extern EgActorSpawnSlot g_egboot_static_nodes_220[EG_ACTOR_SPAWN_SLOT_COUNT];
extern void *g_egequip_work_buffer_ptrs[EG_ACTOR_SPAWN_SLOT_COUNT];
extern EgActorAiExt g_egcore_model_specs[EG_ACTOR_SPAWN_SLOT_COUNT];
extern EgActorVec4 g_egactor_spawn_offsets[EG_ACTOR_TEMPLATE_COUNT];
extern f32 g_egactor_leap_turn_scale;
extern f32 g_egactor_leap_yaw_scale;
extern f32 g_egactor_leap_yaw_offset;
extern f32 g_egactor_melee_turn_scale;

extern f32 atan2f(f32 y, f32 x);
extern void EgCore_InitEntitySlot(EgActorSpawnSlot *slot, EgActorTemplateSlot *tmpl, s32 mode, s32 param_3, s32 param_4, s32 param_5);
extern s32 EgEquip_ProbeSegmentAgainstWorld(EgActorEntity *entity, EgActorVec4 *probe_vecs, f32 probe_dist, s32 param_3, s32 param_4, s32 param_5);
extern void EgEquip_InitActorByPattern(EgActorSpawnSlot *slot);
extern void EgWorld_StepFloatTowards(f32 *value_ptr, f32 target, f32 speed);
extern void Memory_CopyWords(EgActorVec4 *dst, const EgActorVec4 *src, s32 count);

void EgActor_SelectFlankAngle(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_UpdateWarpScaleAndPos(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcAttackWeightA(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcAttackWeightB(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcSpecialAttackWeight(EgActorEntity *entity, EgActorAiState *ai_state);
s32 EgActor_SpawnPartnerEntity(EgActorSpawnSlot *source_slot);
void EgActor_StepAttackMotionA(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_StepAttackMotionB(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_StepLeapAttackMotion(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_StepTrackingAttackMotion(EgActorEntity *entity, EgActorAiState *ai_state);

#endif /* EG_ACTOR_ATTACK_MOTION_WEIGHT_H */
