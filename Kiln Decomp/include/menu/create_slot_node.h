#ifndef EG_MENU_CREATE_SLOT_NODE_H
#define EG_MENU_CREATE_SLOT_NODE_H

#include "common.h"
#include <string.h>

#define EGMENU_W14_SLOT_POOL_COUNT 1024
#define EGMENU_W14_RIG_COUNT 10
#define EGMENU_W14_INV_BLOCK_COUNT 1000
#define EGMENU_W14_INV_EQUIP_BASE 0x2BCU
#define EGMENU_W14_GS_TABLE_COUNT 16
#define EGMENU_W14_STAT_BAR_STYLE_COUNT 3

struct EgPoolSlotBeta;
struct EgMenuW14SlotRecord;
struct EgMenuW14RenderNode;
struct EgMenuW14CursorSlotNode;
struct EgMenuW14StatBarNode;
struct EgMenuW14SlideTask;

typedef struct EgMenuW14Vec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgMenuW14Vec4f;

_Static_assert(sizeof(EgMenuW14Vec4f) == 0x10U, "EgMenuW14Vec4f size");

typedef struct EgMenuW14GlyphUv {
    s16 dx;
    s16 dy;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} EgMenuW14GlyphUv;

_Static_assert(sizeof(EgMenuW14GlyphUv) == 0x14U, "EgMenuW14GlyphUv size");

typedef struct EgMenuW14StatBarStyle {
    u64 tex0;
    EgMenuW14GlyphUv glyph;
    u32 reserved_1c;
} EgMenuW14StatBarStyle;

_Static_assert(sizeof(EgMenuW14StatBarStyle) == 0x20U, "EgMenuW14StatBarStyle size");

typedef struct EgMenuW14BoxRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} EgMenuW14BoxRect;

_Static_assert(sizeof(EgMenuW14BoxRect) == 0x10U, "EgMenuW14BoxRect size");

typedef struct EgMenuW14RigPart {
    u8 raw[0x40];
} EgMenuW14RigPart;

_Static_assert(sizeof(EgMenuW14RigPart) == 0x40U, "EgMenuW14RigPart size");

typedef struct EgMenuW14PlayerStatus {
    u8 reserved_00[0x73];
    s8 state_73;
} EgMenuW14PlayerStatus;

_Static_assert(sizeof(EgMenuW14PlayerStatus) == 0x74U, "EgMenuW14PlayerStatus size");

typedef struct EgMenuW14EquipEnvState {
    u8 reserved_00[0x170];
    u8 sfx_env_flags_170;
} EgMenuW14EquipEnvState;

_Static_assert(sizeof(EgMenuW14EquipEnvState) == 0x171U, "EgMenuW14EquipEnvState size");

typedef struct EgMenuW14PartyEquipSlots {
    u8 category_slots[7];
    u8 equipped_sub_id;
} EgMenuW14PartyEquipSlots;

_Static_assert(sizeof(EgMenuW14PartyEquipSlots) == 8U, "EgMenuW14PartyEquipSlots size");

typedef struct EgMenuW14PartyStatus {
    u32 parity;
    u8 reserved_04[0x52];
    u16 stat_56;
    u8 reserved_58[0x1C];
    s32 scores[2];
    EgMenuW14PartyEquipSlots slots[2];
} EgMenuW14PartyStatus;

_Static_assert(sizeof(EgMenuW14PartyStatus) == 0x8CU, "EgMenuW14PartyStatus size");

typedef struct EgMenuW14InventoryEntry {
    u8 reserved_00[0x1B];
    u8 icon_idx;
    u8 reserved_1c[0x28];
    u16 val_44;
} EgMenuW14InventoryEntry;

_Static_assert(sizeof(EgMenuW14InventoryEntry) == 0x46U, "EgMenuW14InventoryEntry size");

typedef struct EgMenuW14InventoryBlock {
    EgMenuW14InventoryEntry *entries[2];
} EgMenuW14InventoryBlock;

typedef struct EgMenuW14ActorMeshCtx {
    u8 reserved_00[0x24];
    u8 *equip_data;
    u8 reserved_28[0x0C];
    u32 *sound_banks;
} EgMenuW14ActorMeshCtx;

typedef struct EgMenuW14ActionActor {
    u8 reserved_00[0x110];
    EgMenuW14ActorMeshCtx *mesh_ctx;
    u8 reserved_114[0x2D];
    u8 handler_index;
    u8 reserved_142[0x3E];
    s32 voice_active;
    s32 active_voice_id;
    u8 reserved_188[0x18];
    struct EgMenuW14ActionActor *sub_actor;
    u8 reserved_1a4[0x1A];
    u8 alt_sound_flag;
    u8 reserved_1bf;
} EgMenuW14ActionActor;

