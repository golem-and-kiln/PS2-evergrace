#ifndef EG_SCRIPT_ACTION_ATTACK_SLOT_H
#define EG_SCRIPT_ACTION_ATTACK_SLOT_H

#include "common.h"

typedef struct EgScriptW8Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgScriptW8Vec4;

typedef struct EgScriptW8Bone {
    u8 data[0xC0];
} EgScriptW8Bone;

typedef struct EgScriptW8AnimState {
    EgScriptW8Bone *bones_00;
    u8 state_04;
    u8 pad_05;
    u16 frame_06;
    u16 duration_08;
    u8 pad_0a[2];
} EgScriptW8AnimState;

typedef struct EgScriptW8ActionEntry {
    u8 anim_00;
    u8 sfx_slot_offset_01;
    u8 pad_02[0x0A];
    u8 action_0c;
    u8 pad_0d[0x0B];
} EgScriptW8ActionEntry;

typedef struct EgScriptW8ModelConfig {
    u8 pad_00[0x70];
    u8 anim_limit_70;
    u8 pad_71[3];
    f32 turn_rate_74;
    f32 anim_turn_rate_78;
    u8 pad_7c[4];
    EgScriptW8ActionEntry entries_80[8];
} EgScriptW8ModelConfig;

typedef struct EgScriptW8ModelData {
    u8 pad_00[0x24];
    EgScriptW8ModelConfig *config_24;
} EgScriptW8ModelData;

typedef struct EgScriptW8Actor {
    EgScriptW8Vec4 pos_00;
    EgScriptW8Vec4 prev_pos_10;
    EgScriptW8Vec4 rot_20;
    u8 pad_30[0xD0];
    f32 color_100;
    f32 color_104;
    f32 color_108;
    f32 color_10c;
    EgScriptW8ModelData *model_data_110;
    u32 pad_114;
    EgScriptW8AnimState *anim_118;
    u8 pad_11c[0x88];
    f32 ground_y_1a4;
    u8 pad_1a8[0x15];
    u8 pose_saved_1bd;
    u8 pad_1be[0x5C];
    u8 bone_pose_active_21a;
    u8 pad_21b[5];
} EgScriptW8Actor;

typedef union EgScriptW8StateFlags {
    u32 raw;
    u8 bytes[4];
} EgScriptW8StateFlags;

typedef union EgScriptW8StateTailE0 {
    f32 strafe_yaw_e0;
    struct {
        u8 bone_e0;
        u8 timer_e1;
        u8 pad_e2[2];
    } bone;
} EgScriptW8StateTailE0;

typedef struct EgScriptW8State {
    EgScriptW8StateFlags flags_00;
    u8 pad_04[4];
    u8 prev_phase_08;
    u8 phase_09;
    u8 pad_0a[0x0A];
    f32 angle_14;
    f32 dist_18;
    f32 dist_1c;
    u8 pad_20[0x46];
    u8 action_active_66;
    u8 sub_67;
    u8 pad_68;
    u8 step_count_69;
    u8 action_6a;
    u8 pad_6b[0x4B];
    u8 mode_b6;
    u8 pad_b7[5];
    f32 val_bc;
    u8 pad_c0[0x20];
    EgScriptW8StateTailE0 u_e0;
    u8 pad_e4[4];
} EgScriptW8State;

typedef struct EgScriptW8PartyStatus {
    u32 flags_00;
    u8 pad_04[0x20];
    s16 stat_24;
    u8 pad_26[0x36];
    u16 equip_timers_5c[2];
    u16 timer_60[2];
    u16 timer_64[2];
    u16 timer_68[2];
    u16 timer_6c[2];
    u8 pad_70[0x0C];
    u8 slot_ids[2][8];
} EgScriptW8PartyStatus;

typedef struct EgScriptW8HudOverlay {
    u8 pad_00[0x13];
    u8 equip_cursor_13[2];
} EgScriptW8HudOverlay;

typedef struct EgScriptW8ItemBlock {
    u8 pad_00[3];
    u8 variant_kind_03;
    u8 pad_04[7];
    u8 variant_ids_0b[0x11];
    u16 max_durability_1c;
    u8 wear_rate_1e;
    u8 repair_base_1f;
    u8 pad_20[3];
    u8 repair_discount_23;
    u8 equip_weight_24;
    u8 pad_25[3];
} EgScriptW8ItemBlock;

