#include "eg_menu_mouse.h"

#include "ps2_recompiled_functions.h"
#include "ps2_runtime_macros.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

extern "C" {
#include "port/controls.h"
#include "port/platform.h"
}

namespace
{
    // RDRAM fixed guest addresses
    constexpr uint32_t EG_PAD_SLOTS = 0x0031A300u;
    constexpr uint32_t EG_PAD_UP = EG_PAD_SLOTS + 0x00u;
    constexpr uint32_t EG_PAD_DOWN = EG_PAD_SLOTS + 0x01u;
    constexpr uint32_t EG_PAD_LEFT = EG_PAD_SLOTS + 0x02u;
    constexpr uint32_t EG_PAD_RIGHT = EG_PAD_SLOTS + 0x03u;
    constexpr uint32_t EG_PAD_TRIANGLE = EG_PAD_SLOTS + 0x04u;
    constexpr uint32_t EG_PAD_CROSS = EG_PAD_SLOTS + 0x05u;
    constexpr uint32_t EG_PAD_SQUARE = EG_PAD_SLOTS + 0x06u;
    constexpr uint32_t EG_PAD_CIRCLE = EG_PAD_SLOTS + 0x07u;
    constexpr uint32_t EG_PAD_START = EG_PAD_SLOTS + 0x0Eu;
    constexpr uint32_t EG_PAD_SELECT = EG_PAD_SLOTS + 0x0Fu;
    constexpr uint32_t EG_PAD_SQUARE_PRESSURE = EG_PAD_SLOTS + 0x37u;
    constexpr uint32_t EG_PAD_MODE = EG_PAD_SLOTS + 0x40u;

    constexpr uint32_t EG_PARTY_STATUS = 0x001F70F8u;
    constexpr uint32_t EG_HUD_OVERLAY = 0x001E2E10u;
    constexpr uint32_t EG_ANIM_INPUT_LATCH_PTR = 0x0032BE74u;
    constexpr uint32_t EG_REWARD_TABLE = 0x0032B518u;
    constexpr uint32_t EG_STREAM_MONITOR = 0x00317EE8u;
    constexpr uint32_t EG_STREAM_STATE = EG_STREAM_MONITOR + 0x0Cu;
    constexpr uint32_t EG_STREAM_CHOICE_COUNT = 0x00317F0Cu;
    constexpr uint32_t EG_STREAM_CHOICE_CURSOR = 0x00317F0Du;
    constexpr uint32_t EG_STREAM_FIRST_ROW = 0x00317F0Eu;
    constexpr uint32_t EG_STREAM_BOX_X = 0x0032BC74u;
    constexpr uint32_t EG_STREAM_BOX_Y = 0x0032BC78u;
    constexpr uint32_t EG_STREAM_BOX_COLS = 0x0032BC7Cu;
    constexpr uint32_t EG_SHOP_LIST_TOTAL = 0x01B17E20u;

    bool g_suppress_cross = false;
    bool g_skip_inter_logo_gap = false;
    bool g_pending_title_intro_skip = false;
    bool g_finish_title_intro_skip = false;
    bool g_suppress_mode10_until_release = false;

