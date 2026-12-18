#ifndef EG_EQUIP_ACTION_PATTERN_ACTORS_H
#define EG_EQUIP_ACTION_PATTERN_ACTORS_H

#include "common.h"
#include <stddef.h>

#define EGEQUIP_W13_ACTOR_CAP 32

typedef struct EgEquipW13Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgEquipW13Vec4;

typedef struct EgEquipW13TargetGeometry {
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
} EgEquipW13TargetGeometry;

typedef struct EgEquipW13TimeWindow {
    f32 min_time;
    f32 max_time;
} EgEquipW13TimeWindow;

typedef struct EgEquipW13DescAction {
    u8 bit_idx_00;
    u8 attach_id_01;
    u8 pad_02[0x16];
} EgEquipW13DescAction;

typedef struct EgEquipW13ActorDescriptor {
    u8 pad_00[0x67];
    u8 counter_chance_67;
    u8 pad_68[0x18];
    EgEquipW13DescAction actions_80[4];
    u8 pad_e0[0x16];
    u8 evade_cooldown_flag_f6;
    u8 counter_zone_f7;
    u8 pad_f8[0x10];
    u8 aggro_flag_108;
    u8 pad_109[0x2B];
    u8 persist_mode_a_134;
    u8 persist_mode_b_135;
    u8 persist_mode_c_136;
    u8 pad_137;
    u8 pad_138[0x05];
    u8 visual_flag_13d;
    u8 skip_vertical_13e;
    u8 pad_13f;
} EgEquipW13ActorDescriptor;

typedef struct EgEquipW13AnimState {
    u8 pad_00[0x04];
    u8 anim_id;
    u8 pad_05;
    u16 frame;
    u16 frame_count;
} EgEquipW13AnimState;

typedef struct EgEquipW13SlotLink {
    u16 pad_00;
    s16 kind_id_02;
    u8 pad_04[0x20];
    EgEquipW13ActorDescriptor *descriptor;
    void *script_data_28;
} EgEquipW13SlotLink;

typedef struct EgEquipW13PushWork {
    f32 x;
    f32 ground_y;
    f32 z;
    f32 w;
    u8 collision_flag;
    u8 pad_11[0x0E];
    u8 ground_state_1f;
} EgEquipW13PushWork;

typedef struct EgEquipW13ScriptStream {
    u32 words[4];
} EgEquipW13ScriptStream;

typedef struct EgEquipW13Actor {
    EgEquipW13Vec4 pos;
    EgEquipW13Vec4 prev_pos;
    u32 pad_20;
    f32 angle;
    u8 pad_28[0x08];
    EgEquipW13Vec4 scale;
    u8 pad_40[0xC0];
    f32 color_rgba[4];
    EgEquipW13SlotLink *slot_link;
    u32 pad_114;
    EgEquipW13AnimState *anim_state;
    void *fade_ctrl_11c;
    u8 pad_120[0x1F];
    u8 visual_flag_13f;
    u8 pad_140;
    u8 faction_kind_141;
    u8 culled_142;
    u8 hidden_143;
    u8 pad_144[0x0C];
    s16 hit_state_150;
    s16 pad_152;
    s16 damage_154;
    u8 pad_156[0x4A];
    EgEquipW13PushWork push_work_1a0;
    u8 pad_1c0[0x14];
    f32 surface_y_1d4;
    u8 pad_1d8[0x08];
    EgEquipW13ScriptStream script_stream_1e0;
    u8 pad_1f0[0x14];
    f32 turn_speed_204;
    f32 target_angle_208;
    u8 pad_20c[0x05];
    u8 lock_motion_211;
    s8 spawn_blocked_212;
    u8 pad_213[0x0D];
} EgEquipW13Actor;

