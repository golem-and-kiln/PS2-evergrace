#ifndef EG_FIELD_CULL_BOX_VISIBLE_H
#define EG_FIELD_CULL_BOX_VISIBLE_H

#include "common.h"
#include "eg_vu0_state.h"

#define EGFIELD_W12_SCRATCHPAD_ADDR 0x70000000U
#define EGFIELD_W12_CLIP_MIN_X 0x6C00
#define EGFIELD_W12_CLIP_MAX_X 0x9400
#define EGFIELD_W12_CLIP_MIN_Y 0x7900
#define EGFIELD_W12_CLIP_MAX_Y 0x8700

typedef struct EgFieldW12Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgFieldW12Vec4;

_Static_assert(sizeof(EgFieldW12Vec4) == 0x10U, "EgFieldW12Vec4 must be 16 bytes");

typedef struct EgFieldW12IVec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EgFieldW12IVec4;

_Static_assert(sizeof(EgFieldW12IVec4) == 0x10U, "EgFieldW12IVec4 must be 16 bytes");

typedef struct EgFieldW12CullBox {
    u8 reserved_00[2];
    u8 vertex_count;
    u8 reserved_03;
    u16 vec_offset_words;
    u16 reserved_06;
} EgFieldW12CullBox;

_Static_assert(sizeof(EgFieldW12CullBox) == 8U, "EgFieldW12CullBox must be 8 bytes");

/* Lifted functions */
s32 EgField_IsCullBoxVisible(const EgFieldW12CullBox *cull_box);

/* Inline helpers to keep .c free of raw pointer casts/arithmetic */
static inline EgFieldW12IVec4 *egfield_w12_scratchpad_vecs(void) {
    return (EgFieldW12IVec4 *)(uintptr_t)EGFIELD_W12_SCRATCHPAD_ADDR;
}

static inline const EgFieldW12Vec4 *egfield_w12_cull_box_verts(const EgFieldW12CullBox *cull_box) {
    const u8 *base = (const u8 *)(const void *)cull_box;
    u32 byte_offset = (u32)cull_box->vec_offset_words << 2;
    return (const EgFieldW12Vec4 *)(const void *)(base + byte_offset);
}

#endif /* EG_FIELD_CULL_BOX_VISIBLE_H */