    uint8_t readU8(const uint8_t *rdram, uint32_t addr) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off >= PS2_RAM_SIZE)
            return 0u;
        return rdram[off];
    }

    int8_t readS8(const uint8_t *rdram, uint32_t addr) noexcept
    {
        return static_cast<int8_t>(readU8(rdram, addr));
    }

    void writeU8(uint8_t *rdram, uint32_t addr, uint8_t val) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off >= PS2_RAM_SIZE)
            return;
        rdram[off] = val;
    }

    int16_t readS16(const uint8_t *rdram, uint32_t addr) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 2u > PS2_RAM_SIZE)
            return 0;
        int16_t v = 0;
        std::memcpy(&v, rdram + off, sizeof(v));
        return v;
    }

    void writeS16(uint8_t *rdram, uint32_t addr, int16_t val) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 2u > PS2_RAM_SIZE)
            return;
        std::memcpy(rdram + off, &val, sizeof(val));
    }

    uint32_t readU32(const uint8_t *rdram, uint32_t addr) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 4u > PS2_RAM_SIZE)
            return 0u;
        uint32_t v = 0u;
        std::memcpy(&v, rdram + off, sizeof(v));
        return v;
    }

    int32_t readS32(const uint8_t *rdram, uint32_t addr) noexcept
    {
        return static_cast<int32_t>(readU32(rdram, addr));
    }

    void writeU32(uint8_t *rdram, uint32_t addr, uint32_t val) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 4u > PS2_RAM_SIZE)
            return;
        std::memcpy(rdram + off, &val, sizeof(val));
    }

    void writeS32(uint8_t *rdram, uint32_t addr, int32_t val) noexcept
    {
        writeU32(rdram, addr, static_cast<uint32_t>(val));
    }

    bool inRect(float mx, float my, float x, float y, float w, float h) noexcept
    {
        return mx >= x && mx < (x + w) && my >= y && my < (y + h);
    }

    void suppressCross(uint8_t *rdram) noexcept
    {
        g_suppress_cross = true;
        writeU8(rdram, EG_PAD_CROSS, 0u);
        port_controls_suppress_menu_cross();
    }

    bool beginMenuHook(uint8_t *rdram, PortMenuMouse &m) noexcept
    {
        std::memset(&m, 0, sizeof(m));
        const int valid = port_controls_menu_mouse_state(&m);
        if (g_suppress_cross)
        {
            if (!valid || (!m.left_down && readU8(rdram, EG_PAD_CROSS) == 0u))
                g_suppress_cross = false;
            else
                writeU8(rdram, EG_PAD_CROSS, 0u);
        }
        return valid != 0;
    }

    int mapSliderRange(float mx, float barX, float barW, int minVal, int maxVal) noexcept
    {
        if (barW <= 0.0f)
            return minVal;
        const float t = std::clamp((mx - barX) / barW, 0.0f, 1.0f);
        return std::clamp(static_cast<int>(std::lround(t * static_cast<float>(maxVal - minVal))) + minVal, minVal, maxVal);
    }

    uint8_t stepSparseItem(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime,
                           uint8_t side, uint8_t group, uint8_t curId, uint8_t dir)
    {
        const R5900Context saved = *ctx;
        SET_GPR_U32(ctx, 4, side);
        SET_GPR_U32(ctx, 5, group);
        SET_GPR_U32(ctx, 6, curId);
        SET_GPR_U32(ctx, 7, dir);
        SET_GPR_U32(ctx, 31, 0x00100000u);
        ctx->pc = 0x0014DDA8u;
        sub_0014DDA8_0x14dda8(rdram, ctx, runtime);
        const uint8_t next = static_cast<uint8_t>(GPR_U32(ctx, 2) & 0xFFu);
        *ctx = saved;
        return next;
    }

    bool stepSparseRange(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime,
                         uint8_t side, uint8_t group, uint8_t startId, int delta, uint8_t &outId)
    {
        if (delta == 0)
        {
            outId = startId;
            return true;
        }
        const uint8_t dir = (delta > 0) ? 1u : 0u;
        const int steps = std::abs(delta);
        uint8_t id = startId;
        for (int i = 0; i < steps; ++i)
        {
            const uint8_t next = stepSparseItem(rdram, ctx, runtime, side, group, id, dir);
            if (dir == 1u)
            {
                if (next <= id)
                    return false;
            }
            else
            {
                if (next >= id)
                    return false;
            }
            id = next;
        }
        outId = id;
        return true;
    }

    bool isTitleSkipPressed(const uint8_t *rdram, const PortMenuMouse &m, bool valid) noexcept
    {
        if (valid && (m.left_pressed || m.right_pressed))
            return true;
        return readU8(rdram, EG_PAD_TRIANGLE) == 1u ||
               readU8(rdram, EG_PAD_CROSS) == 1u ||
               readU8(rdram, EG_PAD_SQUARE) == 1u ||
               readU8(rdram, EG_PAD_CIRCLE) == 1u ||
               readU8(rdram, EG_PAD_START) == 1u ||
               readU8(rdram, EG_PAD_SELECT) == 1u;
    }

    bool isAnyTitleActionDown(const uint8_t *rdram, const PortMenuMouse &m, bool valid) noexcept
    {
        if (valid && m.left_down)
            return true;
        return readU8(rdram, EG_PAD_TRIANGLE) != 0u ||
               readU8(rdram, EG_PAD_CROSS) != 0u ||
               readU8(rdram, EG_PAD_SQUARE) != 0u ||
               readU8(rdram, EG_PAD_CIRCLE) != 0u ||
               readU8(rdram, EG_PAD_START) != 0u ||
               readU8(rdram, EG_PAD_SELECT) != 0u;
    }

    // 1. Intro Logo/Title Skip, Press Start, Title Menu, New Game Char Select, and Mode 13 END guard
    void hookTitleMenu(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const bool valid = beginMenuHook(rdram, m);
        const uint32_t latch = readU32(rdram, EG_ANIM_INPUT_LATCH_PTR);
        if (latch != 0u)
        {
            const uint8_t mode = readU8(rdram, latch + 0x1C0Du);
            if (mode >= 11u)
            {
                g_skip_inter_logo_gap = false;
                g_pending_title_intro_skip = false;
                g_finish_title_intro_skip = false;
                g_suppress_mode10_until_release = false;
            }

            if (mode <= 9u && port_options.input == nullptr && port_options.record_input == nullptr)
            {
                const bool skipPressed = isTitleSkipPressed(rdram, m, valid);
                if (mode == 0u)
                {
                    if (skipPressed)
                        writeS16(rdram, latch + 0x1C56u, 59);
                }
                else if (mode == 1u || mode == 2u)
                {
                    if (skipPressed)
                    {
                        writeU8(rdram, latch + 0x1C0Du, 2u);
                        writeS16(rdram, latch + 0x1C56u, 0);
                        writeU8(rdram, latch + 0x1C10u, 0u);
                        g_skip_inter_logo_gap = true;
                    }
                }
                else if (mode == 3u)
                {
                    if (skipPressed || g_skip_inter_logo_gap)
                    {
                        writeS16(rdram, latch + 0x1C56u, 29);
                        g_skip_inter_logo_gap = false;
                    }
                }
                else if (mode == 4u || mode == 5u)
                {
                    if (skipPressed)
                    {
                        writeU8(rdram, latch + 0x1C0Du, 5u);
                        writeS16(rdram, latch + 0x1C56u, 0);
                        writeU8(rdram, latch + 0x1C10u, 0u);
                    }
                }
                else
                {
                    if (g_finish_title_intro_skip && (mode == 7u || mode == 9u))
                    {
                        g_finish_title_intro_skip = false;
                        g_pending_title_intro_skip = false;
                        g_suppress_mode10_until_release = true;
                        writeU8(rdram, latch + 0x1C0Du, 10u);
                        writeU8(rdram, latch + 0x1C1Au, 0x7Fu);
                        writeU8(rdram, latch + 0x1C10u, 0x80u);
                        writeU8(rdram, latch + 0x1C11u, 0u);
                        writeU8(rdram, latch + 0x1C12u, 0x7Fu);
                        writeU8(rdram, latch + 0x1C13u, 0x7Fu);
                        writeU8(rdram, latch + 0x1C15u, 0x7Cu);
                        writeU8(rdram, latch + 0x1C16u, 0x7Cu);
                        writeU8(rdram, latch + 0x1C1Cu, 0x80u);
                        writeU8(rdram, latch + 0x1C0Fu, 0u);
                        writeS16(rdram, latch + 0x1C56u, 0);
                        writeS16(rdram, latch + 0x1C58u, 150);
                        writeS32(rdram, latch + 0x1C74u, 0);
                    }
                    else if (skipPressed || g_pending_title_intro_skip)
                    {
                        if (mode == 6u)
                        {
                            if (readS16(rdram, latch + 0x1C58u) <= 1)
                            {
                                g_pending_title_intro_skip = true;
                            }
                            else
                            {
                                g_pending_title_intro_skip = false;
                                g_finish_title_intro_skip = true;
                                writeU8(rdram, latch + 0x1C0Du, 7u);
                                writeU8(rdram, latch + 0x1C1Au, 0x7Fu);
                                writeU8(rdram, latch + 0x1C10u, 0x80u);
                                writeU8(rdram, latch + 0x1C11u, 0u);
                                writeU8(rdram, latch + 0x1C12u, 0x7Fu);
                                writeS16(rdram, latch + 0x1C58u, 150);
                            }
                        }
                        else if (mode == 7u)
                        {
                            g_pending_title_intro_skip = false;
                            g_finish_title_intro_skip = true;
                            writeU8(rdram, latch + 0x1C1Au, 0x7Fu);
                            writeU8(rdram, latch + 0x1C10u, 0x80u);
                            writeU8(rdram, latch + 0x1C11u, 0u);
                            writeU8(rdram, latch + 0x1C12u, 0x7Fu);
                        }
                        else if (mode == 8u)
                        {
                            g_pending_title_intro_skip = false;
                            g_finish_title_intro_skip = true;
                            writeU8(rdram, latch + 0x1C1Cu, 0x7Fu);
                        }
                        else if (mode == 9u)
                        {
                            g_pending_title_intro_skip = false;
                            g_suppress_mode10_until_release = true;
                            writeU8(rdram, latch + 0x1C13u, 0x7Cu);
                            writeU8(rdram, latch + 0x1C15u, 0x7Cu);
                            writeU8(rdram, latch + 0x1C16u, 0x7Cu);
                            writeU8(rdram, latch + 0x1C0Fu, 0u);
                            writeS16(rdram, latch + 0x1C56u, 0);
                            writeS32(rdram, latch + 0x1C74u, 0);
                        }
                    }
                }
                if (skipPressed && valid && m.left_down)
                    suppressCross(rdram);
            }
            else if (mode == 10u)
            {
                if (g_suppress_mode10_until_release)
                {
                    writeU8(rdram, EG_PAD_START, 0u);
                    writeU8(rdram, EG_PAD_CROSS, 0u);
                    writeU8(rdram, latch + 0x1C0Fu, 0u);
                    if (!isAnyTitleActionDown(rdram, m, valid))
                        g_suppress_mode10_until_release = false;
                }
                else if (readU8(rdram, latch + 0x1C10u) == 0x80u)
                {
                    if (valid && m.left_down)
                    {
                        writeU8(rdram, EG_PAD_START, m.left_pressed ? 1u : 2u);
                        suppressCross(rdram);
                    }
                    else if (port_options.input == nullptr && port_options.record_input == nullptr)
                    {
                        static constexpr uint32_t kFaceBtns[4] = {
                            EG_PAD_CROSS, EG_PAD_CIRCLE, EG_PAD_SQUARE, EG_PAD_TRIANGLE
                        };
                        for (uint32_t addr : kFaceBtns)
                        {
                            const uint8_t v = readU8(rdram, addr);
                            if (v != 0u)
                            {
                                writeU8(rdram, EG_PAD_START, v);
                                break;
                            }
                        }
                    }
                }
            }
            else if (mode == 11u)
            {
                if (valid)
                {
                    const bool ready = readU8(rdram, latch + 0x1C19u) == 0x80u &&
                                       readS16(rdram, latch + 0x1C68u) < 0x21 &&
                                       readS16(rdram, latch + 0x1C6Cu) < 0x85 &&
                                       readS16(rdram, latch + 0x1C6Au) < 0x21 &&
                                       readS16(rdram, latch + 0x1C6Eu) < 0x85;
                    if (ready)
                    {
                        const uint8_t tier = readU8(rdram, latch + 0x1C08u);
                        int hit = -1;
                        if (inRect(m.x, m.y, 415.0f, 242.0f, 172.0f, 28.0f))
                            hit = 0;
                        else if (tier >= 1u && inRect(m.x, m.y, 415.0f, 274.0f, 172.0f, 28.0f))
                            hit = 1;
                        else if (inRect(m.x, m.y, 415.0f, 306.0f, 172.0f, 28.0f))
                            hit = 2;
                        else if (tier >= 2u && inRect(m.x, m.y, 415.0f, 338.0f, 172.0f, 28.0f))
                            hit = 3;
                        else if (tier >= 2u && inRect(m.x, m.y, 415.0f, 370.0f, 172.0f, 28.0f))
                            hit = 4;
                        else if ((tier == 3u || tier == 5u) && inRect(m.x, m.y, 32.0f, 338.0f, 201.0f, 28.0f))
                            hit = 5;
                        else if ((tier == 4u || tier == 5u) && inRect(m.x, m.y, 32.0f, 370.0f, 100.0f, 28.0f))
                            hit = 6;

                        if (hit >= 0)
                        {
                            if (m.moved || m.left_pressed)
                            {
                                writeU8(rdram, latch + 0x1C0Eu, static_cast<uint8_t>(hit));
                                writeU8(rdram, latch + 0x1C1Bu, 0x80u);
                                writeS16(rdram, latch + 0x1C56u, 0);
                                writeS32(rdram, latch + 0x1C74u, 0);
                            }
                        }
                        else if (m.left_pressed)
                        {
                            suppressCross(rdram);
                        }
                    }
                }
            }
            else if (mode == 12u)
            {
                if (valid && readU8(rdram, latch + 0x1C19u) == 0x80u)
                {
                    const uint8_t pick = (m.x < 320.0f) ? 1u : 0u;
                    const uint8_t curPick = readU8(rdram, latch + 0x1C0Eu);
                    if (m.left_pressed)
                    {
                        if (pick != curPick)
                        {
                            writeU8(rdram, latch + 0x1C0Eu, pick);
                            writeU8(rdram, latch + 0x1C1Bu, 0u);
                        }
                        writeS16(rdram, latch + 0x1C56u, 0);
                        writeS32(rdram, latch + 0x1C74u, 0);
                    }
                    else if (m.moved && pick != curPick)
                    {
                        if (readU8(rdram, EG_PAD_LEFT) == 0u && readU8(rdram, EG_PAD_RIGHT) == 0u)
                        {
                            writeU8(rdram, EG_PAD_RIGHT, 1u);
                        }
                        else
                        {
                            writeU8(rdram, latch + 0x1C0Eu, pick);
                            writeU8(rdram, latch + 0x1C1Bu, 0u);
                            writeS16(rdram, latch + 0x1C56u, 0);
                            writeS32(rdram, latch + 0x1C74u, 0);
                        }
                    }
                }
            }
            else if (mode == 13u)
            {
                // step_case_13 checks pad[5]/pad[7] before delegating to 0x0015E628;
                // block Cross unless clicking directly on Mode 13 END (375, 320, 75, 24).
                if (valid && m.left_pressed && !inRect(m.x, m.y, 375.0f, 320.0f, 75.0f, 24.0f))
                    suppressCross(rdram);
            }
        }
        sub_00196B08_0x196b08(rdram, ctx, runtime);
    }

    // 2. Pause / Camp Menu Hub
    void hookMainMenuHub(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t sub = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && sub != 0u)
        {
            const bool active = readU8(rdram, sub + 0x391u) == 0u &&
                                readU8(rdram, sub + 0x395u) == 0x24u &&
                                readU8(rdram, sub + 0x431u) == 0u &&
                                readU8(rdram, sub + 0x4A9u) == 0u &&
                                readU8(rdram, sub + 0x398u) == 0u &&
                                readU8(rdram, sub + 0x3A8u) == 0u;
            if (active)
            {
                const uint8_t tabMode = readU8(rdram, sub + 0x3F9u);
                const uint8_t mainBox = readU8(rdram, sub + 0x3E8u);
                if (tabMode == 0u && readU8(rdram, sub + 0x3FCu) == 0x19u && mainBox == 0u)
                {
                    const bool swapLocked = readU8(rdram, EG_REWARD_TABLE) == 0x0Fu;
                    int hit = -1;
                    for (int i = 0; i < 6; ++i)
                    {
                        if (i == 2 && swapLocked)
                            continue;
                        if (inRect(m.x, m.y, 50.0f, 31.0f + static_cast<float>(i * 40), 181.0f, 40.0f))
                        {
                            hit = i;
                            break;
                        }
                    }
                    if (hit >= 0)
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x3FAu, static_cast<uint8_t>(hit));
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
                else if (tabMode == 1u && readU8(rdram, sub + 0x3FDu) == 0x1Au &&
                         readU8(rdram, sub + 0x3FFu) == 0u && mainBox == 0u)
                {
                    int hit = -1;
                    for (int i = 0; i < 6; ++i)
                    {
                        if (inRect(m.x, m.y, 0.0f, 31.0f + static_cast<float>(i * 41), 242.0f, 41.0f))
                        {
                            hit = i;
                            break;
                        }
                    }
                    if (hit >= 0)
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x3FBu, static_cast<uint8_t>(hit));
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
                else if (mainBox == 2u && tabMode == 0u && readU8(rdram, sub + 0x3FAu) == 2u)
                {
                    int pick = -1;
                    if (inRect(m.x, m.y, 198.0f, 184.0f, 244.0f, 34.0f))
                        pick = 0;
                    else if (inRect(m.x, m.y, 198.0f, 224.0f, 244.0f, 34.0f))
                        pick = 1;
                    if (pick >= 0)
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x3FBu, static_cast<uint8_t>(pick));
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
                else if (mainBox == 2u && ((tabMode == 0u && readU8(rdram, sub + 0x3FAu) == 5u) ||
                                           (tabMode == 1u && readU8(rdram, sub + 0x3FBu) == 5u)))
                {
                    if (inRect(m.x, m.y, 250.0f, 240.0f, 85.0f, 32.0f))
                    {
                        // YES -> let Cross pass through
                    }
                    else if (inRect(m.x, m.y, 340.0f, 240.0f, 85.0f, 32.0f))
                    {
                        if (m.left_pressed)
                        {
                            writeU8(rdram, EG_PAD_CIRCLE, 1u);
                            suppressCross(rdram);
                        }
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
            }
        }
        sub_00154CC0_0x154cc0(rdram, ctx, runtime);
    }

    // 3. Options Menu & Title Mode 13 Analog Pressure Setup
    void hookOptionsMenu(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t sub = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && sub != 0u)
        {
            const uint8_t optState = readU8(rdram, sub + 0x4B4u);
            const bool active = readU8(rdram, sub + 0x391u) == 4u &&
                                readU8(rdram, sub + 0x398u) == 0u &&
                                readU8(rdram, sub + 0x3A8u) == 0u &&
                                (optState & 1u) == 0u;
            if (active && optState == 0u)
            {
                int hit = -1;
                for (int i = 0; i < 5; ++i)
                {
                    if (inRect(m.x, m.y, 24.0f, 84.0f + static_cast<float>(i * 50), 248.0f, 42.0f))
                    {
                        hit = i;
                        break;
                    }
                }
                if (hit >= 0)
                {
                    if (m.moved || m.left_pressed)
                        writeU8(rdram, sub + 0x4C5u, static_cast<uint8_t>(hit));
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
            else if (active && optState == 2u)
            {
                const uint8_t row = readU8(rdram, sub + 0x4C5u);
                if (row == 0u)
                {
                    // Sound sub-panel
                    const uint8_t bgm = readU8(rdram, EG_PARTY_STATUS + 0x01u);
                    const uint8_t se = readU8(rdram, EG_PARTY_STATUS + 0x02u);
                    const bool stereoOn = (readU8(rdram, EG_PARTY_STATUS) & 0x40u) != 0u;
                    if (inRect(m.x, m.y, 185.0f, 160.0f, 275.0f, 24.0f))
                    {
                        if (m.moved || m.left_pressed || m.left_down)
                            writeU8(rdram, sub + 0x4C6u, 0u);
                        if (m.left_down)
                        {
                            const uint8_t target = static_cast<uint8_t>(mapSliderRange(m.x, 255.0f, 192.0f, 0, 255));
                            if (target != bgm)
                            {
                                writeU8(rdram, EG_PARTY_STATUS + 0x01u, (target > 0u) ? static_cast<uint8_t>(target - 1u) : 1u);
                                writeU8(rdram, (target > 0u) ? EG_PAD_RIGHT : EG_PAD_LEFT, 1u);
                            }
                            suppressCross(rdram);
                        }
                    }
                    else if (inRect(m.x, m.y, 185.0f, 186.0f, 275.0f, 24.0f))
                    {
                        if (m.moved || m.left_pressed || m.left_down)
                            writeU8(rdram, sub + 0x4C6u, 1u);
                        if (m.left_down)
                        {
                            const uint8_t target = static_cast<uint8_t>(mapSliderRange(m.x, 255.0f, 192.0f, 0, 255));
                            if (target != se)
                            {
                                writeU8(rdram, EG_PARTY_STATUS + 0x02u, (target > 0u) ? static_cast<uint8_t>(target - 1u) : 1u);
                                writeU8(rdram, (target > 0u) ? EG_PAD_RIGHT : EG_PAD_LEFT, 1u);
                            }
                            suppressCross(rdram);
                        }
                    }
                    else if ((bgm != 0u || se != 0u) && inRect(m.x, m.y, 225.0f, 214.0f, 95.0f, 26.0f))
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x4C6u, 2u);
                        if (m.left_pressed)
                        {
                            if (!stereoOn)
                                writeU8(rdram, EG_PAD_RIGHT, 1u);
                            suppressCross(rdram);
                        }
                    }
                    else if ((bgm != 0u || se != 0u) && inRect(m.x, m.y, 330.0f, 214.0f, 95.0f, 26.0f))
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x4C6u, 2u);
                        if (m.left_pressed)
                        {
                            if (stereoOn)
                                writeU8(rdram, EG_PAD_LEFT, 1u);
                            suppressCross(rdram);
                        }
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
                else if (row == 1u)
                {
                    // Vibration sub-panel
                    const uint8_t padMode = readU8(rdram, EG_PAD_MODE);
                    const bool vibAvail = (padMode == 1u || padMode == 2u);
                    const bool vibOn = (readU8(rdram, EG_PARTY_STATUS) & 0x02u) != 0u;
                    if (inRect(m.x, m.y, 225.0f, 194.0f, 90.0f, 28.0f))
                    {
                        if (m.left_pressed)
                        {
                            if (vibAvail && !vibOn)
                                writeU8(rdram, EG_PAD_RIGHT, 1u);
                            suppressCross(rdram);
                        }
                    }
                    else if (inRect(m.x, m.y, 325.0f, 194.0f, 95.0f, 28.0f))
                    {
                        if (m.left_pressed)
                        {
                            if (vibAvail && vibOn)
                                writeU8(rdram, EG_PAD_LEFT, 1u);
                            suppressCross(rdram);
                        }
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
                else if (row == 2u)
                {
                    // Button Analog (Options & New Game Mode 13)
                    const uint32_t latch = readU32(rdram, EG_ANIM_INPUT_LATCH_PTR);
                    const bool mode13 = (latch != 0u && readU8(rdram, latch + 0x1C0Du) == 13u);

                    const float onX = mode13 ? 260.0f : 270.0f;
                    const float onY = mode13 ? 240.0f : 152.0f;
                    const float onW = mode13 ? 75.0f : 80.0f;
                    const float offX = mode13 ? 342.0f : 360.0f;
                    const float offY = onY;
                    const float offW = 85.0f;
                    const float setX = mode13 ? 180.0f : 195.0f;
                    const float setY = mode13 ? 268.0f : 188.0f;
                    const float setW = mode13 ? 255.0f : 265.0f;
                    const float testY = mode13 ? 294.0f : 218.0f;
                    const float barX = mode13 ? 235.0f : 255.0f;
                    const float barW = 192.0f;
                    const float endX = mode13 ? 375.0f : 390.0f;
                    const float endY = mode13 ? 320.0f : 248.0f;
                    const float endW = mode13 ? 75.0f : 85.0f;

                    const uint8_t flags00 = readU8(rdram, EG_PARTY_STATUS);
                    const bool analogOn = (flags00 & 0x04u) != 0u;
                    const bool ds2 = readU8(rdram, EG_PAD_MODE) == 2u;

                    if (inRect(m.x, m.y, onX, onY, onW, 24.0f))
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x4C6u, 0u);
                        if (m.left_pressed)
                        {
                            writeU8(rdram, EG_PARTY_STATUS, static_cast<uint8_t>(flags00 | 0x04u));
                            writeU32(rdram, EG_HUD_OVERLAY + 0x2Cu, readU32(rdram, EG_HUD_OVERLAY + 0x2Cu) | 0x40000000u);
                            suppressCross(rdram);
                        }
                    }
                    else if (inRect(m.x, m.y, offX, offY, offW, 24.0f))
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x4C6u, 0u);
                        if (m.left_pressed)
                        {
                            writeU8(rdram, EG_PARTY_STATUS, static_cast<uint8_t>(flags00 & ~0x04u));
                            writeU32(rdram, EG_HUD_OVERLAY + 0x2Cu, readU32(rdram, EG_HUD_OVERLAY + 0x2Cu) | 0x40000000u);
                            suppressCross(rdram);
                        }
                    }
                    else if (analogOn && ds2 && inRect(m.x, m.y, setX, setY, setW, 26.0f))
                    {
                        if (m.moved || m.left_pressed || m.left_down)
                            writeU8(rdram, sub + 0x4C6u, 1u);
                        if (m.left_down)
                        {
                            const uint8_t val = static_cast<uint8_t>(mapSliderRange(m.x, barX, barW, 1, 255));
                            writeU8(rdram, EG_PARTY_STATUS + 0x03u, val);
                            writeU32(rdram, EG_HUD_OVERLAY + 0x2Cu, readU32(rdram, EG_HUD_OVERLAY + 0x2Cu) | 0x40000000u);
                            suppressCross(rdram);
                        }
                    }
                    else if (analogOn && ds2 && inRect(m.x, m.y, setX, testY, setW, 26.0f))
                    {
                        if (m.moved || m.left_pressed || m.left_down)
                            writeU8(rdram, sub + 0x4C6u, 2u);
                        if (m.left_down)
                        {
                            const uint8_t testVal = static_cast<uint8_t>(mapSliderRange(m.x, barX, barW, 0, 255));
                            writeU8(rdram, EG_PAD_SQUARE, 2u);
                            writeU8(rdram, EG_PAD_SQUARE_PRESSURE, testVal);
                            suppressCross(rdram);
                        }
                    }
                    else if (inRect(m.x, m.y, endX, endY, endW, 24.0f))
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x4C6u, 3u);
                        // Clicking END lets Cross confirm and exit
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
                else if (row == 3u)
                {
                    // Window Colors (R/G/B)
                    int hit = -1;
                    for (int i = 0; i < 3; ++i)
                    {
                        if (inRect(m.x, m.y, 205.0f, 166.0f + static_cast<float>(i * 30), 240.0f, 26.0f))
                        {
                            hit = i;
                            break;
                        }
                    }
                    if (hit >= 0)
                    {
                        if (m.moved || m.left_pressed || m.left_down)
                            writeU8(rdram, sub + 0x4C6u, static_cast<uint8_t>(hit));
                        if (m.left_down)
                        {
                            const uint8_t c = static_cast<uint8_t>(mapSliderRange(m.x, 240.0f, 192.0f, 0, 128));
                            writeU8(rdram, EG_PARTY_STATUS + 0x8Cu + static_cast<uint32_t>(hit), c);
                            const uint32_t r = readU8(rdram, EG_PARTY_STATUS + 0x8Cu);
                            const uint32_t g = readU8(rdram, EG_PARTY_STATUS + 0x8Du);
                            const uint32_t b = readU8(rdram, EG_PARTY_STATUS + 0x8Eu);
                            uint32_t tint = (r << 16) | (g << 8) | b;
                            if (tint - 1u < 0xFFu)
                                tint |= 0x100u;
                            writeU32(rdram, EG_HUD_OVERLAY + 0x04u, tint);
                            suppressCross(rdram);
                        }
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
                else if (row == 4u)
                {
                    // Key Config (8 rows)
                    int hit = -1;
                    for (int r = 0; r < 8; ++r)
                    {
                        if (inRect(m.x, m.y, 38.0f, 106.0f + static_cast<float>(r * 24), 564.0f, 24.0f))
                        {
                            hit = r;
                            break;
                        }
                    }
                    if (hit >= 0)
                    {
                        if (m.moved || m.left_pressed)
                        {
                            const uint8_t target = static_cast<uint8_t>(hit + 4);
                            if (readU8(rdram, sub + 0x4CCu) == 0u)
                                writeU8(rdram, sub + 0x4CDu, target);
                            else if (target != readU8(rdram, sub + 0x4CDu))
                                writeU8(rdram, sub + 0x4CEu, target);
                        }
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
            }
        }
        sub_0015E628_0x15e628(rdram, ctx, runtime);
    }

    // 4. Equipment / Dress-Up Menu
    void hookEquipmentMenu(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t sub = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && sub != 0u)
        {
            const bool active = readU8(rdram, sub + 0x391u) == 1u &&
                                readU8(rdram, sub + 0x395u) == 0x24u &&
                                readU8(rdram, sub + 0x431u) == 0u &&
                                readU8(rdram, sub + 0x398u) == 0u &&
                                readU8(rdram, sub + 0x3A8u) == 0u;
            if (active)
            {
                const uint8_t step = readU8(rdram, sub + 0x42Cu);
                if (step == 0u)
                {
                    if (inRect(m.x, m.y, 434.0f, 72.0f, 34.0f, 34.0f))
                    {
                        if (m.left_pressed)
                        {
                            writeU8(rdram, EG_PAD_LEFT, 1u);
                            suppressCross(rdram);
                        }
                    }
                    else if (inRect(m.x, m.y, 596.0f, 72.0f, 34.0f, 34.0f))
                    {
                        if (m.left_pressed)
                        {
                            writeU8(rdram, EG_PAD_RIGHT, 1u);
                            suppressCross(rdram);
                        }
                    }
                    else if (inRect(m.x, m.y, 480.0f, 26.0f, 148.0f, 201.0f))
                    {
                        // Active equipment panel: click lets Cross open grid
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
                else if (step == 1u && readU8(rdram, sub + 0x430u) == 0x5Au)
                {
                    int hitRow = -1;
                    int hitCol = -1;
                    for (int row = 0; row < 2; ++row)
                    {
                        for (int col = 0; col < 3; ++col)
                        {
                            const float cx = 486.0f + static_cast<float>(col * 46);
                            const float cy = 135.0f + static_cast<float>(row * 46);
                            if (inRect(m.x, m.y, cx, cy, 42.0f, 42.0f))
                            {
                                hitRow = row;
                                hitCol = col;
                                break;
                            }
                        }
                        if (hitRow >= 0)
                            break;
                    }
                    if (hitRow >= 0)
                    {
                        if (m.moved || m.left_pressed)
                        {
                            const int curLinear = static_cast<int>(readU8(rdram, sub + 0x42Eu));
                            const int scrollOff = static_cast<int>(readU8(rdram, sub + 0x432u));
                            const int scrollDir = static_cast<int>(readU8(rdram, sub + 0x433u));
                            const int topRow = scrollOff - scrollDir;
                            const int targetLinear = (topRow + hitRow) * 3 + hitCol;
                            if (targetLinear >= 0 && targetLinear != curLinear)
                            {
                                const uint8_t side = readU8(rdram, EG_PARTY_STATUS) & 1u;
                                const uint8_t cat = readU8(rdram, sub + 0x42Bu);
                                const uint8_t curId = readU8(rdram, sub + 0x42Du);
                                uint8_t nextId = curId;
                                if (stepSparseRange(rdram, ctx, runtime, side, cat, curId, targetLinear - curLinear, nextId))
                                {
                                    writeU8(rdram, sub + 0x42Du, nextId);
                                    writeU8(rdram, sub + 0x42Eu, static_cast<uint8_t>(targetLinear));
                                    writeU8(rdram, sub + 0x432u, static_cast<uint8_t>(targetLinear / 3));
                                    writeU8(rdram, sub + 0x433u, static_cast<uint8_t>(hitRow));
                                }
                                else if (m.left_pressed)
                                {
                                    suppressCross(rdram);
                                }
                            }
                        }
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
                else if (step == 2u)
                {
                    int pick = -1;
                    if (inRect(m.x, m.y, 496.0f, 142.0f, 50.0f, 74.0f))
                        pick = 0;
                    else if (inRect(m.x, m.y, 552.0f, 142.0f, 66.0f, 74.0f))
                        pick = 1;
                    if (pick >= 0)
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x42Fu, static_cast<uint8_t>(pick));
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
            }
        }
        sub_00157508_0x157508(rdram, ctx, runtime);
    }

    // 5. Items Menu & Sub-Popups (Repair / Stat Boost / Warp)
    void hookItemsMenu(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t sub = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && sub != 0u)
        {
            const uint8_t boxState = readU8(rdram, sub + 0x450u);
            const bool active = readU8(rdram, sub + 0x391u) == 2u &&
                                readU8(rdram, sub + 0x398u) == 0u &&
                                readU8(rdram, sub + 0x3A8u) == 0u &&
                                (boxState & 1u) == 0u;
            if (active && boxState == 0u)
            {
                const int count = static_cast<int>(readU8(rdram, sub + 0x463u));
                const int vis = std::min(7, count);
                int hit = -1;
                for (int r = 0; r < vis; ++r)
                {
                    if (inRect(m.x, m.y, 24.0f, 144.0f + static_cast<float>(r * 24), 212.0f, 24.0f))
                    {
                        hit = r;
                        break;
                    }
                }
                if (hit >= 0)
                {
                    if (m.moved || m.left_pressed)
                    {
                        const int curVis = static_cast<int>(readU8(rdram, sub + 0x464u));
                        if (hit != curVis)
                        {
                            const uint8_t side = readU8(rdram, EG_PARTY_STATUS) & 1u;
                            const uint8_t curSlot = readU8(rdram, sub + 0x461u);
                            uint8_t nextSlot = curSlot;
                            if (stepSparseRange(rdram, ctx, runtime, side, 8u, curSlot, hit - curVis, nextSlot))
                            {
                                writeU8(rdram, sub + 0x461u, nextSlot);
                                writeU8(rdram, sub + 0x464u, static_cast<uint8_t>(hit));
                            }
                            else if (m.left_pressed)
                            {
                                suppressCross(rdram);
                            }
                        }
                    }
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
            else if (active && boxState == 2u)
            {
                const uint8_t slot = readU8(rdram, sub + 0x461u);
                if (slot == 5u)
                {
                    // Repair popup (5 slots)
                    int hit = -1;
                    for (int i = 0; i < 5; ++i)
                    {
                        if (inRect(m.x, m.y, 175.0f, 144.0f + static_cast<float>(i * 27), 270.0f, 27.0f))
                        {
                            if (readS16(rdram, sub + 0x466u + static_cast<uint32_t>(i * 2)) != 0)
                                hit = i;
                            break;
                        }
                    }
                    if (hit >= 0)
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x462u, static_cast<uint8_t>(hit));
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
                else if (slot == 8u || slot == 9u)
                {
                    // Stat Boost popup (5 slots)
                    int hit = -1;
                    for (int i = 0; i < 5; ++i)
                    {
                        if (inRect(m.x, m.y, 175.0f, 144.0f + static_cast<float>(i * 27), 270.0f, 27.0f))
                        {
                            hit = i;
                            break;
                        }
                    }
                    if (hit >= 0)
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x462u, static_cast<uint8_t>(hit));
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
                else if (slot == 0x21u)
                {
                    // Warp YES / NO
                    int pick = -1;
                    if (inRect(m.x, m.y, 210.0f, 266.0f, 90.0f, 28.0f))
                        pick = 0;
                    else if (inRect(m.x, m.y, 336.0f, 266.0f, 90.0f, 28.0f))
                        pick = 1;
                    if (pick >= 0)
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, sub + 0x462u, static_cast<uint8_t>(pick));
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
            }
        }
        sub_0015AF78_0x15af78(rdram, ctx, runtime);
    }

    // 6. Pause Menu Palmira Action List (10 visible rows)
    void hookPalmiraPauseMenu(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t sub = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && sub != 0u)
        {
            const bool active = readU8(rdram, sub + 0x391u) == 3u &&
                                readU8(rdram, sub + 0x4A9u) == 0u &&
                                readU8(rdram, sub + 0x398u) == 0u &&
                                readU8(rdram, sub + 0x3A8u) == 0u;
            if (active)
            {
                const int cursor = static_cast<int>(readU8(rdram, sub + 0x4A6u));
                const int scroll = static_cast<int>(readU8(rdram, sub + 0x4A7u));
                const int maxCount = static_cast<int>(readU8(rdram, sub + 0x478u));
                const int top = cursor - scroll;
                int hit = -1;
                for (int r = 0; r < 10; ++r)
                {
                    const int idx = top + r;
                    if (idx >= 0 && idx < maxCount &&
                        inRect(m.x, m.y, 24.0f, 92.0f + static_cast<float>(r * 24), 232.0f, 24.0f))
                    {
                        hit = r;
                        break;
                    }
                }
                if (hit >= 0)
                {
                    if (m.moved || m.left_pressed)
                    {
                        writeU8(rdram, sub + 0x4A6u, static_cast<uint8_t>(top + hit));
                        writeU8(rdram, sub + 0x4A7u, static_cast<uint8_t>(hit));
                    }
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
        }
        sub_0015D938_0x15d938(rdram, ctx, runtime);
    }

    // 7. In-Field Quick Palmira Action Overlay
    void hookQuickPalmiraOverlay(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t ov = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && ov != 0u)
        {
            const bool active = readU8(rdram, ov + 0x00u) == 2u &&
                                readU8(rdram, ov + 0x60u) != 0u &&
                                readU8(rdram, ov + 0x63u) == 0u &&
                                readU8(rdram, ov + 0x10u) == 0u &&
                                readU8(rdram, ov + 0x20u) == 0u;
            if (active)
            {
                const int sel = static_cast<int>(readU8(rdram, ov + 0x5Eu));
                const int scroll = static_cast<int>(readU8(rdram, ov + 0x5Fu));
                const int count = static_cast<int>(readU8(rdram, ov + 0x30u));
                const int top = sel - scroll;
                int hit = -1;
                for (int r = 0; r < 10; ++r)
                {
                    const int idx = top + r;
                    if (idx >= 0 && idx < count &&
                        inRect(m.x, m.y, 24.0f, 95.0f + static_cast<float>(r * 24), 220.0f, 22.0f))
                    {
                        hit = r;
                        break;
                    }
                }
                if (hit >= 0)
                {
                    if (m.moved || m.left_pressed)
                    {
                        writeU8(rdram, ov + 0x5Eu, static_cast<uint8_t>(top + hit));
                        writeU8(rdram, ov + 0x5Fu, static_cast<uint8_t>(hit));
                    }
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
        }
        sub_00163918_0x163918(rdram, ctx, runtime);
    }

    // 8. Help / Manual Screen
    void hookHelpManualMenu(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t sub = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && sub != 0u)
        {
            const uint8_t box = readU8(rdram, sub + 0x408u);
            const bool active = readU8(rdram, sub + 0x391u) == 6u &&
                                readU8(rdram, sub + 0x3A8u) == 0u &&
                                (box & 1u) == 0u;
            if (active && box == 0u)
            {
                int hit = -1;
                for (int i = 0; i < 9; ++i)
                {
                    if (inRect(m.x, m.y, 24.0f, 90.0f + static_cast<float>(i * 24), 248.0f, 22.0f))
                    {
                        hit = i;
                        break;
                    }
                }
                if (hit >= 0)
                {
                    if (m.moved || m.left_pressed)
                        writeU8(rdram, sub + 0x419u, static_cast<uint8_t>(hit));
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
            else if (active && box == 2u)
            {
                const uint8_t topic = readU8(rdram, sub + 0x419u);
                if (topic == 0u || topic == 5u || topic == 8u)
                {
                    if (inRect(m.x, m.y, 480.0f, 138.0f, 40.0f, 32.0f))
                    {
                        if (m.left_pressed)
                        {
                            writeU8(rdram, sub + 0x41Au, 0u);
                            suppressCross(rdram);
                        }
                    }
                    else if (inRect(m.x, m.y, 480.0f, 276.0f, 40.0f, 32.0f))
                    {
                        if (m.left_pressed)
                        {
                            writeU8(rdram, sub + 0x41Au, 1u);
                            suppressCross(rdram);
                        }
                    }
                }
            }
        }
        sub_001568F0_0x1568f0(rdram, ctx, runtime);
    }

    // 9. Memory Card Save / Load Screens
    void hookMemCardMenu(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t mc = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && mc != 0u)
        {
            const uint8_t st = readU8(rdram, mc + 0x00u);
            if (st == 6u)
            {
                const uint8_t cardFlags = readU8(rdram, mc + 0x02u);
                int pick = -1;
                if ((cardFlags & 2u) != 0u && inRect(m.x, m.y, 210.0f, 198.0f, 220.0f, 24.0f))
                    pick = 0;
                else if ((cardFlags & 1u) != 0u && inRect(m.x, m.y, 210.0f, 224.0f, 220.0f, 24.0f))
                    pick = 1;
                if (pick >= 0)
                {
                    if (m.moved || m.left_pressed)
                        writeU8(rdram, mc + 0x03u, static_cast<uint8_t>(pick));
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
            else if (st == 13u || st == 18u)
            {
                const float yesY = (st == 13u) ? 224.0f : 211.0f;
                const float noY = (st == 13u) ? 250.0f : 237.0f;
                int pick = -1;
                if (inRect(m.x, m.y, 260.0f, yesY, 120.0f, 24.0f))
                    pick = 0;
                else if (inRect(m.x, m.y, 260.0f, noY, 120.0f, 24.0f))
                    pick = 1;
                if (pick >= 0)
                {
                    if (m.moved || m.left_pressed)
                        writeU8(rdram, mc + 0x07u, static_cast<uint8_t>(pick));
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
            else if (st == 17u)
            {
                if (inRect(m.x, m.y, 220.0f, 120.0f, 40.0f, 22.0f))
                {
                    if (m.left_pressed)
                    {
                        writeU8(rdram, EG_PAD_UP, 1u);
                        suppressCross(rdram);
                    }
                }
                else if (inRect(m.x, m.y, 220.0f, 320.0f, 40.0f, 22.0f))
                {
                    if (m.left_pressed)
                    {
                        writeU8(rdram, EG_PAD_DOWN, 1u);
                        suppressCross(rdram);
                    }
                }
                else
                {
                    const int scrollTop = static_cast<int>(readU8(rdram, mc + 0x11u));
                    const int maxFiles = static_cast<int>(readU8(rdram, mc + 0x09u)) +
                                         static_cast<int>(readU8(rdram, mc + 0x12u));
                    int hitIdx = -1;
                    for (int r = 0; r < 8; ++r)
                    {
                        const int idx = scrollTop + r;
                        if (idx < maxFiles &&
                            inRect(m.x, m.y, 135.0f, 142.0f + static_cast<float>(r * 23), 370.0f, 22.0f))
                        {
                            hitIdx = idx;
                            break;
                        }
                    }
                    if (hitIdx >= 0)
                    {
                        if (m.moved || m.left_pressed)
                            writeU8(rdram, mc + 0x04u, static_cast<uint8_t>(hitIdx));
                    }
                    else if (m.left_pressed)
                    {
                        suppressCross(rdram);
                    }
                }
            }
            else if (st == 24u)
            {
                if (m.left_pressed)
                {
                    writeU8(rdram, EG_PAD_CIRCLE, 1u);
                    suppressCross(rdram);
                }
            }
        }
        sub_001AC4C8_0x1ac4c8(rdram, ctx, runtime);
    }

    // 10. Post-Chapter Save Prompt & Next Chapter Dialog
    void hookChapterDialog(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t sub = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && sub != 0u)
        {
            const uint8_t ms = readU8(rdram, sub + 0x391u);
            if (ms == 1u && readU8(rdram, sub + 0x398u) == 2u)
            {
                int pick = -1;
                if (inRect(m.x, m.y, 235.0f, 238.0f, 75.0f, 26.0f))
                    pick = 0;
                else if (inRect(m.x, m.y, 320.0f, 238.0f, 75.0f, 26.0f))
                    pick = 1;
                if (pick >= 0)
                {
                    if (m.moved || m.left_pressed)
                        writeU8(rdram, sub + 0x3FBu, static_cast<uint8_t>(pick));
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
            else if (ms == 3u && readU8(rdram, sub + 0x3A8u) == 2u)
            {
                int pick = -1;
                if (inRect(m.x, m.y, 205.0f, 188.0f, 230.0f, 28.0f))
                    pick = 0;
                else if (inRect(m.x, m.y, 205.0f, 228.0f, 230.0f, 28.0f))
                    pick = 1;
                if (pick >= 0)
                {
                    if (m.moved || m.left_pressed)
                        writeU8(rdram, sub + 0x3FBu, static_cast<uint8_t>(pick));
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
        }
        sub_00161DB0_0x161db0(rdram, ctx, runtime);
    }

    // 11a. Shop Main Command List
    void hookShopDialogInput(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t shop = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && shop != 0u)
        {
            const uint32_t panel = readU32(rdram, shop + 0x14u);
            if (panel != 0u)
            {
                const int cnt = std::clamp(readS32(rdram, panel + 0x2Cu), 0, 8);
                const float x = (cnt == 5) ? 64.0f : 48.0f;
                int hit = -1;
                for (int i = 0; i < cnt; ++i)
                {
                    if (inRect(m.x, m.y, x, 84.0f + static_cast<float>(i * 24), 112.0f, 24.0f))
                    {
                        hit = i;
                        break;
                    }
                }
                if (hit >= 0)
                {
                    if (m.moved || m.left_pressed)
                        writeS32(rdram, panel + 0x30u, hit);
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
        }
        sub_0016B360_0x16b360(rdram, ctx, runtime);
    }

    // 11b. Shop 8xN Item Grid (offsets verified from sub_0016AED0_0x16aed0.cpp)
    void hookShopGridInput(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t shop = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && shop != 0u && readU8(rdram, EG_STREAM_CHOICE_COUNT) == 0u)
        {
            const uint32_t grid = readU32(rdram, shop + 0x1Cu);
            if (grid != 0u)
            {
                const int maxRows = std::clamp(readS32(rdram, grid + 0x9Cu), 0, 4);
                int hitRow = -1;
                int hitCol = -1;
                uint32_t hitSlotPtr = 0u;
                for (int row = 0; row < maxRows; ++row)
                {
                    for (int col = 0; col < 8; ++col)
                    {
                        const float cx = 220.0f + static_cast<float>(col * 50);
                        const float cy = 96.0f + static_cast<float>(row * 50);
                        if (inRect(m.x, m.y, cx, cy, 42.0f, 42.0f))
                        {
                            const uint32_t sp = readU32(rdram, grid + 0x1Cu + static_cast<uint32_t>((row * 8 + col) * 4));
                            if (sp != 0u && readS32(rdram, sp + 0x30u) != -1)
                            {
                                hitRow = row;
                                hitCol = col;
                                hitSlotPtr = sp;
                            }
                            break;
                        }
                    }
                    if (hitRow >= 0)
                        break;
                }
                if (hitRow >= 0)
                {
                    if (m.moved || m.left_pressed)
                    {
                        const int curCol = readS32(rdram, grid + 0xA0u);
                        const int curRow = readS32(rdram, grid + 0xA4u);
                        if (hitCol != curCol || hitRow != curRow)
                        {
                            if (curRow >= 0 && curRow < maxRows && curCol >= 0 && curCol < 8)
                            {
                                const uint32_t oldPtr = readU32(rdram, grid + 0x1Cu + static_cast<uint32_t>((curRow * 8 + curCol) * 4));
                                if (oldPtr != 0u)
                                    writeU32(rdram, oldPtr + 0x38u, 0u);
                            }
                            if (!m.left_pressed)
                            {
                                // Step cleanly through Right-key handler so native SFX & model preview update
                                const int fakeCol = (hitCol + 7) % 8;
                                writeS32(rdram, grid + 0xA0u, fakeCol);
                                writeS32(rdram, grid + 0xA4u, hitRow);
                                writeU8(rdram, EG_PAD_RIGHT, 1u);
                            }
                            else
                            {
                                writeU32(rdram, hitSlotPtr + 0x38u, 1u);
                                writeS32(rdram, grid + 0xA0u, hitCol);
                                writeS32(rdram, grid + 0xA4u, hitRow);
                            }
                        }
                    }
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
        }
        sub_0016AED0_0x16aed0(rdram, ctx, runtime);
    }

    // 11c. Shop 10-Row List
    void hookShopListInput(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t shop = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && shop != 0u && readU8(rdram, EG_STREAM_CHOICE_COUNT) == 0u)
        {
            const uint32_t lc = readU32(rdram, shop + 0x28u);
            if (lc != 0u)
            {
                const int total = readS32(rdram, EG_SHOP_LIST_TOTAL);
                const int scrollTop = readS32(rdram, lc + 0x78u);
                int hit = -1;
                for (int r = 0; r < 10; ++r)
                {
                    if (scrollTop + r >= 0 && scrollTop + r < total &&
                        inRect(m.x, m.y, 296.0f, 88.0f + static_cast<float>(r * 22), 304.0f, 22.0f))
                    {
                        hit = r;
                        break;
                    }
                }
                if (hit >= 0)
                {
                    if (m.moved || m.left_pressed)
                        writeS32(rdram, lc + 0x70u, hit);
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
        }
        sub_0016BD20_0x16bd20(rdram, ctx, runtime);
    }

    // 12. Universal NPC / Shop Yes-No Stream Dialog (uses 640x224 field-space Y -> x2)
    void hookStreamDialogOverlay(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        if (beginMenuHook(rdram, m))
        {
            const uint8_t count = readU8(rdram, EG_STREAM_CHOICE_COUNT);
            const bool active = (readU32(rdram, EG_STREAM_MONITOR) & 3u) != 0u &&
                                readU8(rdram, EG_STREAM_STATE) == 2u &&
                                count > 0u;
            if (active)
            {
                const float boxX = static_cast<float>(readS32(rdram, EG_STREAM_BOX_X));
                const int boxY = readS32(rdram, EG_STREAM_BOX_Y);
                const int cols = readS32(rdram, EG_STREAM_BOX_COLS);
                const int firstRow = static_cast<int>(readU8(rdram, EG_STREAM_FIRST_ROW));
                const float w = static_cast<float>(std::max(cols, 4) * 14);
                int hit = -1;
                for (int c = 0; c < static_cast<int>(count); ++c)
                {
                    const float y = static_cast<float>((boxY + (firstRow + c) * 16) * 2);
                    if (inRect(m.x, m.y, boxX, y, w, 32.0f))
                    {
                        hit = c;
                        break;
                    }
                }
                if (hit >= 0)
                {
                    if (m.moved || m.left_pressed)
                        writeU8(rdram, EG_STREAM_CHOICE_CURSOR, static_cast<uint8_t>(hit));
                }
                else if (m.left_pressed)
                {
                    suppressCross(rdram);
                }
            }
        }
        sub_00191FB0_0x191fb0(rdram, ctx, runtime);
    }

    // Shared 5x3 Gallery grid handler (Creature Note & Equip Gallery)
    void handleGallery5x3Grid(uint8_t *rdram, uint32_t grid, uint32_t stateOffset, int8_t expectedState,
                              uint32_t selectedOffset, const PortMenuMouse &m)
    {
        if (readS8(rdram, grid + stateOffset) != expectedState || readU32(rdram, grid + 0x4Cu) != 0u)
            return;

        int hitIdx = -1;
        uint32_t hitSlot = 0u;
        for (int row = 0; row < 3; ++row)
        {
            for (int col = 0; col < 5; ++col)
            {
                const int idx = row * 5 + col;
                const float cx = 48.0f + static_cast<float>(col * 114);
                const float cy = 80.0f + static_cast<float>(row * 110);
                if (inRect(m.x, m.y, cx, cy, 94.0f, 94.0f))
                {
                    const uint32_t slot = readU32(rdram, grid + 0x10u + static_cast<uint32_t>(idx * 4));
                    if (slot != 0u)
                    {
                        hitIdx = idx;
                        hitSlot = slot;
                    }
                    break;
                }
            }
            if (hitIdx >= 0)
                break;
        }
        if (hitIdx >= 0)
        {
            if (m.moved || m.left_pressed)
            {
                const int curIdx = readS32(rdram, grid + selectedOffset);
                if (hitIdx != curIdx)
                {
                    if (curIdx >= 0 && curIdx < 15)
                    {
                        const uint32_t oldSlot = readU32(rdram, grid + 0x10u + static_cast<uint32_t>(curIdx * 4));
                        if (oldSlot != 0u)
                            writeU8(rdram, oldSlot + 0x38u, 0u);
                    }
                    writeU8(rdram, hitSlot + 0x38u, 1u);
                    writeS32(rdram, grid + selectedOffset, hitIdx);
                }
            }
        }
        else if (m.left_pressed)
        {
            suppressCross(rdram);
        }
    }

    // 13a. Creature Note 5x3 Portrait Grid
    void hookCreatureGrid(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t grid = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && grid != 0u)
            handleGallery5x3Grid(rdram, grid, 0x7Cu, 3, 0x70u, m);
        sub_001A09F8_0x1a09f8(rdram, ctx, runtime);
    }

    // 13b. Creature Note 10-Row List
    void hookCreatureList(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t list = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && list != 0u && readU32(rdram, list + 0x18u) == 0u)
        {
            int hitRow = -1;
            uint32_t hitSlot = 0u;
            for (int r = 0; r < 10; ++r)
            {
                if (inRect(m.x, m.y, 47.0f, 82.0f + static_cast<float>(r * 18), 194.0f, 18.0f))
                {
                    const uint32_t slot = readU32(rdram, list + 0x2Cu + static_cast<uint32_t>(r * 4));
                    if (slot != 0u)
                    {
                        hitRow = r;
                        hitSlot = slot;
                    }
                    break;
                }
            }
            if (hitRow >= 0)
            {
                if (m.moved || m.left_pressed)
                {
                    const int curRow = readS32(rdram, list + 0x5Cu);
                    if (hitRow != curRow)
                    {
                        if (curRow >= 0 && curRow < 10)
                        {
                            const uint32_t oldSlot = readU32(rdram, list + 0x2Cu + static_cast<uint32_t>(curRow * 4));
                            if (oldSlot != 0u)
                                writeU32(rdram, oldSlot + 0x28u, 0u);
                        }
                        writeU32(rdram, hitSlot + 0x28u, 1u);
                        writeS32(rdram, list + 0x5Cu, hitRow);
                    }
                }
            }
            else if (m.left_pressed)
            {
                suppressCross(rdram);
            }
        }
        sub_001A02D8_0x1a02d8(rdram, ctx, runtime);
    }

    // 13c. Equip Gallery Character Select
    void hookEquipGalleryCharSelect(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t sel = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && sel != 0u && readS8(rdram, sel + 0x30u) == 0)
        {
            int pick = -1;
            if (inRect(m.x, m.y, 230.0f, 190.0f, 180.0f, 32.0f))
                pick = 0;
            else if (inRect(m.x, m.y, 230.0f, 230.0f, 180.0f, 32.0f))
                pick = 1;
            if (pick >= 0)
            {
                if ((m.moved || m.left_pressed) && pick != readS32(rdram, sel + 0x2Cu))
                    writeU8(rdram, EG_PAD_UP, 1u);
            }
            else if (m.left_pressed)
            {
                suppressCross(rdram);
            }
        }
        sub_001A6560_0x1a6560(rdram, ctx, runtime);
    }

    // 13d. Equip Gallery 5-Icon Bar
    void hookEquipGalleryIconBar(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t bar = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && bar != 0u && readU32(rdram, bar + 0x40u) == 0u)
        {
            int hit = -1;
            for (int i = 0; i < 5; ++i)
            {
                if (inRect(m.x, m.y, 330.0f + static_cast<float>(i * 50), 30.0f, 45.0f, 45.0f))
                {
                    hit = i;
                    break;
                }
            }
            if (hit >= 0)
            {
                if ((m.moved || m.left_pressed) && hit != readS32(rdram, bar + 0x48u))
                {
                    writeS32(rdram, bar + 0x48u, (hit + 4) % 5);
                    writeU8(rdram, EG_PAD_RIGHT, 1u);
                }
            }
            else if (m.left_pressed)
            {
                suppressCross(rdram);
            }
        }
        sub_001A6B40_0x1a6b40(rdram, ctx, runtime);
    }

    // 13e. Equip Gallery 5x3 Portrait Grid
    void hookEquipGalleryGrid(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        PortMenuMouse m{};
        const uint32_t grid = GPR_U32(ctx, 4);
        if (beginMenuHook(rdram, m) && grid != 0u)
            handleGallery5x3Grid(rdram, grid, 0x84u, 4, 0x78u, m);
        sub_001A5988_0x1a5988(rdram, ctx, runtime);
    }
} // namespace

namespace eg_menu_mouse
{
    void installHooks(void (*installer)(uint32_t addr, PS2Runtime::RecompiledFunction fn))
    {
        if (!installer)
            return;

        installer(0x00196B08u, hookTitleMenu);
        installer(0x00154CC0u, hookMainMenuHub);
        installer(0x0015E628u, hookOptionsMenu);
        installer(0x00157508u, hookEquipmentMenu);
        installer(0x0015AF78u, hookItemsMenu);
        installer(0x0015D938u, hookPalmiraPauseMenu);
        installer(0x00163918u, hookQuickPalmiraOverlay);
        installer(0x001568F0u, hookHelpManualMenu);
        installer(0x001AC4C8u, hookMemCardMenu);
        installer(0x00161DB0u, hookChapterDialog);
        installer(0x0016B360u, hookShopDialogInput);
        installer(0x0016AED0u, hookShopGridInput);
        installer(0x0016BD20u, hookShopListInput);
        installer(0x00191FB0u, hookStreamDialogOverlay);
        installer(0x001A09F8u, hookCreatureGrid);
        installer(0x001A02D8u, hookCreatureList);
        installer(0x001A6560u, hookEquipGalleryCharSelect);
        installer(0x001A6B40u, hookEquipGalleryIconBar);
        installer(0x001A5988u, hookEquipGalleryGrid);
    }

    void onFrameEnd(uint8_t *rdram)
    {
        (void)rdram;
        port_controls_menu_mouse_end_frame();
    }
} // namespace eg_menu_mouse
