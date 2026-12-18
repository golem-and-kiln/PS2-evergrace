#ifndef EG_ANIM_CMD_REG_ITEM_H
#define EG_ANIM_CMD_REG_ITEM_H

#include <math.h>
#include "common.h"

typedef struct EgAnimW13Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgAnimW13Vec4;

typedef struct EgAnimW13StreamMonitor {
    u32 flags_00;
} EgAnimW13StreamMonitor;

typedef struct EgAnimW13OverlayConfig {
    u8 pad_00[0x10];
    u8 active_10;
    u8 mode_flag_11;
    u8 pad_12[0x02];
} EgAnimW13OverlayConfig;

typedef struct EgAnimW13PartyStatus {
    u32 flags_00;
} EgAnimW13PartyStatus;

typedef struct EgAnimW13DrawQueueEntry {
    u8 mode_00;
    u8 pad_01[3];
    s16 tbp_04;
    s16 val_06;
    s16 w_08;
    s16 h_0a;
    s16 stride_0c;
    s16 lines_0e;
    union {
        struct {
            s16 val_10;
            s16 val_12;
        } s16_pair;
        u32 src_10;
    };
    u32 src_14;
} EgAnimW13DrawQueueEntry;

typedef struct EgAnimW13ScriptCtx {
    u8 header[0x20];
    s32 regs[16];
    f32 float_regs[16];
} EgAnimW13ScriptCtx;

typedef struct EgAnimW13DialogOp {
    s32 param_a;
    s32 param_b;
    s32 param_c;
    s32 bgm_id;
    u32 text_addr;
    u8 pad_14[0x28];
    s32 started;
    s32 active;
} EgAnimW13DialogOp;

typedef struct EgAnimW13SubAreaOp {
    s32 value;
    u8 pad_04[0x3C];
    s32 active;
} EgAnimW13SubAreaOp;

typedef struct EgAnimW13AmbientParticlesOp {
    s32 count;
    s32 max_alpha;
    s32 speed_param;
    f32 wind_scale;
    f32 spawn_prob;
    u32 rgba0;
    u32 rgba1;
    u32 rgba2;
    u32 rgba3;
    u8 pad_24[0x1C];
    s32 active;
} EgAnimW13AmbientParticlesOp;

typedef struct EgAnimW13GsSoundOp {
    s32 handle_idx;
    s32 slot;
    s32 volume;
    s32 pan;
    s32 pitch;
    s32 flags;
    u8 pad_18[0x28];
    s32 active;
} EgAnimW13GsSoundOp;

typedef struct EgAnimW13ItemSlotOp {
    s32 side;
    s32 category;
    s32 item_id;
    s32 value;
    u8 pad_10[0x30];
    s32 active;
} EgAnimW13ItemSlotOp;

typedef struct EgAnimW13TaskSlotOp {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    f32 val_18;
    u32 kind;
    u32 flags;
    u8 pad_24[0x1C];
    s32 active;
} EgAnimW13TaskSlotOp;

typedef struct EgAnimW13EffectParticlesOp {
    u32 target_kind;
    u32 target_id;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    s32 count;
    s32 effect_idx;
    f32 scale;
    f32 param;
    s32 mode_param;
    u8 pad_28[0x18];
    s32 active;
} EgAnimW13EffectParticlesOp;

typedef struct EgAnimW13EmitterOp {
    u32 target_kind;
    u32 target_id;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 base_angle;
    f32 jitter;
    s32 param_a;
    s32 param_b;
    u8 pad_24[0x1C];
    s32 active;
} EgAnimW13EmitterOp;

typedef struct EgAnimW13FloatUnaryOp {
    f32 value;
    s32 dst_reg;
    u8 pad_08[0x38];
    s32 active;
} EgAnimW13FloatUnaryOp;

typedef struct EgAnimW13FloatBinaryOp {
    f32 val_a;
    f32 val_b;
    s32 dst_reg;
    u8 pad_0c[0x34];
    s32 active;
} EgAnimW13FloatBinaryOp;

