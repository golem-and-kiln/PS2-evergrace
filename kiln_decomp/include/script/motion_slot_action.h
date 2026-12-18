#ifndef EG_SCRIPT_MOTION_SLOT_ACTION_H
#define EG_SCRIPT_MOTION_SLOT_ACTION_H

#include "common.h"

typedef struct EgScriptW10Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgScriptW10Vec4;

STATIC_ASSERT(sizeof(EgScriptW10Vec4) == 0x10, "EgScriptW10Vec4 size");

typedef struct EgScriptW10AnimState {
    u8 *bones_00;
    u8 state_04;
    u8 pad_05;
    u16 frame_06;
    u16 duration_08;
    u8 pad_0a[2];
} EgScriptW10AnimState;

typedef struct EgScriptW10ModelBounds {
    u8 pad_00[8];
    f32 min_x_08;
    f32 max_x_0c;
    f32 min_y_10;
    f32 max_y_14;
    f32 min_z_18;
    f32 max_z_1c;
} EgScriptW10ModelBounds;

STATIC_ASSERT(sizeof(EgScriptW10ModelBounds) == 0x20, "EgScriptW10ModelBounds size");

typedef struct EgScriptW10ModelConfig {
    u8 pad_00[0x74];
    f32 turn_rate_74;
    f32 anim_turn_rate_78;
    u8 pad_7c[0x10];
    u8 val_8c;
    u8 pad_8d[0x7C];
    u8 pattern_109[7];
    u8 pad_110[0x10];
} EgScriptW10ModelConfig;

STATIC_ASSERT(sizeof(EgScriptW10ModelConfig) == 0x120, "EgScriptW10ModelConfig size");

typedef struct EgScriptW10ModelData {
    u8 pad_00[2];
    s16 kind_02;
    u8 pad_04[4];
    EgScriptW10ModelBounds *bounds_08;
    u8 pad_0c[0x18];
    EgScriptW10ModelConfig *config_24;
} EgScriptW10ModelData;

typedef struct EgScriptW10PushWork {
    u8 pad_00[4];
    f32 y;
    u8 pad_08[0x0A];
    u8 skip_flag;
    u8 pad_13;
} EgScriptW10PushWork;

STATIC_ASSERT(sizeof(EgScriptW10PushWork) == 0x14, "EgScriptW10PushWork size");

typedef struct EgScriptW10Actor {
    EgScriptW10Vec4 pos_00;
    EgScriptW10Vec4 prev_pos_10;
    EgScriptW10Vec4 rot_20;
    u8 pad_30[0xE0];
    EgScriptW10ModelData *model_data_110;
    u32 pad_114;
    EgScriptW10AnimState *anim_118;
    u8 pad_11c[0x20];
    s16 actor_id_13c;
    u8 pad_13e[0x22];
    EgScriptW10PushWork push_work_160;
    u8 pad_174[0x38];
    f32 val_1ac;
    u8 pad_1b0;
    u8 hover_flag_1b1;
    u8 hover_flag_1b2;
    u8 pad_1b3[0x0D];
} EgScriptW10Actor;

typedef struct EgScriptW10State {
    u32 flags_00;
    u8 pad_04[4];
    u8 prev_phase_08;
    u8 phase_09;
    u8 pad_0a[0x0A];
    f32 angle_14;
    f32 dist_18;
    u8 pad_1c[0x4A];
    u8 action_active_66;
    u8 sub_67;
    u8 pad_68[2];
    u8 action_6a;
    u8 pad_6b[9];
    f32 speed_74;
    u8 pad_78[0x40];
    f32 val_b8;
    f32 timer_bc;
    u8 pad_c0[0x28];
} EgScriptW10State;

STATIC_ASSERT(sizeof(EgScriptW10State) == 0xE8, "EgScriptW10State size");

typedef union EgScriptW10ModelSpecTailDC {
    u8 pattern_dc[7];
    struct {
        u8 pad_dc[4];
        u8 tail_mode_e0;
        u8 pad_e1;
        u8 tail_param_e2;
        u8 pad_e3;
    } fields;
} EgScriptW10ModelSpecTailDC;

