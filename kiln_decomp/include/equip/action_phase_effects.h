#ifndef EG_EQUIP_ACTION_PHASE_EFFECTS_H
#define EG_EQUIP_ACTION_PHASE_EFFECTS_H

#include "common.h"
#include <stddef.h>

typedef struct EgEquipW12Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgEquipW12Vec4;

typedef struct EgEquipW12DescAction {
    u8 bit_idx_00;
    u8 attach_id_01;
    u8 pad_02[0x0A];
    u16 duration_0c;
    u8 pad_0e[0x0A];
} EgEquipW12DescAction;

typedef struct EgEquipW12ActorDescriptor {
    u8 pad_00[0x16];
    s16 item_id_16;
    u8 pad_18[0x58];
    u8 wait_frames_70;
    u8 pad_71[0x03];
    f32 turn_rate_74;
    f32 anim_turn_rate_78;
    f32 alt_turn_rate_7c;
    EgEquipW12DescAction actions_80[4];
    u8 pad_e0[0x14];
    u16 attach_idx_f4;
    u8 pad_f6[0x32];
    f32 hover_offset_128;
    u8 pad_12c[0x0D];
    u8 hover_mode_139;
    u8 pad_13a[0x06];
    u8 anim_mod_140[0x10];
} EgEquipW12ActorDescriptor;

typedef struct EgEquipW12SlotLink {
    u8 pad_00[0x24];
    EgEquipW12ActorDescriptor *descriptor;
} EgEquipW12SlotLink;

typedef struct EgEquipW12AnimState {
    u8 pad_00[0x04];
    u8 anim_id;
    u8 pad_05;
    u16 frame;
    u16 frame_count;
} EgEquipW12AnimState;

typedef struct EgEquipW12Actor {
    EgEquipW12Vec4 pos;
    u8 pad_10[0x14];
    f32 angle;
    u8 pad_28[0xE8];
    EgEquipW12SlotLink *slot_link;
    u32 pad_114;
    EgEquipW12AnimState *anim_state;
    u8 pad_11c[0x88];
    f32 ground_y_1a4;
    u8 pad_1a8[0x49];
    u8 voice_id_1f1;
    u8 pad_1f2[0x16];
    f32 timer_208;
    u8 pad_20c[0x14];
} EgEquipW12Actor;

typedef struct EgEquipW12ActionState {
    u32 phase_mask_00;
    u8 pad_04[0x04];
    u8 mode_08;
    u8 status_09;
    u8 pad_0a[0x05];
    u8 hover_locked_0f;
    u8 pad_10[0x04];
    f32 angle_14;
    u8 pad_18[0x04];
    f32 timer_1c;
    u8 pad_20[0x24];
    f32 target_angle_44;
    f32 target_dist_48;
    u8 pad_4c[0x1A];
    u8 sub_flag_66;
    u8 submode_67;
    u8 pad_68;
    u8 timer_69;
    u8 sub_flag_6a;
    u8 pad_6b[0x05];
    f32 min_hover_y_70;
    u8 pad_74[0x40];
    u8 hover_action_idx_b4;
    u8 pad_b5;
    u8 attach_slot_b6;
    u8 pad_b7[0x05];
    f32 prev_timer_bc;
    f32 move_angle_c0;
    u8 pad_c4[0x2C];
} EgEquipW12ActionState;

typedef struct EgEquipW12EffectParam {
    u8 kind_00;
    u8 count_01;
    u8 max_sub_state_02;
    u8 cycle_mod_03;
    s16 spread_04;
    u16 pad_06;
} EgEquipW12EffectParam;

typedef struct EgEquipW12EffectSlot {
    u8 active;
    u8 sub_state;
    u8 state;
    u8 pad_03;
    EgEquipW12Actor *owner;
    u32 reserved_08;
    EgEquipW12EffectParam *param_ptr;
    EgEquipW12Vec4 position;
} EgEquipW12EffectSlot;

typedef struct EgEquipW12EffectSlotCfg {
    s32 slot_id;
    s32 param_a;
} EgEquipW12EffectSlotCfg;

typedef struct EgEquipW12GaugeConfig {
    EgEquipW12EffectSlotCfg effect_slots[16];
} EgEquipW12GaugeConfig;

STATIC_ASSERT(sizeof(EgEquipW12Vec4) == 0x10, "EgEquipW12Vec4 size");
STATIC_ASSERT(sizeof(EgEquipW12DescAction) == 0x18, "EgEquipW12DescAction size");
STATIC_ASSERT(offsetof(EgEquipW12ActorDescriptor, attach_idx_f4) == 0xF4, "attach_idx_f4 offset");
STATIC_ASSERT(offsetof(EgEquipW12ActorDescriptor, hover_offset_128) == 0x128, "hover_offset_128 offset");
STATIC_ASSERT(offsetof(EgEquipW12ActorDescriptor, hover_mode_139) == 0x139, "hover_mode_139 offset");
STATIC_ASSERT(offsetof(EgEquipW12ActorDescriptor, anim_mod_140) == 0x140, "anim_mod_140 offset");
STATIC_ASSERT(sizeof(EgEquipW12AnimState) == 0x0A, "EgEquipW12AnimState size");
STATIC_ASSERT(sizeof(EgEquipW12ActionState) == 0xF0, "EgEquipW12ActionState size");
STATIC_ASSERT(sizeof(EgEquipW12EffectParam) == 0x08, "EgEquipW12EffectParam size");
STATIC_ASSERT(sizeof(EgEquipW12EffectSlotCfg) == 0x08, "EgEquipW12EffectSlotCfg size");
STATIC_ASSERT(sizeof(EgEquipW12GaugeConfig) == 0x80, "EgEquipW12GaugeConfig size");

