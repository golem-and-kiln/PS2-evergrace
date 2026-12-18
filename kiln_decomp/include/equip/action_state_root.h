#ifndef EG_EQUIP_ACTION_STATE_ROOT_H
#define EG_EQUIP_ACTION_STATE_ROOT_H

#include "common.h"
#include "equip/motion_compute_target.h"

typedef struct EgEquipWave3ActorDescriptor {
    u8 padding_00[0x7C];
    f32 detect_range;
    u8 padding_80[4];
    f32 range_xz;
    f32 range_y_min;
    f32 range_y_max;
    u8 padding_90[0x66];
    u8 turn_check_mode;
    u8 padding_f7;
} EgEquipWave3ActorDescriptor;

typedef struct EgEquipWave3ActorSlotLink {
    u8 padding_00[2];
    s16 kind_id;
    u8 padding_04[0x20];
    EgEquipWave3ActorDescriptor *descriptor;
} EgEquipWave3ActorSlotLink;

typedef struct EgEquipWave3Actor {
    EgEquipVec4 position;
    u8 padding_10[0x10];
    u32 spawn_anchor;
    EgEquipTransform transform;
    u8 padding_3c[0xC4];
    f32 color_rgba[4];
    EgEquipWave3ActorSlotLink *slot_link;
    u8 padding_114[4];
    EgEquipAnimState *anim_state;
    u8 padding_11c[0x20];
    s16 record_index;
    u8 padding_13e;
    u8 visual_flag;
    u8 padding_140[0xA4];
    s16 drop_item_id;
    u8 padding_1e6[2];
    u8 reward_index;
    u8 padding_1e9[9];
    u8 death_state;
} EgEquipWave3Actor;

typedef struct EgEquipWave3ActionState {
    u8 padding_00;
    u8 anim_variant;
    u8 padding_02[6];
    u8 mode;
    u8 status;
    u8 padding_0a[10];
    f32 step_amount;
    u8 padding_18[0x4A];
    u8 phase_flag_62;
    u8 padding_63[3];
    u8 sub_flag;
    u8 submode;
    u8 padding_68[12];
    f32 step_xz;
    f32 accum_y;
    f32 target_scale;
    u8 padding_80[0x20];
    u32 last_anim_frame;
} EgEquipWave3ActionState;

typedef struct EgEquipWave3Record {
    u8 padding_00[8];
    u8 mode_08;
    u8 mode_09;
    u8 padding_0a[10];
    f32 step_amount;
    u8 padding_18[0x9C];
    u8 primary_flag;
    u8 secondary_flag;
    u8 padding_b6[0x3A];
} EgEquipWave3Record;

typedef struct EgEquipPoolActor {
    u8 padding_00[0x190];
    s16 item_slots[8];
    u8 padding_1a0[0x80];
} EgEquipPoolActor;

typedef struct EgEquipWorkBuffer {
    u8 data[0x5000];
} EgEquipWorkBuffer;

typedef struct EgEquipProgressState {
    u8 padding_00[0x40];
    u8 phase_40;
    u8 padding_41[0x32];
    s8 sub_73;
    u8 padding_74[4];
} EgEquipProgressState;

typedef struct EgEquipRosterMember {
    u8 padding_00[3];
    u8 equip_state;
    u8 padding_04[4];
} EgEquipRosterMember;

typedef struct EgEquipRosterState {
    u32 active_index;
    u8 padding_04[0x7C];
    EgEquipRosterMember members[2];
} EgEquipRosterState;

extern EgEquipProgressState g_egfield_player_status;
extern u8 g_egequip_crest_spawn_flag;
extern EgEquipWorkBuffer *g_egequip_work_buffer_ptrs[];
extern EgEquipPoolActor g_egboot_static_nodes_220[];
extern EgEquipRosterState g_egcore_party_status;
extern f32 g_egequip_detect_scale;
extern f32 g_egequip_turn_thresh_pos;
extern f32 g_egequip_turn_thresh_neg;
extern f32 g_egequip_min_turn_diff;
extern f32 g_egequip_max_turn_diff;
extern s32 g_egequip_init_flag;
extern void *g_egequip_reward_table;
extern EgEquipWorkBuffer g_egequip_work_buffers[];

s32 FlagTable_GetBit(void *reward_table, u8 reward_index);
void FlagTable_SetBit(void *reward_table, u8 reward_index, s32 flag);
void EgRender_SpawnEffectSlot(s32 crest_kind, EgEquipWave3Actor *actor_a, EgEquipWave3Actor *actor_b, u32 *spawn_anchor);
void EgAi_TrySpawnChestOrDrop(EgEquipWave3Actor *actor, s16 item_id);
s32 EgField_CancelActiveEntityAction(EgEquipWave3Actor *actor, s32 mode);
s32 EgEquip_TryFinishEntityAction(EgEquipWave3Actor *actor, EgEquipWave3ActionState *action, f32 detect_range);

s32 EgEquip_ApplyActionRootMotionAndAdvance(void *actor_ptr, void *action_ptr, s32 play_anim);
s32 EgEquip_IsPlayerInCylinderRange(const EgEquipWave3Actor *actor);
void EgEquip_UpdateSpawnMaterializeEffect(EgEquipWave3Actor *actor, EgEquipWave3ActionState *action);
void EgEquip_ResetActorPools(void);
s32 EgEquip_CheckSpecialActionCondition(const EgEquipWave3Actor *actor);
void EgEquip_ProcessDropAndDeathState(EgEquipWave3Actor *actor);
void EgEquip_UpdateEngageTurnState(EgEquipWave3Actor *actor, EgEquipWave3ActionState *action);

#endif /* EG_EQUIP_ACTION_STATE_ROOT_H */
