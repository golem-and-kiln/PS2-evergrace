#ifndef EG_SCRIPT_ACTION_MOTION_CALC_H
#define EG_SCRIPT_ACTION_MOTION_CALC_H

#include "common.h"

typedef struct EgScriptW9Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgScriptW9Vec4;

typedef struct EgScriptW9Bone {
    u8 data[0xC0];
} EgScriptW9Bone;

typedef struct EgScriptW9AnimState {
    EgScriptW9Bone *bones_00;
    u8 state_04;
    u8 pad_05;
    u16 frame_06;
    u16 duration_08;
    u8 pad_0a[2];
} EgScriptW9AnimState;

typedef struct EgScriptW9ActionEntry {
    u8 anim_00;
    u8 pad_01;
    u8 pad_02[0x0A];
    u8 action_0c;
    u8 pad_0d[0x0B];
} EgScriptW9ActionEntry;

STATIC_ASSERT(sizeof(EgScriptW9ActionEntry) == 0x18, "EgScriptW9ActionEntry size");

typedef struct EgScriptW9ModelConfig {
    u8 pad_00[0x74];
    f32 turn_rate_74;
    f32 anim_turn_rate_78;
    u8 pad_7c[4];
    EgScriptW9ActionEntry entries_80[8];
} EgScriptW9ModelConfig;

typedef struct EgScriptW9ModelData {
    u8 pad_00[2];
    s16 kind_02;
    u8 pad_04[0x20];
    EgScriptW9ModelConfig *config_24;
} EgScriptW9ModelData;

typedef struct EgScriptW9Actor {
    EgScriptW9Vec4 pos_00;
    EgScriptW9Vec4 prev_pos_10;
    EgScriptW9Vec4 rot_20;
    u8 pad_30[0xD0];
    f32 color_100;
    f32 color_104;
    f32 color_108;
    f32 color_10c;
    EgScriptW9ModelData *model_data_110;
    u32 pad_114;
    EgScriptW9AnimState *anim_118;
    u8 pad_11c[0x20];
    s16 actor_id_13c;
    u8 pad_13e;
    u8 gif_render_mode_13f;
    u8 pad_140[0x10];
    u64 flags_150;
    s32 timer_158;
    u8 pad_15c[0x48];
    f32 ground_y_1a4;
    u8 pad_1a8[0x10];
    f32 target_yaw_1b8;
    u8 pad_1bc[0x34];
    u8 mode_1f0;
    u8 pad_1f1[0x0F];
} EgScriptW9Actor;

typedef struct EgScriptW9ModelSpec {
    u8 pad_00[0x28];
    u8 slot_28;
    u8 mode_29;
    u8 pad_2a[0x41];
    u8 reset_active_6b;
    u8 pad_6c[0x84];
} EgScriptW9ModelSpec;

STATIC_ASSERT(sizeof(EgScriptW9ModelSpec) == 0xF0, "EgScriptW9ModelSpec size");

typedef struct EgScriptW9State {
    u32 flags_00;
    u8 pad_04[4];
    u8 prev_phase_08;
    u8 phase_09;
    u8 pad_0a;
    u8 pivot_turn_enabled_0b;
    u8 pad_0c[8];
    f32 angle_14;
    f32 dist_18;
    f32 dist_1c;
    u8 pad_20[0x10];
    f32 target_angle_30;
    u8 pad_34[0x32];
    u8 action_active_66;
    u8 sub_67;
    u8 pad_68;
    u8 step_count_69;
    u8 action_6a;
    u8 pad_6b[0x4B];
    u8 mode_b6;
    u8 pad_b7[0x19];
    u8 use_target_yaw_d0;
    u8 pad_d1[7];
    u8 phase_d8;
    u8 pad_d9[3];
    u32 timer_dc;
    f32 strafe_yaw_e0;
    u8 pad_e4[4];
} EgScriptW9State;

STATIC_ASSERT(sizeof(EgScriptW9State) == 0xE8, "EgScriptW9State size");

typedef struct EgScriptW9ActorGroupRow {
    u32 slots[10];
} EgScriptW9ActorGroupRow;

STATIC_ASSERT(sizeof(EgScriptW9ActorGroupRow) == 0x28, "EgScriptW9ActorGroupRow size");

typedef union EgScriptW9ActorGroupTable {
    EgScriptW9ActorGroupRow rows[1];
    u8 bytes[1];
} EgScriptW9ActorGroupTable;

