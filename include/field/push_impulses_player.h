#ifndef EG_FIELD_PUSH_IMPULSES_PLAYER_H
#define EG_FIELD_PUSH_IMPULSES_PLAYER_H

#include <stddef.h>
#include "common.h"
#include "field/setup_spawn_slots.h"

typedef struct EgFieldMatrix4 {
    f32 cols[4][4];
} EgFieldMatrix4;

typedef struct EgFieldEnvMatrices {
    EgFieldMatrix4 mat_a;
    EgFieldMatrix4 mat_b;
    EgFieldMatrix4 mat_c;
    u8 reserved_c0[0x10];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} EgFieldEnvMatrices;

typedef struct EgFieldPushImpulseList {
    u8 count;
    u8 reserved_01[0x0F];
    f32 angles[32];
    f32 magnitudes[32];
    f32 disp_x[32];
    f32 disp_z[32];
    u8 hit_flags[32];
} EgFieldPushImpulseList;

typedef struct EgFieldPushResult {
    u8 reserved_00[0x18];
    f32 turn_delta;
    u8 hit_type;
    u8 reserved_1d[3];
} EgFieldPushResult;

typedef struct EgFieldDialogTextBank {
    u8 reserved_00[0x30];
    u8 entries[2][20];
    const char *subtitle;
} EgFieldDialogTextBank;

typedef struct EgFieldRigPart {
    u8 reserved_00;
    u8 flags;
    u8 reserved_02[0x1E];
    EgFieldTrackStream *track_stream;
    EgFieldDialogTextBank *text_bank;
    void *mesh_part;
    u8 reserved_2c[0x14];
} EgFieldRigPart;

typedef struct EgFieldEquipSlot {
    u8 reserved_000[0x110];
    EgFieldRigPart *rig_part;
    u8 reserved_114[0x3C];
} EgFieldEquipSlot;

typedef struct EgFieldPlatformBody {
    f32 x;
    f32 y;
    f32 z;
    u8 reserved_0c[0x18];
    f32 facing_angle;
    u8 reserved_28[0x119];
    u8 state_141;
    u8 reserved_142[0xAE];
    u64 flags_1f0;
} EgFieldPlatformBody;

typedef struct EgFieldMoveEntity {
    f32 x;
    f32 y;
    f32 z;
    u32 reserved_0c;
    f32 prev_x;
    f32 prev_y;
    f32 prev_z;
    u8 reserved_1c[8];
    f32 facing_angle;
    u8 reserved_28[0xE8];
    EgFieldRigPart *rig_part;
    u32 reserved_114;
    EgFieldRootAnimCtrl *anim_ctrl;
    u8 reserved_11c[0x25];
    u8 dialog_mode;
    u8 reserved_142[0x5E];
    EgFieldPlatformBody *platform_body;
    f32 ground_y;
    u32 jump_clamp_flag;
    f32 min_y_offset;
    u8 reserved_1b0[8];
    f32 turn_delta;
    u32 reserved_1bc;
    f32 platform_prev_x;
    f32 platform_prev_y;
    f32 platform_prev_z;
    u32 reserved_1cc;
    f32 platform_prev_yaw;
    u32 reserved_1d4;
    EgFieldPlatformBody *prev_platform;
    u32 reserved_1dc;
    u8 equip_slots[11][0x10];
    u8 reserved_290[0x18];
    f32 base_y;
} EgFieldMoveEntity;

typedef struct EgFieldDialogEntity {
    u8 reserved_000[0x110];
    EgFieldRigPart *rig_part;
    u8 reserved_114[0x2D];
    u8 dialog_mode;
    u8 reserved_142[0xB4];
    s8 text_index;
    u8 reserved_1f7[5];
    const char *custom_text;
} EgFieldDialogEntity;

