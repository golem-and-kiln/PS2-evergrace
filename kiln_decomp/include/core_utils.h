#ifndef CORE_UTILS_H
#define CORE_UTILS_H

#include "common.h"

void Memory_ZeroWords(u32 *dst, u32 word_count);
u32 Memory_AlignUp(u32 value, u32 alignment);
void Memory_CopyWords(u32 *dst, const u32 *src, u32 word_count);

#endif /* CORE_UTILS_H */
