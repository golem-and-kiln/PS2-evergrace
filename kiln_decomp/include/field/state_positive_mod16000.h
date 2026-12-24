#ifndef EG_FIELD_STATE_POSITIVE_MOD16000_H
#define EG_FIELD_STATE_POSITIVE_MOD16000_H

#include "field/state_dialog_turn.h"

#define EGFIELD_DMAC_D2_CHCR (*(volatile u32 *)0x1000A000)
#define EGFIELD_GIF_STAT     (*(volatile u32 *)0x10003020)

typedef struct StatePositiveMod16000EgFieldVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} StatePositiveMod16000EgFieldVec4;

typedef struct EgFieldSkeletonNode {
    u8 bone_id;
    u8 flags;
    u8 bone_type;
    u8 reserved_03;
    s32 parent_index;
    s32 child_index;
    s32 sibling_index;
} EgFieldSkeletonNode;

typedef struct EgFieldSkeletonDesc {
    u8 reserved_00;
    u8 bone_count;
    u8 sub_count;
    u8 extra_flag;
    u32 reserved_04;
    EgFieldSkeletonNode *nodes;
    u32 sub_info;
    u8 *keyed_count_ptr;
    EgFieldSkeletonNode *extra_nodes[1];
} EgFieldSkeletonDesc;

typedef struct EgFieldAnimBone {
    u8 reserved_00[0x80];
    StatePositiveMod16000EgFieldVec4 pos;
    StatePositiveMod16000EgFieldVec4 rot;
    struct EgFieldAnimBone *parent;
    struct EgFieldAnimBone *child;
    struct EgFieldAnimBone *sibling;
    u8 reserved_ac;
    u8 bone_type;
    u8 bone_id;
    u8 flags;
    u8 reserved_b0[0x10];
} EgFieldAnimBone;

typedef struct EgFieldClothNode {
    u8 index;
    u8 reserved_01[3];
    u16 id_a;
    u16 id_b;
    f32 param_x;
    f32 param_y;
    f32 param_z;
    void *payload;
} EgFieldClothNode;

typedef struct EgFieldClothSubWork {
    u8 node_count;
    u8 count_01;
    u8 has_extra_data_02;
    u8 type_03;
    EgFieldClothNode *nodes;
    void *weights;
    void *extra_ptr;
    void *src_header;
    u8 reserved_14[0x10];
} EgFieldClothSubWork;

typedef struct EgFieldClothStreamHead {
    u8 count_01;
    u8 has_extra_data_02;
    u16 weight_word_offset;
    u8 type_03;
    u8 reserved_05[0x0B];
    u8 extra_data[1];
} EgFieldClothStreamHead;

typedef struct EgFieldClothStreamNode {
    u8 index;
    u8 reserved_01;
    u16 id_a;
    u32 word_stride;
    f32 param_x;
    f32 param_y;
    f32 param_z;
    u16 id_b;
    u8 reserved_16[0x0A];
    u8 payload[1];
} EgFieldClothStreamNode;

typedef struct EgFieldClothMeta {
    u8 reserved_00[5];
    u8 node_count;
    u8 reserved_06[0x26];
    s32 word_count;
} EgFieldClothMeta;

typedef struct EgFieldClothHolder {
    u8 reserved_00[0x20];
    EgFieldClothSubWork *sub_work;
} EgFieldClothHolder;

typedef struct EgFieldAnimWork {
    EgFieldAnimBone *bones;
    u8 reserved_04[0x0C];
    EgFieldClothSubWork *sub_ctrl;
    void *extra_block;
    u32 reserved_18;
    f32 scale_w;
} EgFieldAnimWork;

typedef struct EgFieldFullBounds {
    f32 xz_radius;
    f32 xz_radius_sq;
    f32 xyz_radius_sq;
    f32 min_y;
    f32 max_y;
    f32 mid_y;
    u8 prim_a_count_18;
    u8 collidable;
    u8 reserved_1a[6];
} EgFieldFullBounds;

