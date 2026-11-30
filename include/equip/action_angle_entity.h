#ifndef EG_EQUIP_ACTION_ANGLE_ENTITY_H
#define EG_EQUIP_ACTION_ANGLE_ENTITY_H

#include "common.h"
#include "equip/actors_target_attack.h"

struct EgFieldEntity;

typedef struct EgEquipW6AnimCtrl {
    u8 reserved_00[0x04];
    u8 anim_id;
    u8 reserved_05;
    u16 current_frame;
    u16 target_frame;
} EgEquipW6AnimCtrl;

typedef struct EgEquipW6SlotDesc {
    u8 reserved_00[0x78];
    f32 rot_rate_78;
} EgEquipW6SlotDesc;

typedef struct EgEquipW6SlotLink {
    u8 reserved_00[0x02];
    s16 kind_02;
    u8 reserved_04[0x20];
    EgEquipW6SlotDesc *descriptor;
} EgEquipW6SlotLink;

typedef struct EgEquipW6ActorView {
    u8 reserved_000[0x110];
    EgEquipW6SlotLink *slot_link;
    u32 reserved_114;
    EgEquipW6AnimCtrl *anim_ctrl;
    u8 reserved_11c[0x20];
    s16 record_index;
    u8 reserved_13e[0xB2];
    u8 state_1f0;
} EgEquipW6ActorView;

typedef struct EgEquipW6MotionView {
    u32 flags;
    u8 reserved_04[0x04];
    u8 mode_08;
    u8 anim_id_09;
    u8 reserved_0a[0x04];
    u8 flag_0e;
    u8 reserved_0f[0x05];
    f32 angle_14;
    u8 reserved_18[0x18];
    f32 angle_30;
    u8 reserved_34[0x32];
    u8 timer_66;
    u8 active_67;
    u8 reserved_68[0x02];
    u8 sub_flag_6a;
    u8 reserved_6b[0x4D];
    f32 move_speed_b8;
} EgEquipW6MotionView;

typedef struct EgEquipW6ModelSpec {
    u8 reserved_00[0x6B];
    u8 flag_6b;
    u8 reserved_6c[0x48];
    u16 flag_b4;
    u8 reserved_b6[0x3A];
} EgEquipW6ModelSpec;

extern EgEquipW6ModelSpec g_egcore_model_specs[];
extern f32 g_egequip_deg_to_rad_ca10;

extern s32 EgField_UpdateEntityAnim(struct EgFieldEntity *entity, s32 anim_id, s32 step_param);
extern f32 EgWorld_StepWrappedAngle(f32 *angle_out, f32 target_angle, f32 step);
extern s32 EgEquip_ResolveMotionDirection(EgEquipEntity *entity, const EgEquipMotionState *motion, f32 target_angle);
extern s32 EgEquip_ApplyActionRootMotionAndAdvance(EgEquipActor *actor, EgEquipWave3ActionState *action, s32 play_anim);
extern void EgEquip_ResetActorModelState(EgEquipWave5Actor *actor);

s32 EgEquip_ReturnZero(void);
void EgEquip_ClearModelSpecSlot(EgEquipWave5Actor *actor);
void EgEquip_MarkActorRewardClear(EgEquipWave5Actor *actor);
void EgEquip_ResetFinishedEntityAnim(EgEquipActor *actor, EgEquipMotionState *motion);
s32 EgEquip_TryFinishEntityAction(EgEquipWave3Actor *actor, EgEquipWave3ActionState *action, f32 turn_rate);
void EgEquip_StepActionTowardsAngle(EgEquipEntity *entity, EgEquipMotionState *motion, f32 turn_rate);
s32 EgEquip_StepSubActionAngleAndAdvance(EgEquipEntity *entity, EgEquipMotionState *motion, f32 turn_rate);
void EgEquip_StepPrimaryActionAngleAndAdvance(EgEquipEntity *entity, EgEquipMotionState *motion, f32 turn_rate);
void EgEquip_DispatchSubActionPhase(EgEquipWave5Actor *actor, EgEquipWave5ActionState *action);

#endif /* EG_EQUIP_ACTION_ANGLE_ENTITY_H */
