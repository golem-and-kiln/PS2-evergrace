#ifndef EG_ACTOR_CALC_WEIGHT_IDLE_H
#define EG_ACTOR_CALC_WEIGHT_IDLE_H

#include "common.h"

#define EG_ACTOR_ENTITY_COUNT 32

typedef struct {
    u32 slots[10];
} EgActorGroupRow;

typedef union {
    EgActorGroupRow rows[1];
    u8 bytes[1];
} EgActorGroupTable;

typedef struct {
    u16 flags;
    s8 result_id;
    u8 pad_03;
    u32 reserved;
} EgActorSlotEntry;

typedef struct {
    u8 pad_00[0x74];
    f32 action_rate;
    u8 pad_78[0x14];
    u8 action_cooldown;
    u8 pad_8d[3];
} EgActorStats;

typedef struct {
    u8 pad_00[0x02];
    s16 actor_id;
    u8 pad_04[0x20];
    EgActorStats *stats;
} EgActorProfile;

typedef struct {
    u8 pad_00[0x110];
    EgActorProfile *profile;
    u8 pad_114[0x9C];
} EgActorEntity;

typedef struct {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_0c[0x18];
    f32 yaw;
} EgActorTransform;

typedef struct {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_0c[0x137];
    u8 inactive;
    u8 pad_144[0x9C];
    u8 kind;
    u8 pad_1e1[0x1F];
} EgActorWorldObject;

typedef struct {
    u8 pad_00[0x08];
    u8 state_mode;
    u8 action_id;
    u8 pad_0a[0x0E];
    f32 distance;
    u8 pad_1c[0x4A];
    u8 sub_state;
    u8 phase_active;
    u8 pad_68[0x02];
    u8 cooldown_timer;
    u8 pad_6b[0x71];
    s32 aggression;
} EgActorAiState;

extern EgActorGroupTable *g_egactor_group_table;
extern EgActorSlotEntry g_egactor_slot_entries[];
extern EgActorEntity g_egboot_static_nodes_1b0[EG_ACTOR_ENTITY_COUNT];
extern u32 g_egboot_entity_b_count;
extern EgActorWorldObject *g_egboot_entity_b_list;
extern EgActorTransform g_egfield_spawn_pos;
extern f32 g_egactor_search_radius_sq;
extern f32 g_egactor_mirror_origin_x;
extern f32 g_egactor_far_dist_limit;
extern f32 g_egactor_near_dist_limit;
extern f32 g_egactor_idle_scale_a;
extern f32 g_egactor_idle_bias_a;
extern f32 g_egactor_idle_scale_b;
extern f32 g_egactor_idle_bias_b;
extern f32 g_egactor_idle_scale_c;
extern f32 g_egactor_idle_bias_c;
extern f32 g_egactor_attack_speed_scale;
extern f32 g_egactor_dist_rand_scale;
extern f32 g_egactor_dist_threshold;
extern f32 g_egactor_dist_far_bias;
extern f32 g_egactor_dist_near_bias;
extern f32 g_egactor_move_speed_scale;
extern f32 g_egactor_aggro_scale_a;
extern f32 g_egactor_aggro_high_bias_a;
extern f32 g_egactor_aggro_low_bias_a;
extern f32 g_egactor_aggro_scale_b;
extern f32 g_egactor_aggro_high_bias_b;
extern f32 g_egactor_aggro_low_bias_b;

extern s32 rand(void);
extern void EgField_UpdateEntityAnim(EgActorEntity *entity, u32 action_id, s32 flags);
extern s32 EgEquip_StepPrimaryMotion(EgActorEntity *entity, EgActorAiState *ai_state, f64 interval);
extern s32 EgEquip_UpdateTimedMotion(EgActorEntity *entity, EgActorAiState *ai_state, s32 mode);
extern s32 EgEquip_ApplyDefaultMotionStep(EgActorEntity *entity, EgActorAiState *ai_state, f64 interval);

s32 EgActor_FindSlotResult(s32 group_index, s32 slot_index);
s32 EgActor_HasActiveTargetId(s32 target_id);
EgActorWorldObject *EgActor_FindNearbyWorldObject(void);
s32 EgActor_MirrorTransformFromPlayer(EgActorTransform *dest_transform);
f32 EgActor_CalcFarWeight(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcNearWeight(EgActorEntity *entity, EgActorAiState *ai_state);
s32 EgActor_CountActiveSlots(s32 group_index, s32 slot_index);
void EgActor_TriggerActionAndCooldown(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcIdleWeightA(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcIdleWeightB(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcIdleWeightC(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_TryStartAttackPhase(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcDistanceWeight(EgActorEntity *entity, EgActorAiState *ai_state);
void EgActor_UpdateActionPhase(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcAggroWeightA(EgActorEntity *entity, EgActorAiState *ai_state);
f32 EgActor_CalcAggroWeightB(EgActorEntity *entity, EgActorAiState *ai_state);

#endif /* EG_ACTOR_CALC_WEIGHT_IDLE_H */
