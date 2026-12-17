#include "common.h"
#include "core_utils.h"

void Memory_ZeroWords(u32 *dst, u32 word_count) {
    while (word_count != 0) {
        *dst = 0;
        dst += 1;
        word_count -= 1;
    }
}

u32 Memory_AlignUp(u32 value, u32 alignment) {
    u32 remainder = value % alignment;

    if (remainder != 0) {
        value += alignment - remainder;
    }
    return value;
}

void Memory_CopyWords(u32 *dst, const u32 *src, u32 word_count) {
    while (word_count != 0) {
        *dst = *src;
        src += 1;
        dst += 1;
        word_count -= 1;
    }
}
