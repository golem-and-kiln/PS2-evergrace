#include "eg_port_hooks.h"
#include "eg_menu_mouse.h"
#include "ps2_recompiled_functions.h"
#include "ps2_recomp_pc_hooks.h"
#include "ps2_runtime_macros.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>

extern "C" {
#include "eg_quicksave.h"
#include "port/controls.h"
#include "port/host.h"
#include "port/platform.h"
#include "port/savestate.h"
#include "port/settings.h"
void Widescreen_Mark(int what);
}

namespace
{
    constexpr uint32_t EG_FUNC_SYNC_SWAP_DBUFF = 0x00103560u;
    constexpr uint32_t EG_FUNC_UPDATE_CAMERA_AND_SKY = 0x0012A598u;
    constexpr uint32_t EG_FUNC_DRAW_HUD_OVERLAY = 0x00116A80u;
    constexpr uint32_t EG_FUNC_BUILD_HUD_STRIP = 0x0011D3E8u;
    constexpr uint32_t EG_FUNC_UPDATE_COMPASS_HUD = 0x0011D6B0u;
    constexpr uint32_t EG_FUNC_ANIM_DRAW_HUD_PANELS = 0x0019CC10u;
    constexpr uint32_t EG_FUNC_ANIM_DRAW_HUD_BANNER = 0x0019CED0u;
    constexpr uint32_t EG_FUNC_ANIM_DRAW_HUD_GAUGE = 0x0019D5D0u;
    constexpr uint32_t EG_FUNC_BUILD_MOVIE_FRAME_PKT = 0x001B3A68u;

    constexpr uint32_t EG_ADDR_FIELD_CONTROL_STATE = 0x001E51B0u;
    constexpr uint32_t EG_ADDR_FIELD_PLAYER_ACTOR = 0x001F7BC0u;
    constexpr uint32_t EG_ADDR_FIELD_ENV_CAM_POS = 0x001E58D0u;
    constexpr uint32_t EG_ADDR_FIELD_ENV_CAM_ROT = 0x001E58E0u;
    constexpr uint32_t EG_ADDR_FIELD_STAGE_WORK_A = 0x001E5910u;
    constexpr uint32_t EG_ADDR_FIELD_STAGE_WORK_B = 0x001E59C0u;
    constexpr uint32_t EG_ADDR_OVERLAY_LOCKED = 0x0032B410u;
    constexpr uint32_t EG_ADDR_CULL_DRAW_DISTANCE = 0x0032B48Cu;

    std::atomic<uint32_t> g_eg_frame_counter{0};
    float g_cull_base_dist = 0.0f;
    float g_cull_last_written = -1.0f;
    float g_mouse_yaw_pending = 0.0f;
    float g_mouse_pitch_offset = 0.0f;
    float g_stick_yaw_pending = 0.0f;
    float g_stick_pitch_pending = 0.0f;
    float g_cam_zoom_offset = 0.0f;
    bool g_cam_recenter_requested = false;
    bool g_movie_skip_active = false;
    uint16_t g_movie_skip_prev_held = 0u;
    bool g_movie_skip_triggered = false;