typedef struct EgScriptW10ModelSpec {
    u8 pad_00[8];
    u8 stage_state_08;
    u8 stage_timer_09;
    u8 pad_0a[0xC6];
    f32 pos_d0;
    f32 pos_d4;
    u8 init_phase_d8;
    u8 pad_d9[3];
    EgScriptW10ModelSpecTailDC u_dc;
    s32 val_e4;
    s32 kind_e8;
    u8 pad_ec[4];
} EgScriptW10ModelSpec;

STATIC_ASSERT(sizeof(EgScriptW10ModelSpec) == 0xF0, "EgScriptW10ModelSpec size");

typedef struct EgScriptW10PartyStatus {
    u32 flags_00;
} EgScriptW10PartyStatus;

typedef struct EgScriptW10ItemBlock {
    u8 pad_00[0x1B];
    u8 icon_1b;
    u16 max_durability_1c;
    u8 pad_1e[2];
} EgScriptW10ItemBlock;

STATIC_ASSERT(sizeof(EgScriptW10ItemBlock) == 0x20, "EgScriptW10ItemBlock size");

typedef struct EgScriptW10ActorSlotEntry {
    u32 word0;
    u8 pad_04;
    u8 broken_05;
    u16 val_06;
} EgScriptW10ActorSlotEntry;

STATIC_ASSERT(sizeof(EgScriptW10ActorSlotEntry) == 8, "EgScriptW10ActorSlotEntry size");

/* External canonical globals (from symbol_addrs.txt) */
extern EgScriptW10PartyStatus g_egcore_party_status;
extern EgScriptW10ItemBlock *g_egscript_inventory_blocks[];
extern EgScriptW10ActorSlotEntry g_egactor_slot_entries[];
extern EgScriptW10ModelSpec g_egcore_model_specs[];
extern s32 g_egequip_reward_table;

/* New Wave 10 globals */
extern u32 g_egscript_w10_flag_bits[4];                 /* 0x001E2E70 */
extern f32 g_egscript_w10_step_phase_deg_to_rad;        /* 0x0032AAB4 */
extern f32 g_egscript_w10_idle_delay_chase_angle;       /* 0x0032AB84 */
extern f32 g_egscript_w10_chase_start_angle;            /* 0x0032AB88 */
extern f32 g_egscript_w10_idle_watch_deg_to_rad;        /* 0x0032ABD0 */
extern f32 g_egscript_w10_idle_watch_near_dist;         /* 0x0032ABD4 */
extern f32 g_egscript_w10_idle_watch_far_dist;          /* 0x0032ABD8 */
extern f32 g_egscript_w10_flank_approach_deg_to_rad;    /* 0x0032AC10 */
extern f32 g_egscript_w10_spawn_height_alt;             /* 0x0032AC30 */
extern f32 g_egscript_w10_spawn_height_prev;            /* 0x0032AC34 */
extern f32 g_egscript_w10_spawn_height_default;         /* 0x0032AC38 */
extern f32 g_egscript_w10_strafe_back_deg_to_rad;       /* 0x0032ACBC */
extern f32 g_egscript_w10_strafe_back_pi;               /* 0x0032ACC0 */
extern f32 g_egscript_w10_strafe_back_min_step;         /* 0x0032ACC4 */
extern f32 g_egscript_w10_sidestep_slow_deg_to_rad;     /* 0x0032AD60 */
extern f32 g_egscript_w10_sidestep_slow_min_step;       /* 0x0032AD64 */
extern f32 g_egscript_w10_sidestep_slow_pi;             /* 0x0032AD68 */
extern f32 g_egscript_w10_sidestep_slow_half_pi;        /* 0x0032AD6C */
extern f32 g_egscript_w10_sidestep_fast_deg_to_rad;     /* 0x0032AE5C */
extern f32 g_egscript_w10_sidestep_fast_pi;             /* 0x0032AE60 */
extern f32 g_egscript_w10_sidestep_fast_half_pi;        /* 0x0032AE64 */
extern f32 g_egscript_w10_facing_weight_half_pi;        /* 0x0032AFB8 */
extern f32 g_egscript_w10_facing_weight_rand;           /* 0x0032AFBC */
extern f32 g_egscript_w10_facing_weight_dist;           /* 0x0032AFC0 */
extern f32 g_egscript_w10_facing_weight_far_bias;       /* 0x0032AFC4 */
extern f32 g_egscript_w10_facing_weight_near_bias;      /* 0x0032AFC8 */