typedef struct EgMenuW14AnimScriptHeader {
    s16 anim_offsets[80];
    s32 hit_table_word_offset;
} EgMenuW14AnimScriptHeader;

_Static_assert(sizeof(EgMenuW14AnimScriptHeader) == 0xA4U, "EgMenuW14AnimScriptHeader size");

typedef union EgMenuW14AnimScriptStream {
    EgMenuW14AnimScriptHeader header;
    s32 words[1];
    u8 bytes[1];
} EgMenuW14AnimScriptStream;

typedef struct EgMenuW14AnimTimeline {
    EgMenuW14AnimScriptStream *script;
    u8 *cursor;
} EgMenuW14AnimTimeline;

typedef struct EgMenuW14AnimFrameHeader {
    union {
        s32 end_sentinel;
        u16 frame_num;
    } tag;
    u8 fx_count;
    u8 hit_count;
    u8 snd_count;
    u8 reserved_07;
} EgMenuW14AnimFrameHeader;

_Static_assert(sizeof(EgMenuW14AnimFrameHeader) == 8U, "EgMenuW14AnimFrameHeader size");

typedef struct EgMenuW14AnimFxCmd {
    u8 part_code;
    u8 fx_type;
    u16 reserved_02;
    u16 scale_tenths;
    u16 param_b;
} EgMenuW14AnimFxCmd;

_Static_assert(sizeof(EgMenuW14AnimFxCmd) == 8U, "EgMenuW14AnimFxCmd size");

typedef struct EgMenuW14AnimHitCmd {
    u8 part_code;
    u8 arg_a;
    u8 arg_b;
    u8 reserved_03;
    s32 table_idx;
} EgMenuW14AnimHitCmd;

_Static_assert(sizeof(EgMenuW14AnimHitCmd) == 8U, "EgMenuW14AnimHitCmd size");

typedef struct EgMenuW14AnimSndCmd {
    u8 bank_raw;
    u8 sfx_id;
    u8 param;
    s8 pitch_byte;
} EgMenuW14AnimSndCmd;

_Static_assert(sizeof(EgMenuW14AnimSndCmd) == 4U, "EgMenuW14AnimSndCmd size");

typedef struct EgMenuW14RenderNode {
    void (*callback)(struct EgMenuW14RenderNode *node);
    u8 reserved_04[4];
    u8 slot_kind;
    s8 active_flag;
    s8 close_flag;
    u8 tint_alpha;
    u8 reserved_0c[4];
    union {
        struct {
            u64 tex0;
            EgMenuW14GlyphUv glyph;
            s32 pos_x;
            s32 pos_y;
            s32 alpha;
            u32 color;
            s32 priority;
        } sprite;
        struct {
            s32 x;
            s32 y;
            s32 digits;
            s32 zero_pad;
            s32 value;
            s32 alpha;
            u32 color;
            s32 priority;
        } num;
    } data;
} EgMenuW14RenderNode;

typedef struct EgMenuW14CursorSlotNode {
    void (*callback)(struct EgMenuW14CursorSlotNode *node);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09[7];
    EgMenuW14RenderNode *icon_node;
    EgMenuW14RenderNode *badge_node;
    EgMenuW14RenderNode *count_node;
    EgMenuW14RenderNode *border_a;
    EgMenuW14RenderNode *border_b;
    s32 pos_x;
    s32 pos_y;
    s32 priority;
    s32 item_id;
    s32 slot_idx;
    u32 cur_mask;
    u32 prev_mask;
    s32 blink_tick;
    s32 count;
    u32 flags;
    s32 active_state;
} EgMenuW14CursorSlotNode;

typedef struct EgMenuW14StatBarNode {
    void (*callback)(struct EgMenuW14StatBarNode *node);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09[7];
    EgMenuW14RenderNode *bar_node;
    EgMenuW14RenderNode *value_node;
    EgMenuW14RenderNode *delta_node;
    s32 x;
    s32 y;
    s32 bar_width;
    s32 cur_val;
    s32 max_val;
    s32 delta;
    s32 align_right;
    s32 color_mode;
    s32 priority;
    s32 anim_state;
} EgMenuW14StatBarNode;

typedef struct EgMenuW14SlideTask {
    void (*callback)(struct EgMenuW14SlideTask *task);
    u8 reserved_04[4];
    u8 slot_kind;
    u8 reserved_09[7];
    EgMenuW14RenderNode *child_node;
    s32 base_x;
    s32 slide_dir;
    s32 base_y;
    s32 row_stride;
    s32 *row_idx_ptr;
    s32 anim_step;
    s32 close_request;
} EgMenuW14SlideTask;