typedef struct EgScriptW9ActorSlotEntry {
    u32 word0;
    u8 pad_04;
    u8 broken_05;
    u16 val_06;
} EgScriptW9ActorSlotEntry;

STATIC_ASSERT(sizeof(EgScriptW9ActorSlotEntry) == 8, "EgScriptW9ActorSlotEntry size");

/* External canonical globals (from symbol_addrs.txt) */
extern EgScriptW9Actor g_egfield_spawn_pos;
extern EgScriptW9Actor *g_egboot_entity_b_list;
extern s32 g_egboot_entity_b_count;
extern s32 g_egequip_reward_table;
extern EgScriptW9ModelSpec g_egcore_model_specs[];
extern EgScriptW9ActorGroupTable *g_egactor_group_table;
extern EgScriptW9ActorSlotEntry g_egactor_slot_entries[];

/* New Wave 9 globals */
extern f32 g_egscript_w9_stage2_spawn_x;             /* 0x0032AAA0 */
extern f32 g_egscript_w9_stage2_spawn_y;             /* 0x0032AAA4 */
extern f32 g_egscript_w9_stage2_spawn_z;             /* 0x0032AAA8 */
extern f32 g_egscript_w9_timed_turn_deg_to_rad_a;    /* 0x0032AAD4 */
extern f32 g_egscript_w9_timed_turn_deg_to_rad_b;    /* 0x0032AAD8 */
extern f32 g_egscript_w9_dive_angle_limit;           /* 0x0032AB34 */
extern f32 g_egscript_w9_pivot_turn_thresh_pos;      /* 0x0032ABF8 */
extern f32 g_egscript_w9_pivot_turn_thresh_neg;      /* 0x0032ABFC */
extern f32 g_egscript_w9_pivot_turn_step_pos;        /* 0x0032AC00 */
extern f32 g_egscript_w9_pivot_turn_step_neg;        /* 0x0032AC04 */
extern f32 g_egscript_w9_pivot_deg_to_rad;           /* 0x0032AC08 */
extern f32 g_egscript_w9_pivot_chase_dist_limit;     /* 0x0032AC0C */
extern f32 g_egscript_w9_mode_turn_deg_to_rad;       /* 0x0032AC44 */
extern f32 g_egscript_w9_retreat_weight_a_pi;        /* 0x0032ACE0 */
extern f32 g_egscript_w9_retreat_weight_a_rand;      /* 0x0032ACE4 */
extern f32 g_egscript_w9_retreat_weight_a_dist;      /* 0x0032ACE8 */
extern f32 g_egscript_w9_retreat_weight_a_far_bias;  /* 0x0032ACEC */
extern f32 g_egscript_w9_retreat_weight_a_near_bias; /* 0x0032ACF0 */
extern f32 g_egscript_w9_backstep_drift_deg_to_rad;  /* 0x0032AD48 */
extern f32 g_egscript_w9_backstep_drift_pi;          /* 0x0032AD4C */
extern f32 g_egscript_w9_backstep_drift_min_step;    /* 0x0032AD50 */
extern f32 g_egscript_w9_forward_step_deg_to_rad;    /* 0x0032AD54 */
extern f32 g_egscript_w9_forward_step_min_step;      /* 0x0032AD58 */
extern f32 g_egscript_w9_forward_step_pi;            /* 0x0032AD5C */
extern f32 g_egscript_w9_retreat_weight_b_pi;        /* 0x0032ADAC */
extern f32 g_egscript_w9_retreat_weight_b_rand;      /* 0x0032ADB0 */
extern f32 g_egscript_w9_retreat_weight_b_dist;      /* 0x0032ADB4 */
extern f32 g_egscript_w9_retreat_weight_b_far_bias;  /* 0x0032ADB8 */
extern f32 g_egscript_w9_retreat_weight_b_near_bias; /* 0x0032ADBC */
extern f32 g_egscript_w9_backpedal_turn_pi;          /* 0x0032AE4C */
extern f32 g_egscript_w9_backpedal_turn_deg_to_rad;  /* 0x0032AE50 */
extern f32 g_egscript_w9_forward_turn_deg_to_rad;    /* 0x0032AE54 */
extern f32 g_egscript_w9_forward_turn_pi;            /* 0x0032AE58 */
extern f32 g_egscript_w9_half_pi_retreat_pi;         /* 0x0032AEBC */
extern f32 g_egscript_w9_half_pi_retreat_half_pi;    /* 0x0032AEC0 */
extern f32 g_egscript_w9_half_pi_retreat_rand;       /* 0x0032AEC4 */
extern f32 g_egscript_w9_half_pi_retreat_dist;       /* 0x0032AEC8 */
extern f32 g_egscript_w9_half_pi_retreat_far_bias;   /* 0x0032AECC */
extern f32 g_egscript_w9_half_pi_retreat_near_bias;  /* 0x0032AED0 */
extern f32 g_egscript_w9_pi_retreat_pi;              /* 0x0032AF90 */
extern f32 g_egscript_w9_pi_retreat_rand;            /* 0x0032AF94 */
extern f32 g_egscript_w9_pi_retreat_dist;            /* 0x0032AF98 */
extern f32 g_egscript_w9_pi_retreat_far_bias;        /* 0x0032AF9C */
extern f32 g_egscript_w9_pi_retreat_near_bias;       /* 0x0032AFA0 */

