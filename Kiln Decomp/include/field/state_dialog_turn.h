#ifndef EG_FIELD_STATE_DIALOG_TURN_H
#define EG_FIELD_STATE_DIALOG_TURN_H

typedef struct EgFieldRigBounds {
    u8 reserved_00[0x10];
    f32 height;
} EgFieldRigBounds;

typedef struct EgFieldRigProperties {
    u8 reserved_00[0x12];
    u8 dialog_flags;
} EgFieldRigProperties;

typedef struct EgFieldActorRig {
    u8 reserved_00[0x18];
    void *model_data;
    EgFieldRigBounds *bounds;
    u32 reserved_20;
    EgFieldRigProperties *properties;
} EgFieldActorRig;

typedef struct EgFieldAnimController {
    u32 reserved_00;
    u8 state_flag;
    u8 reserved_05;
    u16 anim_id;
} EgFieldAnimController;

typedef struct EgFieldActor {
    f32 x;
    f32 y;
    f32 z;
    u8 reserved_00c[0x18];
    f32 facing_angle;
    u8 reserved_028[0xE8];
    EgFieldActorRig *rig;
    u32 reserved_114;
    EgFieldAnimController *anim_ctrl;
    u8 reserved_11c[0x88];
    f32 ground_y;
    u8 reserved_1a8[0x0B];
    u8 ground_lock;
    u8 reserved_1b4[0x3E];
    u8 facing_lock;
    u8 reserved_1f3[0x2D];
} EgFieldActor;

typedef struct EgFieldControlBlock {
    u8 reserved_000[3];
    u8 equip_flag_a;
    f32 speed_scale;
    u8 reserved_008[9];
    u8 equip_flag_b;
    u8 reserved_012[0x2E];
    u8 move_mode;
    u8 reserved_041[3];
    f32 target_angle;
    u32 reserved_048;
    f32 move_velocity;
    u8 reserved_050[0x20];
    s8 action_state;
    s8 combo_cur_anim;
    s8 combo_next_anim;
    s8 action_substate;
    u8 reserved_074;
    u8 action_active;
    u8 reserved_076[6];
    f32 recoil_speed;
    u8 reserved_080[0x0B];
    s8 action_anim_id;
    u8 reserved_08c[4];
    s32 action_timer;
    f32 action_power;
    s8 guard_hit_state;
    u8 guard_hit_flag;
    u16 reserved_09a;
    u32 guard_timer;
    u8 reserved_0a0[0x40];
    u8 lockon_active;
    u8 look_enable;
    u8 reserved_0e2[6];
    f32 aim_pitch;
    f32 aim_yaw;
    u8 reserved_0f0[0x20];
    u8 turn_enabled;
    u8 turn_anim_id;
    u16 reserved_112;
    f32 turn_target_angle;
    u8 reserved_118[0x28];
    u8 fall_lock;
    u8 reserved_141;
    u16 fall_frames;
    f32 fall_speed;
    u8 reserved_148[8];
    union {
        s16 land_frames;
        s16 climb_timer;
    };
    u16 reserved_152;
    f32 land_speed;
    u8 reserved_158[8];
    s8 jump_anim_id;
    u8 reserved_161[5];
    u16 jump_frames;
    union {
        f32 jump_speed;
        f32 climb_speed;
    };
    u8 reserved_16c[7];
    u8 fade_started;
    u8 reserved_174[0x9C];
    u8 dialog_active_a;
    s8 dialog_fade_a;
    u16 reserved_212;
    EgFieldActor *dialog_target_a;
    u8 reserved_218[0x80];
    u8 dialog_active_b;
    s8 dialog_fade_b;
    u8 dialog_timer_b;
    u8 reserved_29b[0x85];
    u8 marker_mode_a;
    u8 reserved_321[0x0F];
    u8 marker_mode_b;
    u8 reserved_331[7];
    s64 marker_duration;
    u8 reserved_340[0x20];
    f32 marker_x;
    f32 marker_y;
    f32 marker_z;
    f32 marker_w;
} EgFieldControlBlock;

typedef struct EgFieldPartyInventory {
    u32 active_slot_raw;
    u8 reserved_04[0x78];
    u8 slot_equip_ids[2][8];
} EgFieldPartyInventory;

