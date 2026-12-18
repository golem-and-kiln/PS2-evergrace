#ifndef EG_SCRIPT_CONTROLLER_SPLIT_SLIME_H
#define EG_SCRIPT_CONTROLLER_SPLIT_SLIME_H

#include "common.h"

#define EGSCRIPT_W11_ENTITY_POOL_SIZE 32
#define EGSCRIPT_W11_TEMPLATE_COUNT   8
#define EGSCRIPT_W11_STATE_COUNT      16
#define EGSCRIPT_W11_WEIGHT_COUNT     18

typedef struct EgScriptW11Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgScriptW11Vec4;

STATIC_ASSERT(sizeof(EgScriptW11Vec4) == 0x10, "EgScriptW11Vec4 size");

typedef struct EgScriptW11AnimState {
    u8 *bones_00;
    u8 state_04;
    u8 pad_05;
    u16 frame_06;
    u16 duration_08;
    u8 pad_0a[2];
} EgScriptW11AnimState;

typedef struct EgScriptW11ActionEntry {
    u8 anim_00;
    u8 sfx_slot_offset_01;
    u8 pad_02[2];
    f32 min_dist_04;
    f32 max_dist_08;
    u8 pad_0c[0x0C];
} EgScriptW11ActionEntry;

STATIC_ASSERT(sizeof(EgScriptW11ActionEntry) == 0x18, "EgScriptW11ActionEntry size");

typedef struct EgScriptW11ModelConfig {
    u8 pad_00[2];
    s16 val_02;
    u8 pad_04[0x7C];
    EgScriptW11ActionEntry entries_80[4];
    u8 pad_e0[0x28];
    u8 aggro_flag_108;
    u8 pad_109[0x1F];
    f32 float_128;
} EgScriptW11ModelConfig;

STATIC_ASSERT(sizeof(EgScriptW11ModelConfig) == 0x12C, "EgScriptW11ModelConfig size");

typedef struct EgScriptW11ModelData {
    u8 pad_00[2];
    s16 kind_02;
    u8 pad_04[0x20];
    EgScriptW11ModelConfig *config_24;
    u8 pad_28[0x18];
} EgScriptW11ModelData;

typedef struct EgScriptW11PushWork {
    u8 pad_00[4];
    f32 y;
    u8 pad_08[0x0A];
    u8 skip_flag;
    u8 pad_13;
} EgScriptW11PushWork;

STATIC_ASSERT(sizeof(EgScriptW11PushWork) == 0x14, "EgScriptW11PushWork size");

typedef struct EgScriptW11Actor {
    EgScriptW11Vec4 pos_00;
    EgScriptW11Vec4 prev_pos_10;
    EgScriptW11Vec4 rot_20;
    EgScriptW11Vec4 scale_30;
    u8 pad_40[0xD0];
    EgScriptW11ModelData *model_data_110;
    u32 pad_114;
    EgScriptW11AnimState *anim_118;
    u8 pad_11c[0x20];
    s16 actor_id_13c;
    u8 pad_13e;
    u8 gif_render_mode_13f;
    u8 pad_140[3];
    u8 dead_flag_143;
    u8 pad_144[4];
    u32 layer_mask_148;
    u8 pad_14c[4];
    u16 flags_150;
    u8 pad_152[2];
    s16 hit_val_154;
    u8 pad_156[0x4A];
    EgScriptW11PushWork push_work_1a0;
    u8 pad_1b4[9];
    u8 pose_saved_1bd;
    u8 pad_1be[0x32];
    u8 mode_1f0;
    u8 pad_1f1[0x0F];
    u16 val_200;
    u8 pad_202[2];
    f32 step_height_204;
    f32 diameter_208;
    f32 float_20c;
    u8 pad_210;
    u8 lock_motion_211;
    u8 spawn_blocked_212;
    u8 pad_213[0x0D];
} EgScriptW11Actor;

typedef struct EgScriptW11EntityB {
    u8 data[0x200];
} EgScriptW11EntityB;

STATIC_ASSERT(sizeof(EgScriptW11EntityB) == 0x200, "EgScriptW11EntityB size");

typedef struct EgScriptW11SpawnPos {
    EgScriptW11Vec4 pos_00;
    u8 pad_10[0x2A4];
    f32 float_2b4;
} EgScriptW11SpawnPos;

