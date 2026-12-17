#include "world/sound_slot_stream.h"

void EgWorld_NoopStubA(void) {
}

void EgWorld_SetGsTestRgbOnly(void) {
    EgBoot_SetGsTest(0x47, 1, 0, 0, 3, 0, 0, 1, 3);
}

void EgWorld_SetGsTestAlphaEqual(void) {
    EgBoot_SetGsTest(0x47, 1, 4, 0x7F, 0, 0, 0, 1, 3);
}

void EgWorld_ParentTaskNextStep(EgWorldW15ParentTask *task) {
    if (task->ready_flag == 0) {
        return;
    }

    if (task->secondary_child != NULL) {
        task->secondary_child->done_flag = 1U;
    }

    EgWorld_StartFadeOut(task->child);
    task->callback = EgWorld_FinishParentFadeTask;
}

void EgWorld_NoopStubB(void) {
}

void EgWorld_RestoreBanksAndStopSoundHandle(s32 *handle) {
    EgWorld_RestoreSoundBankFadeStates();
    EgWorld_StopAndReleaseSoundHandle(handle);
}

void EgWorld_AdvanceAllActiveChannelFlags(void) {
    u32 channel_index;

    for (channel_index = 0U; channel_index < 0x80U; channel_index++) {
        if (EgWorld_IsChannelFlagSet(channel_index) == 1) {
            EgWorld_AdvanceChannelFlag(channel_index);
        }
    }
}

void EgWorld_ClearEquipAlertCount(void) {
    g_egequip_alert_entry_count = 0;
}

void EgWorld_SetChannelSlotVolume(u32 channel_index, s32 volume) {
    s32 resolved_volume;

    if (channel_index >= 0x40U) {
        return;
    }

    resolved_volume = (volume == -1) ? 100 : volume;
    g_egworld_channel_slots[channel_index].volume = (s8)resolved_volume;
    EgUtil_SendVoiceCmd(0, (s32)channel_index, resolved_volume);
}

void EgWorld_SetChannelSlotPitch(u32 channel_index, s32 pitch) {
    if (channel_index >= 0x40U) {
        return;
    }

    g_egworld_channel_slots[channel_index].base_pitch = (u16)pitch;
    EgUtil_SendVoiceCmd(2, (s32)channel_index, pitch);
}

s32 EgWorld_SendSdStreamCmd(s32 param_a, s32 param_b) {
    return EgUtil_SendSoundRpcCmd(
        1,
        0x3070,
        1,
        (s32)((u32)param_a & 0xFFFFU),
        (s32)((u32)param_b & 0xFFFFU));
}

void EgWorld_SetSoundBankAuxParam(s32 bank_index, s32 param) {
    EgWorldW15SoundBank *bank;

    if ((u32)bank_index >= 0x11U) {
        return;
    }

    bank = &g_egworld_sound_banks[(u32)bank_index];
    EgUtil_SetAuxSoundSlotParam((s32)bank->bank_id_b, param);
    bank->fade_state_0c = 1;
}

s32 EgWorld_AllocSoundStreamSlot(
    s32 channel_flags,
    s32 vol_left,
    s32 vol_right,
    s32 rate_mode,
    s32 loop_mode,
    s32 bank_left,
    s32 bank_right) {
    return EgUtil_AllocSoundStreamSlot(
        channel_flags,
        (s16)vol_left,
        (s16)vol_right,
        (s16)rate_mode,
        (s16)loop_mode,
        (s16)bank_left,
        (s16)bank_right);
}

s32 EgWorld_FreeSoundStreamSlot(s32 stream_idx) {
    return EgUtil_FreeSoundStreamSlot(stream_idx);
}

void EgWorld_SendSoundStreamSlot(s32 stream_idx) {
    EgUtil_SendSoundStreamSlot(stream_idx);
}

void EgWorld_ResumeSoundSlots(void) {
    EgUtil_ResumeSoundSlots();
}

void EgWorld_PauseSoundSlots(void) {
    EgUtil_PauseSoundSlots();
}

void EgWorld_ApplyAutoLoadChunks(const u8 *save_buffer) {
    const EgWorldSaveBuffer *save = (const EgWorldSaveBuffer *)(const void *)save_buffer;

    Memory_CopyWords((u32 *)g_egworld_save_chunk_a_target, save->chunk_a, 0x400U);
    Memory_CopyWords(g_egworld_w15_script_flag_block, save->script_flags, 0x8U);
}