/* External callees */
extern s32 rand(void);
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern void EgBoot_CopyGsVramImage(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 sp0);
extern s32 EgField_UpdateEntityAnim(EgScriptW10Actor *actor, s32 anim_id, s32 step_param);
extern void EgField_UpdateAndResolveCollisions(EgScriptW10Actor *actor, EgScriptW10PushWork *push_work, f32 diameter, f32 step_height);
extern void EgEquip_ResetActorModelState(EgScriptW10Actor *actor);
extern s32 EgEquip_ApplyActionRootMotionAndAdvance(EgScriptW10Actor *actor, EgScriptW10State *state, s32 update_anim);
extern s32 EgEquip_StepPhaseMotion(EgScriptW10Actor *actor, EgScriptW10State *state, f32 rate);
extern void EgEquip_UpdateEntityVisualScale(EgScriptW10Actor *actor, const EgScriptW10State *state);
extern void EgActor_SelectFlankAngle(EgScriptW10Actor *actor, EgScriptW10State *state);
extern s32 PackedLookup_FindValueIndex(s32 slot_group, s32 slot_number, s32 target_value);
extern s32 EgWorld_StepWrappedAngle(f32 *angle_out, f32 target_angle, f32 step);
extern s32 EgWorld_LerpStepWrappedAngleClamped(
    f32 *angle_out,
    f32 target_angle,
    f32 ratio,
    f32 min_step,
    f32 max_step
);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);

/* Inline helpers for Readability Gate */
static inline s32 egscript_w10_u16_as_s16_s32(u16 val) {
    return (s32)(s16)val;
}

static inline f32 egscript_w10_f32_from_bits(u32 bits) {
    union {
        u32 u;
        f32 f;
    } conv;
    conv.u = bits;
    return conv.f;
}

/* Lifted Wave 10 functions */
void EgScript_UpdateTimedStepMotionAction(EgScriptW10Actor *actor, EgScriptW10State *state);
void EgScript_InitActorModelSpecDefaults(EgScriptW10Actor *actor);
void EgScript_UpdateIdleDelayAndChase(EgScriptW10Actor *actor, EgScriptW10State *state);
void EgScript_UpdateReadyAnimAction(EgScriptW10Actor *actor, EgScriptW10State *state);
void EgScript_UpdateChaseStartAction(EgScriptW10Actor *actor, EgScriptW10State *state);
void EgScript_UpdateIdleWatchAndFlank(EgScriptW10Actor *actor, EgScriptW10State *state);
void EgScript_UpdateFlankApproachMotion(EgScriptW10Actor *actor, EgScriptW10State *state);
void EgScript_ResetActorAndSetSpawnHeight(EgScriptW10Actor *actor);
void EgScript_UpdateBackstepStrafeMotion(EgScriptW10Actor *actor, EgScriptW10State *state);
void EgScript_UpdateSlowSidestepMotion(EgScriptW10Actor *actor, EgScriptW10State *state);
void EgScript_InitActorModelSpecPattern(EgScriptW10Actor *actor);
void EgScript_UpdateFastSidestepMotion(EgScriptW10Actor *actor, EgScriptW10State *state);
f32 EgScript_CalcFacingActionWeightA(EgScriptW10Actor *actor, EgScriptW10State *state);
void EgScript_UpdateActorBoundsAndCollision(EgScriptW10Actor *actor);
s32 EgScript_SetSlotItemFlagBit13(s32 item_code, s32 flag);
s32 EgScript_GetOrResetSlotDurability(s32 slot_number, s32 target_value, s32 mode);
s32 EgScript_GetOrSetSlotBrokenFlag(s32 slot_number, s32 target_value, s32 value);
s32 EgScript_GetOrSetSlotByte04(s32 slot_number, s32 target_value, s32 value);
void EgScript_DrawSlotItemIcons(s32 item_id);
s32 EgScript_CalcFlagCompletionPercent(void);

#endif /* EG_SCRIPT_MOTION_SLOT_ACTION_H */