typedef struct EgEquipW13ActionState {
    u32 phase_mask_00;
    u8 pad_04[0x04];
    u8 mode_08;
    u8 status_09;
    u8 pad_0a[0x02];
    EgEquipW13TargetGeometry target_geom_0c;
    u8 pad_28[0x3B];
    u8 color_timer_63;
    u8 pad_64[0x02];
    u8 sub_flag_66;
    u8 submode_67;
    u8 pad_68[0x02];
    u8 timer_6a;
    u8 pad_6b[0x11];
    f32 scale_7c;
    EgEquipW13TimeWindow windows_80[4];
    u32 saved_frame_a0;
    u8 pad_a4[0x10];
    u8 pad_b4;
    u8 override_mode_b5;
    u8 attach_slot_b6;
    u8 pad_b7[0x39];
} EgEquipW13ActionState;

typedef struct EgEquipW13PlayerStatus {
    u8 pad_00[0x40];
    u8 mode_40;
    u8 pad_41[0xB7];
    EgEquipW13Actor *target_actor_f8;
    u8 pad_fc[0x04];
} EgEquipW13PlayerStatus;

typedef struct EgEquipW13PartyStatus {
    u32 parity;
    u8 pad_04[0x7F];
    u8 slot_83[2][8];
    u8 pad_93;
} EgEquipW13PartyStatus;

typedef struct EgEquipW13InvItem {
    u8 pad_00[0x40];
    u8 equip_tier_40;
} EgEquipW13InvItem;

typedef struct EgEquipW13EnvMatrices {
    u8 pad_00[0xD0];
    EgEquipW13Vec4 cam_rot;
} EgEquipW13EnvMatrices;

typedef void (*EgEquipW13ActionHandler)(EgEquipW13Actor *actor, EgEquipW13ActionState *action);
typedef s32 (*EgEquipW13PatternStepFn)(EgEquipW13Actor *actor, EgEquipW13ActionState *action);
typedef void (*EgEquipW13PatternInitFn)(EgEquipW13Actor *actor);

typedef struct EgEquipW13PatternEntry {
    EgEquipW13PatternStepFn step_fn;
    EgEquipW13PatternInitFn init_fn;
} EgEquipW13PatternEntry;

STATIC_ASSERT(sizeof(EgEquipW13Vec4) == 0x10, "EgEquipW13Vec4 size");
STATIC_ASSERT(sizeof(EgEquipW13TargetGeometry) == 0x1C, "EgEquipW13TargetGeometry size");
STATIC_ASSERT(sizeof(EgEquipW13TimeWindow) == 0x08, "EgEquipW13TimeWindow size");
STATIC_ASSERT(sizeof(EgEquipW13DescAction) == 0x18, "EgEquipW13DescAction size");
STATIC_ASSERT(sizeof(EgEquipW13ActorDescriptor) == 0x140, "EgEquipW13ActorDescriptor size");
STATIC_ASSERT(sizeof(EgEquipW13AnimState) == 0x0A, "EgEquipW13AnimState size");
STATIC_ASSERT(sizeof(EgEquipW13PushWork) == 0x20, "EgEquipW13PushWork size");
STATIC_ASSERT(sizeof(EgEquipW13ScriptStream) == 0x10, "EgEquipW13ScriptStream size");
STATIC_ASSERT(sizeof(EgEquipW13ActionState) == 0xF0, "EgEquipW13ActionState size");
STATIC_ASSERT(offsetof(EgEquipW13ActionState, target_geom_0c) == 0x0C, "target_geom_0c offset");
STATIC_ASSERT(offsetof(EgEquipW13ActionState, windows_80) == 0x80, "windows_80 offset");
STATIC_ASSERT(offsetof(EgEquipW13ActionState, attach_slot_b6) == 0xB6, "attach_slot_b6 offset");
STATIC_ASSERT(sizeof(EgEquipW13PartyStatus) == 0x94, "EgEquipW13PartyStatus size");
STATIC_ASSERT(offsetof(EgEquipW13PartyStatus, slot_83) == 0x83, "slot_83 offset");
STATIC_ASSERT(sizeof(EgEquipW13EnvMatrices) == 0xE0, "EgEquipW13EnvMatrices size");

