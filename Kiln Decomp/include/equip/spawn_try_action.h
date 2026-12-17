#ifndef EG_EQUIP_SPAWN_TRY_ACTION_H
#define EG_EQUIP_SPAWN_TRY_ACTION_H

#include "common.h"

typedef struct EgEquipW7Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgEquipW7Vec4;

typedef struct EgEquipW7ProbeDir {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgEquipW7ProbeDir;

typedef struct EgEquipW7RangePair {
    f32 min_val;
    f32 max_val;
} EgEquipW7RangePair;

typedef struct EgEquipW7AnimCtrl {
    u8 pad_00[0x04];
    u8 anim_id;
    u8 pad_05;
    u16 current_frame;
    u16 target_frame;
} EgEquipW7AnimCtrl;

typedef struct EgEquipW7BitEntry {
    u8 bit_index;
    u8 pad_01[0x17];
} EgEquipW7BitEntry;

typedef struct EgEquipW7BitList {
    u8 count;
    u8 pad_01[0x03];
    EgEquipW7BitEntry *entries;
} EgEquipW7BitList;

typedef struct EgEquipW7DescAction {
    u8 anim_00;
    u8 sfx_slot_offset_01;
    u8 action_disabled_02;
    s8 hit_mode_03;
    f32 val_04;
    f32 val_08;
    u8 pad_0c[0x0C];
} EgEquipW7DescAction;

typedef struct EgEquipW7ActorDescriptor {
    u16 pad_00;
    u16 u16_02;
    f32 f32_04;
    f32 f32_08;
    f32 f32_0c;
    f32 scale_10;
    s16 s16_14;
    u8 pad_16[0x4A];
    f32 spawn_dist_60;
    u8 spawn_weight_64;
    u8 pad_65[0x09];
    s8 s8_6e;
    u8 u8_6f;
    u8 pad_70[0x02];
    u8 u8_72;
    u8 pad_73[0x0D];
    EgEquipW7DescAction actions_80[4];
    u8 pad_e0[0x30];
    f32 f32_110;
    f32 f32_114;
    s16 s16_118[3];
    u8 u8_11e[3];
    u8 pad_121[0x07];
    f32 y_offset_128;
    u16 u16_12c;
    u8 pad_12e[0x06];
    u8 persist_mode_a_134;
    u8 persist_mode_b_135;
    u8 skip_ground_turn_136;
    u8 skip_break_steal_137;
    u8 charge_reaction_mode_138;
} EgEquipW7ActorDescriptor;

typedef struct EgEquipW7SlotLink {
    u8 pad_00[0x20];
    EgEquipW7BitList *bit_list_20;
    EgEquipW7ActorDescriptor *descriptor;
    void *script_data_28;
} EgEquipW7SlotLink;

typedef struct EgEquipW7PushWork {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 wall_blocked_10;
    u8 pad_11[0x0E];
    u8 ground_state_1f;
} EgEquipW7PushWork;

typedef struct EgEquipW7ScriptStream {
    u32 words[4];
} EgEquipW7ScriptStream;

typedef struct EgEquipW7SpawnOffset {
    u8 id_00;
    u8 pad_01[0x03];
    s16 target_id_04;
    u8 pad_06[0x0A];
} EgEquipW7SpawnOffset;

typedef struct EgEquipW7Actor {
    EgEquipW7Vec4 pos;
    EgEquipW7Vec4 prev_pos;
    u32 init_param_20;
    f32 angle;
    u32 init_param_28;
    f32 scale_w_2c;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    f32 scale_w_3c;
    u8 pad_040[0xC0];
    f32 color_rgba[4];
    EgEquipW7SlotLink *slot_link;
    u32 pad_114;
    EgEquipW7AnimCtrl *anim_ctrl;
    u8 pad_11c[0x20];
    s16 record_index;
    u8 pad_13e;
    u8 visual_flag;
    u8 pad_140;
    u8 faction_kind_141;
    u8 pad_142;
    u8 active_state_143;
    u8 pad_144[0x04];
    u32 layer_mask_148;
    u8 pad_14c[0x04];
    u16 hit_flags_150;
    u16 hit_flags_152;
    s16 hit_timer_154;
    u8 pad_156[0x3A];
    s16 item_slots[8];
    EgEquipW7PushWork push_work_1a0;
    u8 pad_1c0[0x20];
    EgEquipW7ScriptStream script_stream_1e0;
    EgEquipW7SpawnOffset spawn_offset_1f0;
    u16 u16_200;
    u16 pad_202;
    f32 vel_204;
    f32 vel_208;
    f32 vel_20c;
    u8 pad_210;
    u8 lock_motion_211;
    s8 spawn_blocked_212;
    u8 pad_213[0x0D];
} EgEquipW7Actor;

typedef struct EgEquipW7PlayerActor {
    EgEquipW7Actor base;
    u8 pad_220[0x94];
    f32 offset_y_2b4;
} EgEquipW7PlayerActor;

typedef struct EgEquipW7MotionState {
    u32 flags_00;
    u32 flags_04;
    u8 mode_08;
    u8 anim_id_09;
    u8 pad_0a;
    u8 pad_0b[0x09];
    f32 angle_14;
    f32 radius_18;
    f32 float_1c;
    u8 pad_20[0x08];
    u8 slot_28;
    u8 pad_29[0x1B];
    f32 move_speed_44;
    u8 pad_48[0x18];
    u8 state_60;
    u8 prob_61;
    u8 pad_62[0x02];
    s16 step_state_64;
    u8 action_active_66;
    u8 active_67;
    u8 phase_68;
    u8 pad_69;
    u8 sub_flag_6a;
    u8 reset_clear_6b;
    u8 pad_6c[0x10];
    f32 scale_7c;
    EgEquipW7RangePair ranges_80[4];
    u32 u32_a0;
    f32 pos_a4;
    f32 pos_a8;
    f32 pos_ac;
    f32 angle_b0;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad_b7;
    f32 move_speed_b8;
    f32 move_decel_bc;
    f32 move_angle_c0;
    s16 trigger_frame_c4;
    u8 pad_c6[0x2A];
} EgEquipW7MotionState;

typedef struct EgEquipW7LayerSpawnEntry {
    u16 tmpl_id_a;
    u16 tmpl_id_b;
    f32 spawn_prob;
    u8 layer_flag;
    u8 pad_09[0x07];
} EgEquipW7LayerSpawnEntry;

typedef struct EgEquipW7SpawnTemplate {
    u16 pad_00;
    s16 kind_id;
    u8 pad_04[0x20];
    EgEquipW7ActorDescriptor *descriptor;
    u8 pad_28[0x18];
} EgEquipW7SpawnTemplate;

typedef struct EgEquipW7InvItem {
    u8 pad_00[0x03];
    u8 equip_slot_03;
    u8 pad_04[0x21];
    u8 lock_flag_25;
} EgEquipW7InvItem;

typedef struct EgEquipW7PartyStatus {
    u32 parity;
    u8 pad_04[0x1C];
    s16 stat_20;
    s16 stat_22;
    u8 pad_24[0x5F];
    u8 slot_83[2][8];
} EgEquipW7PartyStatus;

typedef struct EgEquipW7MenuTask {
    u8 pad_00[0x14];
    s32 state_14;
    EgEquipW7Actor *actor_18;
    u8 pad_1c[0x334];
} EgEquipW7MenuTask;

extern s32 g_egfield_dialog_flag;
extern u32 g_egequip_default_state_id;
extern u32 g_egequip_init_flag;
extern u32 g_egequip_active_count;
extern s32 g_egboot_active_layer_mask;
extern void *g_egcore_draw_slice_cursor;
extern EgEquipW7Actor g_egboot_static_nodes_220[];
extern EgEquipW7SpawnTemplate g_egactor_spawn_templates[];
extern EgEquipW7SpawnOffset g_egactor_spawn_offsets[];
extern EgEquipW7PlayerActor g_egfield_spawn_pos;
extern void *g_egequip_work_buffer_ptrs[];
extern EgEquipW7MotionState g_egcore_model_specs[];
extern EgEquipW7InvItem *g_egscript_inventory_blocks[];
extern EgEquipW7PartyStatus g_egcore_party_status;
extern EgEquipW7MenuTask g_egmenu_tasks[];

extern u32 g_egequip_w7_active_layer_id;
extern EgEquipW7LayerSpawnEntry g_egequip_w7_layer_spawn_table[32];
extern f32 g_egequip_w7_spawn_angle_scale;
extern f32 g_egequip_w7_spawn_angle_bias;
extern f32 g_egequip_w7_spawn_facing_offset;
extern u32 g_egequip_w7_spawn_layer_mask;
extern u8 g_egequip_w7_player_hit_mode;
extern f32 g_egequip_w7_turn_thresh_a;
extern f32 g_egequip_w7_turn_thresh_b;
extern f32 g_egequip_w7_turn_thresh_c;
extern f32 g_egequip_w7_charge_turn_thresh_a;
extern f32 g_egequip_w7_charge_turn_thresh_b;
extern f32 g_egequip_w7_charge_turn_thresh_c;
extern f32 g_egequip_w7_charge_turn_thresh_d;
extern f32 g_egequip_w7_charge_turn_thresh_e;

extern s32 rand(void);
extern f32 sinf(f32 x);
extern f32 CRT__cosf(f32 x);
extern f32 atan2f(f32 y, f32 x);
extern void EgCore_TriggerEntityAttachment(EgEquipW7Actor *actor, s32 mode_or_sound);
extern void EgCore_UpdateActorAttachStatus(EgEquipW7Actor *actor, s32 new_status);
extern void EgCore_InitEntitySlot(EgEquipW7Actor *actor, const EgEquipW7SpawnTemplate *tmpl, s32 mode, s32 param3, s32 param4, s32 param5);
extern s32 EgField_UpdateEntityAnim(EgEquipW7Actor *actor, s32 anim_id, s32 step_param);
extern s32 ActorModel_HasPartTag(const EgEquipW7Actor *actor, s32 target_tag);
extern void EgField_UpdateAndResolveCollisions(EgEquipW7Actor *actor, EgEquipW7PushWork *push_work, f32 radius_xz, f32 height);
extern s32 EgEquip_ProbeSegmentAgainstWorld(const EgEquipW7Actor *origin_actor, const EgEquipW7ProbeDir *probe_dir, f32 max_dist, s32 p3, s32 p4, s32 p5);
extern void EgEquip_InitActorByPattern(EgEquipW7Actor *actor);
extern s32 Equip_GetSlotAttribute(const EgEquipW7Actor *actor, const EgEquipW7MotionState *motion, s32 slot_kind);
extern s32 EgEquip_SetupActionMoveProbe(EgEquipW7Actor *actor, EgEquipW7MotionState *motion, s32 mode);
extern s32 EgEquip_InitRandomFallbackTarget(EgEquipW7Actor *actor, EgEquipW7MotionState *motion);
extern s32 EgEquip_ProcessActorDamageReaction(EgEquipW7Actor *actor, EgEquipW7MotionState *motion, u8 aggro_flag);
extern void EgEquip_FlushMissingVoice(EgEquipW7Actor *actor);
extern void EgEquip_IncrementActiveCount(EgEquipW7Actor *actor);
extern s32 EgAi_SpawnDynamicEntity(EgEquipW7Actor *actor, s32 item_id, s32 force_replace);
extern s32 EgAi_UpdateSlotEntryCount(s32 item_id, s32 delta, s32 mode);
extern s32 EgActor_HasActiveTargetId(s32 target_id);
extern void EgScript_UpdateEquipDurability(s32 slot_id, s32 mode, s32 param);
extern void EgMenu_InitActionTimeline(EgEquipW7ScriptStream *stream, void *script_data);
extern void EgCombat_AdvanceUnitScript(EgEquipW7Actor *actor, s32 anim_id, s32 frame, EgEquipW7ScriptStream *stream);
extern void EgRender_AssignObjectSlots(EgEquipW7Actor *actor);
extern void EgWorld_ReleaseEntitySound(EgEquipW7Actor *actor);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern f32 EgUtil_WrapAngle(f32 angle);
extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern void Memory_CopyWords(u32 *dst, const u32 *src, u32 word_count);
extern f32 EgUtil_AngleSignedDiff(f32 angle_a, f32 angle_b);
extern f32 EgUtil_AngleAbsDiff(f32 angle_a, f32 angle_b);

static inline f32 eg_w7_f32_from_bits(u32 bits) {
    union {
        u32 u;
        f32 f;
    } conv;
    conv.u = bits;
    return conv.f;
}

static inline void eg_w7_zero_actor(EgEquipW7Actor *actor, u32 word_count) {
    Memory_ZeroWords((u32 *)actor, word_count);
}

static inline void eg_w7_copy_spawn_offset(EgEquipW7SpawnOffset *dst, const EgEquipW7SpawnOffset *src, u32 word_count) {
    Memory_CopyWords((u32 *)dst, (const u32 *)src, word_count);
}

void EgEquip_ResetActorModelState(EgEquipW7Actor *actor);
void EgEquip_SpawnActorByTemplateId(s32 spawn_id, f32 pos_x, f32 pos_y, f32 pos_z, f32 angle);
void EgEquip_TrySpawnActiveLayerActor(void);
void EgEquip_SelectNextActionPhase(EgEquipW7Actor *actor, EgEquipW7MotionState *motion);
s32 EgEquip_SetupChargeMovePhase(EgEquipW7Actor *actor, EgEquipW7MotionState *motion, s32 step_count);
void EgEquip_UpdateChargePulseColor(EgEquipW7Actor *actor, EgEquipW7MotionState *motion);
void EgEquip_UpdateActionScaleFade(EgEquipW7Actor *actor, EgEquipW7MotionState *motion);
void EgEquip_TryBreakOrStealTarget(EgEquipW7Actor *actor, EgEquipW7MotionState *motion_unused, s32 mode, s32 param);
void EgEquip_HandleAttackHitReaction(EgEquipW7Actor *actor, EgEquipW7Actor *other_actor);

#endif /* EG_EQUIP_SPAWN_TRY_ACTION_H */
