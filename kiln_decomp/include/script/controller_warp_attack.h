#ifndef EG_SCRIPT_CONTROLLER_WARP_ATTACK_H
#define EG_SCRIPT_CONTROLLER_WARP_ATTACK_H

#include "common.h"

#define EGSCRIPT_W12_STATE_COUNT     16
#define EGSCRIPT_W12_STATE_EXT_COUNT 18
#define EGSCRIPT_W12_WEIGHT_COUNT    18

typedef struct EgScriptW12Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgScriptW12Vec4;

STATIC_ASSERT(sizeof(EgScriptW12Vec4) == 0x10, "EgScriptW12Vec4 size");

typedef struct EgScriptW12AnimState {
    u8 *bones_00;
    u8 state_04;
    u8 pad_05;
    u16 frame_06;
    u16 duration_08;
    u8 pad_0a[2];
} EgScriptW12AnimState;

typedef struct EgScriptW12ModelConfig {
    u8 pad_00[4];
    f32 step_height_04;
    u8 pad_08[0x100];
    u8 aggro_flag_108;
    u8 pad_109[0x23];
} EgScriptW12ModelConfig;

STATIC_ASSERT(sizeof(EgScriptW12ModelConfig) == 0x12C, "EgScriptW12ModelConfig size");

typedef struct EgScriptW12ModelData {
    u8 pad_00[2];
    s16 kind_02;
    u8 pad_04[0x20];
    EgScriptW12ModelConfig *config_24;
    u8 pad_28[0x18];
} EgScriptW12ModelData;

typedef struct EgScriptW12PushWork {
    u8 pad_00[4];
    f32 y;
    u8 pad_08[9];
    u8 arena_bounds_flag_11;
    u8 skip_flag;
    u8 pad_13;
} EgScriptW12PushWork;

STATIC_ASSERT(sizeof(EgScriptW12PushWork) == 0x14, "EgScriptW12PushWork size");

typedef struct EgScriptW12Actor {
    EgScriptW12Vec4 pos_00;
    EgScriptW12Vec4 prev_pos_10;
    EgScriptW12Vec4 rot_20;
    EgScriptW12Vec4 scale_30;
    u8 pad_40[0xD0];
    EgScriptW12ModelData *model_data_110;
    u32 pad_114;
    EgScriptW12AnimState *anim_118;
    u8 pad_11c[0x34];
    u16 flags_150;
    u8 pad_152[2];
    s16 hit_val_154;
    u8 pad_156[0x4A];
    EgScriptW12PushWork push_work_1a0;
    u8 pad_1b4[0x50];
    f32 step_height_204;
    f32 diameter_208;
    u8 pad_20c[0x14];
} EgScriptW12Actor;

typedef struct EgScriptW12SpawnPos {
    EgScriptW12Vec4 pos_00;
    u8 pad_10[0x2A8];
} EgScriptW12SpawnPos;

STATIC_ASSERT(sizeof(EgScriptW12SpawnPos) == 0x2B8, "EgScriptW12SpawnPos size");

typedef struct EgScriptW12TargetGeometry {
    u8 slot_00;
    u8 mode_01;
    u8 pad_02;
    u8 pad_03;
    f32 pitch_04;
    f32 angle_08;
    f32 dist_0c;
    f32 dist3d_10;
    f32 evade_x_14;
    f32 evade_z_18;
} EgScriptW12TargetGeometry;

STATIC_ASSERT(sizeof(EgScriptW12TargetGeometry) == 0x1C, "EgScriptW12TargetGeometry size");

typedef struct EgScriptW12State {
    u8 pad_00[8];
    u8 phase_08;
    u8 phase_09;
    u8 pad_0a[2];
    EgScriptW12TargetGeometry geom_0c;
    u8 pad_28[0x3E];
    u8 action_active_66;
    u8 sub_67;
    u8 pad_68[0x14];
    f32 scale_7c;
    u8 pad_80[0x5C];
    s32 timer_dc;
    u8 pad_e0[0x10];
} EgScriptW12State;

STATIC_ASSERT(sizeof(EgScriptW12State) == 0xF0, "EgScriptW12State size");

typedef void (*EgScriptW12StateCallback)(EgScriptW12Actor *actor, EgScriptW12State *state);
typedef f32 (*EgScriptW12WeightCallback)(EgScriptW12Actor *actor, EgScriptW12State *state);