extern EgEquipW13Actor g_egfield_spawn_pos;
extern EgEquipW13PlayerStatus g_egfield_player_status;
extern EgEquipW13PartyStatus g_egcore_party_status;
extern EgEquipW13InvItem *g_egscript_inventory_blocks[];
extern s32 g_egcore_overlay_locked;
extern EgEquipW13Actor g_egboot_static_nodes_220[];
extern EgEquipW13ActionState g_egcore_model_specs[];
extern EgEquipW13EnvMatrices g_egfield_env_matrices;

extern EgEquipW13ActionHandler g_egequip_w13_action_handlers_c[];
extern EgEquipW13PatternEntry g_egequip_w13_pattern_table[];
extern f32 g_egequip_w13_front_angle_a;
extern f32 g_egequip_w13_front_angle_b;
extern f32 g_egequip_w13_counter_dist_limit;
extern f32 g_egequip_w13_counter_angle_a;
extern f32 g_egequip_w13_counter_angle_b;
extern f32 g_egequip_w13_counter_angle_c;
extern f32 g_egequip_w13_counter_angle_d;
extern f32 g_egequip_w13_cull_dist_limit;
extern f32 g_egequip_w13_cull_angle_limit;

extern s32 rand(void);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);
extern void EgCore_TriggerEntityAttachment(EgEquipW13Actor *actor, s32 attach_id);
extern void EgEquip_ComputeTargetGeometry(
    const EgEquipW13Actor *src_actor,
    const EgEquipW13Actor *dst_actor,
    EgEquipW13TargetGeometry *out_geom);
extern s32 EgEquip_ComputeEvadePoint(
    const EgEquipW13Actor *actor,
    const EgEquipW13Actor *target_actor,
    const EgEquipW13ActionState *action,
    EgEquipW13TargetGeometry *geom);
extern s32 EgEquip_ProcessActorDamageReaction(EgEquipW13Actor *actor, EgEquipW13ActionState *action, u8 aggro_flag);
extern void EgEquip_UpdateEntityVisualScale(EgEquipW13Actor *actor, const EgEquipW13ActionState *action);
extern void EgField_UpdateAndResolveCollisions(
    EgEquipW13Actor *actor,
    EgEquipW13PushWork *push_work,
    f32 target_angle,
    f32 turn_speed);
extern void EgWorld_ReleaseEntitySound(EgEquipW13Actor *actor);
extern void EgEquip_ResetActorEquipState(EgEquipW13Actor *actor, EgEquipW13ActionState *action, s32 increment_active);
extern void EgEquip_UpdateActorVerticalAndCollision(EgEquipW13Actor *actor);
extern s32 EgEquip_CheckActionRangeAndAnim(const EgEquipW13Actor *actor, EgEquipW13ActionState *action);
extern s32 EgEquip_ApplyActionRootMotionAndAdvance(EgEquipW13Actor *actor, EgEquipW13ActionState *action, s32 play_anim);
extern void EgCombat_DispatchUnitEvent(
    EgEquipW13Actor *actor,
    s32 anim_id,
    s32 frame,
    const EgEquipW13ScriptStream *stream);
extern void EgEquip_TrySpawnActiveLayerActor(void);
extern void EgEquip_TryRecallSavedPose(EgEquipW13Actor *actor, EgEquipW13ActionState *action);
extern void EgField_UpdateOcclusionFade(
    const EgEquipW13Actor *actor,
    const EgEquipW13PushWork *push_work,
    void *fade_ctrl);
extern void EgWorld_ClearEquipAlertCount(void);

static inline const EgEquipW13DescAction *eg_equip_w13_desc_action(
    const EgEquipW13ActorDescriptor *desc,
    u32 index
) {
    return &desc->actions_80[index];
}

s32 EgEquip_StepActionPatternC(EgEquipW13Actor *actor, EgEquipW13ActionState *action);
void EgEquip_UpdateAllActors(void);

#endif /* EG_EQUIP_ACTION_PATTERN_ACTORS_H */
