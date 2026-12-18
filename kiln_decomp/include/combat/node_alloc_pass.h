#ifndef EG_COMBAT_NODE_ALLOC_PASS_H
#define EG_COMBAT_NODE_ALLOC_PASS_H

#include "common.h"

struct EgCombatRenderNode;
struct EgCombatModelController;
struct EgCombatMenuController;

typedef struct EgCombatStageObject {
    u8 reserved_00[0x12];
    s16 sort_depth;
    u8 reserved_14[0x1C];
} EgCombatStageObject;

typedef struct EgCombatStageObjectTable {
    u8 header_pad[0x10];
    EgCombatStageObject objects[128];
} EgCombatStageObjectTable;

typedef struct EgCombatRenderTargetEntry {
    void *actor;
    EgCombatStageObject *stage_obj;
    s32 slot_index;
    s32 sort_depth;
    u32 flags;
} EgCombatRenderTargetEntry;

typedef struct EgCombatRenderTargetList {
    EgCombatRenderTargetEntry entries[128];
    s32 count;
} EgCombatRenderTargetList;

typedef struct EgCombatRenderPassDesc {
    s32 word0;
    s32 word1;
    s32 word2;
    s32 packet_size;
    s32 pass_param_a;
    s32 pass_param_b;
    s32 pass_param_c;
    s32 pass_param_d;
} EgCombatRenderPassDesc;

typedef struct EgCombatBatchPacketHeader {
    u8 reserved_00[0x20];
    s32 base_offset_a;
    s32 base_offset_b;
    u8 reserved_28[0x14];
    s32 priority;
} EgCombatBatchPacketHeader;

typedef struct EgCombatMeshPassPayload {
    u8 reserved_14[0x18];
    s32 pass_priority;
    s32 counters[5];
} EgCombatMeshPassPayload;

/* Embedded payload union member starting at parent render node +0x14 (state_a0/a4/a8 are parent-relative). */
typedef struct EgCombatBatchPassPayload {
    u8 reserved_14[0x08];
    s32 sub_handles[32];
    s32 batch_count;
    s32 state_a0;
    s32 state_a4;
    s32 state_a8;
} EgCombatBatchPassPayload;

typedef struct EgCombatSpritePassPayload {
    u8 reserved_14[0x10];
    s32 target_index;
    s32 tex_handle;
    s32 param_x;
    s32 param_y;
    s32 owner_id;
    s32 timer;
    s32 phase;
} EgCombatSpritePassPayload;

typedef union EgCombatRenderNodePayload {
    EgCombatMeshPassPayload mesh_pass;
    EgCombatBatchPassPayload batch_pass;
    EgCombatSpritePassPayload sprite_pass;
} EgCombatRenderNodePayload;

typedef void (*EgCombatRenderNodeCallback)(struct EgCombatRenderNode *node);

typedef struct EgCombatRenderNode {
    EgCombatRenderNodeCallback callback;
    u8 reserved_04[4];
    u8 node_type;
    u8 reserved_09[2];
    u8 enabled;
    u8 reserved_0c[4];
    void *packet_buf;
    EgCombatRenderNodePayload payload;
} EgCombatRenderNode;

typedef struct EgCombatOverlayQueueEntry {
    u16 target_id;
    s16 kind;
    s32 pos_x;
    s32 pos_y;
} EgCombatOverlayQueueEntry;

typedef struct EgCombatOverlayQueue {
    EgCombatOverlayQueueEntry entries[128];
    s32 count;
} EgCombatOverlayQueue;

typedef struct EgCombatActorRenderData {
    u8 reserved_00[0x58];
    s32 tex_handle;
} EgCombatActorRenderData;

typedef struct EgCombatVec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCombatVec4f;

typedef struct EgCombatMatrix4f {
    EgCombatVec4f cols[4];
} EgCombatMatrix4f;

typedef struct EgCombatBoundsBox {
    EgCombatVec4f min_pt;
    EgCombatVec4f max_pt;
} EgCombatBoundsBox;

typedef struct EgCombatRect4i {
    s32 min_x;
    s32 min_y;
    s32 max_x;
    s32 max_y;
} EgCombatRect4i;

