#ifndef EG_EQUIP_ACTION_DECISION_H
#define EG_EQUIP_ACTION_DECISION_H

#include "common.h"

typedef struct EgEquipW10Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgEquipW10Vec4;

typedef struct EgEquipW10TargetGeometry {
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
} EgEquipW10TargetGeometry;

typedef struct EgEquipW10TimeWindow {
    f32 min_time;
    f32 max_time;
} EgEquipW10TimeWindow;

typedef struct EgEquipW10ActionState {
    u32 phase_mask_00;
    u8 reserved_04[4];
    u8 mode_08;
    u8 status_09;
    u8 alert_flag_0a;
    u8 reserved_0b;
    EgEquipW10TargetGeometry target_geom_0c;
    EgEquipW10TargetGeometry ally_geom_28;
    u8 reserved_44[0x22];
    u8 sub_flag_66;
    u8 submode_67;
    u8 alert_state_68;
    u8 reserved_69;
    u8 timer_6a;
    u8 reserved_6b[0x15];
    EgEquipW10TimeWindow windows_80[4];
    u8 reserved_a0[0x14];
    u8 field_b4;
    u8 override_mode_b5;
    u8 attach_slot_b6;
    u8 reserved_b7;
    u8 reserved_b8[8];
} EgEquipW10ActionState;

typedef struct EgEquipW10ActorDescriptor {
    u8 reserved_00[0x67];
    u8 counter_chance_67;
    u8 reserved_68[0x8E];
    u8 evade_cooldown_flag_f6;
    u8 counter_zone_f7;
    u8 reserved_f8[0x10];
    u8 aggro_flag_108;
    u8 reserved_109[0x2C];
    u8 force_alert_135;
    u8 reserved_136[0x0A];
} EgEquipW10ActorDescriptor;

typedef struct EgEquipW10Rig {
    u8 reserved_00[0x24];
    EgEquipW10ActorDescriptor *descriptor;
} EgEquipW10Rig;

typedef struct EgEquipW10Actor {
    EgEquipW10Vec4 pos;
    u8 reserved_10[0x14];
    f32 angle;
    u8 reserved_28[0xE8];
    EgEquipW10Rig *rig;
    u8 reserved_114[0x3C];
    s16 hit_state_150;
    s16 reserved_152;
    s16 damage_154;
    u8 reserved_156[0xCA];
} EgEquipW10Actor;

typedef struct EgEquipW10EntityB {
    EgEquipW10Vec4 pos;
    u8 reserved_10[0x1F0];
} EgEquipW10EntityB;

typedef struct EgEquipW10PlayerStatus {
    u8 reserved_00[0x40];
    u8 mode_40;
    u8 reserved_41[0xB7];
    EgEquipW10Actor *target_actor_f8;
    u8 reserved_fc[4];
} EgEquipW10PlayerStatus;

typedef struct EgEquipW10RenderActor {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgEquipW10RenderActor;

extern EgEquipW10Actor g_egfield_spawn_pos;
extern EgEquipW10EntityB *g_egboot_entity_b_list;
extern EgEquipW10Actor g_egboot_static_nodes_220[];
extern EgEquipW10PlayerStatus g_egfield_player_status;

extern f32 g_egequip_w10_engage_dist_limit;
extern f32 g_egequip_w10_ally_near_angle_limit;
extern f32 g_egequip_w10_ally_far_angle_limit;
extern f32 g_egequip_w10_partner_range_sq;

extern void EgEquip_ComputeTargetGeometry(EgEquipW10Actor *actor, const void *target_actor, EgEquipW10TargetGeometry *out_geom);
extern s32 EgEquip_ComputeEvadePoint(EgEquipW10Actor *actor, const void *target_actor, EgEquipW10ActionState *action, EgEquipW10TargetGeometry *geom);
extern s32 Equip_GetSlotAttribute(const EgEquipW10Actor *actor, const EgEquipW10ActionState *action, s32 slot_kind);
extern s32 EgEquip_SetupActionMoveProbe(EgEquipW10Actor *actor, EgEquipW10ActionState *action, s32 mode);
extern s32 EgEquip_ProcessActorDamageReaction(EgEquipW10Actor *actor, EgEquipW10ActionState *action, u8 aggro_flag);
extern f32 EgEquip_ComputeMaxAlertScore(const EgEquipW10Actor *actor);
extern void EgEquip_UpdateEntityVisualScale(EgEquipW10Actor *actor, EgEquipW10ActionState *action);
extern void EgEquip_SelectNextActionPhase(EgEquipW10Actor *actor, EgEquipW10ActionState *action);
extern void EgCore_TriggerEntityAttachment(EgEquipW10Actor *actor, s32 attach_id);
extern EgEquipW10RenderActor *EgRender_FindNthNearestActor(EgEquipW10Actor **actor_ref, s32 rank_index);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);
extern s32 rand(void);

s32 EgEquip_UpdateActionDecision(EgEquipW10Actor *actor, EgEquipW10ActionState *action);

static inline f32 eg_equip_w10_f32_from_bits(u32 bits) {
    union {
        u32 u;
        f32 f;
    } conv;
    conv.u = bits;
    return conv.f;
}

#endif /* EG_EQUIP_ACTION_DECISION_H */
