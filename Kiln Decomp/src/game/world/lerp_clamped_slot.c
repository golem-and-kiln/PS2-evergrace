#include "world/lerp_clamped_slot.h"

static s32 egworld_w14_compute_lerp_step(s32 target, s32 cur, s32 ratio, s32 min_step) {
    s32 step = ((target - cur) * ratio) / 100;

    if (step < 0) {
        step = -step;
    }
    if (step < min_step) {
        step = min_step;
    }
    return step;
}

static s32 egworld_w14_compute_clamped_lerp_step(
    s32 target,
    s32 cur,
    s32 ratio,
    s32 min_step,
    s32 max_step) {
    s32 step = egworld_w14_compute_lerp_step(target, cur, ratio, min_step);

    if (max_step < step) {
        step = max_step;
    }
    return step;
}

s32 EgWorld_FadeOutSoundHandleSlot(s32 slot_idx, s32 volume) {
    s32 handle = g_egscript_gs_packet_table[slot_idx];

    if (handle == 0x64) {
        return 0;
    }

    EgWorld_SetSoundBankAuxParam(handle, 0);
    EgWorld_SetMainSoundBanksVolume(volume);
    return 1;
}

s32 EgWorld_StepStageAudioSync(void) {
    s32 target_vol = ((s32)g_egequip_env_state.bgm_vol_scale_103 * (s32)g_egcore_party_status.bgm_vol_scale) / 255;
    s32 step;

    if (g_egworld_w6_sound_aux_flag != -1 && g_egworld_w6_bgm_active_flag != 0) {
        if (EgWorld_TriggerDefaultUiSfx() == 1) {
            target_vol = (target_vol * 8) / 10;
        }
    }

    if (g_egworld_w6_active_bgm_id != target_vol) {
        EgWorld_StartStageBgm(target_vol);
    }

    step = g_egworld_w6_sound_slot_backup;
    if (step == -1) {
        s32 aux_flag = g_egworld_w6_sound_aux_flag;

        if (aux_flag == g_egworld_w6_sound_mode_flag) {
            return 0;
        }
        if (aux_flag == -1) {
            g_egworld_w6_sound_slot_backup = 5;
            return 1;
        }
        EgWorld_StartStageBgm(0);
        EgWorld_RestoreBanksAndStopSoundHandle(&g_egscript_gs_packet_table[0]);
        g_egworld_w6_sound_slot_backup = 0;
        return 1;
    }

    if (step < 5) {
        g_egworld_w6_sound_slot_backup = step + 1;
        return 1;
    }

    if (step < 10) {
        if (g_egworld_w6_pending_voice_id >= 0) {
            EgWorld_FreeSoundStreamSlot(g_egworld_w6_pending_voice_id);
            g_egworld_w6_pending_voice_id = -1;
        }
        g_egworld_w6_sound_slot_backup = step + 1;
        return 1;
    }

    if (step == 10) {
        const u8 *bank_seq = (g_egworld_w6_sound_mode_flag == 0)
            ? g_egstage_w9_sound_bank_a
            : g_egstage_w9_sound_bank_b;

        FlushCache(0);
        EgWorld_ReloadSoundHandleBank(&g_egscript_gs_packet_table[0], bank_seq, 0x000BB810);
        g_egworld_w6_sound_slot_backup = step + 1;
        return 1;
    }

    if (step == 11) {
        if (EgWorld_PollAndReleaseActiveVoice(0) != 0) {
            g_egworld_w6_sound_slot_backup = step + 1;
        }
        return 1;
    }

    if (step == 12) {
        s32 voice_id = (s32)((g_egequip_env_state.flags_100 >> 1) & 0x7FU);
        s32 bank_id = (s32)((u32)g_egequip_env_state.voice_bank_101 << 8);

        EgWorld_PlayEnvVoice(voice_id, bank_id);
        g_egworld_w6_sound_slot_backup = step + 1;
        return 1;
    }

    if (step < 17) {
        g_egworld_w6_sound_slot_backup = step + 1;
        return 1;
    }

    if (step == 17) {
        s32 bgm_vol = ((s32)g_egequip_env_state.bgm_vol_scale_103 * (s32)g_egcore_party_status.bgm_vol_scale) / 255;

        EgWorld_SetSoundBankAuxParam(g_egscript_gs_packet_table[0], 0);
        EgWorld_StartStageBgm(bgm_vol);
        g_egworld_w6_sound_slot_backup = g_egworld_w6_sound_slot_backup + 1;
        return 1;
    }

    if (step < 23) {
        g_egworld_w6_sound_slot_backup = step + 1;
        return 1;
    }

    g_egworld_w6_sound_slot_backup = -1;
    g_egworld_w6_sound_aux_flag = g_egworld_w6_sound_mode_flag;
    return 2;
}

