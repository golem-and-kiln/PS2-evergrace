#ifndef EG_CORE_UV_SHIFT_PACKED_H
#define EG_CORE_UV_SHIFT_PACKED_H

#include "common.h"
#include "core/quad_viewport_probe.h"

typedef struct EgCoreUvSubPacket {
    u16 pad_00;
    u16 extra_count;
    u32 mid_words[5];
    u64 uv_qword;
    u32 tail_words[4];
} EgCoreUvSubPacket;

typedef struct EgCoreUvUnit {
    u32 lead_words[0x0C];
    u16 sub_count;
    u16 pad_32;
    u8 *sub_bytes;
    u32 tail_words[6];
} EgCoreUvUnit;

typedef struct EgCoreTailSubPacket {
    u32 lead_words[0x0C];
    u64 uv_qword;
    u32 mid_words[0x0A];
    u32 flags;
    u32 tail_words[3];
    EgCoreDrawBranch branches[1];
} EgCoreTailSubPacket;

typedef struct EgCoreUvModelView {
    u8 unit_count;
    u8 pad_01[7];
    EgCoreDrawSlice *slices_a[2];
    EgCoreDrawSlice *slices_b[2];
} EgCoreUvModelView;

void EgCore_ScrollModelUvCoords(EgCoreUvModelView *model_view, s32 delta_u, s32 delta_v);

#endif /* EG_CORE_UV_SHIFT_PACKED_H */
