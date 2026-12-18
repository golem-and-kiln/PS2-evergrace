#ifndef EG_RENDER_NODE_SLOT_EFFECT_H
#define EG_RENDER_NODE_SLOT_EFFECT_H

#include "common.h"
#include "render/stream_read_packet.h"

#define EGRENDER_DMAC_GIF_CHCR ((volatile u32 *)0x1000A000)

struct EgRenderScriptSlot;
struct EgRenderScriptNode;
struct EgRenderEffectSlot;
struct EgRenderEmitterObj;

typedef s32 (*EgRenderNodeCallback)(struct EgRenderScriptSlot *slot, struct EgRenderScriptNode *node);
typedef u8 *(*EgRenderOpcodeHandler)(struct EgRenderScriptSlot *slot, u8 *stream, u32 *out_value);
typedef u8 *(*EgRenderControlHandler)(struct EgRenderScriptSlot *slot, s32 *running);
typedef void (*EgRenderEffectUpdateFn)(struct EgRenderEffectSlot *slot);
typedef void (*EgRenderParticleCallback)(void);
typedef void (*EgRenderEmitterCallback)(void *unused_ctx, struct EgRenderEmitterObj *emitter);

typedef struct EgRenderScriptNode {
    u32 args[16];
    EgRenderNodeCallback callback;
} EgRenderScriptNode;

typedef struct EgRenderScriptSlot {
    u8 active;
    u8 reserved01[3];
    u8 wait_flag;
    u8 immediate_flag;
    u8 reserved06[6];
    u8 *pc;
    u8 *saved_pc;
    u8 reserved14[0x8C];
    EgRenderScriptNode nodes[16];
} EgRenderScriptSlot;

typedef struct EgRenderFadeNode {
    s32 target_kind;
    u32 target_id;
    u8 alpha_val;
    u8 reserved09[3];
    s32 fade_frames;
    u8 reserved10[0x30];
    s32 active;
} EgRenderFadeNode;

typedef struct EgRenderPoolObj {
    u8 reserved000[0x24];
    f32 yaw;
    u8 reserved028[0xE4];
    f32 fade_timer;
    u8 reserved110[0x2F];
    u8 alpha;
    u8 reserved140[0x03];
    u8 skip_flag;
    u8 reserved144[0x9C];
    union {
        u8 id_byte;
        u8 target_id;
    };
    u8 reserved1E1[0x1F];
} EgRenderPoolObj;

typedef struct EgRenderEntitySlot {
    u8 reserved000[0x24];
    f32 yaw;
    u8 reserved028[0xE4];
    f32 fade_timer;
    void *active_ptr;
    u8 reserved114[0x2B];
    u8 alpha;
    u8 reserved140[0x03];
    u8 skip_flag;
    u8 reserved144[0xAC];
    union {
        u8 id_byte;
        u8 target_id;
    };
    u8 reserved1F1[0x2F];
} EgRenderEntitySlot;

typedef struct EgRenderQuadWord {
    u64 lo;
    u64 hi;
} EgRenderQuadWord;

typedef struct EgRenderVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgRenderVec4;

typedef struct EgRenderMotionTarget {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 reserved0C[0x18];
    f32 yaw;
} EgRenderMotionTarget;

typedef struct EgRenderMotionNode {
    u32 target_kind;
    u32 target_id;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    s32 remaining_frames;
    s32 motion_mode;
    u8 reserved1C[0x24];
    s32 active;
} EgRenderMotionNode;

typedef struct EgRenderYawNode {
    u32 target_kind;
    u32 target_id;
    f32 delta_yaw;
    s32 remaining_frames;
    u8 reserved10[0x30];
    s32 active;
} EgRenderYawNode;

typedef struct EgRenderEffectHeader {
    u8 reserved00[2];
    s16 type_id;
    u8 reserved04[0x24];
    u32 anim_data;
} EgRenderEffectHeader;

typedef struct EgRenderEffectBankHeader {
    u8 reserved00[4];
    u8 bank;
    u8 reserved05;
    u16 id;
} EgRenderEffectBankHeader;

