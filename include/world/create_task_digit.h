#ifndef EG_WORLD_CREATE_TASK_DIGIT_H
#define EG_WORLD_CREATE_TASK_DIGIT_H

#include "common.h"

typedef struct EgWorldW16Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgWorldW16Vec4;

typedef struct EgWorldW16QuadUv {
    s16 w;
    s16 h;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgWorldW16QuadUv;

typedef struct EgWorldW16SpritePreset {
    u64 tex0;
    EgWorldW16QuadUv uv;
    u32 reserved_1c;
} EgWorldW16SpritePreset;

typedef struct EgWorldW16MenuRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgWorldW16MenuRect;

typedef struct EgWorldW16ViewportRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s32 bg_color;
    s32 z_depth;
} EgWorldW16ViewportRect;

typedef struct EgWorldW16BoundsPair {
    EgWorldW16Vec4 min_bound;
    EgWorldW16Vec4 max_bound;
} EgWorldW16BoundsPair;

typedef struct EgWorldW16TaskHeader {
    void *callback;
    s8 type_id;
    s8 active_flag;
    u8 done_flag;
    u8 visible_flag;
    s32 reserved_08;
    s32 reserved_0c;
} EgWorldW16TaskHeader;

typedef struct EgWorldW16DigitLabelTask {
    EgWorldW16TaskHeader header;
    s32 pos_x;
    s32 pos_y;
    s32 value;
    s32 digits;
    s32 show_sign;
    s32 alpha;
    u32 tint_rgb;
    s32 layer_z;
    s32 flags;
} EgWorldW16DigitLabelTask;

typedef struct EgWorldW16BobbingArrowTask {
    EgWorldW16TaskHeader header;
    void *sprite;
    s32 base_x;
    s32 base_y;
    s32 step_y;
    s32 *row_cursor_ptr;
    s32 phase;
    s32 dir;
    s8 stop_flag;
    u8 reserved_2d[3];
} EgWorldW16BobbingArrowTask;

typedef struct EgWorldW16WindowTask {
    EgWorldW16TaskHeader header;
    void *widget_primary;
    void *widget_secondary;
    void *widget_tertiary;
    s32 current_x;
    s32 current_y;
    s32 target_x;
    s32 target_y;
    s32 offset_x;
    s32 offset_y;
    s32 close_flag_b;
} EgWorldW16WindowTask;

typedef struct EgWorldW16StatBarTask {
    EgWorldW16TaskHeader header;
    void *bar_sprite;
    EgWorldW16DigitLabelTask *value_label;
    EgWorldW16DigitLabelTask *delta_label;
    s32 pos_x;
    s32 pos_y;
    s32 bar_width;
    s32 current_val;
    s32 max_val;
    s32 delta_val;
    s32 align_right;
    s32 style;
    s32 layer_z;
    s32 close_flag_a;
} EgWorldW16StatBarTask;

typedef struct EgWorldW16SliderTask {
    EgWorldW16TaskHeader header;
    void *widget;
    s32 target_val;
    s32 min_val;
    s32 current_val;
    s8 direction;
    s8 stop_requested;
    u8 reserved_22[2];
} EgWorldW16SliderTask;

typedef struct EgWorldW16RecordSlot EgWorldW16RecordSlot;
typedef void (*EgWorldW16RecordCallback)(EgWorldW16RecordSlot *slot);

typedef struct EgWorldW16RecordSpriteBody {
    u64 header_desc;
    EgWorldW16QuadUv uv;
    s32 pos_x;
    s32 pos_y;
    s32 alpha;
    s32 tint_rgb;
    s32 layer_z;
} EgWorldW16RecordSpriteBody;

typedef struct EgWorldW16RecordBoxBody {
    EgWorldW16MenuRect rect;
    s32 reserved_20[4];
    s32 color_a;
    s32 color_b;
    s32 color_line;
    s32 layer_z;
} EgWorldW16RecordBoxBody;

typedef struct EgWorldW16RecordTextBody {
    s32 x;
    s32 y;
    u32 text_addr;
    s32 flags;
    s32 z;
    u8 skip_lines;
    u8 reserved_25[3];
    s32 pulse_enable;
} EgWorldW16RecordTextBody;

typedef struct EgWorldW16RecordDigitBody {
    s32 pos_x;
    s32 pos_y;
    s32 value;
    s32 digits;
    s32 show_sign;
    s32 alpha;
    u32 tint_rgb;
    s32 layer_z;
    s32 flags;
} EgWorldW16RecordDigitBody;

