#ifndef EG_SCRIPT_SPEC_ACTION_TURN_H
#define EG_SCRIPT_SPEC_ACTION_TURN_H

#include "common.h"

#define EGSCRIPT_W13_PATTERN_LEN 7

typedef struct EgScriptW13Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgScriptW13Vec4;

STATIC_ASSERT(sizeof(EgScriptW13Vec4) == 0x10, "EgScriptW13Vec4 size");

typedef struct EgScriptW13AnimState {
    u8 *bones_00;
    u8 state_04;
    u8 pad_05;
    u16 frame_06;
    u16 duration_08;
    u8 pad_0a[2];
} EgScriptW13AnimState;

typedef struct EgScriptW13ModelConfig {
    u8 pad_00[0x74];
    f32 turn_rate_74;
    f32 anim_turn_rate_78;
    u8 pad_7c[0x8D];
    u8 pattern_109[EGSCRIPT_W13_PATTERN_LEN];
    u8 pad_110[0x10];
} EgScriptW13ModelConfig;

STATIC_ASSERT(sizeof(EgScriptW13ModelConfig) == 0x120, "EgScriptW13ModelConfig size");

typedef struct EgScriptW13ModelData {
    u8 pad_00[0x24];
    EgScriptW13ModelConfig *config_24;
} EgScriptW13ModelData;

typedef union EgScriptW13ActorId {
    s16 actor_id_13c;
    struct {
        u8 lo_13c;
        u8 hi_13c;
    } bytes;
} EgScriptW13ActorId;

STATIC_ASSERT(sizeof(EgScriptW13ActorId) == 2, "EgScriptW13ActorId size");

typedef struct EgScriptW13Actor {
    EgScriptW13Vec4 pos_00;
    EgScriptW13Vec4 prev_pos_10;
    EgScriptW13Vec4 rot_20;
    u8 pad_30[0xE0];
    EgScriptW13ModelData *model_data_110;
    u32 pad_114;
    EgScriptW13AnimState *anim_118;
    u8 pad_11c[0x20];
    EgScriptW13ActorId u_13c;
    u8 pad_13e[3];
    u8 faction_kind_141;
    u8 pad_142[0xD7];
    u8 sub_mode_219;
    u8 pad_21a[6];
} EgScriptW13Actor;

typedef struct EgScriptW13State {
    u8 pad_00[8];
    u8 prev_phase_08;
    u8 phase_09;
    u8 pad_0a[0x0A];
    f32 angle_14;
    u8 pad_18[0xC4];
    s32 timer_dc;
    u8 pad_e0[0x10];
} EgScriptW13State;

STATIC_ASSERT(sizeof(EgScriptW13State) == 0xF0, "EgScriptW13State size");

typedef union EgScriptW13ModelSpecTailDC {
    s32 timer_dc;
    u8 pattern_dc[EGSCRIPT_W13_PATTERN_LEN];
} EgScriptW13ModelSpecTailDC;

typedef struct EgScriptW13ModelSpec {
    u32 flags_00;
    u8 pad_04[4];
    u8 spec_state_08;
    u8 pad_09[0xD3];
    EgScriptW13ModelSpecTailDC u_dc;
    u8 pad_e4[0x0C];
} EgScriptW13ModelSpec;

STATIC_ASSERT(sizeof(EgScriptW13ModelSpec) == 0xF0, "EgScriptW13ModelSpec size");

typedef struct EgScriptW13ActorSlotEntry {
    u32 word0;
    u8 equip_slot_04;
    u8 broken_05;
    u16 val_06;
} EgScriptW13ActorSlotEntry;

STATIC_ASSERT(sizeof(EgScriptW13ActorSlotEntry) == 8, "EgScriptW13ActorSlotEntry size");

/* External canonical globals (from symbol_addrs.txt) */
extern EgScriptW13ModelSpec g_egcore_model_specs[];
extern EgScriptW13ActorSlotEntry g_egactor_slot_entries[];

/* New Wave 13 globals */
extern f32 g_egscript_w13_turn_idle_deg_to_rad;         /* 0x0032AC40 */
extern f32 g_egscript_w13_idle_anim_turn_deg_to_rad;    /* 0x0032AEF4 */
extern f32 g_egscript_w13_dir_turn_deg_to_rad;          /* 0x0032AF88 */

/* External callees */
extern s32 EgField_UpdateEntityAnim(EgScriptW13Actor *actor, s32 anim_id, s32 step_param);
extern void EgEquip_ResetActorModelState(EgScriptW13Actor *actor);
extern s32 EgEquip_ApplyActionRootMotionAndAdvance(
    EgScriptW13Actor *actor,
    EgScriptW13State *state,
    s32 play_anim
);
extern void EgEquip_UpdateSpawnMaterializeEffect(EgScriptW13Actor *actor, EgScriptW13State *state);
extern s32 PackedLookup_FindValueIndex(s32 slot_group, s32 slot_number, s32 target_value);
extern s32 EgWorld_StepWrappedAngle(f32 *angle_out, f32 target_angle, f32 step);
extern f32 EgUtil_AngleSignedDiff(f32 angle_a, f32 angle_b);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);

/* Inline helpers for Readability Gate */
static inline u32 *egscript_w13_actor_words(EgScriptW13Actor *actor) {
    return (u32 *)(void *)actor;
}

/* Lifted Wave 13 functions */
void EgScript_UpdatePhase4RootMotionAction(EgScriptW13Actor *actor, EgScriptW13State *state);
void EgScript_ResetActorAndSetSpecBit10(EgScriptW13Actor *actor);
void EgScript_ResetActorAndPromoteSpecPhase(EgScriptW13Actor *actor);
void EgScript_UpdateMaterializeToPhase3(EgScriptW13Actor *actor, EgScriptW13State *state);
void EgScript_UpdateMaterializeToPhase1(EgScriptW13Actor *actor, EgScriptW13State *state);
void EgScript_UpdateTurnToTargetIdleAction(EgScriptW13Actor *actor, EgScriptW13State *state);
void EgScript_UpdatePhase1AnimResetAction(EgScriptW13Actor *actor, EgScriptW13State *state);
void EgScript_ResetActorAndSetSubMode2(EgScriptW13Actor *actor);
void EgScript_ResetActorAndSetSpecTimer(EgScriptW13Actor *actor);
void EgScript_UpdateTimerSelectIdleAnim(EgScriptW13Actor *actor, EgScriptW13State *state);
void EgScript_ResetActorAndCopySpecPattern(EgScriptW13Actor *actor);
void EgScript_UpdateIdleAnimAndTurn(EgScriptW13Actor *actor, EgScriptW13State *state);
void EgScript_ResetActorAndSetSubMode1(EgScriptW13Actor *actor);
void EgScript_UpdateDirectionalTurnAnim(EgScriptW13Actor *actor, EgScriptW13State *state);
void EgScript_ResetActorStatePreserveId(EgScriptW13Actor *actor);
s32 EgScript_GetGroupSlotByte04(s32 slot_group, s32 slot_number, s32 target_value);

#endif /* EG_SCRIPT_SPEC_ACTION_TURN_H */
