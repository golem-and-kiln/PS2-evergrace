#ifndef EG_MENU_MOUSE_H
#define EG_MENU_MOUSE_H

#include <cstdint>
#include "ps2_runtime.h"

namespace eg_menu_mouse
{
    void installHooks(void (*installer)(uint32_t addr, PS2Runtime::RecompiledFunction fn));
    void onFrameEnd(uint8_t *rdram);
} // namespace eg_menu_mouse

#endif /* EG_MENU_MOUSE_H */
