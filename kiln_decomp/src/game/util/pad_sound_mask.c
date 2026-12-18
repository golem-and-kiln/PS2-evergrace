#include "common.h"
#include "util/pad_sound_mask.h"

f32 EgUtil_AngleSignedDiff(f32 angle_a, f32 angle_b) {
    f32 wrapped_a = EgUtil_WrapAngle(angle_a);
    f32 wrapped_b = EgUtil_WrapAngle(angle_b);

    return EgUtil_WrapAngle(wrapped_a - wrapped_b);
}

void EgUtil_CopyHalfwords(u16 *dst, const u16 *src, u32 count) {
    while (count != 0U) {
        *dst = *src;
        dst += 1;
        src += 1;
        count -= 1U;
    }
}

void EgUtil_SwapBytes(u8 *buf_a, u8 *buf_b, u32 count) {
    while (count != 0U) {
        u8 byte_a = *buf_a;
        u8 byte_b = *buf_b;

        *buf_a = byte_b;
        *buf_b = byte_a;
        buf_a += 1;
        buf_b += 1;
        count -= 1U;
    }
}

void EgUtil_InitCdStream(void) {
    EgUtil_SearchCdFiles();
    g_egutil_cd_stream.mode = 0U;
}

s32 EgUtil_IsMovieAudioFlushed(void) {
    if (g_egutil_movie_audio_enabled == 0) {
        return 1;
    }
    return EgUtil_IsThresholdReached(&g_egutil_movie_audio_state);
}

s32 MovieStream_Delete(EgUtilW13MovieStream *stream) {
    IpuDma_WriteToIpuChcr(5U);
    *EGUTIL_W13_D4_MADR = 0U;
    *EGUTIL_W13_D4_TADR = 0U;
    DeleteSema(stream->sema_id);
    return 1;
}

s32 Movie_OnMpegDmaStop(void) {
    MovieStream_StopDma(&g_egutil_movie_video_state.stream);
    return 1;
}

s32 Movie_OnMpegDmaRestart(void) {
    MovieStream_RestartDma(&g_egutil_movie_video_state.stream);
    return 1;
}

void MovieOut_Init(EgUtilW13MovieRingState *ring_state, u32 tex_base, u32 dma_base, s32 frame_count) {
    s32 i;

    ring_state->queued_count = 0;
    ring_state->tex_base = tex_base;
    ring_state->write_idx = 0;
    ring_state->dma_base = dma_base;
    ring_state->frame_count = frame_count;

    for (i = 0; i < frame_count; i++) {
        EgUtilW13MovieRingFrame *frame = egutil_w13_ring_frame_at(dma_base, i);
        frame->state = 0;
    }
}

void MovieDisplay_PutFieldEnv(EgUtilW13MovieDisplay *disp, s32 field_odd) {
    u32 fbp = (field_odd == 0) ? disp->field0_fbp : disp->field1_fbp;

    disp->dispfb_word = (disp->dispfb_word & ~EGUTIL_W13_DISPFB_FBP_MASK) | (fbp & EGUTIL_W13_DISPFB_FBP_MASK);
    sceGsPutDispEnv(disp);
}

s32 EgUtil_MovieDmacHandler(s32 channel) {
    (void)channel;

    if (g_egutil_movie_disp_zero_0 != 0 && g_egutil_movie_disp_zero_2 != 0) {
        MovieOut_DropOldest(&g_egutil_movie_ring_state);
        g_egutil_movie_disp_zero_2 = 0;
    }
    return 0;
}

void MovieDisplay_BeginSync(s32 target_field) {
    while (sceGsSyncV(0) == target_field) {
    }

    g_egutil_movie_disp_zero_0 = 1;
    g_egutil_w10_movie_drop_count = 0;
    g_egutil_movie_disp_zero_1 = 0;
}

s32 EgUtil_OpenPadPort(s32 port, s32 slot) {
    g_egutil_w8_pad_port_mask[port] |= (u8)(1U << (u32)slot);
    return SCE__scePadPortOpen(port, slot, &g_egutil_channel_slots[port][slot]);
}

