#ifndef EG_ANIM_CMD_HUD_LAYOUT_H
#define EG_ANIM_CMD_HUD_LAYOUT_H

#include "common.h"
#include "anim/cmd_camera_offset.h"

typedef struct EgAnimHudMenuCoordPair {
    f32 shifted_x;
    f32 base_x;
} EgAnimHudMenuCoordPair;

typedef struct EgAnimHudMenuRowPair {
    f32 highlight_y;
    f32 base_y;
} EgAnimHudMenuRowPair;

typedef struct EgAnimHudMenuLayout {
    u8 prefix_00000[0x40003];
    s8 selected_slot;
    u8 pad_40004[0x1C];
    s32 cursor_state;
    u8 pad_40024[0x20];
    EgAnimHudMenuCoordPair x_coords[12];
    EgAnimHudMenuRowPair y_coords[12];
} EgAnimHudMenuLayout;

typedef struct EgAnimVecBank {
    u8 prefix_00[0xC0];
    f32 primary_vec[3];
    f32 primary_pad;
    f32 secondary_vec[3];
} EgAnimVecBank;

typedef struct EgAnimStreamMonitor {
    u32 flags;
    u8 pad_04[0x21];
    u8 status_code;
    u8 pad_26[0x14];
    s16 active_track;
    u8 pad_3C[0x0A];
    s16 pending_count;
} EgAnimStreamMonitor;

typedef struct EgAnimHudWidget EgAnimHudWidget;
typedef void (*EgAnimWidgetStepFn)(EgAnimHudWidget *widget);

struct EgAnimHudWidget {
    EgAnimWidgetStepFn step_fn;
    u8 pad_04[2];
    u8 stop_flag;
    u8 visible_flag;
    u32 pad_08[2];
    union {
        struct {
            EgAnimHudWidget *child_list[4];
        } group;
        struct {
            EgAnimHudWidget *panel;
            u8 pad_14;
            u8 dismissed;
        } handle;
        struct {
            u32 pad_10;
            s32 pos_x;
            u32 pad_18[3];
            s32 target_x;
            u32 pad_28[2];
            s32 scroll_x;
        } metrics;
    } view;
    u8 pad_34[4];
    s8 show_children;
    s8 closing;
};

typedef union EgAnimFloatBytes {
    f32 value;
    u8 bytes[4];
} EgAnimFloatBytes;

typedef struct EgAnimCameraRigTail {
    f32 target_vec[3];
    f32 pad_0c;
    f32 look_vec[3];
    f32 pad_1c;
    f32 eye_vec[3];
} EgAnimCameraRigTail;

typedef struct EgAnimAreaDescriptor {
    u8 pad_00[0x29];
    u8 area_id;
    s16 sub_area_id;
} EgAnimAreaDescriptor;

typedef struct EgAnimEffectDescriptor {
    f32 param_f0;
    f32 param_f1;
    s32 param_i0;
    s32 param_i1;
    f32 param_f2;
    s32 param_i2;
} EgAnimEffectDescriptor;

typedef struct EgAnimSpawnSlot {
    u8 pad_000[0x110];
    s32 in_use;
    u8 pad_114[0x28];
    u16 entry_index;
    u8 pad_13E[0x72];
} EgAnimSpawnSlot;

typedef struct EgAnimEffectInstance {
    u32 owner_tag;
    u8 pad_004[4];
    u16 slot_index;
    u8 pad_00A[6];
    EgAnimEffectDescriptor *descriptor;
    u8 pad_014[4];
    u32 *dispatch_ptr;
    u8 pad_01C[4];
    void *context_ptr;
    u8 pad_024[3];
    u8 state_flag;
    u8 pad_028[8];
    s32 phase;
    f32 elapsed;
    f32 duration;
    u8 pad_03C[0x305];
    u8 active;
    u8 pad_342[0x0E];
} EgAnimEffectInstance;

extern EgAnimHudMenuLayout *g_eganim_hud_menu_layout;
extern EgAnimVecBank g_eganim_vec_bank;
extern EgAnimStreamMonitor g_eganim_stream_monitor;
extern u8 g_eganim_overlay_bank_slots[2][8];
extern EgAnimCameraRigTail g_eganim_camera_rig_tail;
extern EgAnimAreaDescriptor g_eganim_area_descriptor;
extern s32 g_eganim_scene_mode;
extern s32 g_eganim_scene_area;
extern s32 g_eganim_scene_sub_area;
extern s32 g_eganim_scene_slot;
extern s32 g_eganim_default_area;
extern EgAnimEffectDescriptor g_eganim_effect_descriptor;
extern EgAnimSpawnSlot g_eganim_spawn_slots[0x15E];
extern EgAnimEffectInstance g_eganim_effect_instances[0x15E];
extern u32 g_eganim_default_owner_tag;
extern u32 g_eganim_effect_dispatch[];
extern void *g_eganim_effect_context;

void EgAnim_LayoutHudMenuGrid(void);
s32 EgAnim_CmdLoadPrimaryVec3(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdLoadSecondaryVec3(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdCheckStreamStatus(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
void EgAnim_DismissHudWidget(EgAnimHudWidget *widget);
s32 EgAnim_CmdQueryOverlayBankSlot(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdConfigureCameraPresetA(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdConfigureCameraPresetB(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
s32 EgAnim_CmdSetSceneArea(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);
void EgAnim_UpdateHudWidgetLayout(EgAnimHudWidget *widget);
s32 EgAnim_CmdSpawnEffectInstance(EgAnimMotionChannel *channel, EgAnimScriptCommand *command);

#endif /* EG_ANIM_CMD_HUD_LAYOUT_H */