typedef struct EgFieldEquipSettings {
    u8 reserved_00[0x13];
    u8 active_equip_slot[2];
} EgFieldEquipSettings;

typedef struct EgFieldWarpMarker {
    u8 reserved_00[0x30];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
} EgFieldWarpMarker;

typedef struct EgFieldSpatialCell {
    u16 count;
    u8 actor_indices[30];
} EgFieldSpatialCell;

typedef struct EgFieldGridBucket {
    u8 *indices;
    u32 count;
} EgFieldGridBucket;

extern EgFieldEquipSettings g_egcore_hud_overlay;
extern EgFieldGridBucket g_egfield_grid_buckets[32][32];
extern EgFieldWarpMarker g_egfield_spawn_marker;
extern EgFieldControlBlock g_egfield_player_status;
extern u8 g_egfield_spawn_slots_d[];
extern EgFieldPartyInventory g_egcore_party_status;
extern EgFieldActor g_egfield_spawn_pos;

extern f32 g_egfield_grid_min_y_init;
extern f32 g_egfield_turn_angle_threshold;
extern f32 g_egfield_turn_step_factor;
extern f32 g_egfield_turn_max_step;
extern f32 g_egfield_turn_min_step;
extern f32 g_egfield_talk_angle_offset;
extern f32 g_egfield_talk_turn_factor;
extern f32 g_egfield_talk_turn_max_step;

extern EgFieldSpatialCell *g_egboot_scratch_bank_ptr_1;
extern u8 *g_egcore_draw_slice_cursor;
extern s32 g_egfield_dialog_flag;
extern s32 g_egcore_overlay_locked;
extern EgFieldActor *g_egboot_entity_a_list;
extern s32 g_egboot_entity_a_count;
extern f32 g_egfield_grid_max_y;
extern s32 g_egcombat_prev_menu_state;

void EgBoot_SetOverlayTransform(s32 duration, f32 x0, f32 y0, f32 z0, f32 r0, f32 g0, f32 b0, f32 a0, f32 r1, f32 g1, f32 b1, f32 a1, f32 scale);
void EgBoot_SetOverlayCmdMode(s32 active);
s32 EgBoot_IsVifModeEnabled(void);
s32 EgField_UpdateEntityAnimAlt(EgFieldActor *actor, s32 anim_id, s32 loop_flag);
void EgField_UpdateAnimAndModel(EgFieldActor *actor, s32 anim_id);
s32 EgField_UpdateEntityAnim(EgFieldActor *actor, s32 anim_id, s32 loop_flag);
s32 ActorModel_GetAttachSlotId(EgFieldActor *actor);
void EgField_FindTargetEntity(s32 mode);
void EgScript_UpdateEquipDurability(s32 param_a, s32 param_b, s32 param_c);
s32 EgScript_GetOrSetSlotBrokenFlag(u32 slot_type, u32 item_id, s32 mode);
void EgField_OffsetSpawnPosXZ(f32 step_distance);
void Math_StepTowardS8(s32 target, s8 *value_ptr, s32 step);
s32 EgWorld_LerpStepFloatTowards(f32 *value_ptr, f32 target, f32 factor, f32 max_step);
void EgWorld_LerpStepFloatClamped(f32 *angle_ptr, f32 target, f32 factor, f32 max_step, f32 min_step);
void EgWorld_LerpStepWrappedAngle(f32 *angle_ptr, f32 target, f32 factor, f32 max_step);
f32 EgUtil_AngleAbsDiff(f32 target, f32 current);
void Memory_ZeroWords(void *dst, s32 word_count);

void EgField_BuildActorSpatialGrid(void);
void EgField_UpdateDialogFade(void);
void EgField_TriggerEquipSkillMarker(void);
s32 EgField_UpdateTurnState(s32 state_id);
s32 EgField_UpdateFallState(s32 state_id);
s32 EgField_UpdateActionStopState(s32 state_id);
s32 EgField_UpdateUpperEquipAnim(s32 state_id);
s32 EgField_UpdateJumpState(s32 state_id);
s32 EgField_UpdateKnockbackFallState(s32 state_id);
s32 EgField_UpdateInteractionTurnState(s32 state_id);
s32 EgField_UpdateDialogTalkState(s32 state_id);

#endif /* EG_FIELD_STATE_DIALOG_TURN_H */