extern u32 g_egequip_default_state_id;
extern EgEquipW12EffectSlot g_egequip_effect_slots[16];
extern EgEquipW12GaugeConfig g_egfield_gauge_cfg;
extern u32 g_egequip_w12_effect_type_table[4];

extern s32 rand(void);
extern s32 ActiveVoice_IsPresent(s32 target_id);
extern void EgRender_FlushBuffers(u32 script_id, void *param);
extern s32 EgRender_DispatchEffectSlot(s32 mode, s32 param_a, s32 param_b, void *arg_a, void *arg_b);
extern void EgCore_TriggerEntityAttachment(EgEquipW12Actor *actor, s32 attach_id);
extern void EgCore_UpdateModelMatrixAndQuad(EgEquipW12Actor *actor, s32 anim_id);
extern s32 EgField_UpdateEntityAnim(EgEquipW12Actor *actor, s32 anim_id, s32 step_param);
extern s32 EgField_UpdateEntityAnimAlt(EgEquipW12Actor *actor, s32 anim_id, s32 step_param);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern s32 EgWorld_StepWrappedAngle(f32 *angle_out, f32 target_angle, f32 step);
extern f32 EgUtil_WrapAngle(f32 angle);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);
extern s32 EgScript_UpdateEquipDurability(s32 equip_slot, s32 mode, s32 amount);

extern void EgEquip_UpdateTargetActors(void);
extern s32 EgEquip_SelectMotionParity(const EgEquipW12ActionState *action);
extern s32 Equip_GetSlotAttribute(const EgEquipW12Actor *actor, const EgEquipW12ActionState *action, s32 slot_kind);
extern s32 EgEquip_CheckPrimaryMotionBounds(EgEquipW12Actor *actor, EgEquipW12ActionState *action);
extern s32 EgEquip_ApplyActionRootMotionAndAdvance(EgEquipW12Actor *actor, EgEquipW12ActionState *action, s32 play_anim);
extern s32 EgEquip_StepPhaseMotion(EgEquipW12Actor *actor, EgEquipW12ActionState *action, f32 rate);
extern s32 EgEquip_StepPrimaryMotion(EgEquipW12Actor *actor, EgEquipW12ActionState *action, f32 rate);
extern void EgEquip_StepActionTowardsAngle(EgEquipW12Actor *actor, EgEquipW12ActionState *action, f32 turn_rate);
extern s32 EgEquip_UpdateTimedMotion(EgEquipW12Actor *actor, EgEquipW12ActionState *action, s32 apply_transform);
extern void EgEquip_ApplyDefaultMotionStep(EgEquipW12Actor *actor, EgEquipW12ActionState *action);
extern void EgEquip_StepPrimaryActionAngleAndAdvance(EgEquipW12Actor *actor, EgEquipW12ActionState *action, f32 turn_rate);
extern s32 EgEquip_StepDescentMotion(EgEquipW12Actor *actor, EgEquipW12ActionState *action, f32 rate);
extern s32 EgEquip_StepAscentMotion(EgEquipW12Actor *actor, EgEquipW12ActionState *action, f32 rate);
extern s32 EgEquip_StepLungeMotion(EgEquipW12Actor *actor, EgEquipW12ActionState *action, f32 rate);

static inline f32 eg_equip_w12_f32_from_bits(u32 bits) {
    union {
        u32 u;
        f32 f;
    } conv;
    conv.u = bits;
    return conv.f;
}

static inline const EgEquipW12DescAction *eg_equip_w12_desc_action(
    const EgEquipW12ActorDescriptor *desc,
    u32 index
) {
    const u8 *base = (const u8 *)(const void *)desc;
    return (const EgEquipW12DescAction *)(const void *)(base + 0x80U + (index * 0x18U));
}

void EgEquip_UpdateTargetsAndEffects(void);
void EgEquip_UpdateEffectSlots(void);
s32 EgEquip_InitRandomFallbackTarget(EgEquipW12Actor *actor, EgEquipW12ActionState *action);
void EgEquip_TurnAndAdvanceAction(EgEquipW12Actor *actor, EgEquipW12ActionState *action, f32 turn_rate);
void EgEquip_UpdateTimedPhaseActionA(EgEquipW12Actor *actor, EgEquipW12ActionState *action);
void EgEquip_UpdateTimedPhaseActionB(EgEquipW12Actor *actor, EgEquipW12ActionState *action);
void EgEquip_StepPrimaryActionAndTrigger(EgEquipW12Actor *actor, EgEquipW12ActionState *action);
void EgEquip_UpdateActionPhaseDefault(EgEquipW12Actor *actor, EgEquipW12ActionState *action);
void EgEquip_UpdateActionPhaseTowardsAngle(EgEquipW12Actor *actor, EgEquipW12ActionState *action);
void EgEquip_UpdateHoverAction(EgEquipW12Actor *actor, EgEquipW12ActionState *action);
void EgEquip_StepAltMotionAndTrigger(EgEquipW12Actor *actor, EgEquipW12ActionState *action);
void EgEquip_FlushMissingVoice(EgEquipW12Actor *actor);
void EgEquip_ClearSlotEffects(const EgEquipW12Actor *actor);
s32 EgEquip_ScaleSlotDamageByAnim(const EgEquipW12Actor *actor, s32 value);
void EgEquip_UpdateActionPhaseAttack(EgEquipW12Actor *actor, EgEquipW12ActionState *action);

#endif /* EG_EQUIP_ACTION_PHASE_EFFECTS_H */
