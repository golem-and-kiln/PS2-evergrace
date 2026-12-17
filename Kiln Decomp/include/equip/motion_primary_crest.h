#ifndef EG_EQUIP_MOTION_PRIMARY_CREST_H
#define EG_EQUIP_MOTION_PRIMARY_CREST_H

#include "common.h"

typedef struct EgEquipVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgEquipVec4;

typedef struct EgEquipTransform {
    f32 angle;
    u8 padding_04[8];
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
} EgEquipTransform;

typedef struct EgEquipScaleConfig {
    u8 padding_00[0x63];
    u8 skip_color_reset;
    u8 padding_64[0x18];
    f32 target_scale;
} EgEquipScaleConfig;

typedef struct EgEquipMotionRange {
    f32 min_value;
    f32 max_value;
} EgEquipMotionRange;

typedef struct EgEquipMotionPhase {
    u8 padding_00[2];
    u8 bound_index;
    s8 direction;
    f32 target_angle;
    f32 timer;
} EgEquipMotionPhase;

typedef struct EgEquipMotionState {
    u32 flags;
    u8 padding_04[5];
    u8 status;
    u8 padding_0a[10];
    f32 step_amount;
    u8 padding_18[4];
    f32 primary_value;
    u8 padding_20[0x18];
    f32 secondary_value;
    u8 padding_3c[0x38];
    f32 decay_rate;
    u8 padding_78[8];
    EgEquipMotionRange bounds[6];
    u8 padding_b0[4];
    EgEquipMotionPhase phase;
} EgEquipMotionState;

typedef struct EgEquipEntityDescriptor {
    u8 padding_00[0x14];
    u32 motion_param;
    u8 padding_18[0x60];
    f32 speed_scale;
    u8 padding_7c[0x78];
    u16 bound_index;
    u8 padding_f6[0x3E];
    u8 inactive_flag;
    u8 padding_135[8];
    u8 visual_flag;
    u8 padding_13e[2];
} EgEquipEntityDescriptor;

typedef struct EgEquipEntitySlotLink {
    u8 padding_00[0x24];
    EgEquipEntityDescriptor *descriptor;
} EgEquipEntitySlotLink;

typedef struct EgEquipEntity {
    u8 padding_00[0x24];
    EgEquipTransform transform;
    u8 padding_3c[0xC4];
    f32 color_rgba[4];
    EgEquipEntitySlotLink *slot_link;
    u8 padding_114[0x28];
    s16 record_index;
    u8 padding_13e;
    u8 visual_flag;
    u8 padding_140[0xD2];
    s8 ready_state;
} EgEquipEntity;

typedef struct EgEquipEffectSlot {
    u8 active;
    u8 sub_state;
    u8 state;
    u8 padding_03;
    EgEquipEntity *owner;
    u32 reserved_08;
    u32 *param_ptr;
    EgEquipVec4 position;
} EgEquipEffectSlot;

typedef struct EgEquipEntityRecord {
    u8 padding_00[0x6B];
    u8 reset_active_6b;
    u8 padding_6c[0x48];
    union {
        struct {
            u8 primary_flag;
            u8 secondary_flag;
        };
        u16 state_reset_b4;
    };
    u8 padding_b6[0x3A];
} EgEquipEntityRecord;

typedef struct EgEquipFlagState {
    u8 padding_00[0x50];
    u32 primary_flags[4];
    u32 secondary_flags[4];
} EgEquipFlagState;

extern EgEquipFlagState g_egcore_hud_overlay;
extern EgEquipEffectSlot g_egequip_effect_slots[16];
extern EgEquipEntityRecord g_egcore_model_specs[];
extern f32 g_egequip_speed_multiplier;
extern f32 g_egequip_scale_step;
extern s32 g_egequip_active_count;

s32 EgEquip_ApplyActionRootMotionAndAdvance(void *entity, void *motion, s32 play_anim);
f32 EgWorld_StepWrappedAngle(void *angle_or_transform, f32 target_angle, f32 rate);
f32 EgUtil_WrapAngle(f32 angle);
s32 rand(void);

void EgEquip_UpdateEntityVisualScale(EgEquipEntity *entity, const EgEquipScaleConfig *config);
s32 EgEquip_CheckPrimaryMotionBounds(EgEquipEntity *entity, EgEquipMotionState *motion);
void EgEquip_SetEntityRecordFlags(EgEquipEntity *entity, u8 primary_flag, u8 secondary_flag);
void EgEquip_IncrementActiveCount(EgEquipEntity *entity);
void EgEquip_SetPrimaryCrestFlag(s32 flag_index);
u32 EgEquip_TestPrimaryCrestFlag(s32 flag_index);
void EgEquip_SetSecondaryCrestFlag(s32 flag_index);
void EgEquip_AllocEffectSlot(EgEquipEntity *entity, const EgEquipVec4 *position);
s32 EgEquip_CheckSecondaryMotionBounds(EgEquipEntity *entity, EgEquipMotionState *motion);
s32 EgEquip_SelectMotionParity(const EgEquipMotionState *motion);
s32 EgEquip_UpdateTimedMotion(EgEquipEntity *entity, EgEquipMotionState *motion, s32 apply_transform);
void EgEquip_StepPrimaryMotion(EgEquipEntity *entity, EgEquipMotionState *motion, f32 rate);
void EgEquip_ApplyDefaultMotionStep(EgEquipEntity *entity, EgEquipMotionState *motion);
s32 EgEquip_ResolveMotionDirection(EgEquipEntity *entity, const EgEquipMotionState *motion, f32 target_angle);
void EgEquip_StepPhaseMotion(EgEquipEntity *entity, EgEquipMotionState *motion, f32 rate);

#endif /* EG_EQUIP_MOTION_PRIMARY_CREST_H */
