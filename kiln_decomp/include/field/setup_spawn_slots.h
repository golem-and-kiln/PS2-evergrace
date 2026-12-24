#ifndef EG_FIELD_SETUP_SPAWN_SLOTS_H
#define EG_FIELD_SETUP_SPAWN_SLOTS_H

#include "common.h"
#include "field/packet_entity_offset.h"

#define EG_FIELD_SCRATCHPAD_VECS ((SetupSpawnSlotsEgFieldVec4 *)0x70000000)

typedef struct SetupSpawnSlotsEgFieldVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} SetupSpawnSlotsEgFieldVec4;

typedef struct EgFieldScaledMesh {
    u8 reserved_00[2];
    u8 vec_count;
    u8 reserved_03;
    u16 vec_offset_words;
    u16 reserved_06;
} EgFieldScaledMesh;

typedef struct SetupSpawnSlotsEgFieldMeshHost {
    u8 reserved_00[0x18];
    EgFieldScaledMesh *scaled_mesh;
} SetupSpawnSlotsEgFieldMeshHost;

typedef struct EgFieldPlayerStatus {
    u32 reserved_00;
    f32 stat_a;
    f32 stat_b;
    u8 reserved_0c[0x34];
    u8 move_mode;
    u8 reserved_41[3];
    f32 heading_offset;
    f32 heading_base;
    u8 reserved_4c[0xF4];
    u8 fall_lock;
    u8 fall_state;
    u8 reserved_142[6];
    f32 prev_y;
} EgFieldPlayerStatus;

typedef struct EgFieldRootMotion {
    u8 reserved_00[0x20];
    f32 dx;
    f32 dy;
    f32 dz;
} EgFieldRootMotion;

typedef struct EgFieldRootAnimCtrl {
    EgFieldSceneJoint *joints;
    u8 anim_id;
    u8 reserved_05;
    u16 current_frame;
    u16 target_frame;
    u16 reserved_0a;
    u32 reserved_0c;
    u32 enabled;
    EgFieldRootMotion *root_motion;
} EgFieldRootAnimCtrl;

typedef struct EgFieldActorEntity {
    f32 x;
    f32 y;
    f32 z;
    u8 reserved_0c[0x18];
    f32 facing_angle;
    u8 reserved_28[0xE8];
    EgFieldModelRig *model_rig;
    u32 reserved_114;
    EgFieldRootAnimCtrl *anim_ctrl;
    u8 reserved_11c[0x84];
    u32 ground_flag;
    u8 reserved_1a4[0x10];
    f32 fall_scale;
    u8 reserved_1b8[0x100];
    s16 cached_anim_id;
    s16 cached_anim_frame;
} EgFieldActorEntity;

typedef struct EgFieldGaugeTarget {
    u32 reserved_00;
    f32 curr_value;
    u8 reserved_08[0x0C];
    f32 max_value;
} EgFieldGaugeTarget;

typedef struct EgFieldGaugeConfig {
    u8 reserved_00[0x50];
    u32 msg_full;
    u32 param_full;
    u32 msg_low;
    u32 param_low;
} EgFieldGaugeConfig;

typedef struct EgFieldStageWorkA {
    u8 reserved_00[0x40];
    u32 slot_a;
    u32 slot_b;
    u32 slot_c;
    u8 reserved_4c[0x18];
    u8 active_flag;
} EgFieldStageWorkA;

typedef struct EgFieldStageWorkB {
    u8 state_a;
    u8 state_b;
    u8 reserved_02[0x16];
    u32 value_a;
    u8 reserved_1c[0x08];
    u32 value_b;
} EgFieldStageWorkB;

typedef struct SetupSpawnSlotsEgFieldRenderSettings {
    u32 reserved_00;
    u32 mode_flags;
    f32 draw_dist;
    f32 fog_scale;
} SetupSpawnSlotsEgFieldRenderSettings;

extern SetupSpawnSlotsEgFieldVec4 *g_egfield_active_vertex_ptr;
extern EgFieldPlayerStatus g_egfield_player_status;
extern EgFieldGaugeConfig g_egfield_gauge_cfg;
extern EgFieldStageWorkA g_egfield_stage_work_a;
extern EgFieldStageWorkB g_egfield_stage_work_b;
extern u32 g_egcore_party_status;
extern f32 g_egfield_clip_distances[6];
extern s32 g_egfield_draw_dist_index;
extern f32 g_egfield_clip_dist_far_a;
extern f32 g_egfield_clip_dist_far_b;
extern f32 g_egfield_clip_dist_far_c;
extern f32 g_egfield_clip_dist_far_d;
extern f32 g_egfield_fog_scale_table[4];
extern SetupSpawnSlotsEgFieldRenderSettings g_egfield_render_settings;
extern u8 g_egfield_spawn_slots_c[32];
extern u8 g_egfield_spawn_slots_d[32];
extern u8 g_egfield_spawn_slots_e[32];
extern u8 g_egfield_spawn_slots_f[32];
extern u8 g_egfield_spawn_slots_g[32];
extern u8 g_egfield_spawn_slots_h[32];
extern u8 g_egfield_spawn_slots_i[32];

s32 rand(void);
s32 EgRender_DispatchEffectSlot(s32 target, s32 mode, s32 param_b, ...);
void EgField_UpdateCameraAndSky(s32 layer_mode);

void EgField_ScaleMeshToScratchpad(SetupSpawnSlotsEgFieldMeshHost *mesh_host, const SetupSpawnSlotsEgFieldVec4 *scale);
void EgField_UpdateFallDamage(void);
void EgField_ApplyRootMotion(EgFieldActorEntity *actor);
s32 EgField_CheckGaugeThreshold(EgFieldGaugeTarget *target, f32 next_value, f32 delta_limit);
void EgField_ResetStageVisualState(void);
void EgField_SetupSpawnSlotsC(void);
void EgField_SetupSpawnSlotsD(void);
void EgField_SetupSpawnSlotsE(void);
void EgField_SetupSpawnSlotsF(void);
void EgField_SetupSpawnSlotsG(void);
void EgField_SetupSpawnSlotsH(void);
void EgField_SetupSpawnSlotsI(void);

#endif /* EG_FIELD_SETUP_SPAWN_SLOTS_H */
