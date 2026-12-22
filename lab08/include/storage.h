#ifndef LAB08_STORAGE_H
#define LAB08_STORAGE_H

#include "drone.h"
#include <stddef.h>

extern unsigned g_io_ops;

int storage_save_all(const char *filename, const Drone *items, size_t count);

/* Поверта╓ масив у куп╕; к╕льк╕сть запис╕в пише в *out_count.
 * В╕дпов╕дальн╕сть за free() несе викликальний модуль. */
Drone *storage_load(const char *filename, size_t *out_count);

int storage_update_at(const char *filename, size_t index, const Drone *item);

#endif /* LAB08_STORAGE_H */