typedef struct EgWorldW16RecordPreviewBody {
    EgWorldW16Vec4 rot_vec;
    EgWorldW16Vec4 reserved_vec;
    EgWorldW16Vec4 cam_pos;
    EgWorldW16ViewportRect rect;
    EgWorldW16BoundsPair bounds;
    s32 reserved_70[2];
    s32 mode;
} EgWorldW16RecordPreviewBody;

typedef union EgWorldW16RecordBody {
    EgWorldW16RecordSpriteBody sprite;
    EgWorldW16RecordBoxBody box;
    EgWorldW16RecordTextBody text;
    EgWorldW16RecordDigitBody digit;
    EgWorldW16RecordPreviewBody preview;
    u8 raw[0xF0];
} EgWorldW16RecordBody;

struct EgWorldW16RecordSlot {
    EgWorldW16RecordCallback callback;
    u8 type_id;
    s8 active_flag;
    s8 done_flag;
    s8 visible_flag;
    s32 reserved_08[2];
    EgWorldW16RecordBody body;
};

typedef struct EgWorldW16SoundSubItem {
    s8 min_note;
    s8 max_note;
    s16 flags;
} EgWorldW16SoundSubItem;

typedef struct EgWorldW16SoundSubEntry {
    s32 count;
    EgWorldW16SoundSubItem *entries;
} EgWorldW16SoundSubEntry;

typedef struct EgWorldW16SoundBank {
    s32 entry_count;
    EgWorldW16SoundSubEntry *sub_entries;
    s16 bank_id_a;
    s16 bank_id_b;
    s16 field_0c;
    u8 field_0e;
    u8 field_0f;
} EgWorldW16SoundBank;

typedef struct EgWorldW16ChannelSlot {
    EgWorldW16Vec4 pos;
    void *pos_ptr;
    EgWorldW16SoundBank *bank_ptr;
    s32 max_dist;
    s32 prev_dist;
    f32 phase;
    u32 flags;
    u16 base_pitch;
    s16 timer;
    s8 program;
    s8 note;
    s8 volume;
    s8 mode;
} EgWorldW16ChannelSlot;

STATIC_ASSERT(sizeof(EgWorldW16Vec4) == 0x10, "EgWorldW16Vec4 size");
STATIC_ASSERT(sizeof(EgWorldW16QuadUv) == 0x14, "EgWorldW16QuadUv size");
STATIC_ASSERT(sizeof(EgWorldW16SpritePreset) == 0x20, "EgWorldW16SpritePreset size");
STATIC_ASSERT(sizeof(EgWorldW16MenuRect) == 0x10, "EgWorldW16MenuRect size");
STATIC_ASSERT(sizeof(EgWorldW16ViewportRect) == 0x10, "EgWorldW16ViewportRect size");
STATIC_ASSERT(sizeof(EgWorldW16BoundsPair) == 0x20, "EgWorldW16BoundsPair size");
STATIC_ASSERT(sizeof(EgWorldW16SoundSubItem) == 0x04, "EgWorldW16SoundSubItem size");

extern const EgWorldW16SpritePreset g_egworld_w16_sprite_presets[12];
extern EgWorldW16RecordSlot *g_egworld_record_pool;
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_buffers[2];
extern u32 *g_egcore_gif_cursor;
extern EgWorldW16SoundBank g_egworld_sound_banks[17];
extern EgWorldW16ChannelSlot g_egworld_channel_slots[64];

extern void *PoolAlpha_AllocSlot(void);
extern EgWorldW16TaskHeader *EgWorld_CreateMenuSpriteTask(
    const u64 *header_desc,
    const s32 *uv_params,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    u32 tint_rgb,
    u32 layer_flags);
extern void EgWorld_DrawTexturedQuad(
    const u64 *header_desc,
    const EgWorldW16QuadUv *uv,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    s32 tint_rgb,
    s32 z_val);
extern void EgWorld_DrawMenuBoxBorder(
    const EgWorldW16MenuRect *rect,
    s32 color_a,
    s32 color_b,
    s32 color_line,
    s32 z_val);
extern void EgCore_DrawFormattedText(
    const u8 *text,
    s32 x,
    s32 y,
    s32 z,
    s32 flags,
    s32 skip_lines,
    s32 pulse_enable);
extern void EgWorld_RenderModelPreviewViewport(
    s32 mode,
    const EgWorldW16ViewportRect *rect,
    const EgWorldW16Vec4 *rot_vec,
    const EgWorldW16BoundsPair *bounds,
    const EgWorldW16Vec4 *cam_pos);
