#ifndef EG_EQUIP_PATTERN_DAMAGE_REACTION_H
#define EG_EQUIP_PATTERN_DAMAGE_REACTION_H

#include "common.h"

typedef struct EgEquipW14ActorDescriptor {
    u8 pad_00[0xF6];
    u8 evade_cooldown_flag_f6;
    u8 counter_zone_f7;
    u8 pad_f8[0x3D];
    u8 no_break_steal_135;
    u8 pad_136[0x0A];
} EgEquipW14ActorDescriptor;

typedef struct EgEquipW14SlotLink {
    u16 pad_00;
    s16 kind_id_02;
    u8 pad_04[0x20];
    EgEquipW14ActorDescriptor *descriptor;
} EgEquipW14SlotLink;

typedef union EgEquipW14HitState {
    u64 raw64;
    struct {
        u16 flags_150;
        u16 flags_152;
        s16 damage_154;
        u16 pad_156;
    } parts;
} EgEquipW14HitState;

typedef struct EgEquipW14Actor {
    u8 pad_00[0x24];
    f32 angle;
    u8 pad_28[0xD8];
    f32 color_rgba[4];
    EgEquipW14SlotLink *slot_link;
    u8 pad_114[0x3C];
    EgEquipW14HitState hit_150;
    u8 pad_158[0xA8];
    s16 max_hp_200;
    u8 pad_202[0x1E];
} EgEquipW14Actor;

typedef struct EgEquipW14TargetGeometry {
    u8 slot_00;
    u8 kind_01;
    u8 evade_valid_02;
    u8 evade_flag_03;
    f32 pitch_04;
    f32 yaw_08;
    f32 dist_xz_0c;
    f32 dist_3d_10;
    f32 evade_x_14;
    f32 evade_z_18;
} EgEquipW14TargetGeometry;

typedef struct EgEquipW14ActionState {
    u8 pad_00[0x08];
    u8 mode_08;
    u8 status_09;
    u8 hit_reacted_0a;
    u8 pad_0b;
    EgEquipW14TargetGeometry target_geom_0c;
    u8 pad_28[0x3A];
    u8 guard_timer_62;
    u8 color_timer_63;
    s16 hp_64;
    u8 pad_66[0x05];
    u8 clear_hit_on_react_6b;
    u8 pad_6c[0x84];
} EgEquipW14ActionState;

typedef struct EgEquipW14PlayerStatus {
    u8 pad_00[0x40];
    u8 mode_40;
    u8 pad_41[0x32];
    s8 state_73;
    u8 pad_74[0x8C];
} EgEquipW14PlayerStatus;

typedef struct EgEquipW14PartyStatus {
    u32 parity;
    u8 pad_04[0x7F];
    u8 slot_83[2][8];
    u8 pad_93;
} EgEquipW14PartyStatus;

typedef struct EgEquipW14InvItem {
    u8 pad_00[0x40];
    u8 equip_tier_40;
} EgEquipW14InvItem;

typedef s32 (*EgEquipW14PatternStepFn)(EgEquipW14Actor *actor, EgEquipW14ActionState *action);
typedef void (*EgEquipW14PatternInitFn)(EgEquipW14Actor *actor);

typedef struct EgEquipW14PatternEntry {
    EgEquipW14PatternStepFn step_fn;
    EgEquipW14PatternInitFn init_fn;
} EgEquipW14PatternEntry;

STATIC_ASSERT(sizeof(EgEquipW14ActorDescriptor) == 0x140, "EgEquipW14ActorDescriptor size");
STATIC_ASSERT(offsetof(EgEquipW14ActorDescriptor, evade_cooldown_flag_f6) == 0xF6, "evade_cooldown_flag_f6 offset");
STATIC_ASSERT(offsetof(EgEquipW14ActorDescriptor, counter_zone_f7) == 0xF7, "counter_zone_f7 offset");
STATIC_ASSERT(offsetof(EgEquipW14ActorDescriptor, no_break_steal_135) == 0x135, "flag_135 offset");
STATIC_ASSERT(sizeof(EgEquipW14HitState) == 0x08, "EgEquipW14HitState size");
STATIC_ASSERT(sizeof(EgEquipW14TargetGeometry) == 0x1C, "EgEquipW14TargetGeometry size");
STATIC_ASSERT(sizeof(EgEquipW14ActionState) == 0xF0, "EgEquipW14ActionState size");
STATIC_ASSERT(offsetof(EgEquipW14ActionState, target_geom_0c) == 0x0C, "target_geom_0c offset");
STATIC_ASSERT(offsetof(EgEquipW14ActionState, guard_timer_62) == 0x62, "guard_timer_62 offset");
STATIC_ASSERT(offsetof(EgEquipW14ActionState, color_timer_63) == 0x63, "color_timer_63 offset");
STATIC_ASSERT(offsetof(EgEquipW14ActionState, hp_64) == 0x64, "hp_64 offset");
STATIC_ASSERT(offsetof(EgEquipW14ActionState, clear_hit_on_react_6b) == 0x6B, "flag_6b offset");
STATIC_ASSERT(sizeof(EgEquipW14PlayerStatus) == 0x100, "EgEquipW14PlayerStatus size");
STATIC_ASSERT(offsetof(EgEquipW14PlayerStatus, mode_40) == 0x40, "mode_40 offset");
STATIC_ASSERT(offsetof(EgEquipW14PlayerStatus, state_73) == 0x73, "state_73 offset");
STATIC_ASSERT(sizeof(EgEquipW14PartyStatus) == 0x94, "EgEquipW14PartyStatus size");
STATIC_ASSERT(offsetof(EgEquipW14PartyStatus, slot_83) == 0x83, "slot_83 offset");
STATIC_ASSERT(sizeof(EgEquipW14InvItem) == 0x41, "EgEquipW14InvItem size");

extern EgEquipW14PlayerStatus g_egfield_player_status;
extern EgEquipW14PartyStatus g_egcore_party_status;
extern EgEquipW14InvItem *g_egscript_inventory_blocks[];
extern EgEquipW14PatternEntry g_egequip_w13_pattern_table[];

extern f32 g_egequip_w14_counter_angle_a;
extern f32 g_egequip_w14_counter_angle_b;
extern f32 g_egequip_w14_counter_angle_c;
extern f32 g_egequip_w14_counter_angle_d;

extern void EgCore_UpdateActorAttachStatus(EgEquipW14Actor *actor, s32 new_status);
extern void EgCore_RegisterActorAttachment(EgEquipW14Actor *actor, s32 param_id);
extern void EgAnim_HealPlayerPercent(s32 percent);
extern void EgEquip_TryBreakOrStealTarget(
    const EgEquipW14Actor *actor,
    const EgEquipW14ActionState *action_unused,
    s32 mode,
    s32 param);
extern s32 EgEquip_SetupChargeMovePhase(
    const EgEquipW14Actor *actor,
    EgEquipW14ActionState *action,
    s32 step_count);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);

void EgEquip_InitActorByPattern(EgEquipW14Actor *actor);
s32 EgEquip_ProcessActorDamageReaction(EgEquipW14Actor *actor, EgEquipW14ActionState *action, u8 aggro_flag);

#endif /* EG_EQUIP_PATTERN_DAMAGE_REACTION_H */