void EgWorld_PlayEnvVoice(s32 voice_id, s32 bank_id) {
    s32 bank_s16;

    if (g_egworld_w6_pending_voice_id >= 0) {
        EgWorld_StopPendingVoice();
    }

    bank_s16 = (s32)(s16)bank_id;
    g_egworld_w6_pending_voice_id = EgWorld_AllocSoundStreamSlot(voice_id, 0x2000, 0x2000, 1, 1, bank_s16, bank_s16);
    EgWorld_SendSoundStreamSlot(g_egworld_w6_pending_voice_id);
}

void EgWorld_ReleaseChannelSlot(s32 channel) {
    EgWorldW14ChannelSlot *slot;

    if ((u32)channel >= 64U) {
        return;
    }

    EgUtil_ReleaseSoundVoice(channel);
    slot = &g_egworld_channel_slots[channel];
    slot->volume = 100;
    slot->mode = 0;
    slot->bank_ptr = NULL;
    slot->timer = 0;
    slot->flags = 0U;
}

void EgWorld_InitSpuEffects(void) {
    EgUtil_SendSoundRpcCmd(1, 0xD0, 0x800, 0xFCC);
    EgUtil_SendSoundRpcCmd(1, 0xD0, 0x801, 0xFCF);
    EgUtil_SendSoundRpcCmd(1, 0xD0, 0xD81, 0x7FFF);
    EgUtil_SendSoundRpcCmd(1, 0xD0, 0xE81, 0x7FFF);
}

s32 EgWorld_LerpStepS8(s32 target, s8 *current, s32 ratio, s32 min_step) {
    s32 cur = (s32)*current;

    if (cur == target) {
        return -1;
    }

    return Math_StepTowardS8(
        target,
        current,
        egworld_w14_compute_lerp_step(target, cur, ratio, min_step));
}

s32 EgWorld_LerpStepS8Clamped(s32 target, s8 *current, s32 ratio, s32 min_step, s32 max_step) {
    s32 cur = (s32)*current;

    if (cur == target) {
        return -1;
    }

    return Math_StepTowardS8(
        target,
        current,
        egworld_w14_compute_clamped_lerp_step(target, cur, ratio, min_step, max_step));
}

s32 EgWorld_LerpStepU8(s32 target, u8 *current, s32 ratio, s32 min_step) {
    s32 cur = (s32)*current;

    if (cur == target) {
        return -1;
    }

    return eg_w14_step_toward_s8_from_u8(
        target,
        current,
        egworld_w14_compute_lerp_step(target, cur, ratio, min_step));
}

s32 EgWorld_LerpStepU8Clamped(s32 target, u8 *current, s32 ratio, s32 min_step, s32 max_step) {
    s32 cur = (s32)*current;

    if (cur == target) {
        return -1;
    }

    return eg_w14_step_toward_s8_from_u8(
        target,
        current,
        egworld_w14_compute_clamped_lerp_step(target, cur, ratio, min_step, max_step));
}

s32 EgWorld_LerpStepS16(s32 target, s16 *current, s32 ratio, s32 min_step) {
    s32 cur = (s32)*current;

    if (cur == target) {
        return -1;
    }

    return Math_StepTowardS16(
        target,
        current,
        egworld_w14_compute_lerp_step(target, cur, ratio, min_step));
}

s32 EgWorld_LerpStepS16Clamped(s32 target, s16 *current, s32 ratio, s32 min_step, s32 max_step) {
    s32 cur = (s32)*current;

    if (cur == target) {
        return -1;
    }

    return Math_StepTowardS16(
        target,
        current,
        egworld_w14_compute_clamped_lerp_step(target, cur, ratio, min_step, max_step));
}

s32 EgWorld_LerpStepS32(s32 target, s32 *current, s32 ratio, s32 min_step) {
    s32 cur = *current;

    if (cur == target) {
        return -1;
    }

    return Math_StepTowardS32(
        target,
        current,
        egworld_w14_compute_lerp_step(target, cur, ratio, min_step));
}

s32 EgWorld_LerpStepS32Clamped(s32 target, s32 *current, s32 ratio, s32 min_step, s32 max_step) {
    s32 cur = *current;

    if (cur == target) {
        return -1;
    }

    return Math_StepTowardS32(
        target,
        current,
        egworld_w14_compute_clamped_lerp_step(target, cur, ratio, min_step, max_step));
}
