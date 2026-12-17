#ifndef EG_UTIL_VEC4_VEC3_COPY_H
#define EG_UTIL_VEC4_VEC3_COPY_H

#include "common.h"
#include <math.h>
#include <string.h>

typedef struct EgUtilW15Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgUtilW15Vec4;

_Static_assert(sizeof(EgUtilW15Vec4) == 0x10, "EgUtilW15Vec4 must be 16 bytes");

typedef struct EgUtilW15IVec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EgUtilW15IVec4;

_Static_assert(sizeof(EgUtilW15IVec4) == 0x10, "EgUtilW15IVec4 must be 16 bytes");

typedef struct EgUtilW15Mat4 {
    EgUtilW15Vec4 cols[4];
} EgUtilW15Mat4;

_Static_assert(sizeof(EgUtilW15Mat4) == 0x40, "EgUtilW15Mat4 must be 64 bytes");

void EgUtil_CopyVec4(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *src);
void EgUtil_CopyIVec4(EgUtilW15IVec4 *dst, const EgUtilW15IVec4 *src);
void EgUtil_MulMat4(EgUtilW15Mat4 *dst, const EgUtilW15Mat4 *lhs, const EgUtilW15Mat4 *rhs);
void EgUtil_ApplyMat4Vec4(EgUtilW15Vec4 *dst, const EgUtilW15Mat4 *mat, const EgUtilW15Vec4 *vec);
void EgUtil_MulVec4(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs);
void EgUtil_Ftoi4Vec4(EgUtilW15IVec4 *dst, const EgUtilW15Vec4 *src);
void EgUtil_Ftoi0Vec4(EgUtilW15IVec4 *dst, const EgUtilW15Vec4 *src);
void EgUtil_Itof4Vec4(EgUtilW15Vec4 *dst, const EgUtilW15IVec4 *src);
void EgUtil_Itof0Vec4(EgUtilW15Vec4 *dst, const EgUtilW15IVec4 *src);
void EgUtil_AddVec3(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs);
void EgUtil_AddVec4(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs);
void EgUtil_SubVec3(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs);
void EgUtil_SubVec4(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs);
void EgUtil_OuterProductVec3(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs);
void EgUtil_TransformVec3Columns(
    EgUtilW15Vec4 *dst,
    const EgUtilW15Vec4 *col0,
    const EgUtilW15Vec4 *col1,
    const EgUtilW15Vec4 *col2,
    const EgUtilW15Vec4 *col3,
    const EgUtilW15Vec4 *vec
);
void EgUtil_NormalizeVec3(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *src);

#endif /* EG_UTIL_VEC4_VEC3_COPY_H */