typedef struct EgRenderEffectAnim {
    u8 data[0x20];
} EgRenderEffectAnim;

typedef struct EgRenderEffectSlot {
    u8 reserved000[0x110];
    EgRenderEffectHeader *active_ptr;
    u32 reserved114;
    EgRenderEffectBankHeader *header_ptr;
    u8 reserved11C[0x20];
    s16 index;
    u8 reserved13E[5];
    u8 flag143;
    u8 reserved144[0x8C];
    EgRenderEffectAnim anim;
    u8 sub_state;
    u8 reserved1F1[3];
    u32 user_param;
    u32 reserved1F8;
    u32 field1FC;
    u8 rand_phase;
    u8 reserved201[3];
    f32 scale;
    u32 timer;
    u8 reserved20C[0x44];
} EgRenderEffectSlot;

typedef struct EgRenderEffectPreset {
    u8 data[0x40];
} EgRenderEffectPreset;

typedef struct EgRenderParticleAux {
    u8 data[0x90];
} EgRenderParticleAux;

typedef struct EgRenderParticleSlot {
    u8 reserved000[0x0C];
    f32 scale;
    u8 reserved010[0x10];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 field2C;
    u8 reserved030[0x0C];
    f32 field3C;
    u8 reserved040[0xC0];
    f32 color_r;
    f32 color_g;
    f32 color_b;
    f32 color_a;
    u8 reserved110[0x10];
    EgRenderParticleAux *aux;
    EgRenderParticleCallback update_cb;
    u32 field128;
    EgRenderParticleCallback draw_cb;
    EgRenderParticleCallback cleanup_cb;
    u8 reserved134[8];
    s16 index;
    u8 reserved13E;
    u8 flag13F;
    u8 reserved140;
    u8 kind;
    u8 reserved142[0x22];
    s16 field164;
    u8 reserved166[0x0A];
} EgRenderParticleSlot;

typedef struct EgRenderLayerEntry {
    u8 enabled;
    u8 reserved01;
    s16 tex_id;
    u8 reserved04[2];
    u8 width_q;
    u8 height_q;
} EgRenderLayerEntry;

typedef struct EgRenderSceneConfig {
    u8 reserved00[0x34];
    f32 mode_threshold;
    u8 reserved38[8];
    EgRenderLayerEntry layers[8];
} EgRenderSceneConfig;

typedef struct EgRenderEmitterSub {
    u32 target_id;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 base_value;
    f32 jitter_range;
    s32 max_count;
    s32 cur_count;
    u32 param20;
} EgRenderEmitterSub;

typedef struct EgRenderEmitterObj {
    u8 reserved00[8];
    s16 entity_id;
    u8 reserved0A[0x26];
    EgRenderEmitterSub sub;
} EgRenderEmitterObj;

typedef struct EgRenderActorSlot {
    u8 reserved000[0x110];
    u32 active_ptr;
    u8 reserved114[0x9C];
} EgRenderActorSlot;

typedef struct EgRenderEmitterSlot {
    EgRenderEmitterCallback callback;
    u8 reserved004[0x34C];
} EgRenderEmitterSlot;

extern EgRenderOpcodeHandler g_egrender_opcode_handlers[101];
extern EgRenderControlHandler g_egrender_control_handlers[];
extern EgRenderNodeCallback g_egrender_node_callbacks[];
extern EgRenderEntitySlot g_egboot_static_nodes_220[32];
extern s32 g_egboot_entity_b_count;
extern EgRenderPoolObj *g_egboot_entity_b_list;
extern EgRenderQuadWord g_egrender_overlay_color;
extern u8 g_egrender_prompt_text[];
extern EgRenderQuadWord g_egrender_default_effect_vec;
extern EgRenderEffectSlot g_egrender_effect_slots[8];
extern u8 g_egrender_dma_scratch_pool[];
extern EgRenderEffectPreset g_egrender_effect_presets[];
extern u8 *g_egcore_draw_slice_cursor;
extern EgRenderParticleSlot g_egrender_particles[256];
extern EgRenderParticleAux g_egrender_particle_aux[256];
extern EgRenderSceneConfig g_egequip_env_state;
extern f32 g_egrender_rand_scale;
extern u8 g_egrender_input_trigger;
extern EgRenderActorSlot g_egmenu_task_entities[350];
extern EgRenderEmitterSlot g_egmenu_tasks[350];
extern EgRenderEffectUpdateFn g_egrender_effect_update_table[];
extern u32 g_egrender_layer_handles[8];

