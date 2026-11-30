#ifndef EG_EQUIP_ACTION_PATTERN_TABLE_H
#define EG_EQUIP_ACTION_PATTERN_TABLE_H

#include "common.h"
#include "equip/action_state_root.h"

typedef struct EgEquipWave4Vec3 {
    f32 x;
    f32 y;
    f32 z;
} EgEquipWave4Vec3;

typedef struct EgEquipWave4ActorDescriptor {
    u8 padding_00[0x12];
    u8 behavior_flags_12;
    u8 padding_13;
    u8 death_sub_fx_14;
    u8 padding_15[3];
    s16 fx_param_18;
    u8 death_fx_id_1a;
    u8 fx_flag_1b;
    u8 fx_param_1c;
    u8 hit_fx_id_1d;
    s16 fx_scale_1e;
    u8 padding_20[0x0C];
    u8 interact_angle_flags_2c;
    u8 padding_2d[0x17];
    u16 attacker_attr_mask_44;
    u8 padding_46[0x36];
    f32 detect_range;
    f32 interact_range;
    u8 padding_84[0x0C];
    u16 target_attr_mask_90;
    u16 hit_enable_mask_92;
} EgEquipWave4ActorDescriptor;

typedef struct EgEquipWave4ModelMetrics {
    u8 padding_00[0x14];
    f32 height_offset_14;
} EgEquipWave4ModelMetrics;

typedef struct EgEquipWave4SlotLink {
    u8 padding_00[0x1C];
    EgEquipWave4ModelMetrics *model_metrics_1c;
    u8 padding_20[4];
    EgEquipWave4ActorDescriptor *descriptor;
} EgEquipWave4SlotLink;

typedef struct EgEquipWave4HitInfo {
    s16 hit_state_150;
    s16 padding_02;
    s16 damage_154;
} EgEquipWave4HitInfo;

typedef struct EgEquipWave4TurnState {
    u8 data[0x40];
} EgEquipWave4TurnState;

typedef struct EgEquipWave4Actor {
    EgEquipVec4 position;
    u8 padding_10[0x14];
    EgEquipTransform transform;
    u8 padding_3c[0xC4];
    f32 color_rgba[4];
    EgEquipWave4SlotLink *slot_link;
    u8 padding_114[4];
    EgEquipAnimState *anim_state;
    u8 padding_11c[0x20];
    s16 record_index;
    u8 padding_13e;
    u8 visual_flag;
    u8 padding_140;
    u8 faction_kind_141;
    u8 padding_142;
    u8 dead_flag_143;
    u8 padding_144[0x0C];
    EgEquipWave4HitInfo hit_info;
    u8 padding_156[0x4A];
    EgEquipWave4TurnState turn_state;
    u8 padding_1e0;
    u8 death_sfx_id_1e1;
    u8 padding_1e2[2];
    s16 drop_item_id;
    u8 padding_1e6[4];
    u8 interact_sfx_id_1ea;
    u8 padding_1eb[2];
    u8 hit_sfx_id_1ed;
    u8 padding_1ee[2];
    s16 hp_1f0;
    u8 padding_1f2[0x12];
    f32 turn_speed_204;
    f32 target_angle_208;
} EgEquipWave4Actor;

typedef struct EgEquipWave4ActionState {
    u8 padding_00;
    u8 anim_variant;
    u8 padding_02[6];
    u8 mode;
    u8 status;
    u8 padding_0a[10];
    f32 step_amount;
    u8 padding_18[0x4A];
    u8 phase_flag_62;
    u8 padding_63;
    s16 step_state_64;
    u8 sub_flag;
    u8 submode;
    u8 padding_68[2];
    u8 timer_6a;
    u8 padding_6b[5];
    f32 accum_y;
    u8 padding_74[8];
    f32 target_scale;
    u8 padding_80[0x34];
    s16 action_tag_b4;
    u8 padding_b6[2];
} EgEquipWave4ActionState;

typedef struct EgEquipWave4HitContext {
    u8 padding_00[8];
    EgEquipWave4Actor *owner;
} EgEquipWave4HitContext;

