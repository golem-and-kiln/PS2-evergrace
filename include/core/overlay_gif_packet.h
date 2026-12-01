#ifndef EG_CORE_OVERLAY_GIF_PACKET_H
#define EG_CORE_OVERLAY_GIF_PACKET_H

#include "common.h"

#define EGCORE_TASK_SLOT_COUNT 32U
#define EGCORE_ATTACH_SLOT_COUNT 16U

typedef struct EgCoreTaskSlot {
    u8 active;
    u8 kind;
    u8 slot_flags;
    u8 payload[0x3D];
} EgCoreTaskSlot;

typedef struct EgCoreHudOverlay {
    u8 lead_bytes[10];
    s16 pos_x;
    s16 pos_y;
    u8 primary_timer;
    u8 secondary_timer;
    u8 alpha;
    u8 slot_ids[2];
    u8 align_pad;
    u32 mid_words[4];
    f32 scale;
    u8 active_flag;
    u8 tail_pad[3];
} EgCoreHudOverlay;

typedef struct EgCoreIndexMember {
    s8 member_index;
    u8 member_count;
} EgCoreIndexMember;

typedef struct EgCoreMemberHolder {
    u32 lead_words[11];
    const EgCoreIndexMember * const *members;
} EgCoreMemberHolder;

typedef struct EgCoreEntityBody {
    u32 lead_words[0x4F];
    s16 model_id;
} EgCoreEntityBody;

typedef struct EgCoreModelSpec {
    u8 lead_bytes[0x64];
    u16 slot_attr;
    u8 tail_bytes[0x8A];
} EgCoreModelSpec;

typedef struct EgCoreAttachSlot {
    u32 lead_words[4];
    EgCoreEntityBody *owner;
    u16 slot_attr;
    s16 attach_id;
    u8 status;
    u8 pad_bytes[5];
    s16 timer;
} EgCoreAttachSlot;

typedef struct EgCorePartyStatus {
    u32 active_side;
    u32 mid_words[0x1C];
    s32 scores[2];
} EgCorePartyStatus;

typedef struct EgCoreQuadword {
    u64 low;
    u64 high;
} EgCoreQuadword;

typedef struct EgCoreMeshFrame {
    u8 lead_bytes[0x80];
    EgCoreQuadword matrix_quad;
    u8 tail_bytes[0x30];
} EgCoreMeshFrame;

typedef struct EgCoreMeshPacket {
    EgCoreQuadword primary_quad;
    EgCoreQuadword middle_quad;
    EgCoreQuadword default_quad;
} EgCoreMeshPacket;

typedef struct EgCoreMeshCtrl {
    EgCoreMeshFrame *frame_buffer;
    u32 mid_words[4];
    EgCoreMeshPacket *dma_packet;
} EgCoreMeshCtrl;

typedef struct EgCoreAnimTrack {
    u8 lead_bytes[3];
    u8 frame_index;
} EgCoreAnimTrack;

typedef struct EgCoreAnimCtrl {
    u32 lead_words[8];
    EgCoreAnimTrack *active_track;
} EgCoreAnimCtrl;

typedef struct EgCoreModelUnit {
    u32 lead_words[0x44];
    EgCoreAnimCtrl *anim_ctrl;
    u32 gap_word;
    EgCoreMeshCtrl *mesh_ctrl;
} EgCoreModelUnit;

extern u32 *g_egcore_gif_buffers[2];
extern u32 g_egcore_gif_buffer_index;
extern u32 *g_egcore_gif_cursor;
extern EgCoreTaskSlot g_egcore_task_slots[EGCORE_TASK_SLOT_COUNT];
extern f32 g_egcore_hud_default_scale;
extern EgCoreHudOverlay g_egcore_hud_overlay;
extern EgCoreAttachSlot g_egcore_attach_slots[EGCORE_ATTACH_SLOT_COUNT];
extern EgCoreModelSpec g_egcore_model_specs[];
extern EgCorePartyStatus g_egcore_party_status;
extern EgCoreQuadword g_egcore_default_quad;
extern s32 g_egcore_overlay_locked;
extern s16 g_egcore_overlay_timer;

extern void GifDma_SendScratchpadChain(u32 scratchpad_addr, u32 qwc);

static inline void EgCore_SendGifPacketWordsBase(const void *pkt, s32 qwc) {
    GifDma_SendScratchpadChain((u32)(uintptr_t)pkt, (u32)qwc);
}
extern void EgCore_SelectModelAnimClip(EgCoreModelUnit *model_unit, s32 clip_id);
extern s32 EgField_CancelActiveEntityAction(void *entity, s32 mode);
extern s32 EgScript_ConsumeSlotActionCharge(s32 slot_group, s32 slot_number, s32 action_id);

u32 *EgCore_BeginGifTexPacket(const u64 *tex0_data);
void EgCore_ClearTransientTaskSlots(void);
void EgCore_ClearAllTaskSlots(void);
void EgCore_ResetHudOverlay(void);
s32 EgCore_HasMatchingSubEntry(const void *unused_ctx, const EgCoreMemberHolder *holder, s32 index);
void EgCore_RegisterActorAttachment(EgCoreEntityBody *entity, s32 param_id);
void EgCore_AddOverlayPoints(s32 tier);
void EgCore_FlushGifPacket(s32 eop_back_words);
void EgCore_UpdateModelMatrixAndQuad(void *model_unit);
void EgCore_TriggerOverlaySlotCheck(void);

#endif /* EG_CORE_OVERLAY_GIF_PACKET_H */