typedef struct EgMenuW14SlotRecord {
    void (*callback)(struct EgMenuW14SlotRecord *slot);
    u8 reserved_04[4];
    u8 slot_kind;
    s8 active_flag;
    s8 close_flag;
    s8 visible_flag;
    u8 reserved_0c[4];
    union {
        u8 raw[0xF0];
        struct {
            EgMenuW14BoxRect rect;
            u8 reserved_20[0x10];
            s32 color_a;
            s32 color_b;
            s32 color_c;
            s32 priority;
        } box;
        struct {
            s32 x;
            s32 y;
            const u8 *str;
            s32 priority;
            s32 alpha;
            u8 flags;
        } text;
        struct {
            s32 x;
            s32 y;
            s32 digits;
            s32 zero_pad;
            s32 value;
            s32 alpha;
            u32 color;
            s32 priority;
        } num;
        struct {
            u64 tex0;
            EgMenuW14GlyphUv glyph;
            s32 pos_x;
            s32 pos_y;
            s32 alpha;
            u32 color;
            s32 priority;
        } sprite;
        struct {
            s32 rect[4];
            EgMenuW14Vec4f rot_vec;
            EgMenuW14Vec4f vec_b;
            f32 bounds[8];
            s32 pad_60;
            s32 type_id;
        } model;
    } payload;
} EgMenuW14SlotRecord;

/* Existing canonical globals */
extern EgMenuW14RigPart g_egfield_player_rigs[EGMENU_W14_RIG_COUNT];
extern EgMenuW14PlayerStatus g_egfield_player_status;
extern EgMenuW14PartyStatus g_egcore_party_status;
extern EgMenuW14InventoryBlock g_egscript_inventory_blocks[EGMENU_W14_INV_BLOCK_COUNT];
extern u32 g_egscript_gs_packet_table[EGMENU_W14_GS_TABLE_COUNT];
extern s32 g_egrender_command_pending;
extern EgMenuW14EquipEnvState g_egequip_env_state;
extern EgMenuW14SlotRecord *g_egcombat_slot_pool;

/* New Wave 14 globals */
extern EgMenuW14ActorMeshCtx *g_egmenu_w14_active_rig_ctx;
extern EgMenuW14ActionActor g_egmenu_w14_rig_actor_1f87f0;
extern const EgMenuW14GlyphUv g_egmenu_w14_item_icon_uv;
extern const EgMenuW14StatBarStyle g_egmenu_w14_stat_bar_styles[EGMENU_W14_STAT_BAR_STYLE_COUNT];

/* External callees and callback targets */
extern void EgCore_EvalEntityPartTransformA(
    EgMenuW14ActionActor *actor,
    EgMenuW14RigPart *rig_part,
    s32 part_id,
    EgMenuW14Vec4f *out_pos,
    EgMenuW14Vec4f *out_rot);
extern void EgField_HandleGuardHit(void *self_actor, void *attacker, void *hit_info);
extern void *EgActor_AllocDrawPacket(
    EgMenuW14ActionActor *actor,
    s32 fx_type,
    u32 param_a,
    u32 param_b,
    const EgMenuW14Vec4f *pos,
    const EgMenuW14Vec4f *vel,
    void (*hit_cb)(void *, void *, void *),
    f32 scale);
extern s32 EgRender_DispatchEffectSlot(
    s32 arg_a,
    s32 arg_b,
    s32 arg_c,
    const s32 *table_entry,
    EgMenuW14ActionActor *actor);
extern s32 RangeRule_CheckValue(u32 category_id, s32 group_id, s32 test_value);
extern void EgWorld_PushPendingItem(s16 item_id);
extern s32 EgWorld_PlaySoundEffectAtTarget(
    EgMenuW14ActionActor *actor,
    u32 bank_val,
    s32 sfx_id,
    s32 param,
    s32 pitch,
    s32 vol,
    s32 pan,
    s32 aux,
    s32 flags);
extern struct EgPoolSlotBeta *PoolBeta_AllocSlot(void);
extern EgMenuW14RenderNode *EgMenu_CreateSpriteNode(
    const void *tex_a,
    const void *tex_b,
    s32 x,
    s32 y,
    s32 alpha,
    u32 color,
    s32 priority);
extern EgMenuW14RenderNode *EgMenu_CreateNumberNode(
    s32 x,
    s32 y,
    s32 value,
    s32 digits,
    s32 zero_pad,
    s32 alpha,
    u32 color,
    s32 priority);
