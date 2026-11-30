#ifndef EG_VU0_STATE_H
#define EG_VU0_STATE_H

#include <string.h>
#include "common.h"

/** Portable PS2 VU0 macro-mode register state mirror for cross-function COP2 pipelines. */
typedef struct EgVu0Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgVu0Vec4;

typedef struct EgVu0State {
    EgVu0Vec4 vf[32];
    EgVu0Vec4 acc;
    f32 q;
    f32 i;
    u32 clip_flag;
    u32 mac_flag;
    u32 status_flag;
} EgVu0State;

extern EgVu0State g_eg_vu0;

static inline EgVu0Vec4 eg_vu0_vf0(void) {
    EgVu0Vec4 v = { 0.0f, 0.0f, 0.0f, 1.0f };
    return v;
}

static inline void eg_vu0_load_vec4(s32 idx, const void *src) {
    if (idx > 0 && idx < 32) {
        memcpy(&g_eg_vu0.vf[idx], src, sizeof(EgVu0Vec4));
    }
}

static inline void eg_vu0_store_vec4(void *dst, s32 idx) {
    if (idx == 0) {
        EgVu0Vec4 z = eg_vu0_vf0();
        memcpy(dst, &z, sizeof(EgVu0Vec4));
    } else if (idx > 0 && idx < 32) {
        memcpy(dst, &g_eg_vu0.vf[idx], sizeof(EgVu0Vec4));
    }
}

#endif /* EG_VU0_STATE_H */