s32 EgUtil_GetPadState(s32 port, s32 slot) {
    return g_egutil_channel_slots[port][slot].pad_state;
}

s32 EgUtil_GetPadReqState(s32 port, s32 slot) {
    return g_egutil_channel_slots[port][slot].req_state;
}

u16 EgUtil_GetPadHeldMask(s32 port, s32 slot) {
    return g_egutil_channel_slots[port][slot].held_mask;
}

u16 EgUtil_GetPadPressedMask(s32 port, s32 slot) {
    return g_egutil_channel_slots[port][slot].pressed_mask;
}

u16 EgUtil_GetPadRepeatMask(s32 port, s32 slot) {
    return g_egutil_channel_slots[port][slot].repeat_mask;
}

void EgUtil_DisablePadButtonRepeat(s32 port, s32 slot, u16 mask) {
    EgUtilW13PadSlot *pad_slot = &g_egutil_channel_slots[port][slot];

    pad_slot->enabled_mask &= (u16)(~mask);
}

void EgUtil_SetPadActDirect(s32 port, s32 slot, const u8 *act_data) {
    EgUtilW13PadSlot *pad_slot = &g_egutil_channel_slots[port][slot];
    s32 i;

    for (i = 0; i < (s32)EGUTIL_W13_PAD_ACT_BYTES; i++) {
        pad_slot->act_direct[i] = act_data[i];
    }
}

void EgUtil_SetPadMainModeLock(s32 port, s32 slot, u8 main_mode_lock) {
    EgUtilW13PadSlot *pad_slot = &g_egutil_channel_slots[port][slot];

    pad_slot->main_mode_lock = main_mode_lock;
    pad_slot->target_mode = 0U;
}

void EgUtil_SetFontColor(const EgUtilW13FontColor *color) {
    g_egutil_font_ctx.color_r = color->r;
    g_egutil_font_ctx.color_g = color->g;
    g_egutil_font_ctx.color_b = color->b;
}

void EgUtil_EnableSoundSystem(void) {
    if (g_egutil_slot_table->sound_enabled_4d6 != 1U) {
        EgUtil_SendSoundRpcCmd(1, 0x40);
        g_egutil_slot_table->sound_enabled_4d6 = 1U;
    }
}

void EgUtil_DisableSoundSystem(void) {
    if (g_egutil_slot_table->sound_enabled_4d6 != 0U) {
        EgUtil_SendSoundRpcCmd(1, 0x50);
        g_egutil_slot_table->sound_enabled_4d6 = 0U;
    }
}

s32 EgUtil_FindFreeSoundSlot(void) {
    const EgUtilW13SoundMgr *mgr = g_egutil_slot_table;
    s32 idx;

    for (idx = 0; idx < (s32)EGUTIL_W13_IOP_SLOT_COUNT; idx++) {
        if (mgr->slots[idx].addr_00 == 0U) {
            return idx;
        }
    }
    return -1;
}

s32 EgUtil_QuerySoundTransferStatus(s32 mode) {
    return EgUtil_SendSoundRpcCmd(1, 0x80, mode, 0);
}

s32 EgUtil_StartAuxSoundSlot(s32 aux_slot) {
    const EgUtilW13SoundMgr *mgr;

    if ((u32)aux_slot >= EGUTIL_W13_AUX_SLOT_LIMIT) {
        return -1;
    }

    mgr = g_egutil_slot_table;
    return EgUtil_SendSoundRpcCmd(1, 0x2010, mgr->aux_slots[aux_slot].param_c);
}

s32 EgUtil_SetAuxSoundSlotVolume(s32 aux_slot, s32 volume) {
    const EgUtilW13SoundMgr *mgr = g_egutil_slot_table;
    s32 clamped_vol = (s32)(s16)volume;

    return EgUtil_SendSoundRpcCmd(1, 0x1060, mgr->aux_slots[aux_slot].param_c, clamped_vol);
}

s32 EgUtil_StartSoundStreamEx(s32 handle, s32 param_a, s32 param_b) {
    return (EgUtil_SendSoundRpcCmd(1, 0x30C0, handle, param_a, param_b) == 0) ? handle : -1;
}
