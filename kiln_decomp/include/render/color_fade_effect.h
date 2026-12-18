#ifndef EG_RENDER_COLOR_FADE_EFFECT_H
#define EG_RENDER_COLOR_FADE_EFFECT_H

#include "common.h"
#include <stdint.h>

struct EgRenderW14Entity;
struct EgRenderW14Task;
struct EgRenderW14ScriptSlot;
struct EgRenderW14ScriptNode;

typedef void (*EgRenderW14TaskCallback)(struct EgRenderW14Entity *entity, struct EgRenderW14Task *task);
typedef s32 (*EgRenderW14NodeCallback)(struct EgRenderW14ScriptSlot *slot, struct EgRenderW14ScriptNode *node);

typedef struct EgRenderW14Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgRenderW14Vec4;

typedef struct EgRenderW14ModelSpec {
    u8 reserved_00[0x6C];
    s32 active_id;
    u8 reserved_70[0x80];
} EgRenderW14ModelSpec;

typedef struct EgRenderW14PhaseParam {
    u8 trigger_flag;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    s32 dur;
    f32 scale_start;
    f32 scale_end;
    f32 alpha_start;
    f32 alpha_step;
    u8 reserved_18[0x08];
} EgRenderW14PhaseParam;

typedef struct EgRenderW14EffectParam {
    u8 reserved_00[0x08];
    EgRenderW14PhaseParam phases[3];
    u8 reserved_68[0x04];
} EgRenderW14EffectParam;

typedef struct EgRenderW14Entity {
    EgRenderW14Vec4 pos;
    u8 reserved_010[0x10];
    EgRenderW14Vec4 rot;
    u8 reserved_030[0xD0];
    EgRenderW14Vec4 color;
    u8 reserved_110[0x2C];
    s16 record_index;
    u8 reserved_13e[0x72];
} EgRenderW14Entity;

typedef struct EgRenderW14TaskSub30 {
    u32 dur_a;
    u32 dur_b;
    u32 dur_c;
    u32 frame_counter;
    u8 reserved_10[0x30];
} EgRenderW14TaskSub30;

typedef struct EgRenderW14Task {
    EgRenderW14TaskCallback callback;
    u32 state_04;
    s16 slot_index;
    s16 reserved_0a;
    s32 work_buf_index;
    const EgRenderW14EffectParam *param;
    u32 state_14;
    const EgRenderW14Entity *source_entity;
    s32 active_id;
    s32 state_20;
    s8 phase_stopped_24;
    u8 reserved_25[0x0B];
    EgRenderW14TaskSub30 sub30;
    u8 reserved_70[0x2E0];
} EgRenderW14Task;

typedef struct EgRenderW14ScriptNode {
    u32 args[16];
    EgRenderW14NodeCallback callback;
} EgRenderW14ScriptNode;

typedef struct EgRenderW14ScriptSlot {
    u8 reserved_00[0x14];
    void *target_14;
    u8 reserved_18[0x08];
    u32 ints_20[16];
    f32 floats_60[16];
    EgRenderW14ScriptNode nodes[16];
} EgRenderW14ScriptSlot;

typedef struct EgRenderW14TargetBody {
    u8 reserved_000[0x141];
    u8 entity_type;
    u8 reserved_142[0x0E];
    u8 slot_150[0x10];
    u8 reserved_160[0x80];
    u8 slot_1e0[0x10];
    u8 slot_1f0[0x10];
    u8 reserved_200[0x10];
    u8 slot_210[0x10];
    u8 reserved_220[0x70];
    u8 slot_290[0x10];
} EgRenderW14TargetBody;

STATIC_ASSERT(sizeof(EgRenderW14Vec4) == 0x10, "EgRenderW14Vec4 size mismatch");
STATIC_ASSERT(sizeof(EgRenderW14ModelSpec) == 0xF0, "EgRenderW14ModelSpec size mismatch");
STATIC_ASSERT(sizeof(EgRenderW14PhaseParam) == 0x20, "EgRenderW14PhaseParam size mismatch");
STATIC_ASSERT(sizeof(EgRenderW14EffectParam) == 0x6C, "EgRenderW14EffectParam size mismatch");
STATIC_ASSERT(sizeof(EgRenderW14Entity) == 0x1B0, "EgRenderW14Entity size mismatch");
STATIC_ASSERT(sizeof(EgRenderW14TaskSub30) == 0x40, "EgRenderW14TaskSub30 size mismatch");
STATIC_ASSERT(sizeof(EgRenderW14TargetBody) == 0x2A0, "EgRenderW14TargetBody size mismatch");

static inline EgRenderW14TargetBody *eg_render_w14_ptr_to_target_body(void *ptr) {
    return (EgRenderW14TargetBody *)ptr;
}

extern EgRenderW14ModelSpec g_egcore_model_specs[];
extern s32 g_egequip_default_state_id;
extern EgRenderW14Vec4 g_egmenu_fx_zero_vec;

extern void Entity_ResetSlot(u32 slot_index);
extern void *EgRender_ResolveTarget(u32 target_kind, u32 target_id, void *ctx);

void EgRender_UpdateColorFadeEffect(EgRenderW14Entity *entity, EgRenderW14Task *task);
s32 EgRender_NodeSetTargetStateByte(EgRenderW14ScriptSlot *slot, EgRenderW14ScriptNode *node);

#endif /* EG_RENDER_COLOR_FADE_EFFECT_H */
