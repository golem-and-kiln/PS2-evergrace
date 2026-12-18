#ifndef EG_SCRIPT_HOVERING_STATE_H
#define EG_SCRIPT_HOVERING_STATE_H

#include "common.h"

typedef struct EgScriptW14Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgScriptW14Vec4;

STATIC_ASSERT(sizeof(EgScriptW14Vec4) == 0x10, "EgScriptW14Vec4 size");

typedef struct EgScriptW14Actor {
    EgScriptW14Vec4 pos_00;
    u8 pad_10[0x12C];
    s16 actor_id_13c;
    u8 pad_13e[0xE2];
} EgScriptW14Actor;

STATIC_ASSERT(sizeof(EgScriptW14Actor) == 0x220, "EgScriptW14Actor size");

typedef struct EgScriptW14SpawnPos {
    EgScriptW14Vec4 pos_00;
    u8 pad_10[0x2A4];
    f32 hover_offset_2b4;
} EgScriptW14SpawnPos;

STATIC_ASSERT(sizeof(EgScriptW14SpawnPos) == 0x2B8, "EgScriptW14SpawnPos size");

typedef struct EgScriptW14ModelSpec {
    u8 pad_00[8];
    u8 phase_08;
    u8 pad_09[0x5D];
    u8 hover_active_66;
    u8 pad_67[0x69];
    EgScriptW14Vec4 pos_d0;
    s32 counter_e0;
    u8 pad_e4[0x0C];
} EgScriptW14ModelSpec;

STATIC_ASSERT(sizeof(EgScriptW14ModelSpec) == 0xF0, "EgScriptW14ModelSpec size");

/* External canonical globals (from symbol_addrs.txt) */
extern EgScriptW14ModelSpec g_egcore_model_specs[];
extern EgScriptW14SpawnPos g_egfield_spawn_pos;

/* External callees */
extern void EgEquip_ResetActorModelState(EgScriptW14Actor *actor);

/* Lifted Wave 14 functions */
void EgScript_ResetHoveringActorState(EgScriptW14Actor *actor);

#endif /* EG_SCRIPT_HOVERING_STATE_H */
