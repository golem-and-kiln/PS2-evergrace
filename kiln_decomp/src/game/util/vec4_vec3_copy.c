#include "common.h"
#include "util/vec4_vec3_copy.h"

void EgUtil_CopyVec4(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *src) {
    memcpy(dst, src, sizeof(*dst));
}

void EgUtil_CopyIVec4(EgUtilW15IVec4 *dst, const EgUtilW15IVec4 *src) {
    memcpy(dst, src, sizeof(*dst));
}

void EgUtil_MulMat4(EgUtilW15Mat4 *dst, const EgUtilW15Mat4 *lhs, const EgUtilW15Mat4 *rhs) {
    EgUtilW15Mat4 m0 = *lhs;
    EgUtilW15Mat4 m1 = *rhs;
    EgUtilW15Mat4 out;
    s32 col;

    for (col = 0; col < 4; col++) {
        f32 cx = m1.cols[col].x;
        f32 cy = m1.cols[col].y;
        f32 cz = m1.cols[col].z;
        f32 cw = m1.cols[col].w;

        out.cols[col].x = m0.cols[0].x * cx + m0.cols[1].x * cy + m0.cols[2].x * cz + m0.cols[3].x * cw;
        out.cols[col].y = m0.cols[0].y * cx + m0.cols[1].y * cy + m0.cols[2].y * cz + m0.cols[3].y * cw;
        out.cols[col].z = m0.cols[0].z * cx + m0.cols[1].z * cy + m0.cols[2].z * cz + m0.cols[3].z * cw;
        out.cols[col].w = m0.cols[0].w * cx + m0.cols[1].w * cy + m0.cols[2].w * cz + m0.cols[3].w * cw;
    }

    *dst = out;
}

void EgUtil_ApplyMat4Vec4(EgUtilW15Vec4 *dst, const EgUtilW15Mat4 *mat, const EgUtilW15Vec4 *vec) {
    EgUtilW15Mat4 m = *mat;
    EgUtilW15Vec4 v = *vec;
    EgUtilW15Vec4 out;

    out.x = m.cols[0].x * v.x + m.cols[1].x * v.y + m.cols[2].x * v.z + m.cols[3].x * v.w;
    out.y = m.cols[0].y * v.x + m.cols[1].y * v.y + m.cols[2].y * v.z + m.cols[3].y * v.w;
    out.z = m.cols[0].z * v.x + m.cols[1].z * v.y + m.cols[2].z * v.z + m.cols[3].z * v.w;
    out.w = m.cols[0].w * v.x + m.cols[1].w * v.y + m.cols[2].w * v.z + m.cols[3].w * v.w;

    *dst = out;
}

void EgUtil_MulVec4(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs) {
    EgUtilW15Vec4 a = *lhs;
    EgUtilW15Vec4 b = *rhs;
    EgUtilW15Vec4 out;

    out.x = a.x * b.x;
    out.y = a.y * b.y;
    out.z = a.z * b.z;
    out.w = a.w * b.w;

    *dst = out;
}

void EgUtil_Ftoi4Vec4(EgUtilW15IVec4 *dst, const EgUtilW15Vec4 *src) {
    EgUtilW15Vec4 v = *src;
    EgUtilW15IVec4 out;

    out.x = (s32)(v.x * 16.0f);
    out.y = (s32)(v.y * 16.0f);
    out.z = (s32)(v.z * 16.0f);
    out.w = (s32)(v.w * 16.0f);

    *dst = out;
}

void EgUtil_Ftoi0Vec4(EgUtilW15IVec4 *dst, const EgUtilW15Vec4 *src) {
    EgUtilW15Vec4 v = *src;
    EgUtilW15IVec4 out;

    out.x = (s32)v.x;
    out.y = (s32)v.y;
    out.z = (s32)v.z;
    out.w = (s32)v.w;

    *dst = out;
}

void EgUtil_Itof4Vec4(EgUtilW15Vec4 *dst, const EgUtilW15IVec4 *src) {
    EgUtilW15IVec4 v = *src;
    EgUtilW15Vec4 out;

    out.x = (f32)v.x * 0.0625f;
    out.y = (f32)v.y * 0.0625f;
    out.z = (f32)v.z * 0.0625f;
    out.w = (f32)v.w * 0.0625f;

    *dst = out;
}

void EgUtil_Itof0Vec4(EgUtilW15Vec4 *dst, const EgUtilW15IVec4 *src) {
    EgUtilW15IVec4 v = *src;
    EgUtilW15Vec4 out;

    out.x = (f32)v.x;
    out.y = (f32)v.y;
    out.z = (f32)v.z;
    out.w = (f32)v.w;

    *dst = out;
}

void EgUtil_AddVec3(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs) {
    EgUtilW15Vec4 out = *lhs;
    EgUtilW15Vec4 b = *rhs;

    out.x = out.x + b.x;
    out.y = out.y + b.y;
    out.z = out.z + b.z;

    *dst = out;
}

void EgUtil_AddVec4(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs) {
    EgUtilW15Vec4 a = *lhs;
    EgUtilW15Vec4 b = *rhs;
    EgUtilW15Vec4 out;

    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    out.w = a.w + b.w;

    *dst = out;
}

void EgUtil_SubVec3(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs) {
    EgUtilW15Vec4 out = *lhs;
    EgUtilW15Vec4 b = *rhs;

    out.x = out.x - b.x;
    out.y = out.y - b.y;
    out.z = out.z - b.z;

    *dst = out;
}

void EgUtil_SubVec4(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs) {
    EgUtilW15Vec4 a = *lhs;
    EgUtilW15Vec4 b = *rhs;
    EgUtilW15Vec4 out;

    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w - b.w;

    *dst = out;
}

void EgUtil_OuterProductVec3(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *lhs, const EgUtilW15Vec4 *rhs) {
    EgUtilW15Vec4 out = *lhs;
    EgUtilW15Vec4 b = *rhs;
    f32 ax = out.x;
    f32 ay = out.y;
    f32 az = out.z;

    out.x = ay * b.z - b.y * az;
    out.y = az * b.x - b.z * ax;
    out.z = ax * b.y - b.x * ay;

    *dst = out;
}

void EgUtil_TransformVec3Columns(
    EgUtilW15Vec4 *dst,
    const EgUtilW15Vec4 *col0,
    const EgUtilW15Vec4 *col1,
    const EgUtilW15Vec4 *col2,
    const EgUtilW15Vec4 *col3,
    const EgUtilW15Vec4 *vec
) {
    EgUtilW15Vec4 c0 = *col0;
    EgUtilW15Vec4 c1 = *col1;
    EgUtilW15Vec4 c2 = *col2;
    EgUtilW15Vec4 c3 = *col3;
    EgUtilW15Vec4 out = *vec;
    f32 vx = out.x;
    f32 vy = out.y;
    f32 vz = out.z;
    f32 vw = out.w;

    out.x = c0.x * vx + c1.x * vy + c2.x * vz + c3.x * vw;
    out.y = c0.y * vx + c1.y * vy + c2.y * vz + c3.y * vw;
    out.z = c0.z * vx + c1.z * vy + c2.z * vz + c3.z * vw;

    *dst = out;
}

void EgUtil_NormalizeVec3(EgUtilW15Vec4 *dst, const EgUtilW15Vec4 *src) {
    EgUtilW15Vec4 out = *src;
    f32 len_sq = ((out.z * out.z) + (out.x * out.x)) + (out.y * out.y);
    f32 len = sqrtf(len_sq);
    f32 inv_len = 1.0f / len;

    out.x *= inv_len;
    out.y *= inv_len;
    out.z *= inv_len;

    *dst = out;
}
