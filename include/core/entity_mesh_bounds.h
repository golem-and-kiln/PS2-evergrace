#ifndef EG_CORE_ENTITY_MESH_BOUNDS_H
#define EG_CORE_ENTITY_MESH_BOUNDS_H

#include "common.h"
#include "core/target_region_entity.h"

typedef struct EgCoreProbeUnit {
    u32 lead_words[0x0E];
    u16 vert_count;
    u16 pad_3A;
    const EgCoreVec4f *verts;
    u32 tail_words[4];
} EgCoreProbeUnit;

typedef struct EgCoreProbeSlice {
    const EgCoreProbeUnit *units;
} EgCoreProbeSlice;

typedef struct EgCoreProbeAltHeader {
    u8 pad_00;
    u8 unit_count;
} EgCoreProbeAltHeader;

typedef struct EgCoreProbeMeshCtrl {
    u8 unit_count;
    u8 flags;
    u16 pad_02;
    u32 pad_04;
    const EgCoreProbeSlice *slices[2];
    u32 mid_words[4];
    const EgCoreProbeAltHeader *alt_header;
} EgCoreProbeMeshCtrl;

typedef struct EgCoreProbeBoneNode {
    u8 lead_bytes[0xAE];
    u8 unit_index;
    u8 tail_bytes[0x11];
} EgCoreProbeBoneNode;

typedef struct EgCoreProbeEntity {
    EgCoreVec4f origin;
    u32 pad_10[5];
    f32 yaw_angle;
    u32 pad_28[0x3A];
    const EgCoreProbeMeshCtrl *mesh_ctrl;
    u32 pad_114;
    const EgCoreProbeBoneNode *const *bone_nodes;
} EgCoreProbeEntity;

extern EgCoreVec4f g_egcore_probe_init_diff;

extern f32 EgCore_NormalizeYawAngle(f32 angle);
extern void sceVu0RotMatrixY(EgCoreVec4f *dst, const EgCoreVec4f *src, f32 angle);

s32 EgCore_CheckEntityMeshBounds(const EgCoreProbeEntity *target, const EgCoreProbeEntity *source);

#endif /* EG_CORE_ENTITY_MESH_BOUNDS_H */