typedef union EgScriptW8SlotWord0 {
    u32 raw;
    struct {
        u8 pad_00;
        u8 pad_01;
        s8 val_02;
        u8 pad_03;
    } bytes;
} EgScriptW8SlotWord0;

typedef struct EgScriptW8ActorSlotEntry {
    EgScriptW8SlotWord0 word0;
    u8 pad_04;
    u8 broken_05;
    u16 val_06;
} EgScriptW8ActorSlotEntry;

typedef struct EgScriptW8SpawnPos {
    u8 pad_00[0x118];
    EgScriptW8AnimState *anim_118;
    u8 pad_11c[0x184];
    s16 stat_2a0;
    u8 pad_2a2[2];
} EgScriptW8SpawnPos;

/* External canonical globals (from symbol_addrs.txt) */
extern EgScriptW8PartyStatus g_egcore_party_status;
extern EgScriptW8HudOverlay g_egcore_hud_overlay;
extern EgScriptW8ItemBlock *g_egscript_inventory_blocks[];
extern EgScriptW8ActorSlotEntry g_egactor_slot_entries[];
extern u8 g_eganim_overlay_bank_slots[2][8];
extern EgScriptW8SpawnPos g_egfield_spawn_pos;
extern f32 g_egcore_hud_default_scale;
extern s32 g_egfield_warp_sound_handle;

/* New Wave 8 globals */
extern f32 g_egscript_w8_chain_deg_to_rad_a;       /* 0x0032AABC */
extern f32 g_egscript_w8_chain_turn_thresh_hi;     /* 0x0032AAC0 */
extern f32 g_egscript_w8_chain_turn_thresh_lo;     /* 0x0032AAC4 */
extern f32 g_egscript_w8_chain_deg_to_rad_b;       /* 0x0032AAC8 */
extern f32 g_egscript_w8_chain_follow_angle;       /* 0x0032AACC */
extern f32 g_egscript_w8_chain_follow_dist;        /* 0x0032AAD0 */
extern f32 g_egscript_w8_pursuit_deg_to_rad_a;     /* 0x0032AADC */
extern f32 g_egscript_w8_pursuit_turn_thresh_hi;   /* 0x0032AAE0 */
extern f32 g_egscript_w8_pursuit_turn_thresh_lo;   /* 0x0032AAE4 */
extern f32 g_egscript_w8_pursuit_deg_to_rad_b;     /* 0x0032AAE8 */
extern f32 g_egscript_w8_pursuit_probe_step_major; /* 0x0032AAEC */
extern f32 g_egscript_w8_pursuit_probe_step_minor; /* 0x0032AAF0 */
extern f32 g_egscript_w8_pursuit_probe_dist;       /* 0x0032AAF4 */
extern f32 g_egscript_w8_strafe_deg_to_rad;        /* 0x0032AB1C */
extern f32 g_egscript_w8_strafe_pi;                /* 0x0032AB20 */
extern f32 g_egscript_w8_strafe_half_pi_a;         /* 0x0032AB24 */
extern f32 g_egscript_w8_strafe_half_pi_b;         /* 0x0032AB28 */
extern f32 g_egscript_w8_fade_angle_limit;         /* 0x0032AB80 */
extern f32 g_egscript_w8_guard_deg_to_rad_a;       /* 0x0032AB98 */
extern f32 g_egscript_w8_guard_turn_thresh_hi;     /* 0x0032AB9C */
extern f32 g_egscript_w8_guard_turn_thresh_lo;     /* 0x0032ABA0 */
extern f32 g_egscript_w8_guard_cancel_angle;       /* 0x0032ABA4 */
extern f32 g_egscript_w8_guard_deg_to_rad_b;       /* 0x0032ABA8 */
extern f32 g_egscript_w8_sync_deg_to_rad;          /* 0x0032AC24 */
extern f32 g_egscript_w8_sync_turn_thresh_hi;      /* 0x0032AC28 */
extern f32 g_egscript_w8_sync_turn_thresh_lo;      /* 0x0032AC2C */
extern u32 g_egscript_w8_effect_param;             /* 0x0032B508 */