extern void EgCombat_UpdateCursorHighlight(EgMenuW14CursorSlotNode *node);
extern void EgCombat_CancelMultiEffectTask(EgMenuW14StatBarNode *node);
extern void EgMenu_StepSlideTask(EgMenuW14SlideTask *task);
extern void EgCombat_DrawFramedBox(const EgMenuW14BoxRect *rect, s32 color_a, s32 color_b, s32 color_line, s32 z_val);
extern void EgCore_DrawFormattedText(const u8 *text, s32 x, s32 y, s32 alpha, s32 z_val, s32 color, s32 pulse_enable);
extern void EgCombat_DrawFormattedNumber(s32 value, s32 width, s32 show_plus, s32 x, s32 y, s32 alpha, s32 color, s32 z_val);
extern void EgCombat_EmitSpriteQuadPair(const u64 *tex0_data, const EgMenuW14GlyphUv *glyph, s32 x, s32 y, s32 alpha, s32 color, s32 z_val);
extern void EgMenu_RenderModelPreview(s32 mode, const s32 *rect, const EgMenuW14Vec4f *rot_vec, const f32 *bounds);

/* Inline helpers (avoid raw casts in .c) */
static inline u8 *egmenu_w14_timeline_offset(EgMenuW14AnimTimeline *timeline, s32 word_offset) {
    return timeline->script->bytes + (word_offset << 2);
}

static inline const s32 *egmenu_w14_timeline_words_at(const EgMenuW14AnimTimeline *timeline, s32 word_offset) {
    return &timeline->script->words[word_offset];
}

static inline const EgMenuW14AnimFrameHeader *egmenu_w14_frame_header(const u8 *ptr) {
    return (const EgMenuW14AnimFrameHeader *)(const void *)ptr;
}

static inline const EgMenuW14AnimFxCmd *egmenu_w14_fx_cmd(const u8 *ptr) {
    return (const EgMenuW14AnimFxCmd *)(const void *)ptr;
}

static inline const EgMenuW14AnimHitCmd *egmenu_w14_hit_cmd(const u8 *ptr) {
    return (const EgMenuW14AnimHitCmd *)(const void *)ptr;
}

static inline const EgMenuW14AnimSndCmd *egmenu_w14_snd_cmd(const u8 *ptr) {
    return (const EgMenuW14AnimSndCmd *)(const void *)ptr;
}

static inline EgMenuW14ActorMeshCtx *egmenu_w14_rig_as_mesh_ctx(EgMenuW14RigPart *rig_part) {
    return (EgMenuW14ActorMeshCtx *)(void *)rig_part;
}

static inline u16 egmenu_w14_read_u16_at(const u8 *ptr, s32 offset) {
    u16 val;
    memcpy(&val, ptr + offset, sizeof(val));
    return val;
}

static inline EgMenuW14CursorSlotNode *egmenu_w14_alloc_cursor_slot_node(void) {
    return (EgMenuW14CursorSlotNode *)(void *)PoolBeta_AllocSlot();
}

static inline EgMenuW14StatBarNode *egmenu_w14_alloc_stat_bar_node(void) {
    return (EgMenuW14StatBarNode *)(void *)PoolBeta_AllocSlot();
}

static inline EgMenuW14SlideTask *egmenu_w14_alloc_slide_task(void) {
    return (EgMenuW14SlideTask *)(void *)PoolBeta_AllocSlot();
}

/* Lifted Wave 14 functions */
void EgMenu_StepArmorActionTimeline(
    EgMenuW14ActionActor *actor,
    s32 anim_id,
    s32 target_frame,
    EgMenuW14AnimTimeline *timeline);
EgMenuW14CursorSlotNode *EgMenu_CreateCursorSlotNode(
    s32 item_id,
    s32 count,
    s32 slot_idx,
    u32 flags,
    s32 x,
    s32 y,
    s32 alpha,
    u32 color,
    s32 priority);
EgMenuW14StatBarNode *EgMenu_CreateStatBarNode(
    s32 x,
    s32 y,
    s32 bar_width,
    s32 cur_val,
    s32 max_val,
    s32 delta,
    s32 align_right,
    s32 color_mode,
    s32 priority);
void EgMenu_UpdateAndDrawSlotPool(void);
EgMenuW14SlideTask *EgMenu_CreateSlideTask(
    const u64 *tex_a,
    const EgMenuW14GlyphUv *tex_b,
    s32 base_x,
    s32 slide_dir,
    s32 base_y,
    s32 row_stride,
    s32 *row_idx_ptr,
    s32 alpha,
    u32 color,
    s32 priority);

#endif /* EG_MENU_CREATE_SLOT_NODE_H */
