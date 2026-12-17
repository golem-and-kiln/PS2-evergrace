#ifndef EG_QUICKSAVE_H
#define EG_QUICKSAVE_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

int port_quick_write(int slot, const void *data, size_t size);
int port_quick_read(int slot, void *data, size_t max_size);
void eg_quicksave_poll(int in_gameplay);

#ifdef __cplusplus
}
#endif

#endif /* EG_QUICKSAVE_H */
