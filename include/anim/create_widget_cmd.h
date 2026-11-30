#ifndef EG_ANIM_CREATE_WIDGET_CMD_H
#define EG_ANIM_CREATE_WIDGET_CMD_H

typedef struct {
    void (*update_fn)(void *widget);
    u8 active;
    u8 pad_05[11];
    void *panel;
    u8 mode;
    u8 panel_flag;
    u8 pad_16[2];
} EgAnimPromptWidget;

typedef struct {
    s32 header[4];
    s32 pos_x;
    s32 pos_y;
    s32 width;
    s32 height;
} EgAnimMenuBoxSpec;

typedef struct {
    u8 header[16];
    u8 entries[16];
} EgAnimMenuResourceTable;

typedef struct {
    void (*update_fn)(void *widget);
    u8 active;
    u8 pad_05[11];
    void *panel;
    s32 pad_14;
    s32 list_state;
    void *box_widget;
    u8 pad_20[52];
    EgAnimMenuResourceTable *res_table;
    u8 *res_entries;
    s32 scroll_offset;
    s32 first_valid;
    s32 last_valid;
    s32 selected_idx;
    u8 confirm_flag;
    u8 pad_6d[3];
} EgAnimListMenuWidget;

typedef struct {
    u8 pad_00[64];
    s32 ready;
} EgAnimPanelStatus;

typedef struct {
    u8 pad_00[7];
    u8 alpha;
} EgAnimSpriteSlot;

typedef struct {
    void (*update_fn)(void *widget);
    u8 active;
    u8 pad_05[11];
    EgAnimPanelStatus *panel;
    EgAnimSpriteSlot *sprite_a;
    EgAnimSpriteSlot *sprite_b;
    EgAnimSpriteSlot *sprite_c;
    u8 tex_header[12];
    s32 pos_x;
    s32 pos_y;
    s32 layer_z;
    u8 alpha;
    u8 pad_39[3];
} EgAnimDetailSpriteWidget;

typedef struct {
    u32 words[5];
} EgAnimQuadColor;

typedef struct {
    u8 header[8];
    u8 payload[24];
} EgAnimSpriteTemplate;

typedef struct {
    u32 flags;
    u8 pad_04[9];
    u8 has_asterisk;
    u8 pad_0e[2];
} EgAnimTextParserState;

typedef struct {
    void (*update_fn)(void *widget);
    u8 active;
    u8 pad_05[11];
    void *sub_panel;
    s32 grid_state;
    EgAnimSpriteSlot *slots[4];
    EgAnimPromptWidget *prompt;
    u8 cursor_index;
    u8 mode;
    u8 pad_2e[2];
} EgAnimGridMenuWidget;

typedef struct {
    u8 header[0x40020];
    u32 alpha_table[256];
} EgAnimTexWorkBuffer;

typedef struct {
    u8 raw[0x40420];
} EgAnimTexSlot;

typedef union {
    u64 u64x2[2];
    u32 u32x4[4];
} EgAnimGifQuad;

typedef struct {
    u32 r;
    u32 g;
    u32 b;
    u32 a;
} EgAnimRgbaColor;

typedef struct {
    u8 raw[64];
} EgAnimGifSpriteDesc;

typedef struct {
    u8 header[32];
    s32 registers[32];
} EgAnimScriptContext;

typedef struct {
    u8 pad_00[0x141];
    u8 state;
    u8 pad_142[14];
    u64 status_bits;
} EgAnimTargetEntity;

typedef struct {
    s32 target_kind;
    s32 target_id;
    s32 count;
    s32 effect_id;
    s32 effect_param;
    u8 pad_14[44];
    s32 pending;
} EgAnimEffectCommand;

typedef struct {
    s32 target_kind;
    s32 target_id;
    s32 dst_reg_a;
    s32 dst_reg_b;
    s32 dst_reg_c;
    u8 pad_14[44];
    s32 pending;
} EgAnimStatusCommand;

typedef struct {
    s32 target_kind;
    s32 target_id;
    f32 param_08;
    f32 param_0c;
    f32 param_10;
    f32 param_14;
    f32 param_18;
    f32 param_1c;
    f32 param_20;
    f32 param_24;
    f32 param_28;
    f32 param_2c;
    f32 param_30;
    u8 mode_byte;
    u8 pad_35[11];
    s32 pending;
} EgAnimCameraCommand;