extern u8 *Font_DecodeNextGlyph(u8 *str, u16 *out_glyph);
extern void EgBoot_DrawCenterFadeOverlay(s32 arg0, s32 arg1, s32 arg2);
extern void EgBoot_DrawGlyphGrid(u16 *glyphs, EgRenderQuadWord *color, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 count);
extern void sceGsSyncPath(s32 mode, s32 arg1);
extern void FlushCache(s32 mode);
extern void EgBoot_SyncAndSwapDisplayBuffers(s32 arg0);
extern void sceGsSyncV(s32 mode);
extern void *EgRender_ResolveTarget(u32 target_kind, u32 target_id, ...);
extern f32 sinf(f32 angle);
extern f32 CRT__cosf(f32 angle);
extern s32 EgCore_InitEntitySlot(EgRenderEffectSlot *slot, EgRenderEffectPreset *preset, s32 arg2, u32 arg3, u32 arg4, EgRenderQuadWord *vec);
extern s32 rand(void);
extern void EgMenu_InitActionTimeline(EgRenderEffectAnim *anim, u32 anim_data);
extern void EgCombat_AdvanceUnitScript(EgRenderEffectSlot *slot, u8 bank, u16 id, EgRenderEffectAnim *anim);
extern void Memory_ZeroWords(void *dst, u32 word_count);
extern void EgBoot_TransformProjectVerts(void);
extern void EgBoot_TransformProjectVertsFog(void);
extern void EgBoot_LightVertsFloat(void);
extern void EgBoot_SubmitEntityGifTexturedLitAlt(void);
extern void EgCore_AllocTaskSlot64(u32 id_a, u32 id_b, s32 mode, EgRenderVec4 *pos, s32 flag, u32 param, f32 angle);
extern void Entity_ResetSlot(s32 entity_id);
extern f32 EgUtil_WrapAngle(f32 angle);
extern void EgWorld_AdvanceAllActiveChannelFlags(void);
extern void EgWorld_ClearActiveBgmState(void);
extern void EgCombat_DispatchUnitEvent(EgRenderEffectSlot *slot, u8 bank, u16 id, EgRenderEffectAnim *anim);
extern void EgAnim_AllocAndDownloadGsTexture(u32 *out_handle, s16 tex_id, s32 arg2, s32 arg3, s32 width, s32 height);

void EgRender_RunScriptSlot(EgRenderScriptSlot *slot);
s32 EgRender_ApplyFadeNode(void *unused_ctx, EgRenderFadeNode *fade_node);
u8 *EgRender_DispatchScriptNode(EgRenderScriptSlot *slot, u8 *stream, s32 *out_result);
void EgRender_DisplayPromptOverlay(void);
s32 EgRender_UpdateMotionNode(void *unused_ctx, EgRenderMotionNode *motion_node);
void EgRender_SpawnEffectSlot(s32 mode, u32 user_param, u32 param_c, u32 param_d);
void EgRender_InitParticlePool(void);
void EgRender_UpdateEmitterSlot(void *unused_ctx, EgRenderEmitterObj *emitter);
void EgRender_ResetEffectSlots(void);
s32 EgRender_UpdateYawNode(void *unused_ctx, EgRenderYawNode *yaw_node);
void EgRender_UpdateCommandOverlay(void);
void EgRender_StopAllEmitterSlots(void);
void EgRender_UpdateEffectSlots(void);
void EgRender_InitRenderStateImpl(void);

#endif /* EG_RENDER_NODE_SLOT_EFFECT_H */