STATIC_ASSERT(sizeof(EgScriptW11SpawnPos) == 0x2B8, "EgScriptW11SpawnPos size");

typedef struct EgScriptW11TargetGeometry {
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
} EgScriptW11TargetGeometry;

STATIC_ASSERT(sizeof(EgScriptW11TargetGeometry) == 0x1C, "EgScriptW11TargetGeometry size");

typedef struct EgScriptW11RangePair {
    f32 min_dist;
    f32 max_dist;
} EgScriptW11RangePair;

STATIC_ASSERT(sizeof(EgScriptW11RangePair) == 8, "EgScriptW11RangePair size");

typedef union EgScriptW11StateTailE0 {
    s32 counter;
    struct {
        u8 mode_e0;
        u8 timer_e1;
        u8 step_e2;
        u8 pad_e3;
    } bytes;
} EgScriptW11StateTailE0;

typedef struct EgScriptW11State {
    u32 flags_00;
    u8 pad_04[4];
    u8 phase_08;
    u8 phase_09;
    u8 pad_0a[2];
    EgScriptW11TargetGeometry geom_0c;
    EgScriptW11TargetGeometry target_geom_28;
    u8 pad_44[0x22];
    u8 action_active_66;
    u8 sub_67;
    u8 pad_68[2];
    u8 action_6a;
    u8 special_bit_6b;
    u8 pad_6c[0x10];
    f32 scale_7c;
    EgScriptW11RangePair ranges_80[4];
    u8 pad_a0[0x14];
    u16 val_b4;
    u8 attack_slot_b6;
    u8 pad_b7;
    f32 val_b8;
    f32 timer_bc;
    u8 pad_c0[0x10];
    u8 charge_in_range_d0;
    u8 pad_d1[0x0F];
    EgScriptW11StateTailE0 u_e0;
    f32 stage_e4;
    s32 spawn_kind_e8;
    u8 pad_ec[4];
} EgScriptW11State;

STATIC_ASSERT(sizeof(EgScriptW11State) == 0xF0, "EgScriptW11State size");

typedef struct EgScriptW11PartyStatus {
    u32 flags_00;
} EgScriptW11PartyStatus;

typedef void (*EgScriptW11StateCallback)(EgScriptW11Actor *actor, EgScriptW11State *state);
typedef f32 (*EgScriptW11WeightCallback)(EgScriptW11Actor *actor, EgScriptW11State *state);

/* External canonical globals (from symbol_addrs.txt) */
extern void *g_egequip_work_buffer_ptrs[];
extern EgScriptW11State g_egcore_model_specs[];
extern EgScriptW11ModelData g_egactor_spawn_templates[];
extern EgScriptW11Actor g_egboot_static_nodes_220[];
extern EgScriptW11PartyStatus g_egcore_party_status;
extern EgScriptW11SpawnPos g_egfield_spawn_pos;
extern u32 g_egequip_default_state_id;
extern void *g_egcore_draw_slice_cursor;
extern EgScriptW11EntityB *g_egboot_entity_b_list;
extern s32 g_egequip_reward_table;

/* New Wave 11 globals */
extern EgScriptW11StateCallback g_egscript_w11_state_table_140560[EGSCRIPT_W11_STATE_COUNT];   /* 0x001ECDD8 */
extern EgScriptW11StateCallback g_egscript_w11_state_table_140f28[EGSCRIPT_W11_STATE_COUNT];   /* 0x001ECE18 */
extern EgScriptW11StateCallback g_egscript_w11_state_table_142fc8[EGSCRIPT_W11_STATE_COUNT];   /* 0x001ED110 */
extern EgScriptW11StateCallback g_egscript_w11_state_table_144fd0[EGSCRIPT_W11_STATE_COUNT];   /* 0x001ED318 */
extern EgScriptW11StateCallback g_egscript_w11_state_table_145d18[EGSCRIPT_W11_STATE_COUNT];   /* 0x001ED398 */
extern EgScriptW11StateCallback g_egscript_w11_state_table_149220[EGSCRIPT_W11_STATE_COUNT];   /* 0x001ED5B8 */
extern EgScriptW11WeightCallback g_egscript_w11_weight_table_149220[EGSCRIPT_W11_WEIGHT_COUNT]; /* 0x001ED5F8 */
extern f32 g_egscript_w11_charge_dist_limit;   /* 0x0032AAAC */
extern f32 g_egscript_w11_close_dist_limit;    /* 0x0032AAB0 */
extern f32 g_egscript_w11_half_pi;             /* 0x0032AB54 */
extern f32 g_egscript_w11_zone_x_min;          /* 0x0032AC1C */
extern f32 g_egscript_w11_zone_xz_max;         /* 0x0032AC20 */
extern f32 g_egscript_w11_move_dist_sq_limit;  /* 0x0032AE2C */