typedef struct EgFieldDialogOverlay {
    u8 reserved_000[0x210];
    u8 active_a;
    u8 reserved_211[2];
    u8 count_a;
    EgFieldDialogEntity *target_entity;
    u8 reserved_218[8];
    u16 glyphs_a[40];
    u8 flags_a[40];
    u8 active_b;
    u8 reserved_299;
    u8 timer_b;
    u8 count_b;
    u32 reserved_29c[3];
    u16 glyphs_b[40];
    u8 flags_b[40];
} EgFieldDialogOverlay;

typedef struct EgFieldGroundStatusOverlay {
    u8 reserved_000[0x40];
    u8 move_mode;
    u8 reserved_041[0xFF];
    u8 fall_lock;
    u8 fall_state;
    u16 fall_substate;
    u32 fall_timer;
} EgFieldGroundStatusOverlay;

typedef struct EgFieldTrackLink {
    u8 flag;
    u8 reserved_01;
    u16 node_id;
    s32 saved_value;
    s32 next_index;
    s32 link_value;
} EgFieldTrackLink;

typedef struct EgFieldTrackChain {
    u8 reserved_00;
    u8 node_count;
    u8 group_count;
    u8 reserved_03;
    u32 reserved_04;
    EgFieldTrackLink *links;
    u32 reserved_0c;
    u8 *base_info;
    EgFieldTrackLink *link_ptrs[1];
} EgFieldTrackChain;

extern EgFieldEnvMatrices g_egfield_env_matrices;
extern EgFieldMatrix4 g_egfield_identity_matrix;
extern EgFieldMatrix4 g_egfield_proj_basis_a;
extern EgFieldMatrix4 g_egfield_proj_basis_b;
extern EgFieldPushImpulseList g_egfield_push_impulses;
extern f32 g_egfield_zero_turn_a;
extern f32 g_egfield_facing_offset_a;
extern f32 g_egfield_zero_turn_b;
extern f32 g_egfield_facing_offset_b;
extern f32 g_egfield_step_up_max;
extern f32 g_egfield_step_down_max;
extern f32 g_egfield_fall_slope_scale;
extern void *g_egfield_arena_cursor;
extern EgFieldEquipSlot g_egfield_equip_slots[11];
extern EgFieldRigPart g_egfield_player_rigs[11];

void sceVu0RotMatrixX(EgFieldMatrix4 *dst, const EgFieldMatrix4 *src, f32 angle);
void sceVu0RotMatrixY(EgFieldMatrix4 *dst, const EgFieldMatrix4 *src, f32 angle);
void sceVu0RotMatrixZ(EgFieldMatrix4 *dst, const EgFieldMatrix4 *src, f32 angle);
f32 atan2f(f32 y, f32 x);
f32 sqrtf(f32 value);
size_t strlen(const char *text);
f32 EgField_AngleDiff(f32 target, f32 current);
const char *EgField_DecodeTextGlyph(const char *text, u16 *dst_glyph);
void EgField_ApproachFloat(f32 *value_ptr, f32 target, f32 factor, f32 max_step);
EgFieldTrackLink *EgField_AlignArenaPtr(void *cursor, s32 alignment);
void EgField_DrawEquipPart(EgFieldMoveEntity *entity, u32 anim_id, u32 frame, void *slot_work);

void EgField_UpdateSkyMatrices(void);
void EgField_ApplyPushImpulses(EgFieldMoveEntity *entity, s32 skip_facing_update);
void EgField_ApplyPushImpulsesWithState(EgFieldMoveEntity *entity, EgFieldPushResult *result, s32 skip_facing_update);
void EgField_OpenEntityText(EgFieldDialogEntity *entity);
void EgField_FollowMovingPlatform(void);
void EgField_SnapPlayerToGround(s32 area_id);
s32 EgField_AllocTrackLink(EgFieldModelRig *model_rig, s32 target_id);
void EgField_RenderPlayerParts(void);

#endif /* EG_FIELD_PUSH_IMPULSES_PLAYER_H */