extern void *EgCore_BeginGifTexPacket(const u64 *tex0_data);
extern void EgCore_DrawDigitString(s32 value, s32 flags, s32 x, s32 y, s32 color, s32 z_val);
extern void EgCore_FlushGifPacket(s32 eop_back_words);
extern void EgMenu_FormatSignedInt(char *buf, s32 value, s32 width, s32 show_plus);
extern s32 EgWorld_AllocChannelSlot(void);
extern void SCE__internal_sub_001BECB8(void *start, void *end);

extern void EgWorld_SetGsTestRgbOnly(EgWorldW16TaskHeader *task);
extern void EgWorld_SetGsTestAlphaEqual(EgWorldW16TaskHeader *task);
extern void EgWorld_FinishWindowTaskA(EgWorldW16StatBarTask *task);
extern void EgWorld_UpdateBobbingArrowTask(EgWorldW16BobbingArrowTask *task);
extern void EgWorld_StepWindowMoveTask(EgWorldW16WindowTask *task);
extern void EgWorld_UpdateSliderBarTask(EgWorldW16SliderTask *task);

static inline const s32 *eg_w16_quad_uv_as_s32(const EgWorldW16QuadUv *uv) {
    return (const s32 *)(const void *)uv;
}

static inline const u8 *eg_w16_u32_to_u8_ptr(u32 addr) {
    return (const u8 *)(uintptr_t)addr;
}

static inline EgWorldW16DigitLabelTask *eg_w16_as_digit_label_task(void *ptr) {
    return (EgWorldW16DigitLabelTask *)ptr;
}

static inline EgWorldW16BobbingArrowTask *eg_w16_as_bobbing_arrow_task(void *ptr) {
    return (EgWorldW16BobbingArrowTask *)ptr;
}

static inline EgWorldW16WindowTask *eg_w16_as_window_task(void *ptr) {
    return (EgWorldW16WindowTask *)ptr;
}

static inline EgWorldW16StatBarTask *eg_w16_as_stat_bar_task(void *ptr) {
    return (EgWorldW16StatBarTask *)ptr;
}

static inline EgWorldW16SliderTask *eg_w16_as_slider_task(void *ptr) {
    return (EgWorldW16SliderTask *)ptr;
}

EgWorldW16DigitLabelTask *EgWorld_CreateDigitLabelTask(
    s32 pos_x,
    s32 pos_y,
    s32 value,
    s32 digits,
    s32 show_sign,
    s32 alpha,
    u32 tint_rgb,
    s32 layer_z,
    s32 flags);
void EgWorld_ProcessRecordPoolTasks(void);
void EgWorld_DrawDigitLabel(
    s32 value,
    s32 digits,
    s32 show_sign,
    s32 pos_x,
    s32 pos_y,
    s32 alpha,
    u32 tint_rgb,
    s32 layer_z,
    s32 flags);
EgWorldW16BobbingArrowTask *EgWorld_CreateBobbingArrowTask(
    const u64 *header_desc,
    const s32 *uv_params,
    s32 base_x,
    s32 base_y,
    s32 step_y,
    s32 *row_cursor_ptr,
    s32 dir,
    s32 alpha,
    u32 tint_rgb,
    u32 layer_flags);
EgWorldW16WindowTask *EgWorld_CreateWindowMoveTask(
    s32 preset_a_idx,
    s32 preset_b_idx,
    s32 target_x,
    s32 target_y,
    s32 start_x,
    s32 start_y,
    s32 offset_x,
    s32 offset_y,
    s32 base_layer);
EgWorldW16StatBarTask *EgWorld_CreateStatBarTask(
    s32 flag_mode,
    s32 pos_x,
    s32 pos_y,
    s32 bar_width,
    s32 current_val,
    s32 max_val,
    s32 delta_val,
    s32 align_right,
    s32 style,
    s32 layer_z);
EgWorldW16SliderTask *EgWorld_CreateSliderBarTask(
    const u64 *header_desc,
    const s32 *uv_params,
    s32 pos_x,
    s32 pos_y,
    s32 min_val,
    s32 target_val,
    u32 tint_rgb,
    u32 layer_flags,
    s32 direction);
s32 EgWorld_PlaySoundEffectAtTarget(
    void *pos_ptr,
    s32 bank_idx,
    s32 sub_idx,
    s32 note,
    s32 base_pitch,
    s32 pan,
    s32 volume,
    s32 max_dist,
    s32 long_timer);
s32 EgWorld_PlaySoundEffectAtPos(
    const EgWorldW16Vec4 *pos,
    s32 bank_idx,
    s32 sub_idx,
    s32 note,
    s32 base_pitch,
    s32 pan,
    s32 volume,
    s32 max_dist,
    s32 long_timer);

#endif /* EG_WORLD_CREATE_TASK_DIGIT_H */