    float wrapRadians(float a) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        constexpr float kTwoPi = 6.28318530717958647692f;
        while (a > kPi)
            a -= kTwoPi;
        while (a < -kPi)
            a += kTwoPi;
        return a;
    }

    float readGuestF32(const uint8_t *rdram, uint32_t addr) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 4u > PS2_RAM_SIZE)
            return 0.0f;
        uint32_t bits = 0;
        std::memcpy(&bits, rdram + off, sizeof(bits));
        float f = 0.0f;
        std::memcpy(&f, &bits, sizeof(f));
        return f;
    }

    uint32_t readGuestU32Bits(const uint8_t *rdram, uint32_t addr) noexcept
    {
        return er_bridge::guestReadU32(rdram, addr);
    }

    void writeGuestF32(uint8_t *rdram, uint32_t addr, float val) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 4u > PS2_RAM_SIZE)
            return;
        uint32_t bits = 0;
        std::memcpy(&bits, &val, sizeof(bits));
        std::memcpy(rdram + off, &bits, sizeof(bits));
    }

    uint8_t readGuestU8(const uint8_t *rdram, uint32_t addr) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off >= PS2_RAM_SIZE)
            return 0u;
        return rdram[off];
    }

    struct GifPacketArg
    {
        int path;
        const uint64_t *qwords;
        size_t bytes;
    };

    void dmacGifSendCb(void *arg)
    {
        const auto *p = static_cast<const GifPacketArg *>(arg);
        port_gs_gif(p->path, p->qwords, p->bytes);
    }

    void sendGifMarker(int path, uint64_t reg, uint64_t value)
    {
        alignas(16) uint64_t pkt[4] = {
            1ull | (1ull << 15) | (1ull << 60),
            0xEull,
            value,
            reg,
        };
        GifPacketArg arg{path, pkt, sizeof(pkt)};
        port_dmac_call(dmacGifSendCb, &arg);
    }

    void updateCullDrawDistance(uint8_t *rdram)
    {
        const float factor = port_draw_distance();
        const float current = readGuestF32(rdram, EG_ADDR_CULL_DRAW_DISTANCE);
        if (!std::isfinite(current) || current <= 1.0f)
            return;

        if (g_cull_base_dist <= 0.0f || std::fabs(current - g_cull_last_written) > 1e-2f)
            g_cull_base_dist = current;

        if (factor != 1.0f)
        {
            const float scaled = std::min(g_cull_base_dist * factor, 1.0e7f);
            if (std::fabs(current - scaled) > 1e-2f)
            {
                writeGuestF32(rdram, EG_ADDR_CULL_DRAW_DISTANCE, scaled);
                g_cull_last_written = scaled;
            }
        }
        else if (std::fabs(current - g_cull_base_dist) > 1e-2f && g_cull_last_written > 0.0f)
        {
            writeGuestF32(rdram, EG_ADDR_CULL_DRAW_DISTANCE, g_cull_base_dist);
            g_cull_last_written = g_cull_base_dist;
        }
    }

    void guestEgSyncAndSwapOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        g_eg_frame_counter.fetch_add(1u, std::memory_order_relaxed);
        const int inGameplay = eg_port_hooks::isInGameplay(rdram) ? 1 : 0;

        eg_quicksave_poll(inGameplay);
        ps2_port_hooks::refreshViewScreenMatricesIfChanged(rdram);
        updateCullDrawDistance(rdram);

        if (inGameplay)
            port_controls_keep_gameplay();

        float yawDelta = 0.0f;
        float pitchDelta = 0.0f;
        if (inGameplay)
        {
            const int wheel = port_controls_take_gameplay_wheel();
            if (wheel != 0)
            {
                g_cam_zoom_offset = std::clamp(g_cam_zoom_offset - static_cast<float>(wheel) * 0.08f, -0.45f, 0.75f);
            }
            if (port_controls_take_camera_recenter() != 0)
            {
                g_cam_recenter_requested = true;
            }
            if (port_controls_is_modern() && port_settings.camera_mode >= 1)
            {
                g_mouse_yaw_pending = wrapRadians(g_mouse_yaw_pending + g_stick_yaw_pending);
                g_mouse_pitch_offset = std::clamp(g_mouse_pitch_offset + g_stick_pitch_pending, -0.75f, 0.75f);
            }
            g_stick_yaw_pending = 0.0f;
            g_stick_pitch_pending = 0.0f;

            if (port_mouse_look(1, &yawDelta, &pitchDelta))
            {
                g_mouse_yaw_pending = wrapRadians(g_mouse_yaw_pending + yawDelta);
                g_mouse_pitch_offset = std::clamp(g_mouse_pitch_offset + pitchDelta, -0.75f, 0.75f);
            }
        }
        else
        {
            (void)port_mouse_look(0, &yawDelta, &pitchDelta);
            (void)port_controls_take_gameplay_wheel();
            (void)port_controls_take_camera_recenter();
            g_mouse_yaw_pending = 0.0f;
            g_mouse_pitch_offset = 0.0f;
            g_stick_yaw_pending = 0.0f;
            g_stick_pitch_pending = 0.0f;
            g_cam_recenter_requested = false;
        }

        eg_menu_mouse::onFrameEnd(rdram);
        sub_00103560_0x103560(rdram, ctx, runtime);
    }

    void guestEgUpdateCameraOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t savedRet = getRegU32(ctx, 31);
        const int32_t resetMode = getRegS32(ctx, 4);
        const bool inPlay = (resetMode == 0) && eg_port_hooks::isInGameplay(rdram);

        if (!inPlay)
        {
            g_mouse_yaw_pending = 0.0f;
            g_mouse_pitch_offset = 0.0f;
            g_cam_recenter_requested = false;
            if (resetMode != 0)
                g_cam_zoom_offset = 0.0f;
            sub_0012A598_0x12a598(rdram, ctx, runtime);
            return;
        }

        if (g_cam_recenter_requested)
        {
            g_cam_recenter_requested = false;
            g_mouse_yaw_pending = 0.0f;
            g_mouse_pitch_offset = 0.0f;
            g_cam_zoom_offset = 0.0f;
            const float playerYaw = readGuestF32(rdram, EG_ADDR_FIELD_PLAYER_ACTOR + 0x24u);
            if (std::isfinite(playerYaw))
            {
                const float snapped = wrapRadians(playerYaw);
                writeGuestF32(rdram, EG_ADDR_FIELD_ENV_CAM_ROT + 4u, snapped);
                writeGuestF32(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x24u, snapped);
            }
        }

        const float yawDelta = g_mouse_yaw_pending;
        g_mouse_yaw_pending = 0.0f;
        if (std::fabs(yawDelta) > 1e-6f)
        {
            const float curCamYaw = readGuestF32(rdram, EG_ADDR_FIELD_ENV_CAM_ROT + 4u);
            const float curWorkYaw = readGuestF32(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x24u);
            if (std::isfinite(curCamYaw))
                writeGuestF32(rdram, EG_ADDR_FIELD_ENV_CAM_ROT + 4u, wrapRadians(curCamYaw + yawDelta));
            if (std::isfinite(curWorkYaw))
                writeGuestF32(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x24u, wrapRadians(curWorkYaw + yawDelta));

            // When not hard-locked to a target, rotate player heading in lockstep so follow-cam smoothing does not pull yaw back.
            if (readGuestU8(rdram, EG_ADDR_FIELD_CONTROL_STATE + 0xE0u) == 0u)
            {
                const float playerYaw = readGuestF32(rdram, EG_ADDR_FIELD_PLAYER_ACTOR + 0x24u);
                if (std::isfinite(playerYaw))
                    writeGuestF32(rdram, EG_ADDR_FIELD_PLAYER_ACTOR + 0x24u, wrapRadians(playerYaw + yawDelta));
            }
        }

        sub_0012A598_0x12a598(rdram, ctx, runtime);
        if (ctx->pc != savedRet)
            return;

        if (std::fabs(g_mouse_pitch_offset) > 1e-5f || std::fabs(g_cam_zoom_offset) > 1e-5f)
        {
            const float basePitch = readGuestF32(rdram, EG_ADDR_FIELD_ENV_CAM_ROT + 0u);
            const float yaw = readGuestF32(rdram, EG_ADDR_FIELD_ENV_CAM_ROT + 4u);
            const float dist = readGuestF32(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x58u);
            if (std::isfinite(basePitch) && std::isfinite(yaw) && std::isfinite(dist))
            {
                const float pitch = std::clamp(basePitch + g_mouse_pitch_offset, -1.1f, 1.1f);
                const float effectiveDist = std::max(1.0f, dist * (1.0f + g_cam_zoom_offset));
                writeGuestF32(rdram, EG_ADDR_FIELD_ENV_CAM_ROT + 0u, pitch);
                writeGuestF32(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x20u, pitch);

                const float baseX = readGuestF32(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x00u);
                const float baseY = readGuestF32(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x04u);
                const float baseZ = readGuestF32(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x08u);
                const float offX = readGuestF32(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x30u);
                const float offY = readGuestF32(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x34u);
                const float offZ = readGuestF32(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x38u);
                const float horiz = effectiveDist * std::cos(pitch);
                const float sy = std::sin(yaw);
                const float cy = std::cos(yaw);
                const float sp = std::sin(pitch);

                const float camX = (baseX - horiz * sy) + offX * cy + offZ * sy;
                const float camY = (baseY + effectiveDist * sp) + offY;
                const float camZ = (baseZ - horiz * cy) - offX * sy + offZ * cy;
                writeGuestF32(rdram, EG_ADDR_FIELD_ENV_CAM_POS + 0u, camX);
                writeGuestF32(rdram, EG_ADDR_FIELD_ENV_CAM_POS + 4u, camY);
                writeGuestF32(rdram, EG_ADDR_FIELD_ENV_CAM_POS + 8u, camZ);

                sub_0012B930_0x12b930(rdram, ctx, runtime);
                SET_GPR_U32(ctx, 31, savedRet);
                ctx->pc = savedRet;
            }
        }
    }

    template <PS2Runtime::RecompiledFunction OrigFn, int MarkMode>
    void guestEgWidescreenWrap(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t retAddr = getRegU32(ctx, 31);
        Widescreen_Mark(MarkMode);
        OrigFn(rdram, ctx, runtime);
        if (ctx->pc == retAddr)
            Widescreen_Mark(PORT_WIDESCREEN_3D);
    }

    // Clamp the bottom-right sprite UV written by EgUtil_BuildMovieFramePacket so bilinear PC upscaling
    // does not bleed into uninitialized texels at column tex_w / row tex_h inside the 1024x1024 GS page.
    void guestEgBuildMovieFramePacketOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t retAddr = getRegU32(ctx, 31);
        const uint32_t dispAddr = getRegU32(ctx, 4);
        const int32_t texW = static_cast<int32_t>(readGuestU32Bits(rdram, dispAddr + 0x40u));
        const int32_t texH = static_cast<int32_t>(readGuestU32Bits(rdram, dispAddr + 0x44u));

        sub_001B3A68_0x1b3a68(rdram, ctx, runtime);
        if (ctx->pc != retAddr || texW <= 1 || texH <= 1)
            return;

        const uint32_t pktEnd = getRegU32(ctx, 2) & PS2_RAM_MASK;
        if (pktEnd < 8u * 16u || pktEnd > PS2_RAM_SIZE)
            return;

        const uint32_t maxU = static_cast<uint32_t>((texW << 4) - 8);
        const uint32_t maxV = static_cast<uint32_t>((texH << 4) - 8);
        const uint32_t rawLimitU = static_cast<uint32_t>(texW << 4);
        const uint32_t rawLimitV = static_cast<uint32_t>(texH << 4);

        // Scan backward from pkt_end for the final GS_REG_UV (0x03) A+D qword in GsPacket_AddTexturedSprite.
        for (uint32_t q = 1u; q <= 8u; ++q)
        {
            const uint32_t off = pktEnd - q * 16u;
            uint64_t val = 0;
            uint64_t reg = 0;
            std::memcpy(&val, rdram + off, 8);
            std::memcpy(&reg, rdram + off + 8u, 8);
            if (reg == 0x03ull)
            {
                uint32_t u = static_cast<uint32_t>(val & 0xFFFFu);
                uint32_t v = static_cast<uint32_t>((val >> 16) & 0xFFFFu);
                if (u >= rawLimitU || v >= rawLimitV)
                {
                    if (u >= rawLimitU)
                        u = maxU;
                    if (v >= rawLimitV)
                        v = maxV;
                    val = (val & ~0xFFFFFFFFull) | static_cast<uint64_t>(u) | (static_cast<uint64_t>(v) << 16);
                    std::memcpy(rdram + off, &val, 8);
                }
                break;
            }
        }
    }

    // Jump-table case [3] in sub_0011E170 (table 0x00323550) targets 0x0011E40C mid-function inside sub_0011E400.
    void guestJump0011E40COverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(0x003195B0u));
        SET_GPR_S32(ctx, 3, static_cast<int32_t>(getRegU32(ctx, 22) << 2));
        ctx->pc = 0x0011E418u;
        sub_0011E400_0x11e400(rdram, ctx, runtime);
    }

    // Jump-table cases [1]=0x00106094 and [2]=0x001060A4 in sub_00105BB8 (table 0x00323270).
    void guestJump00106094Override(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        SET_GPR_ZE32(ctx, 5, static_cast<uint8_t>(READ8(ADD32(GPR_U32(ctx, 16), 318))));
        SET_GPR_U64(ctx, 4, GPR_U64(ctx, 16));
        SET_GPR_U64(ctx, 6, 0u);
        ctx->pc = 0x001060C0u;
        sub_00106048_0x106048(rdram, ctx, runtime);
    }

    // Jump-table case [5]=0x00105FFC in sub_00105BB8 (table 0x00323270).
    void guestJump00105FFCOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        SET_GPR_S32(ctx, 2, static_cast<int32_t>(READ32(ADD32(GPR_U32(ctx, 16), 272))));
        SET_GPR_U64(ctx, 4, GPR_U64(ctx, 16));
        if (GPR_U64(ctx, 19) == GPR_U64(ctx, 2))
        {
            SET_GPR_U64(ctx, 5, 0u);
            SET_GPR_U64(ctx, 6, 0u);
            ctx->pc = 0x001060C0u;
            sub_00106048_0x106048(rdram, ctx, runtime);
            return;
        }
        SET_GPR_S32(ctx, 4, static_cast<int32_t>(READ32(ADD32(GPR_U32(ctx, 2), 48))));
        SET_GPR_S32(ctx, 5, 7744);
        if (GPR_U64(ctx, 4) != 0u)
        {
            SET_GPR_S32(ctx, 2, static_cast<int32_t>(READ32(ADD32(GPR_U32(ctx, 2), 36))));
            SET_GPR_U64(ctx, 6, 0u);
            SET_GPR_U64(ctx, 7, 0u);
            SET_GPR_ZE32(ctx, 8, static_cast<uint8_t>(READ8(ADD32(GPR_U32(ctx, 2), 0))));
            SET_GPR_S32(ctx, 9, 32);
            SET_GPR_U64(ctx, 10, 0u);
            SET_GPR_U32(ctx, 31, 0x106034u);
            SET_GPR_S32(ctx, 8, static_cast<int32_t>(SLL32(GPR_U32(ctx, 8), 6)));
            if (!runtime->dispatchGuestBranch(rdram, ctx, 0x102E88u, 0x10602Cu, 0x106034u,
                                              PS2Runtime::GuestBranchKind::DirectCall, "JAL"))
                return;
            SET_GPR_S32(ctx, 19, static_cast<int32_t>(READ32(ADD32(GPR_U32(ctx, 16), 272))));
        }
        SET_GPR_U64(ctx, 4, GPR_U64(ctx, 16));
        SET_GPR_U64(ctx, 5, 0u);
        SET_GPR_U64(ctx, 6, 0u);
        ctx->pc = 0x001060C0u;
        sub_00106048_0x106048(rdram, ctx, runtime);
    }

    // Standalone VU0 transform helper at 0x00110228 embedded inside sub_0010FF88 (called via JALR at 0x00106B98).
    void guestFunc00110228Override(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        SET_GPR_S32(ctx, 3, static_cast<int32_t>(0x001E04D0u));
        SET_GPR_U64(ctx, 9, GPR_U64(ctx, 4));
        SET_GPR_U64(ctx, 8, GPR_U64(ctx, 5));
        ctx->vu0_vf[12] = _mm_castsi128_ps(READ128(0x001E04D0u));
        SET_GPR_U64(ctx, 2, (GPR_S64(ctx, 7) < 3) ? 1u : 0u);
        SET_GPR_S32(ctx, 10, static_cast<int32_t>(30u << 16));
        if (GPR_U64(ctx, 2) == 0u)
        {
            ctx->pc = 0x00110248u;
            sub_0010FF88_0x10ff88(rdram, ctx, runtime);
            return;
        }
        if (GPR_S32(ctx, 7) <= 0)
        {
            ctx->pc = GPR_U32(ctx, 31);
            return;
        }
        ctx->pc = 0x00110500u;
        sub_0010FF88_0x10ff88(rdram, ctx, runtime);
    }
} // namespace