/* External callees */
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern void EgCore_TriggerEntityAttachment(EgScriptW8Actor *actor, s32 kind);
extern void EgCore_UpdateModelMatrixAndQuad(EgScriptW8Actor *actor);
extern s32 EgField_UpdateEntityAnimAlt(EgScriptW8Actor *actor, s32 anim_id, s32 step_param);
extern s32 EgField_UpdateEntityAnim(EgScriptW8Actor *actor, s32 anim_id, s32 step_param);
extern void EgField_ComputeBoneWorldTransform(
    EgScriptW8SpawnPos *actor,
    EgScriptW8Bone *bone,
    EgScriptW8Vec4 *out_pos,
    EgScriptW8Vec4 *out_angles
);
extern s32 EgEquip_ProbeSegmentAgainstWorld(
    EgScriptW8Actor *actor,
    const EgScriptW8Vec4 *rot,
    f32 dist,
    s32 param_3,
    s32 param_4,
    s32 param_5
);
extern s32 EgEquip_SelectMotionParity(EgScriptW8State *state);
extern s32 Equip_GetSlotAttribute(const EgScriptW8Actor *actor, const u32 *flag_bits, s32 slot_kind);
extern s32 EgEquip_CheckPrimaryMotionBounds(EgScriptW8Actor *actor, EgScriptW8State *state);
extern s32 EgEquip_ApplyActionRootMotionAndAdvance(EgScriptW8Actor *actor, EgScriptW8State *state, s32 update_anim);
extern void EgEquip_StepPrimaryMotion(EgScriptW8Actor *actor, EgScriptW8State *state, f32 rate);
extern s32 EgEquip_UpdateTimedMotion(EgScriptW8Actor *actor, EgScriptW8State *state, s32 step_turn);
extern void EgEquip_ApplyDefaultMotionStep(EgScriptW8Actor *actor, EgScriptW8State *state);
extern s32 PackedLookup_FindValueIndex(s32 slot_group, s32 slot_number, s32 target_value);
extern s32 EgRender_DispatchEffectSlot(
    s32 mode,
    s32 param_a,
    s32 param_b,
    u32 *ctx_param,
    EgScriptW8SpawnPos *spawn_pos
);
extern void EgAnim_RecalcPartyEquipStats(void);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern s32 EgWorld_PlaySoundEffectAtTarget(
    EgScriptW8SpawnPos *spawn_pos,
    s32 sound_handle,
    s32 channel,
    s32 param_3,
    s32 param_4,
    s32 param_5,
    s32 param_6,
    s32 param_7,
    s32 param_8
);
extern f32 EgWorld_StepWrappedAngle(f32 *angle_out, f32 target_angle, f32 step);
extern s32 EgWorld_StepVec3Towards(const EgScriptW8Vec4 *target, EgScriptW8Vec4 *current, f32 step);
extern f32 EgUtil_WrapAngle(f32 angle);
extern f32 EgUtil_AngleSignedDiff(f32 angle_a, f32 angle_b);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);

/* Inline helpers for Readability Gate */
static inline s32 egscript_w8_u16_as_s16_s32(u16 val) {
    return (s32)(s16)val;
}

/* Lifted Wave 8 functions */
void EgScript_UpdateChainAttackAction(EgScriptW8Actor *actor, EgScriptW8State *state);
void EgScript_UpdateBonePursuitAction(EgScriptW8Actor *actor, EgScriptW8State *state);
void EgScript_UpdateSideStrafeMotion(EgScriptW8Actor *actor, EgScriptW8State *state);
void EgScript_UpdateFadeChargeAction(EgScriptW8Actor *actor, EgScriptW8State *state);
void EgScript_UpdateGuardedAttackAction(EgScriptW8Actor *actor, EgScriptW8State *state);
void EgScript_UpdateModelSyncAttackAction(EgScriptW8Actor *actor, EgScriptW8State *state);
s32 EgScript_StepActiveSlotItemId(s32 slot_group, s32 slot_number, s32 target_value, s32 direction);
void EgScript_SetOrIncrementItemSlot(s32 item_code);
s32 EgScript_UpdateEquipDurability(s32 equip_slot, s32 mode, s32 amount);
s32 EgScript_ConsumeSlotActionCharge(s32 slot_group, s32 slot_number, s32 action_id);

#endif /* EG_SCRIPT_ACTION_ATTACK_SLOT_H */