typedef struct EgAnimW13TaskHeader {
    void *callback;
    s8 type_id;
    s8 pause_flag;
    u8 done_flag;
    u8 visible_flag;
    s32 reserved_08;
    s32 reserved_0c;
} EgAnimW13TaskHeader;

typedef struct EgAnimW13CommandWaitBody {
    void *panel;
    EgAnimW13TaskHeader *sub_task;
    s8 fade_active_08;
    u8 pad_09[3];
} EgAnimW13CommandWaitBody;

typedef struct EgAnimW13CommandWaitWidget {
    EgAnimW13TaskHeader header;
    EgAnimW13CommandWaitBody body;
} EgAnimW13CommandWaitWidget;

STATIC_ASSERT(sizeof(EgAnimW13Vec4) == 0x10, "EgAnimW13Vec4 size");
STATIC_ASSERT(sizeof(EgAnimW13OverlayConfig) == 0x14, "EgAnimW13OverlayConfig size");
STATIC_ASSERT(sizeof(EgAnimW13DrawQueueEntry) == 0x18, "EgAnimW13DrawQueueEntry size");
STATIC_ASSERT(sizeof(EgAnimW13ScriptCtx) == 0xA0, "EgAnimW13ScriptCtx size");
STATIC_ASSERT(sizeof(EgAnimW13DialogOp) == 0x44, "EgAnimW13DialogOp size");
STATIC_ASSERT(sizeof(EgAnimW13SubAreaOp) == 0x44, "EgAnimW13SubAreaOp size");
STATIC_ASSERT(sizeof(EgAnimW13AmbientParticlesOp) == 0x44, "EgAnimW13AmbientParticlesOp size");
STATIC_ASSERT(sizeof(EgAnimW13GsSoundOp) == 0x44, "EgAnimW13GsSoundOp size");
STATIC_ASSERT(sizeof(EgAnimW13ItemSlotOp) == 0x44, "EgAnimW13ItemSlotOp size");
STATIC_ASSERT(sizeof(EgAnimW13TaskSlotOp) == 0x44, "EgAnimW13TaskSlotOp size");
STATIC_ASSERT(sizeof(EgAnimW13EffectParticlesOp) == 0x44, "EgAnimW13EffectParticlesOp size");
STATIC_ASSERT(sizeof(EgAnimW13EmitterOp) == 0x44, "EgAnimW13EmitterOp size");
STATIC_ASSERT(sizeof(EgAnimW13FloatUnaryOp) == 0x44, "EgAnimW13FloatUnaryOp size");
STATIC_ASSERT(sizeof(EgAnimW13FloatBinaryOp) == 0x44, "EgAnimW13FloatBinaryOp size");

/* Existing canonical globals */
extern EgAnimW13StreamMonitor g_eganim_stream_monitor;
extern EgAnimW13OverlayConfig g_egscript_overlay_config;
extern s32 g_egscript_gs_packet_table[];
extern s32 g_egrender_command_pending;
extern EgAnimW13PartyStatus g_egcore_party_status;
extern s32 g_eganim_draw_queue_count;
extern EgAnimW13DrawQueueEntry g_eganim_w7_draw_queue[];

/* Existing canonical and unnamed callees */
extern void EgWorld_PlayAreaBgm(s32 entry_id, u32 param_a, u32 param_b);
extern void EgAnim_InitStreamDialogBox(const u8 *text, u8 param_a, u8 param_b, u8 param_c, u32 flag_bit);
extern void EgStage_InitAmbientParticles(
    s32 count,
    s32 max_alpha,
    s32 speed_param,
    f32 wind_scale,
    f32 spawn_prob,
    u32 rgba0,
    u32 rgba1,
    u32 rgba2,
    u32 rgba3);
extern s32 EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern s32 EgAi_UpdateSlotEntryCount(s32 encoded_id, s32 delta, s32 mode);
extern void EgScript_SetOrIncrementItemSlot(s32 item_code);
extern void *EgCore_AllocTaskSlot64(
    s32 param_0c,
    const EgAnimW13Vec4 *vec_a,
    const EgAnimW13Vec4 *vec_c,
    const EgAnimW13Vec4 *vec_b,
    u8 kind,
    u8 slot_flags,
    f32 val_04);
