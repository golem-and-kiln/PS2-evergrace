#ifndef EG_CORE_ENTITY_SLOT_EMIT_H
#define EG_CORE_ENTITY_SLOT_EMIT_H

#include "common.h"

#define EGCORE_W12_SCREEN_X_BASE   0x6C0
#define EGCORE_W12_SCREEN_Y_BASE   0xF20
#define EGCORE_W12_ALPHA_OPAQUE    0x80
#define EGCORE_W12_GIF_PRIM_POINT  0x20004000U
#define EGCORE_W12_GIF_PRIM_POINT_ABE 0x20204000U
#define EGCORE_W12_GIF_REGS_XYZ2_RGBAQ 0x51U

typedef struct EgCoreW12Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreW12Vec4;

typedef struct EgCoreW12ProbeVolume {
    u8 raw[0x80];
} EgCoreW12ProbeVolume;

typedef struct EgCoreW12DrawSlot {
    u8 pad_00;
    u8 flags_01;
    u8 pad_02[0x3A];
} EgCoreW12DrawSlot;

typedef struct EgCoreW12DrawDesc {
    u8 pad_00[8];
    u8 part_flags[8];
    u32 word_counts[4];
} EgCoreW12DrawDesc;

typedef struct EgCoreW12EntitySlot {
    EgCoreW12Vec4 pos;
    u8 pad_10[0x10];
    EgCoreW12Vec4 rot;
    EgCoreW12Vec4 scale;
    u8 pad_40[0xC0];
    EgCoreW12Vec4 color;
    EgCoreW12DrawSlot *draw_slot;
    u32 pad_114;
    void *skeleton_work;
    void *shadow_work;
    EgCoreW12ProbeVolume *probe_volume;
    u8 pad_124[0x1D];
    u8 kind;
    u8 pad_142[0x0E];
} EgCoreW12EntitySlot;

/* Existing canonical globals */
extern void *g_egcore_draw_slice_cursor;
extern u32 *g_egcore_gif_cursor;

/* External callees */
extern u32 Memory_AlignUp(u32 value, u32 alignment);
extern void EgField_InitActorSkeleton(EgCoreW12EntitySlot *entity);
extern void EgCore_InitProbeVolume(const void *unused_ctx, EgCoreW12ProbeVolume *probe);
extern void EgField_InitEntityShadowWork(EgCoreW12EntitySlot *entity);
extern void EgCore_AllocDrawSlots(EgCoreW12DrawSlot *slot, const EgCoreW12DrawDesc *desc, s32 mode, s32 part_idx);
extern void EgCore_AllocDrawSliceWithScratchBanks(EgCoreW12DrawSlot *slot, const EgCoreW12DrawDesc *desc, s32 mode, s32 part_idx);

/* Pointer & slice helpers */
static inline u32 egcore_w12_ptr_to_u32(const void *ptr) {
    return (u32)(uintptr_t)ptr;
}

static inline EgCoreW12ProbeVolume *egcore_w12_u32_to_probe(u32 addr) {
    return (EgCoreW12ProbeVolume *)(uintptr_t)addr;
}

static inline void *egcore_w12_advance_ptr(void *ptr, u32 byte_count) {
    return (void *)((u8 *)ptr + byte_count);
}

/* Lifted functions */
void EgCore_InitEntitySlot(
    EgCoreW12EntitySlot *entity,
    EgCoreW12DrawSlot *draw_slot,
    s32 kind,
    const EgCoreW12Vec4 *pos,
    const EgCoreW12Vec4 *rot,
    const EgCoreW12Vec4 *scale);
void EgCore_EmitDmaPoint(s32 x, s32 y, s32 alpha, s32 color, s32 z_val);
void EgCore_AllocDrawPartSlice(EgCoreW12DrawSlot *slot, const EgCoreW12DrawDesc *desc, s32 mode, s32 part_idx);
void EgCore_NoopStub(void);

#endif /* EG_CORE_ENTITY_SLOT_EMIT_H */
