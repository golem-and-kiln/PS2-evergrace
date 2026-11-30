#ifndef EG_RENDER_MOTION_STATIC_DYNAMIC_H
#define EG_RENDER_MOTION_STATIC_DYNAMIC_H

#include "render/node_channel_flag.h"

typedef struct EgRenderHostMotionView {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 reserved0C[0x18];
    f32 yaw;
} EgRenderHostMotionView;

typedef struct EgRenderStaticDetail {
    u8 reserved000[0x134];
    u8 flag_134;
} EgRenderStaticDetail;

typedef struct EgRenderStaticActiveInfo {
    u8 reserved00[0x24];
    EgRenderStaticDetail *detail_24;
} EgRenderStaticActiveInfo;

extern f32 EgRender_Sinf(f32 angle);
extern f32 EgRender_Cosf(f32 angle);
extern f32 EgRender_Sqrtf(f32 value);

s32 EgRender_StepDynamicStaticMotionAnim(void *unused_ctx, EgRenderMotionAnimNode *motion_anim_node);
s32 EgRender_FindNthNearestStaticHost(EgRenderVec4f *origin, s32 rank_index);

#endif /* EG_RENDER_MOTION_STATIC_DYNAMIC_H */
