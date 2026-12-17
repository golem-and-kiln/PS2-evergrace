#include "common.h"
#include "script/effect_slots_upload.h"

void EgScript_UpdateCombatEffectSlots(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        EgScriptWindGustSlot *slot =
            (EgScriptWindGustSlot *)(void *)&g_egscript_combat_effect_slots[i];

        if ((((f32)rand() * 60.0f) * 0x1.0p-31f) < 1.0f) {
            slot->active = 1U;
            slot->target_value = 4.0f - (((f32)rand() * 4.0f) * 0x1.0p-30f);
        }

        if (slot->active == 1U) {
            f32 target = slot->target_value;
            s32 use_accel;

            if (target > 0.0f) {
                use_accel = (target * g_egscript_wind_pos_scale) > g_egscript_wind_pos_threshold;
            } else {
                use_accel = ((-target) * g_egscript_wind_neg_scale) > g_egscript_wind_neg_threshold;
            }

            if (use_accel != 0) {
                f32 accel_step;

                if (target > 0.0f) {
                    accel_step = target * g_egscript_wind_pos_accel;
                } else {
                    accel_step = (-target) * g_egscript_wind_neg_accel;
                }
                EgWorld_LerpStepFloatTowards(
                    &slot->velocity,
                    accel_step,
                    g_egscript_wind_vel_min,
                    g_egscript_wind_vel_max
                );
            } else {
                EgWorld_LerpStepFloatTowards(
                    &slot->velocity,
                    g_egscript_wind_idle_target,
                    g_egscript_wind_idle_min,
                    g_egscript_wind_idle_max
                );
            }

            if (EgWorld_LerpStepFloatClamped(
                    &slot->intensity,
                    slot->target_value,
                    g_egscript_wind_blend_min,
                    g_egscript_wind_blend_max,
                    slot->velocity
                ) != 0) {
                slot->active = 2U;
            }
        } else if (slot->active == 2U) {
            if (slot->intensity < 0.5f) {
                slot->active = 0U;
                slot->velocity = 0.0f;
            }
            EgWorld_StepFloatTowards(&slot->intensity, 0.0f, g_egscript_wind_decay_step);
        }

        slot->scaled_intensity = slot->intensity * g_egscript_wind_output_scale;
    }
}

void EgScript_UploadSceneVramResources(void) {
    EgScriptVramPacket *packet;
    EgScriptVramTexPacket *tex_packet;
    u32 aligned_size;

    EgUtil_StartCdRead(1, g_egcore_draw_pool_cursor, 0, 0x3B0);
    EgUtil_PollCdStream(1);

    EgWorld_ReloadSoundHandleBank(&g_egscript_gs_packet_table.primary_entry, g_egcore_draw_pool_cursor + 0x40U, 0x5010U);
    EgWorld_PollAndReleaseActiveVoice(1);

    packet = (EgScriptVramPacket *)(u64)g_egcore_draw_pool_cursor;
    EgWorld_ReloadSoundHandleBank(
        &g_egscript_gs_packet_table.secondary_entry,
        g_egcore_draw_pool_cursor + (packet->data_size * 4U) + 0x80U,
        0x1AE7C0U
    );
    EgWorld_PollAndReleaseActiveVoice(1);

    EgUtil_StartCdRead(1, g_egcore_draw_pool_cursor, 0x3B0, 0x670);
    EgUtil_PollCdStream(1);

    packet = (EgScriptVramPacket *)(u64)g_egcore_draw_pool_cursor;
    EgField_AdvancePacketChainA(packet->payload, packet->data_size);

    EgUtil_StartCdRead(1, g_egcore_draw_pool_cursor, 0xA20, 0xB0);
    EgUtil_PollCdStream(1);

    tex_packet = (EgScriptVramTexPacket *)(u64)g_egcore_draw_pool_cursor;
    tex_packet->tex_descriptor = 0x8005680665322740ULL;
    g_egscript_active_tex_packet = g_egcore_draw_pool_cursor;
    aligned_size = tex_packet->data_size & ~3U;
    g_egcore_draw_pool_cursor += aligned_size;

    EgCore_InitDrawSlot(&g_egscript_render_ctx_a, 7, 0, 0);
    EgCore_InitDrawSlot(&g_egscript_render_ctx_b, 7, 0, 0);
    EgCore_InitDrawSlot(&g_egscript_render_ctx_c, 7, 0, 0);

    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[0], 0x2740, 0, 0, 0x400, 0x20, 0);
    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[1], 0x2940, 0, 0, 0x400, 0x20, 0);
    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[2], 0x2B40, 0, 0, 0x400, 0x20, 0);
    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[3], 0x1E40, 0, 0, 0x700, 0x20, 0);
    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[4], 0x2D40, 0, 0, 0x100, 0x20, 0);
    EgBoot_DownloadGsTexture(g_egscript_vram_texture_handles[5], 0x1A40, 0, 0, 0x800, 0x20, 0);
    EgBoot_DownloadGsTexture(g_egscript_vram_extra_texture_handle, 0x2240, 0, 0, 0x200, 0x20, 0);
}