typedef struct EgFieldMeshPrim {
    u8 flag_a;
    u8 flag_b;
    u8 reserved_02[6];
} EgFieldMeshPrim;

typedef struct EgFieldMeshHeader {
    u8 tri_count;
    u8 quad_count;
    u8 vertex_count;
    u8 reserved_03;
    u16 vertex_word_offset;
    u16 reserved_06;
    EgFieldMeshPrim prims[1];
} EgFieldMeshHeader;

typedef struct EgFieldActorRigFull {
    u8 reserved_00[0x18];
    void *model_data;
    EgFieldFullBounds *bounds;
    EgFieldSkeletonDesc *skel_desc;
    u32 reserved_24;
} EgFieldActorRigFull;

typedef struct EgFieldDynActor {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 reserved_010[0x20];
    f32 scale;
    u8 reserved_034[0xDC];
    EgFieldActorRigFull *rig;
    u8 reserved_114[0x2F];
    u8 inactive;
    u8 reserved_144[0x5E];
    u8 skip_collision;
    u8 reserved_1a3[0x5D];
} EgFieldDynActor;

typedef struct EgFieldPushWork {
    u8 reserved_00[4];
    f32 y;
    u8 reserved_08[0x0A];
    u8 skip_flag;
} EgFieldPushWork;

typedef struct EgFieldCollisionState {
    u8 reserved_00;
    u8 hit_flag;
} EgFieldCollisionState;

typedef struct EgFieldGsTexHeader {
    u32 end_offset;
    u32 clut_offset;
    u64 reserved_08;
    u64 tex0;
    u64 reserved_18;
    u8 data[1];
} EgFieldGsTexHeader;

typedef struct EgFieldGsLoadImage {
    u32 raw[16];
} EgFieldGsLoadImage;

typedef struct EgFieldCameraAim {
    u8 reserved_00[0xD0];
    f32 look_pitch;
    f32 look_yaw;
} EgFieldCameraAim;

typedef struct EgFieldCameraFlags {
    u8 reserved_00[0x46];
    u8 aim_active;
} EgFieldCameraFlags;

typedef struct EgFieldCameraRig {
    u8 reserved_00[0x24];
    EgFieldCameraFlags *flags;
} EgFieldCameraRig;

typedef struct EgFieldCombatActor {
    u8 reserved_000[0x141];
    u8 hit_state;
} EgFieldCombatActor;

typedef struct EgFieldHitPayload {
    u8 reserved_00[0x10];
    u8 pos_data[1];
} EgFieldHitPayload;

typedef struct EgFieldPlayerClimbOverlay {
    u8 reserved_000[0x150];
    s16 climb_timer;
} EgFieldPlayerClimbOverlay;

typedef struct EgFieldCombatOverlay {
    u8 reserved_000[4];
    f32 speed_scale;
    u8 reserved_008[0x38];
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
    u8 reserved_0f0[0x70];
    s8 jump_anim_id;
    u8 reserved_161[7];
    f32 jump_speed;
    f32 climb_speed;
} EgFieldCombatOverlay;

extern EgFieldCameraAim g_egfield_env_matrices;
extern EgFieldCollisionState g_egfield_push_impulses;
extern EgFieldCameraRig *g_egfield_camera_ptr;
extern s32 g_egfield_upper_bone_indices[2];
extern s32 g_egfield_guard_effect_id;
extern u8 g_egfield_pad_mode;
extern u8 *g_egfield_pad_pressure_ptr;
extern StatePositiveMod16000EgFieldVec4 g_egfield_unit_vec4;