/* External callees */
extern s32 rand(void);
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern void FlushCache(s32 mode);
extern void EgCore_TriggerEntityAttachment(EgScriptW11Actor *actor, s32 kind);
extern void EgCore_InitEntitySlot(
    EgScriptW11Actor *actor,
    EgScriptW11ModelData *model_data,
    s32 kind,
    const void *pos,
    const void *rot,
    const void *scale
);
extern void EgField_UpdateAndResolveCollisions(
    EgScriptW11Actor *actor,
    EgScriptW11PushWork *push_work,
    f32 diameter,
    f32 step_height
);
extern s32 EgEquip_ReturnZero(void);
extern void EgEquip_ComputeTargetGeometry(
    EgScriptW11Actor *actor,
    const void *target_actor,
    EgScriptW11TargetGeometry *out_geom
);
extern s32 EgEquip_ComputeEvadePoint(
    EgScriptW11Actor *actor,
    const void *target_actor,
    EgScriptW11State *state,
    EgScriptW11TargetGeometry *geom
);
extern s32 EgEquip_CheckActionRangeAndAnim(EgScriptW11Actor *actor, EgScriptW11State *state);
extern s32 EgEquip_UpdateActionDecision(EgScriptW11Actor *actor, EgScriptW11State *state);
extern s32 EgEquip_ProcessActorDamageReaction(EgScriptW11Actor *actor, EgScriptW11State *state, u8 aggro_flag);
extern void EgEquip_UpdateActorVerticalAndCollision(EgScriptW11Actor *actor);
extern void EgEquip_ResetActorEquipState(EgScriptW11Actor *actor, EgScriptW11State *state, s32 increment_active);
extern void EgEquip_UpdateEntityVisualScale(EgScriptW11Actor *actor, const EgScriptW11State *state);
extern void EgScript_InitActorModelSpecDefaults(EgScriptW11Actor *actor);
extern s32 EgActor_StepAiDecisionTick(EgScriptW11Actor *actor, EgScriptW11State *state);
extern void EgActor_SelectNextAiState(
    EgScriptW11Actor *actor,
    EgScriptW11State *state,
    const EgScriptW11WeightCallback *weight_table
);
extern s32 FlagTable_GetBit(s32 group_index, s32 bit_index);
extern s32 EgRender_DispatchEffectSlot(s32 mode, s32 param_a, s32 param_b, void *arg_a, void *arg_b);

/* Inline helpers for Readability Gate */
static inline f32 egscript_w11_f32_from_bits(u32 bits) {
    union {
        u32 u;
        f32 f;
    } conv;
    conv.u = bits;
    return conv.f;
}

static inline const EgScriptW11EntityB *egscript_w11_entity_b_at(u8 slot) {
    return &g_egboot_entity_b_list[(s32)slot - 1];
}

/* Lifted Wave 11 functions */
s32 EgScript_UpdateSplitSlimeController(EgScriptW11Actor *actor, EgScriptW11State *state);
s32 EgScript_UpdateTripleSpawnActorController(EgScriptW11Actor *actor, EgScriptW11State *state);
s32 EgScript_UpdateTrackedEntityActorController(EgScriptW11Actor *actor, EgScriptW11State *state);
s32 EgScript_UpdateAiWeightedActorController(EgScriptW11Actor *actor, EgScriptW11State *state);
s32 EgScript_UpdateHoveringActorController(EgScriptW11Actor *actor, EgScriptW11State *state);
s32 EgScript_UpdateBoundedActorController(EgScriptW11Actor *actor, EgScriptW11State *state);

#endif /* EG_SCRIPT_CONTROLLER_SPLIT_SLIME_H */