typedef struct {
    u8 mode_flag;
    u8 active_state;
    u8 reset_flag;
    u8 pad_03[13];
    EgAnimTargetEntity *target;
    f32 param_14;
    f32 param_18;
    f32 param_1c;
    f32 pad_20;
    f32 param_24;
    f32 param_28;
    f32 pad_2c;
    f32 param_30;
    f32 param_34;
    f32 param_38;
    f32 pad_3c;
    f32 param_40;
    f32 param_44;
    f32 param_48;
} EgAnimCameraRequest;

typedef struct {
    u8 raw[32];
} EgAnimEffectParam;

extern EgAnimMenuBoxSpec g_eganim_list_box_spec;
extern EgAnimMenuResourceTable *g_eganim_menu_res_table;
extern u8 g_eganim_list_entry_count;
extern u8 g_eganim_list_item_ids[];
extern EgAnimQuadColor g_eganim_menu_quad_color;
extern EgAnimSpriteTemplate g_eganim_list_sprite_templates[2];
extern EgAnimTextParserState g_eganim_text_parser;
extern EgAnimSpriteTemplate g_eganim_grid_templates_a[4];
extern EgAnimSpriteTemplate g_eganim_grid_templates_b[3];
extern EgAnimTexWorkBuffer *g_eganim_tex_work_buf;
extern EgAnimTexSlot *g_eganim_tex_slots;
extern s32 g_eganim_active_buffer;
extern EgAnimGifQuad *g_eganim_dma_buffers[2];
extern EgAnimGifSpriteDesc g_eganim_fullscreen_sprite_desc;
extern s32 g_eganim_effect_budget;
extern EgAnimEffectParam g_eganim_default_effect_param;
extern EgAnimCameraRequest g_eganim_camera_request;

extern void *EgAnim_AllocWidgetBlock(void);
extern void *EgAnim_CreateTextPromptBox(s32 style, s32 kind, s32 x, s32 y, s32 w, s32 h, s32 speed, s32 layer, s32 text_id);
extern void EgAnim_StepPromptWidget(void *widget);
extern void *EgAnim_CreateListBoxWidget(EgAnimMenuBoxSpec *spec, s32 x, s32 y, s32 w, s32 h);
extern void EgAnim_AttachBoxWidget(void *box_widget);
extern s32 EgAnim_IsListItemUnlocked(u8 item_id);
extern void EgAnim_StepListMenuWidget(void *widget);
extern EgAnimSpriteSlot *EgAnim_CreateMenuSpriteSlot(void *header, void *payload, s32 x, s32 y, s32 alpha, s32 color, s32 depth);
extern void EgAnim_StepListSprites(void *widget);
extern const u8 *EgAnim_AdvanceStandardGlyph(const u8 *text, u8 *scratch);
extern const u8 *EgAnim_AdvanceExtendedGlyph(const u8 *text, u8 *scratch);
extern void EgAnim_StepGridMenuWidget(void *widget);
extern void EgAnim_PrepareTextureUpload(EgAnimTexSlot *slot);
extern EgAnimGifQuad *EgAnim_AppendGifSpritePacket(EgAnimGifQuad *packet, EgAnimGifSpriteDesc *desc, EgAnimRgbaColor *color, s32 x, s32 y, s32 w, s32 h);
extern void EgAnim_SubmitGifPacket(EgAnimGifQuad *packet, s32 qwc);
extern EgAnimTargetEntity *EgAnim_ResolveScriptTarget(s32 target_kind, s32 target_id, EgAnimScriptContext *script_ctx);
extern void EgAnim_SpawnTargetEffect(s32 effect_id, s32 duration, s32 param, EgAnimEffectParam *desc, EgAnimTargetEntity *target);

EgAnimPromptWidget *EgAnim_CreatePromptWidget(s32 mode, s32 text_id);
EgAnimListMenuWidget *EgAnim_CreateListMenuWidget(void);
void EgAnim_InitListMenuSprites(EgAnimDetailSpriteWidget *widget);
void EgAnim_MeasureTextLayout(const u8 *text, s32 *out_max_cols, s32 *out_lines);
EgAnimGridMenuWidget *EgAnim_CreateGridMenuWidget(s32 mode);
void EgAnim_DrawSpriteBufferPass(s32 slot_index);
s32 EgAnim_CmdSpawnEffect(EgAnimScriptContext *script_ctx, EgAnimEffectCommand *effect_cmd);
s32 EgAnim_CmdReadTargetStatus(EgAnimScriptContext *script_ctx, EgAnimStatusCommand *status_cmd);
s32 EgAnim_CmdTriggerCameraEvent(EgAnimScriptContext *script_ctx, EgAnimCameraCommand *camera_cmd);

#endif /* EG_ANIM_CREATE_WIDGET_CMD_H */