extern void *EgRender_ResolveTarget(u32 target_kind, u32 target_id, void *ctx);
extern void EgRender_SpawnEffectParticles(
    void *actor,
    const EgAnimW13Vec4 *pos,
    s32 count,
    s32 effect_idx,
    s32 mode_param,
    f32 scale,
    f32 param);
extern void EgRender_SpawnEmitterTask(
    void *source_entity,
    s32 param_a,
    s32 param_b,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    f32 base_angle,
    f32 jitter);
extern f32 EgUtil_WrapAngle(f32 angle);
extern f32 EgUtil_AngleSignedDiff(f32 angle_a, f32 angle_b);
extern s32 rand(void);
extern void EgWorld_StartFadeOut(void *task);
extern void EgAnim_DismissLinkedWidgets(void *widget);

/* Wave 13 lifted functions */
s32 EgAnim_CmdOpenDialog(void *ctx, EgAnimW13DialogOp *op);
s32 EgAnim_CmdOpenDialogAndWait(void *ctx, EgAnimW13DialogOp *op);
s32 EgAnim_CmdCheckSubAreaDigit(void *ctx, EgAnimW13SubAreaOp *op);
s32 EgAnim_CmdInitAmbientParticles(void *ctx, EgAnimW13AmbientParticlesOp *op);
s32 EgAnim_CmdPlayGsSound(void *ctx, EgAnimW13GsSoundOp *op);
s32 EgAnim_CmdQueryItemSlotCount(void *ctx, EgAnimW13ItemSlotOp *op);
s32 EgAnim_CmdSetItemSlotCount(void *ctx, EgAnimW13ItemSlotOp *op);
s32 EgAnim_CmdGiveItemSlot(void *ctx, EgAnimW13ItemSlotOp *op);
s32 EgAnim_CmdAllocTaskSlot64(void *ctx, EgAnimW13TaskSlotOp *op);
s32 EgAnim_CmdSpawnEffectParticles(void *ctx, EgAnimW13EffectParticlesOp *op);
s32 EgAnim_CmdSpawnEmitterTask(void *ctx, EgAnimW13EmitterOp *op);
s32 EgAnim_CmdAtan2fReg(EgAnimW13ScriptCtx *ctx, EgAnimW13FloatBinaryOp *op);
s32 EgAnim_CmdSqrtfReg(EgAnimW13ScriptCtx *ctx, EgAnimW13FloatUnaryOp *op);
s32 EgAnim_CmdWrapAngleReg(EgAnimW13ScriptCtx *ctx, EgAnimW13FloatUnaryOp *op);
s32 EgAnim_CmdAngleDiffReg(EgAnimW13ScriptCtx *ctx, EgAnimW13FloatBinaryOp *op);
s32 EgAnim_CmdRandFloatReg(EgAnimW13ScriptCtx *ctx, EgAnimW13FloatUnaryOp *op);
void EgAnim_EnqueueTexUpload(u32 src_addr, s16 tbp, s16 dsax, s16 dsay, s16 width, s16 height);
void EgAnim_EnqueueTexBlit(s16 tbp, s16 val_06, s16 dsax, s16 dsay, s16 width, s16 height, s16 src_x, s16 src_y);
void EgAnim_UpdateCommandWaitFade(EgAnimW13CommandWaitWidget *widget);

/* Pure inline helpers (keep raw casts out of .c) */
static inline const u8 *eganim_w13_u32_as_u8_ptr(u32 addr) {
    return (const u8 *)(uintptr_t)addr;
}

static inline f32 eganim_w13_f32_from_bits(u32 bits) {
    union {
        u32 u;
        f32 f;
    } conv;
    conv.u = bits;
    return conv.f;
}

static inline void *eganim_w13_dismiss_callback_ptr(void) {
    return (void *)EgAnim_DismissLinkedWidgets;
}

#endif /* EG_ANIM_CMD_REG_ITEM_H */