extern f32 g_egfield_bounds_max_y_init;
extern f32 g_egfield_bounds_min_y_init;
extern f32 g_egfield_aim_reset_factor_a;
extern f32 g_egfield_aim_reset_max_a;
extern f32 g_egfield_aim_reset_max_b;
extern f32 g_egfield_aim_pitch_factor_a;
extern f32 g_egfield_aim_pitch_max_a;
extern f32 g_egfield_aim_pitch_factor_b;
extern f32 g_egfield_aim_pitch_max_b;
extern f32 g_egfield_aim_pitch_factor_c;
extern f32 g_egfield_aim_pitch_max_c;
extern f32 g_egfield_look_factor_a;
extern f32 g_egfield_look_max_a;
extern f32 g_egfield_look_factor_b;
extern f32 g_egfield_look_max_b;
extern f32 g_egfield_combat_turn_factor;
extern f32 g_egfield_combat_turn_max_step;
extern f32 g_egfield_combat_turn_min_step;
extern f32 g_egfield_climb_decel_factor;

extern u32 g_egequip_default_state_id;
extern u8 *g_egcore_draw_pool_cursor;
extern EgFieldDynActor *g_egboot_entity_b_list;
extern s32 g_egboot_entity_b_count;
extern s32 g_egworld_slot_value_12;
extern f32 g_egfield_push_radius_x;
extern f32 g_egfield_push_radius_z;
extern f32 g_egfield_push_radius_sq;
extern EgFieldGsLoadImage g_egfield_gs_load_image;

void sceGsSyncPath(s32 mode, s32 timeout);
void sceGsSetDefLoadImage(EgFieldGsLoadImage *lp, s16 dbp, s16 dbw, s16 dpsm, s16 x, s16 y, s16 w, s16 h);
void FlushCache(s32 mode);
void sceGsExecLoadImage(EgFieldGsLoadImage *lp, u32 *src_addr);
f32 sqrtf(f32 value);
void *memset(void *dst, s32 value, size_t size);

void EgCore_UpdateModelMatrixAndQuad(struct EgFieldActor *actor, s32 mode);
void EgField_TagNodeChains(struct EgFieldActor *actor);
s32 ActorModel_HasPartTag(struct EgFieldActor *actor, s32 anim_id);
void EgField_ComputeBoneWorldTransform(struct EgFieldActor *actor, EgFieldAnimBone *bone, s32 mode, StatePositiveMod16000EgFieldVec4 *out_angles);
s32 EgEquip_CheckSpecialActionCondition(EgFieldCombatActor *attacker);
void EgMenu_CancelDefaultTask(void);
void EgEquip_CollectSurfaceContacts(struct EgFieldActor *actor, void *other_actor, StatePositiveMod16000EgFieldVec4 *delta);
void EgEquip_ResolveGroundAndCeilingHits(struct EgFieldActor *actor, EgFieldPushWork *push_work, f32 step_height);
void EgWorld_PlaySoundEffectAtPos(u8 *pos_data, s32 effect_id, s32 count, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8);
void EgWorld_EnqueuePendingEntry(s32 force_a, s32 force_b);
void EgUtil_StepAngleVec3Linear(StatePositiveMod16000EgFieldVec4 *target_vec, StatePositiveMod16000EgFieldVec4 *cur_vec, f32 factor, f32 max_step);
f32 EgUtil_AngleSignedDiff(f32 target, f32 current);
void Memory_CopyWords(void *dst, const void *src, s32 word_count);
void *Memory_AlignUp(void *cursor, s32 alignment);

void EgField_InitActorSkeleton(struct EgFieldActor *actor);
void EgField_InitClothWork(EgFieldClothHolder *holder, EgFieldClothMeta *meta, s32 is_compact);
void *EgField_UploadTexClut(EgFieldGsTexHeader *tex_header);
void EgField_ComputeRigBounds(struct EgFieldActorRig *rig, u32 *mesh_table, s32 table_index);
void EgField_UpdateUpperBodyAim(s32 mode_param);
void EgField_HandleGuardHit(EgFieldCombatActor *self_actor, EgFieldCombatActor *attacker, EgFieldHitPayload *hit_info);
s32 EgField_UpdateCombatAttackState(s32 state_id);
s32 EgField_UpdateClimbJumpState(s32 state_id);
void EgField_ResolveActorCollisions(struct EgFieldActor *actor, EgFieldPushWork *push_work, f32 diameter, f32 step_height);

#endif /* EG_FIELD_STATE_POSITIVE_MOD16000_H */
