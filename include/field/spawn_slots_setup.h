#ifndef EG_FIELD_SPAWN_SLOTS_SETUP_H
#define EG_FIELD_SPAWN_SLOTS_SETUP_H

#include "common.h"
#include "boot/gs_write_gif.h"
#include "boot/target_cull_flag.h"
#include "core/overlay_gif_packet.h"
#include "field/packet_entity_offset.h"
#include "menu/spawn_task_draw.h"

struct EgFieldActor;
struct EgFieldPushWork;

typedef struct EgFieldW6Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgFieldW6Vec4;

typedef struct EgFieldDualVec4 {
    EgFieldW6Vec4 cur;
    EgFieldW6Vec4 prev;
} EgFieldDualVec4;

typedef struct EgFieldFadeRigProps {
    u8 reserved_00[0x11];
    u8 flags_11;
} EgFieldFadeRigProps;

typedef struct EgFieldFadeActorRig {
    u8 reserved_00[0x24];
    EgFieldFadeRigProps *properties;
} EgFieldFadeActorRig;

typedef struct EgFieldFadeTargetActor {
    u8 reserved_000[0x110];
    EgFieldFadeActorRig *rig;
    u8 reserved_114[0x2D];
    u8 state_141;
} EgFieldFadeTargetActor;

typedef struct EgFieldContactLink {
    u32 reserved_00[2];
    EgFieldFadeTargetActor *actor;
} EgFieldContactLink;

typedef struct EgFieldFadeCtrl {
    u32 reserved_00[4];
    f32 alpha;
} EgFieldFadeCtrl;

typedef struct EgFieldQuadPair {
    EgFieldW6Vec4 vec_00;
    EgFieldW6Vec4 vec_10;
    EgFieldW6Vec4 vec_20;
} EgFieldQuadPair;

typedef struct EgFieldRootSceneOverlay {
    EgFieldW6Vec4 vec_00;
    EgFieldW6Vec4 vec_10;
    EgFieldW6Vec4 vec_20;
    u8 reserved_030[0xE0];
    void *child_list;
    u8 reserved_114[0x2B];
    u8 flag_13f;
    u8 reserved_140[2];
    u8 flag_142;
    u8 flag_143;
    u32 reserved_144;
    u32 word_148;
    u32 reserved_14c;
    u32 work_150[0x14];
    s32 probe_1a0[1];
    f32 probe_y_1a4;
    u8 reserved_1a8[0xFE];
    u16 short_2a6;
    f32 range_2a8;
    f32 range_2ac;
    f32 range_2b0;
    f32 range_2b4;
    u16 short_2b8;
    u16 short_2ba;
} EgFieldRootSceneOverlay;

typedef struct EgFieldPartyStageOverlay {
    u8 reserved_00[0x24];
    u16 stage_id;
    u8 reserved_26[0x56];
} EgFieldPartyStageOverlay;

typedef struct EgFieldWarpMarkerExt {
    u8 reserved_00[0x3C];
    f32 target_x;
    f32 target_y;
    f32 target_z;
} EgFieldWarpMarkerExt;

typedef struct EgFieldWarpStatusOverlay {
    u8 reserved_000[0x320];
    u8 flag_320;
    u8 reserved_321[0x0F];
    u8 flag_330;
    u8 reserved_331[7];
    s64 duration_338;
    u8 reserved_340[0x20];
    EgFieldW6Vec4 vec_360;
} EgFieldWarpStatusOverlay;

typedef struct EgFieldPlayerMoveOverlay {
    u8 reserved_00[0x08];
    f32 stat_b;
    u8 reserved_0c[0x40];
    f32 move_velocity;
    f32 step_dist_50;
} EgFieldPlayerMoveOverlay;

typedef struct EgFieldActionTimerOverlay {
    u8 reserved_000[0x150];
    u16 action_timer_150;
} EgFieldActionTimerOverlay;

