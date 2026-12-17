#include "common.h"
#include "util/card_timer_send.h"

static s32 egutil_w14_send_slot_byte_cmd(s32 slot_idx, s32 cmd, s32 value) {
    s32 slot_id = (s32)g_egutil_slot_table->slots[slot_idx].slot_id;
    s32 byte_val = (s32)((u32)value & 0xFFU);

    return EgUtil_SendSoundRpcCmd(1, cmd, slot_id, byte_val);
}

void EgUtil_InitTimerStub(void) {
}

s32 EgUtil_StartSystemTimer(void) {
    return Timer_Setup(0, EGUTIL_W14_TIMER0_MODE, EGUTIL_W14_TIMER0_COMP, Timer_CountOverflow);
}

void EgUtil_ResetTimerTicks(void) {
    g_egutil_w14_timer_overflow_count = 0U;
    *EGUTIL_W14_T0_COUNT = 0U;
}

s32 EgUtil_YieldThread(void) {
    return RotateThreadReadyQueue(0);
}

void Movie_IdleThread(void *arg) {
    (void)arg;

    for (;;) {
        EgUtil_YieldThread();
    }
}

void Movie_DebugPrint(const u8 *msg) {
    (void)msg;
}

void MovieReadBuf_Delete(u32 ctx_buf) {
    (void)ctx_buf;
}

s32 MovieAudio_Delete(const EgUtilW14MovieAudioState *audio_state) {
    sceSifFreeIopHeap(audio_state->spu_buf_base);
    return 1;
}

void MovieVideo_SetTargetCoords(EgUtilW14MovieVideoState *video_state, s32 coord_x, s32 coord_y, s32 coord_z) {
    EgUtil_SetTargetCoords(egutil_w14_video_target_holder(video_state), coord_x, coord_y, coord_z);
}

s32 MovieVideo_AddStrCallback(
    EgUtilW14MovieVideoState *video_state,
    s32 stream_type,
    s32 stream_id,
    EgUtilW14MpegStrCallback callback,
    u32 ctx_buf
) {
    SCE__sceMpegAddStrCallback(video_state, stream_type, stream_id, callback, ctx_buf);
    return 1;
}

s32 MovieVideo_BeginPut(
    EgUtilW14MovieVideoState *video_state,
    u32 *out_addr0,
    s32 *out_size0,
    u32 *out_addr1,
    s32 *out_size1
) {
    return MovieStream_BeginPut(&video_state->stream, out_addr0, out_size0, out_addr1, out_size1);
}

s32 MovieVideo_EndPut(EgUtilW14MovieVideoState *video_state, s32 size) {
    return MovieStream_EndPut(&video_state->stream, size);
}

void MovieVideo_ResetStatus(EgUtilW14MovieVideoState *video_state) {
    video_state->status = 0;
}

s32 MovieVideo_RequestStop(EgUtilW14MovieVideoState *video_state) {
    video_state->status = 1;
    return 1;
}

s32 MovieVideo_GetStatus(const EgUtilW14MovieVideoState *video_state) {
    return video_state->status;
}

s32 MovieVideo_SwapStatus(EgUtilW14MovieVideoState *video_state, s32 new_status) {
    s32 prev_status = video_state->status;

    video_state->status = new_status;
    return prev_status;
}

s32 Movie_OnMpegDefaultCb(void) {
    return 1;
}

s32 Movie_OnMpegAudioSync(void) {
    Movie_StepDefaultAudio();
    return 1;
}

s32 Movie_StepDefaultAudio(void) {
    return EgUtil_StepMovieAudio(&g_egutil_movie_audio_state);
}

void MovieOut_Delete(EgUtilW14MovieRingState *ring_state) {
    (void)ring_state;
}

void MovieOut_Reset(EgUtilW14MovieRingState *ring_state) {
    ring_state->queued_count = 0;
    ring_state->write_idx = 0;
}

s32 MovieOut_IsEmpty(const EgUtilW14MovieRingState *ring_state) {
    return (ring_state->queued_count == 0) ? 1 : 0;
}

void MovieDisplay_EndSync(void) {
    g_egutil_movie_disp_zero_0 = 0;
    g_egutil_w10_movie_drop_count = 0;
}

s32 EgUtil_SendSoundSlotCmd1040(s32 slot_idx, s32 value) {
    return egutil_w14_send_slot_byte_cmd(slot_idx, EGUTIL_W14_SND_CMD_ATTR_A, value);
}

s32 EgUtil_SendSoundSlotCmd1050(s32 slot_idx, s32 value) {
    return egutil_w14_send_slot_byte_cmd(slot_idx, EGUTIL_W14_SND_CMD_ATTR_B, value);
}

s32 EgUtil_GetCardSyncResult(s32 port, s32 slot) {
    return g_egutil_card_state.card_sync_result[port][slot];
}

s32 EgUtil_GetCardType(s32 port, s32 slot) {
    return g_egutil_card_state.card_type[port][slot];
}

s32 EgUtil_GetCardDirEntryCount(void) {
    return g_egutil_card_state.dir_entry_count;
}

s32 EgUtil_GetCardErrorCode(void) {
    return g_egutil_card_state.error_code;
}