typedef struct EgCombatGeomPart {
    u8 reserved_00[0x38];
    u16 vert_count;
    u8 reserved_3a[2];
    EgCombatVec4f *verts;
    u8 reserved_40[0x10];
} EgCombatGeomPart;

typedef struct EgCombatGeomTable {
    EgCombatGeomPart *entries;
} EgCombatGeomTable;

typedef struct EgCombatMeshHeader {
    u8 reserved_00;
    u8 part_count;
} EgCombatMeshHeader;

typedef struct EgCombatMeshInfo {
    u8 reserved_00[0x08];
    EgCombatGeomTable *geom_table;
    u8 reserved_0c[0x14];
    EgCombatMeshHeader *header;
} EgCombatMeshInfo;

typedef struct EgCombatBoneRecord {
    EgCombatMatrix4f matrix;
    u8 reserved_40[0x6D];
    u8 matrix_idx;
    u8 geom_idx;
    u8 reserved_af[0x11];
} EgCombatBoneRecord;

typedef struct EgCombatBoneTable {
    EgCombatBoneRecord *records;
} EgCombatBoneTable;

typedef struct EgCombatMeshContext {
    u8 reserved_00[0x110];
    EgCombatMeshInfo *mesh_info;
    u8 reserved_114[4];
    EgCombatBoneTable *bone_table;
} EgCombatMeshContext;

typedef struct EgCombatModelHeader {
    u8 reserved_00[0x20];
    s32 min_x;
    s32 min_y;
    s32 max_x;
    s32 max_y;
    u8 reserved_30[0x10];
    s32 skip_bounds;
} EgCombatModelHeader;

typedef struct EgCombatModelState {
    u8 reserved_00[0x10];
    EgCombatModelHeader *model_hdr;
    EgCombatRenderNode *bounds_node;
} EgCombatModelState;

typedef void (*EgCombatModelCallback)(struct EgCombatModelController *ctrl);

typedef struct EgCombatModelController {
    EgCombatModelCallback callback;
    u8 reserved_04[0x28];
    EgCombatModelState *state_obj;
} EgCombatModelController;

typedef struct EgCombatPadInput {
    u8 reserved_00[2];
    u8 btn_up;
    u8 btn_down;
    u8 reserved_04;
    u8 btn_confirm;
    u8 reserved_06;
    u8 btn_cancel;
} EgCombatPadInput;

typedef struct EgCombatMenuWidget {
    u8 reserved_00[0x0A];
    u8 close_flag;
} EgCombatMenuWidget;

typedef struct EgCombatMenuGroup {
    u8 reserved_00[0x2C];
    s32 fade_flag;
} EgCombatMenuGroup;

typedef struct EgCombatMenuPanel {
    u8 reserved_00[0x14];
    EgCombatMenuWidget *widget_a;
    EgCombatMenuWidget *widget_b;
    EgCombatMenuWidget *widget_c;
    EgCombatMenuWidget *widget_d;
    EgCombatMenuWidget *slot_widgets[3];
    EgCombatMenuWidget *widget_e;
    EgCombatMenuGroup *group_a;
    EgCombatMenuGroup *group_b;
    u8 reserved_3c[0x0C];
    s32 exit_flag;
} EgCombatMenuPanel;

typedef struct EgCombatMenuExtraPanel {
    u8 reserved_00[0xA0];
    s32 exit_flag;
} EgCombatMenuExtraPanel;

typedef void (*EgCombatMenuCallback)(struct EgCombatMenuController *ctrl);

typedef struct EgCombatMenuController {
    EgCombatMenuCallback callback;
    u8 reserved_04[0x1C];
    EgCombatMenuPanel *panel;
    EgCombatMenuExtraPanel *extra_panel;
    u8 reserved_28[0x24];
    s32 pending_sfx;
    s32 selection;
} EgCombatMenuController;