/* External canonical globals (from symbol_addrs.txt) */
extern EgScriptW12SpawnPos g_egfield_spawn_pos;

/* New Wave 12 globals */
extern EgScriptW12StateCallback g_egscript_w12_state_table_140168[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ECD50 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_140168[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ECD90 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_141860[EGSCRIPT_W12_STATE_EXT_COUNT]; /* 0x001ECE58 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_141860[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ECEA0 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_141ec8[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ECEE8 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_141ec8[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ECF28 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_142348[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ECF70 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_142348[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ECFB0 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_142858[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ECFF8 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_142858[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ED038 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_1429a0[EGSCRIPT_W12_STATE_EXT_COUNT]; /* 0x001ED080 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_1429a0[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ED0C8 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_1434a0[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ED150 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_143770[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ED190 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_143770[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ED1D0 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_143fe8[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ED218 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_1447f8[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ED298 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_144b90[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ED2D8 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_1468c8[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ED418 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_1468c8[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ED458 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_1474d0[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ED4A0 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_1474d0[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ED4E0 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_147cb8[EGSCRIPT_W12_STATE_EXT_COUNT]; /* 0x001ED528 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_147cb8[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ED570 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_14a230[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ED640 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_14a230[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ED680 */
extern EgScriptW12StateCallback g_egscript_w12_state_table_14a9e8[EGSCRIPT_W12_STATE_COUNT];     /* 0x001ED6C8 */
extern EgScriptW12WeightCallback g_egscript_w12_weight_table_14a9e8[EGSCRIPT_W12_WEIGHT_COUNT];  /* 0x001ED708 */
extern f32 g_egscript_w12_arena_x_min;                                                           /* 0x0032AC48 */

/* External callees */
extern void EgField_UpdateAndResolveCollisions(
    EgScriptW12Actor *actor,
    EgScriptW12PushWork *push_work,
    f32 diameter,
    f32 step_height
);
extern s32 EgEquip_ReturnZero(void);
extern void EgEquip_ComputeTargetGeometry(
    EgScriptW12Actor *actor,
    const void *target_actor,
    EgScriptW12TargetGeometry *out_geom
);
extern s32 EgEquip_ComputeEvadePoint(
    EgScriptW12Actor *actor,
    const void *target_actor,
    EgScriptW12State *state,
    EgScriptW12TargetGeometry *geom
);
extern s32 EgEquip_CheckActionRangeAndAnim(EgScriptW12Actor *actor, EgScriptW12State *state);
extern s32 EgEquip_UpdateActionDecision(EgScriptW12Actor *actor, EgScriptW12State *state);
extern s32 EgEquip_ProcessActorDamageReaction(EgScriptW12Actor *actor, EgScriptW12State *state, u8 aggro_flag);
extern void EgEquip_UpdateActorVerticalAndCollision(EgScriptW12Actor *actor);
extern void EgEquip_ResetActorEquipState(EgScriptW12Actor *actor, EgScriptW12State *state, s32 increment_active);
extern s32 EgActor_StepBossAiDecisionTick(EgScriptW12Actor *actor, EgScriptW12State *state);
extern s32 EgActor_StepAiDecisionTick(EgScriptW12Actor *actor, EgScriptW12State *state);
extern void EgActor_SelectNextAiState(
    EgScriptW12Actor *actor,
    EgScriptW12State *state,
    const EgScriptW12WeightCallback *weight_table
);
extern s32 FlagTable_GetBit(s32 group_index, s32 bit_index);

/* Lifted Wave 12 functions */
s32 EgScript_UpdateAttackMotionAActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateLeapDashActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateHoverStrafeActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateBossGuardActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateStandardAiActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateLeapChargeActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateWarpScaleActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateStrafeHoverActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateFadeChargeActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateGuardedAttackActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateStepHeightActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateArenaPatrolActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateBoundedWarpActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateJumpLungeActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateTeleportFadeActorController(EgScriptW12Actor *actor, EgScriptW12State *state);
s32 EgScript_UpdateWarpComboActorController(EgScriptW12Actor *actor, EgScriptW12State *state);

#endif /* EG_SCRIPT_CONTROLLER_WARP_ATTACK_H */