extern "C" void Widescreen_Mark(int what)
{
    if (!port_widescreen())
        return;
    sendGifMarker(2, PORT_GS_REG_WIDESCREEN, static_cast<uint64_t>(static_cast<uint32_t>(what)));
}

extern "C" uint32_t eg_game_frame_counter(void)
{
    return g_eg_frame_counter.load(std::memory_order_relaxed);
}

extern "C" int eg_is_in_gameplay_c(void)
{
    return eg_port_hooks::isInGameplay(ee_ram) ? 1 : 0;
}

namespace eg_port_hooks
{
    void installHooks(void (*installer)(uint32_t addr, PS2Runtime::RecompiledFunction fn))
    {
        if (!installer)
            return;
        installer(EG_FUNC_SYNC_SWAP_DBUFF, guestEgSyncAndSwapOverride);
        installer(EG_FUNC_UPDATE_CAMERA_AND_SKY, guestEgUpdateCameraOverride);
        installer(EG_FUNC_DRAW_HUD_OVERLAY, guestEgWidescreenWrap<sub_00116A80_0x116a80, PORT_WIDESCREEN_HUD_LEFT>);
        installer(EG_FUNC_BUILD_HUD_STRIP, guestEgWidescreenWrap<sub_0011D3E8_0x11d3e8, PORT_WIDESCREEN_HUD_LEFT>);
        installer(EG_FUNC_UPDATE_COMPASS_HUD, guestEgWidescreenWrap<sub_0011D6B0_0x11d6b0, PORT_WIDESCREEN_HUD_LEFT>);
        installer(EG_FUNC_ANIM_DRAW_HUD_PANELS, guestEgWidescreenWrap<sub_0019CC10_0x19cc10, PORT_WIDESCREEN_2D>);
        installer(EG_FUNC_ANIM_DRAW_HUD_BANNER, guestEgWidescreenWrap<sub_0019CED0_0x19ced0, PORT_WIDESCREEN_2D>);
        installer(EG_FUNC_ANIM_DRAW_HUD_GAUGE, guestEgWidescreenWrap<sub_0019D5D0_0x19d5d0, PORT_WIDESCREEN_2D>);
        installer(EG_FUNC_BUILD_MOVIE_FRAME_PKT, guestEgBuildMovieFramePacketOverride);
        installer(0x0011E40Cu, guestJump0011E40COverride);
        installer(0x00106094u, guestJump00106094Override);
        installer(0x001060A4u, guestJump00106094Override);
        installer(0x00105FFCu, guestJump00105FFCOverride);
        installer(0x00110228u, guestFunc00110228Override);
        eg_menu_mouse::installHooks(installer);
    }