extern EgCombatStageObjectTable *g_egcombat_stage_objects;
extern void *g_egcombat_actor_slots[128];
extern EgCombatRenderTargetList g_egcombat_render_targets;
extern u32 g_egcombat_frame_parity;
extern s32 g_egcombat_depth_limits[2];
extern EgCombatRenderPassDesc g_egcombat_pass_desc_default;
extern EgCombatRenderPassDesc g_egcombat_pass_desc_mode0;
extern EgCombatRenderPassDesc g_egcombat_pass_desc_mode5;
extern EgCombatRenderPassDesc g_egcombat_pass_desc_mode4;
extern EgCombatRenderPassDesc g_egcombat_pass_desc_overlay;
extern EgCombatRenderPassDesc g_egcombat_pass_desc_batch;
extern EgCombatOverlayQueue g_egcombat_overlay_queue;
extern s32 g_egcombat_overlay_entry_limit;
extern EgCombatActorRenderData *g_egcombat_target_actors[][2];
extern EgCombatVec4f g_egcombat_default_box_color;
extern EgCombatMeshContext g_egcombat_mesh_context;
extern f32 g_egcombat_bounds_init_min;
extern f32 g_egcombat_bounds_init_max;
extern EgCombatPadInput g_egcombat_pad_input;
extern s32 g_egcombat_menu_voice_handle;
extern s32 g_egcombat_menu_voice_table[];

extern s32 EgEquip_TestPrimaryCrestFlag(s32 slot_index);
extern s32 EgWorld_GetSlotFlagBit(s32 slot_index);
extern s32 GlobalFlag_TestBitMask(s32 slot_index);
extern s32 FlagTable_GetBit(s32 mode, s32 layer);

extern void *PoolBeta_AllocSlot(void);
extern void *EgMenu_CreateBoxAnimNode(const EgCombatRenderPassDesc *desc, s32 pass_param_a, s32 pass_param_b, s32 pass_param_c, s32 pass_param_d);
extern void EgMenu_OpenBoxPanel(void *packet_buf);
extern void EgCombat_InitDialogMenu(EgCombatRenderNode *node);
extern void EgMenu_StepBatchPassSetup(EgCombatRenderNode *node);
extern void EgMenu_InitDetailValueBox(EgCombatRenderNode *node);
extern s32 EgAi_UpdateSlotEntryCount(s32 query_id, s32 param_a, s32 param_b);
extern s32 EgMenu_CreateCursorSlotNode(s32 target_id, s32 kind, s32 pos_x, s32 pos_y, s32 dma_off_a, s32 dma_off_b, s32 alpha, s32 color, s32 priority);

extern s32 EgStage_StepEquipPreviewLoad(s32 flag);
extern void EgField_UpdateEntityAnimAlt(EgCombatMeshContext *ctx, s32 mode, s32 enable);
extern void EgBoot_UpdateNodeTransformFlip(EgCombatMeshContext *ctx);
extern EgCombatRenderNode *EgMenu_CreateBodyVecNode(s32 pass_mode, EgCombatRect4i *rect, EgCombatBoundsBox *bounds, EgCombatVec4f *color, EgCombatVec4f *offset);
extern void EgMenu_UpdateTargetPreviewActions(EgCombatModelController *ctrl);

extern s32 ActiveVoice_IsPresent(s32 sfx_id);
extern void atof(s32 sfx_id);
extern void EgWorld_PlaySoundEffect(s32 voice_handle, s32 slot, s32 volume, s32 pan, s32 pitch, s32 flags);
extern void EgScript_SelectRenderSlot(s32 selection);
extern void EgMenu_ConfirmEquipAction(EgCombatMenuController *ctrl);
extern void EgMenu_CommitEquipSelection(EgCombatMenuController *ctrl);

void EgCombat_CollectVisibleRenderTargets(void);
EgCombatRenderNode *EgCombat_AllocStagePassNode(s32 pass_mode);
EgCombatRenderNode *EgCombat_AllocBatchPassNode(void);
EgCombatRenderNode *EgCombat_AllocTargetHudNode(s32 owner_id);
void EgCombat_PopulateBatchPassHandles(EgCombatRenderNode *node);
void EgCombat_BuildTransformedBoundsNode(EgCombatModelController *ctrl);
void EgCombat_HandleMenuInput(EgCombatMenuController *ctrl);

#endif /* EG_COMBAT_NODE_ALLOC_PASS_H */