typedef struct EgEquipWave4SubRecord {
    u8 padding_00[0x2C];
    s32 active_flag_2c;
    u8 padding_30[0x320];
} EgEquipWave4SubRecord;

typedef struct EgEquipWave4SubSlotHolder {
    u8 padding_000[0xA40];
    EgEquipWave4SlotLink *slot_link;
} EgEquipWave4SubSlotHolder;

typedef void (*EgEquipActionHandler)(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action);

extern f32 g_egequip_interact_view_angle_limit;
extern f32 g_egequip_interact_front_angle_limit;
extern f32 g_egequip_interact_back_angle_offset;
extern f32 g_egequip_interact_back_angle_limit;
extern s32 g_egequip_interact_prompt_state;
extern s32 g_egequip_interact_target_record;
extern s32 g_egequip_interact_prompt_active_val;
extern EgEquipWave4SubRecord g_egequip_sub_actor_records[];
extern EgEquipWave4SubSlotHolder g_egequip_sub_slot_holder;
extern EgEquipWave4SlotLink *g_egequip_player_weapon_slot;
extern s8 g_egequip_equip_match_mode;
extern f32 g_egequip_death_fx_scale_factor;
extern f32 g_egequip_hit_fx_scale_factor;
extern u8 g_egequip_global_action_mode;
extern f32 g_egequip_chase_detect_scale;
extern EgEquipActionHandler g_egequip_action_handlers_a[];
extern EgEquipActionHandler g_egequip_action_handlers_b[];

extern s32 func_0011F108(EgEquipWave4Actor *actor, EgEquipWave4SlotLink *slot_link, s32 index);
extern void func_0011E5B8(EgEquipWave4Actor *actor, EgEquipWave4SlotLink *slot_link, s32 index, EgEquipVec4 *out_pos, s32 flag);
extern void func_00126E98(EgEquipWave4Actor *actor);
extern s32 func_0018E0C0(s32 sound_id);
extern void atof(s32 sound_id);
extern void func_00170C70(EgEquipWave4HitContext *hit_ctx, EgEquipWave4Actor *target_actor, EgEquipWave4HitInfo *out_hit_info);
extern void func_00144CE8(EgEquipWave4Actor *actor);
extern void func_0018BE90(EgEquipWave4Actor *actor, const EgEquipWave4Vec3 *pos, u8 fx_id, s32 fx_flag, u8 fx_param, f32 scale, f32 param);
extern void func_00136F80(EgEquipWave4Actor *actor, const EgEquipWave4Vec3 *pos);
extern s32 func_0013C388(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action, f32 detect_range);
extern void func_00118978(EgEquipWave4Actor *actor, s32 state_id);
extern u8 func_00139960(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action, f32 step_amount);
extern s32 func_001395C0(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action);
extern void func_0013A130(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action);
extern void func_0013EC08(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action, s32 flags);
extern void func_0012EE80(EgEquipWave4Actor *actor, EgEquipWave4TurnState *turn_state, f32 target_angle, f32 turn_speed);
extern void func_0013DFE0(EgEquipWave4Actor *actor);
extern s32 func_00139808(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action);

void EgEquip_CheckActorInteraction(EgEquipWave4Actor *actor);
s32 EgEquip_EvaluateAttackHit(EgEquipWave4HitContext *hit_ctx, EgEquipWave4Actor *target_actor);
void EgEquip_ApplyDamageAndEffects(EgEquipWave4Actor *actor, s32 damage, const EgEquipWave4Vec3 *hit_pos);
void EgEquip_UpdateActionAnimationEnd(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action);
void EgEquip_TryEnterEngageAction(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action);
s32 EgEquip_StepActionPatternA(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action);
s32 EgEquip_StepActionPatternB(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action);
void EgEquip_UpdateMaterializeEffect(EgEquipWave4Actor *actor, EgEquipWave4ActionState *action);

#endif /* EG_EQUIP_ACTION_PATTERN_TABLE_H */
