#ifndef EG_FIELD_PACKET_ENTITY_OFFSET_H
#define EG_FIELD_PACKET_ENTITY_OFFSET_H

#include "common.h"

typedef struct EgFieldSceneJoint {
    u8 reserved_00[0xA0];
    struct EgFieldSceneJoint *next;
    u64 tag_bits;
    u8 reserved_b0[0x10];
} EgFieldSceneJoint;

typedef struct EgFieldAnimCtrl {
    EgFieldSceneJoint *joints;
    u8 anim_id; /* 0x7F = none/idle */
    u8 reserved_05;
    u16 current_frame;
    u16 target_frame;
    u16 reserved_0a;
    u32 reserved_0c;
    u32 enabled;
} EgFieldAnimCtrl;

typedef struct EgFieldTrackStream {
    u8 reserved_00[2];
    u8 group_count;
    u8 reserved_03;
    u32 reserved_04[2];
    u8 *stream_bytes;
} EgFieldTrackStream;

typedef struct EgFieldModelRig {
    u8 reserved_00;
    u8 flags;
    u8 reserved_02[0x1E];
    EgFieldTrackStream *track_stream;
} EgFieldModelRig;

typedef struct EgFieldEntity {
    u8 reserved_000[0x110];
    EgFieldModelRig *model_rig;
    u32 reserved_114;
    EgFieldAnimCtrl *anim_ctrl;
} EgFieldEntity;

typedef struct EgFieldTexPacket {
    u32 byte_stride;
    u32 reserved_04[3];
    u64 tex0;
} EgFieldTexPacket;

typedef struct EgFieldWorldPos {
    f32 x;
    f32 y;
    f32 z;
} EgFieldWorldPos;

extern u8 g_egfield_area_flags[40];
extern f32 g_egfield_scatter_angle_range;
extern EgFieldWorldPos g_egfield_spawn_pos;
extern u8 g_egfield_spawn_slots_a[32];
extern u8 g_egfield_spawn_slots_b[32];

void FlushCache(s32 mode);
f32 sinf(f32 angle);
f32 CRT__cosf(f32 angle);
f32 EgField_SampleAngle(f32 max_angle);
s32 EgField_StepEntityAnim(EgFieldEntity *entity, s32 step_param);
void EgField_StartEntityAnimA(EgFieldEntity *entity, s32 anim_id);
void EgField_StartEntityAnimB(EgFieldEntity *entity, s32 anim_id);
void *EgField_ProcessPacketA(void *packet);
void *EgField_ProcessPacketB(void *packet);
void EgField_InitByteArray(u8 *entries, s32 count);

void EgField_TagNodeChains(EgFieldEntity *entity);
s32 EgField_IsEntityAnimSynced(EgFieldEntity *entity);
u8 *EgField_ResetAreaFlags(void);
void EgField_OffsetSpawnPosXZ(f32 distance);
EgFieldTexPacket *EgField_OffsetTexPacket(EgFieldTexPacket *packet, u32 tbp_offset, u32 cbp_offset);
EgFieldTexPacket *EgField_SetTexPacketVram(EgFieldTexPacket *packet, u32 tbp0, u32 cbp);
s32 EgField_UpdateEntityAnim(EgFieldEntity *entity, s32 anim_id, s32 step_param);
s32 EgField_UpdateEntityAnimAlt(EgFieldEntity *entity, s32 anim_id, s32 step_param);
void *EgField_AdvancePacketChainA(void *packet, u32 count);
EgFieldTexPacket *EgField_OffsetTexPacketChain(EgFieldTexPacket *head, u32 tbp_offset, u32 cbp_offset, u32 count);
void *EgField_AdvancePacketChainB(void *packet, u32 count);
void EgField_StepEntityAnimRepeat(EgFieldEntity *entity, u32 step_count, s32 step_param);
void EgField_SetupSpawnSlotsA(void);
void EgField_SetupSpawnSlotsB(void);

#endif /* EG_FIELD_PACKET_ENTITY_OFFSET_H */