/* External callees */
extern s32 rand(void);
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern void EgCore_UpdateModelMatrixAndQuad(EgScriptW9Actor *actor);
extern s32 EgField_UpdateEntityAnim(EgScriptW9Actor *actor, s32 anim_id, s32 step_param);
extern s32 EgField_UpdateEntityAnimAlt(EgScriptW9Actor *actor, s32 anim_id, s32 step_param);
extern void EgEquip_ResetActorModelState(EgScriptW9Actor *actor);
extern s32 EgEquip_ApplyActionRootMotionAndAdvance(EgScriptW9Actor *actor, EgScriptW9State *state, s32 update_anim);
extern void EgEquip_UpdateEntityVisualScale(EgScriptW9Actor *actor, const EgScriptW9State *state);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern s32 EgWorld_StepWrappedAngle(f32 *angle_out, f32 target_angle, f32 step);
extern s32 EgWorld_LerpStepWrappedAngleClamped(
    f32 *angle_out,
    f32 target_angle,
    f32 ratio,
    f32 min_step,
    f32 max_step
);
extern f32 EgUtil_WrapAngle(f32 angle);
extern f32 EgUtil_AngleSignedDiff(f32 angle_a, f32 angle_b);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);

/* Inline helpers for Readability Gate */
static inline u8 egscript_w9_low_u8_from_s16(s16 value) {
    return (u8)((u16)value & 0xFFU);
}

static inline s32 egscript_w9_packed_base_index(u32 packed) {
    return (s32)packed >> 16;
}

static inline u32 egscript_w9_packed_table_offset(u32 packed) {
    return packed & 0xFFFFU;
}

/* Lifted Wave 9 functions */
void EgScript_ResetActorAndApplyStage2Spawn(EgScriptW9Actor *actor);
void EgScript_UpdateTimedTurnStepAction(EgScriptW9Actor *actor, EgScriptW9State *state);
s32 EgScript_UpdateAerialDiveAttack(EgScriptW9Actor *actor, EgScriptW9State *state);
void EgScript_UpdatePivotChaseMotion(EgScriptW9Actor *actor, EgScriptW9State *state);
void EgScript_UpdateVerticalPhaseAction(EgScriptW9Actor *actor, EgScriptW9State *state);
void EgScript_UpdateConfiguredModeAction(EgScriptW9Actor *actor, EgScriptW9State *state);
f32 EgScript_CalcRetreatActionWeightA(EgScriptW9Actor *actor, EgScriptW9State *state);
void EgScript_UpdateBackstepDriftMotion(EgScriptW9Actor *actor, EgScriptW9State *state);
void EgScript_UpdateForwardStepMotion(EgScriptW9Actor *actor, EgScriptW9State *state);
f32 EgScript_CalcRetreatActionWeightB(EgScriptW9Actor *actor, EgScriptW9State *state);
void EgScript_UpdateBackpedalTurnMotion(EgScriptW9Actor *actor, EgScriptW9State *state);
void EgScript_UpdateForwardTurnMotion(EgScriptW9Actor *actor, EgScriptW9State *state);
f32 EgScript_CalcHalfPiRetreatWeight(EgScriptW9Actor *actor, EgScriptW9State *state);
f32 EgScript_CalcPiRetreatWeight(EgScriptW9Actor *actor, EgScriptW9State *state);
s32 EgScript_CalcSlotGroupCompletionPercent(s32 slot_group);

#endif /* EG_SCRIPT_ACTION_MOTION_CALC_H */
