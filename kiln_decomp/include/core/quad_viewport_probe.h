#ifndef EG_CORE_QUAD_VIEWPORT_PROBE_H
#define EG_CORE_QUAD_VIEWPORT_PROBE_H

#include "common.h"
#include "core/overlay_gif_packet.h"

typedef struct EgCoreVec4f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreVec4f;

typedef struct EgCoreProbeVolume {
    f32 axis_vectors[4][4];
    f32 origin[4];
    f32 spare_vectors[2][4];
    f32 extents[4];
} EgCoreProbeVolume;

typedef struct EgCoreAnimJoint {
    u16 active_flag;
    u16 pad_02;
    u32 pad_04;
    u32 byte_offset;
    u32 tail_words[9];
} EgCoreAnimJoint;

typedef struct EgCoreAnimQuadBlock {
    OverlayGifPacketEgCoreQuadword pad_00;
    OverlayGifPacketEgCoreQuadword first_quad;
    OverlayGifPacketEgCoreQuadword pad_20[2];
    OverlayGifPacketEgCoreQuadword second_quad;
} EgCoreAnimQuadBlock;

typedef struct EgCoreAnimClip {
    u8 clip_id;
    u8 pad_01[3];
    u16 param_a;
    u16 param_b;
    u32 pad_08[3];
    EgCoreAnimJoint *joints;
} EgCoreAnimClip;

typedef struct EgCoreAnimTrackDetail {
    u8 clip_count;
    u8 joint_count;
    u8 pad_02;
    u8 frame_index;
    EgCoreAnimClip *clips;
} EgCoreAnimTrackDetail;

typedef union EgCoreMeshTagWord {
    u64 raw_qword;
    struct {
        u32 low_word;
        u8 byte_four;
        u8 upper_bytes[3];
    } parts;
} EgCoreMeshTagWord;

typedef struct EgCoreMeshFrameDetail {
    u8 lead_bytes[0x80];
    OverlayGifPacketEgCoreQuadword matrix_quad;
    OverlayGifPacketEgCoreQuadword aux_quad;
    u8 mid_bytes[0x08];
    EgCoreMeshTagWord tag_word;
    u8 tail_bytes[0x10];
} EgCoreMeshFrameDetail;

typedef struct EgCoreMeshCtrlDetail {
    EgCoreMeshFrameDetail *frame_buffer;
    u8 active_clip_id;
    u8 pad_05;
    u16 clip_timer;
    u16 param_a;
    u16 param_b;
    u32 pad_0C[2];
    EgCoreMeshPacket *dma_packet;
    u32 status_word;
} EgCoreMeshCtrlDetail;

typedef struct EgCoreDrawBranch {
    u32 lead_words[7];
    u32 marker;
    u32 tail_words[8];
} EgCoreDrawBranch;

typedef struct EgCoreDrawUnit {
    u32 lead_words[0x0C];
    u16 active_mask;
    u16 pad_32;
    u32 tail_words[7];
} EgCoreDrawUnit;

typedef struct EgCoreDrawTail {
    u32 lead_words[0x30];
    u32 flags;
    u32 mid_words[3];
    EgCoreDrawBranch branches[1];
} EgCoreDrawTail;

typedef struct EgCoreDrawSlice {
    EgCoreDrawUnit *start_unit;
    EgCoreDrawTail *end_tail;
    u32 *tail_marker;
    u32 pad_0C;
} EgCoreDrawSlice;

typedef struct EgCoreDrawSlotPair {
    u32 lead_words[4];
    EgCoreDrawSlice *slices[2];
} EgCoreDrawSlotPair;

typedef struct EgCoreDrawDesc {
    u8 lead_bytes[3];
    u8 unit_count;
    u32 pad_words[3];
    u32 word_counts[1];
} EgCoreDrawDesc;

typedef struct EgCoreIndexedVert {
    u32 lead_words[3];
    s16 coord_index;
    u16 pad_0E;
    u32 tail_words[4];
} EgCoreIndexedVert;

typedef struct EgCoreScreenVec {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} EgCoreScreenVec;

typedef struct EgCoreEntityProbe {
    u32 lead_words[0x50];
    u8 pad_140;
    u8 probe_mode;
    u8 pad_142[2];
    u32 mid_words_144[0x30];
    f32 alt_height;
    f32 alt_radius;
    u32 mid_words_20C[0x27];
    f32 main_height;
    f32 main_radius;
} EgCoreEntityProbe;

typedef struct QuadViewportProbeEgCoreDisplayEnv {
    u64 lead_qwords[0x0C];
    u64 primary_regs[8];
    u64 mid_qwords[0x26];
    u64 alt_regs[8];
} QuadViewportProbeEgCoreDisplayEnv;

typedef struct EgCoreGifEnvPacket {
    u32 gif_tag[4];
    u64 regs[8];
    u64 tail_value;
    u64 tail_reg;
} EgCoreGifEnvPacket;

extern EgCoreVec4f g_egboot_vif_init_block_a[4];
extern EgCoreVec4f g_egboot_vif_init_block_b[4];
extern EgCoreDrawSlice *g_egcore_draw_slice_cursor;
extern u32 *g_egcore_draw_pool_cursor;
extern s32 g_egcore_display_env_flag;
extern QuadViewportProbeEgCoreDisplayEnv g_egcore_display_env;

extern s32 EgCore_AddEnvContact(EgCoreEntityProbe *entity, EgCoreProbeVolume *probe, OverlayGifPacketEgCoreTaskSlot *slot, s32 slot_index, f32 radius, f32 half_height);


void EgCore_InitProbeVolume(const void *unused_ctx, EgCoreProbeVolume *probe);
void EgCore_SelectModelAnimClip(EgCoreModelUnit *model_unit, s32 clip_id);
void EgCore_UpdateActorAttachStatus(OverlayGifPacketEgCoreEntityBody *entity, s32 new_status);
void EgCore_AllocDrawSlots(EgCoreDrawSlotPair *slot_pair, const EgCoreDrawDesc *desc, const void *unused_arg, s32 slice_index);
s32 EgCore_IsIndexedQuadInViewport(const EgCoreIndexedVert *start, const EgCoreIndexedVert *end, const EgCoreScreenVec *coords);
s32 EgCore_IsQuadListInViewport(const EgCoreScreenVec *start, const EgCoreScreenVec *end);
void EgCore_CollectTaskSlotContacts(EgCoreEntityProbe *entity, EgCoreProbeVolume *probe);
void EgCore_SubmitDisplayEnvPacket(void);

#endif /* EG_CORE_QUAD_VIEWPORT_PROBE_H */
