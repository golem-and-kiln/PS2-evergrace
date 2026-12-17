#ifndef EG_UTIL_VU0_VEC4_LOAD_H
#define EG_UTIL_VU0_VEC4_LOAD_H

#include "common.h"
#include "eg_vu0_state.h"

typedef struct EgUtilW16Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgUtilW16Vec4;

_Static_assert(sizeof(EgUtilW16Vec4) == 0x10U, "EgUtilW16Vec4 must be 16 bytes");

typedef struct EgUtilW16IVec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EgUtilW16IVec4;

_Static_assert(sizeof(EgUtilW16IVec4) == 0x10U, "EgUtilW16IVec4 must be 16 bytes");

typedef struct EgUtilW16Mat3 {
    EgUtilW16Vec4 cols[3];
} EgUtilW16Mat3;

_Static_assert(sizeof(EgUtilW16Mat3) == 0x30U, "EgUtilW16Mat3 must be 48 bytes");

typedef struct EgUtilW16Mat4 {
    EgUtilW16Vec4 cols[4];
} EgUtilW16Mat4;

_Static_assert(sizeof(EgUtilW16Mat4) == 0x40U, "EgUtilW16Mat4 must be 64 bytes");

typedef struct EgUtilW16FontQuad {
    u8 raw_bytes[0x60];
} EgUtilW16FontQuad;

_Static_assert(sizeof(EgUtilW16FontQuad) == 0x60U, "EgUtilW16FontQuad must be 96 bytes");

typedef struct EgUtilW16FontDmaBuffer {
    u32 giftag_lo;
    u32 giftag_hi;
    u32 regs_lo;
    u32 regs_hi;
    EgUtilW16FontQuad quads[64];
} EgUtilW16FontDmaBuffer;

_Static_assert(sizeof(EgUtilW16FontDmaBuffer) == 0x1810U, "EgUtilW16FontDmaBuffer size");

typedef struct EgUtilW16FontContext {
    void *write_ptr;
    u8 pad_04[0x0C];
    s32 start_x;
    s32 start_y;
    s32 box_w;
    s32 box_h;
    s32 pos_z;
    u8 pad_24[0x0C];
    u32 color_r;
    u32 color_g;
    u32 color_b;
    u32 reserved_3c;
    s32 tex_base;
    s32 clut_base;
    s32 tex_buf_width;
    s32 text_len;
    s8 text_buf[256];
} EgUtilW16FontContext;

extern EgUtilW16FontContext g_egutil_font_ctx;
extern EgUtilW16FontDmaBuffer g_egutil_w9_font_dma_buf;

void EgUtil_Vu0LoadTransformMatrix(const EgUtilW16Mat4 *mat);
void EgUtil_Vu0LoadLightDirMatrix(const EgUtilW16Mat3 *mat);
void EgUtil_Vu0LoadLightColorMatrix(const EgUtilW16Mat4 *mat);
void EgUtil_Vu0LoadFogParams(const EgUtilW16Vec4 *fog_offset, const EgUtilW16Vec4 *fog_scale);
void EgUtil_Vu0ProjectVec4(EgUtilW16IVec4 *dst, const EgUtilW16Vec4 *src);
void EgUtil_Vu0ProjectVec4Fog(EgUtilW16IVec4 *dst, const EgUtilW16Vec4 *src);
void EgUtil_Vu0ProjectTriVec4(
    EgUtilW16IVec4 *dst0,
    EgUtilW16IVec4 *dst1,
    EgUtilW16IVec4 *dst2,
    const EgUtilW16Vec4 *src0,
    const EgUtilW16Vec4 *src1,
    const EgUtilW16Vec4 *src2
);
void EgUtil_Vu0ProjectTriVec4Fog(
    EgUtilW16IVec4 *dst0,
    EgUtilW16IVec4 *dst1,
    EgUtilW16IVec4 *dst2,
    const EgUtilW16Vec4 *src0,
    const EgUtilW16Vec4 *src1,
    const EgUtilW16Vec4 *src2
);
void EgUtil_Vu0LightVertexColor(EgUtilW16IVec4 *dst, const EgUtilW16Vec4 *normal, const EgUtilW16Vec4 *color);
void EgUtil_Vu0LightTriVertexColors(
    EgUtilW16IVec4 *dst0,
    EgUtilW16IVec4 *dst1,
    EgUtilW16IVec4 *dst2,
    const EgUtilW16Vec4 *normal0,
    const EgUtilW16Vec4 *normal1,
    const EgUtilW16Vec4 *normal2,
    const EgUtilW16Vec4 *color0,
    const EgUtilW16Vec4 *color1,
    const EgUtilW16Vec4 *color2
);
void EgUtil_ScaleVec3(EgUtilW16Vec4 *dst, const EgUtilW16Vec4 *src, f32 scale);
void EgUtil_ScaleVec4(EgUtilW16Vec4 *dst, const EgUtilW16Vec4 *src, f32 scale);
void EgUtil_InitFontWindow(
    s32 pos_x,
    s32 pos_y,
    s32 width,
    s32 height,
    s32 offset_x,
    s32 offset_y,
    s32 screen_w,
    s32 screen_h,
    s32 pos_z
);

#endif /* EG_UTIL_VU0_VEC4_LOAD_H */