typedef struct EgFieldModelRenderDesc {
    u8 reserved_00[0x22];
    u16 mode_half_22;
    u8 reserved_24[0x6C];
    u16 tag_id_90;
} EgFieldModelRenderDesc;

typedef struct EgFieldRenderRig {
    u8 reserved_00[0x24];
    EgFieldModelRenderDesc *properties;
} EgFieldRenderRig;

typedef struct EgFieldRenderActor {
    u8 reserved_000[0x110];
    EgFieldRenderRig *rig;
    u8 reserved_114[0x2D];
    u8 state_141;
} EgFieldRenderActor;

typedef struct EgFieldRootCtxVecView {
    EgMenuVec4 vec_00;
    EgMenuVec4 vec_10;
    EgMenuVec4 vec_20;
} EgFieldRootCtxVecView;

extern u8 g_egfield_player_status[];
extern u8 g_egfield_spawn_marker[];

extern f32 g_egfield_fade_step_slow;
extern f32 g_egfield_fade_step_fast;
extern f32 g_egfield_scene_cull_dist_max;
extern f32 g_egfield_scene_cull_dist_mid;
extern s32 g_egfield_warp_sound_handle;

extern u8 g_egfield_spawn_slots_j[40];
extern u8 g_egfield_spawn_slots_k[40];
extern u8 g_egfield_spawn_slots_l[40];
extern u8 g_egfield_spawn_slots_m[40];
extern u8 g_egfield_spawn_slots_n[40];
extern u8 g_egfield_spawn_slots_o[40];

extern void Memory_ZeroWords(u32 *dst, u32 word_count);
extern s32 EgWorld_StepFloatTowards(f32 *value, f32 target, f32 step);
extern s32 EgWorld_LerpStepFloatTowards(f32 *value, f32 target, f32 ratio, f32 min_step);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern s32 EgField_CancelActiveEntityAction(EgFieldEntity *entity, s32 mode);
extern void EgField_ProcessActorGroundProbe(struct EgFieldActor *actor, struct EgFieldPushWork *push_work, f32 diameter, f32 step_height);
extern void EgField_ResolveActorCollisions(struct EgFieldActor *actor, struct EgFieldPushWork *push_work, f32 diameter, f32 step_height);
extern void EgAnim_EnqueueRenderPacket(EgMenuDrawPacketFull *packet);

extern void EgField_SetupSpawnSlotsC(void);
extern void EgField_SetupSpawnSlotsD(void);
extern void EgField_SetupSpawnSlotsE(void);
extern void EgField_SetupSpawnSlotsF(void);
extern void EgField_SetupSpawnSlotsG(void);
extern void EgField_SetupSpawnSlotsH(void);
extern void EgField_SetupSpawnSlotsI(void);

void EgField_UpdateOcclusionFade(const EgFieldDualVec4 *pos, const EgFieldContactLink *contact, EgFieldFadeCtrl *fade_ctrl);
void EgField_UpdateRootSceneVisibility(void);
void EgField_TriggerWarpMarkerEffect(void);
s32 EgField_TriggerStepAndSnapPos(s32 result);
s32 EgField_TriggerTurnAndAdvancePos(s32 result);
s32 EgField_CancelActionIfActive(s32 result);
void EgField_InitAllSpawnSlots(void);
void EgField_SetupSpawnSlotsJ(void);
void EgField_SetupSpawnSlotsK(void);
void EgField_SetupSpawnSlotsL(void);
void EgField_SetupSpawnSlotsM(void);
void EgField_SetupSpawnSlotsN(void);
void EgField_SetupSpawnSlotsO(void);
void EgField_SubmitRenderCommand3D(const EgFieldRenderActor *actor, EgMenuRootContext *root_ctx);
void EgField_UpdateAndResolveCollisions(struct EgFieldActor *actor, struct EgFieldPushWork *push_work, f32 diameter, f32 step_height);

#endif /* EG_FIELD_SPAWN_SLOTS_SETUP_H */