    bool isInGameplay(const uint8_t *rdram)
    {
        if (!rdram || port_mpeg_state_busy() != nullptr)
            return false;
        const uint32_t rigPtr = er_bridge::guestReadU32(rdram, EG_ADDR_FIELD_PLAYER_ACTOR + 0x110u);
        if (rigPtr == 0u)
            return false;
        const uint8_t warpFlag = readGuestU8(rdram, EG_ADDR_FIELD_CONTROL_STATE + 0x210u);
        const uint8_t camRigActive = readGuestU8(rdram, EG_ADDR_FIELD_STAGE_WORK_B + 0x01u);
        const uint8_t talkCamActive = readGuestU8(rdram, EG_ADDR_FIELD_STAGE_WORK_A + 0x64u);
        const uint32_t overlayLocked = readGuestU32Bits(rdram, EG_ADDR_OVERLAY_LOCKED);
        return warpFlag == 0u && camRigActive == 0u && talkCamActive == 0u && overlayLocked == 0u;
    }

    void applyModernPadHooks(uint8_t *rdram, uint8_t *padBuf)
    {
        if (port_mpeg_state_busy() != nullptr)
        {
            if (padBuf && padBuf[0] == 0u && port_options.input == nullptr && port_options.record_input == nullptr)
            {
                const uint16_t rawLow = static_cast<uint16_t>(padBuf[2]) | (static_cast<uint16_t>(padBuf[3]) << 8);
                const uint16_t held = (~rawLow) & 0xFFFFu;
                constexpr uint16_t kMovieSkipMask = 0xF009u;
                if (!g_movie_skip_active)
                {
                    g_movie_skip_active = true;
                    g_movie_skip_prev_held = held;
                    g_movie_skip_triggered = false;
                }
                else
                {
                    if ((held & kMovieSkipMask & ~g_movie_skip_prev_held) != 0u)
                        g_movie_skip_triggered = true;
                    g_movie_skip_prev_held = held;
                    if (g_movie_skip_triggered)
                        padBuf[2] &= ~0x08u; // Force Start pressed so EgUtil_RunMovieLoop aborts cleanly
                }
            }
            return;
        }
        g_movie_skip_active = false;
        g_movie_skip_prev_held = 0u;
        g_movie_skip_triggered = false;

        if (!padBuf || padBuf[0] != 0u || !isInGameplay(rdram))
            return;

        // Modern 2-axis right analog stick camera (Yaw + Pitch) when in Modern controller mode
        if (port_controls_is_modern() && port_settings.camera_mode >= 1)
        {
            const float rx = (static_cast<float>(padBuf[4]) - 128.0f) / 127.0f;
            const float ry = (static_cast<float>(padBuf[5]) - 128.0f) / 127.0f;
            const float mag = std::sqrt(rx * rx + ry * ry);
            const float dz = std::clamp(port_settings.deadzone, 0.05f, 0.40f);
            if (mag > dz)
            {
                const float norm = std::clamp((mag - dz) / (1.0f - dz), 0.0f, 1.0f);
                const float curved = std::pow(norm, 1.35f);
                const float ux = rx / mag;
                const float uy = ry / mag;
                const float scale = 0.055f * std::clamp(static_cast<float>(port_controls_mouse_sensitivity()), 0.25f, 4.0f);
                const float xSign = port_controls_invert_x() ? -1.0f : 1.0f;
                g_stick_yaw_pending = wrapRadians(g_stick_yaw_pending + ux * xSign * curved * scale);
                const float ySign = port_controls_mouse_invert() ? 1.0f : -1.0f;
                g_stick_pitch_pending = std::clamp(g_stick_pitch_pending + uy * ySign * curved * scale, -0.75f, 0.75f);
            }
            padBuf[4] = 0x80u;
            padBuf[5] = 0x80u;
        }

        // PS2 libpad bytes[2..3] are active-low button bits; convert to active-high for helpers.
        const uint16_t rawLow = static_cast<uint16_t>(padBuf[2]) | (static_cast<uint16_t>(padBuf[3]) << 8);
        unsigned int held = (~static_cast<unsigned int>(rawLow)) & 0xFFFFu;

        // Separate run modifier (remaps Circle/Cross dash if Separate Run mod is enabled); bypassed in Classic
        if (!port_controls_is_classic())
        {
            held = port_controls_run_held(held, 0x4000u);
            if (port_controls_take_dodge())
                held |= 0x2000u; // Circle evade
            if (port_controls_guard_held())
                held |= 0x0400u; // L1 guard
        }

        const uint16_t outLow = static_cast<uint16_t>(~held);
        padBuf[2] = static_cast<uint8_t>(outLow & 0xFFu);
        padBuf[3] = static_cast<uint8_t>((outLow >> 8) & 0xFFu);
    }
} // namespace eg_port_hooks
