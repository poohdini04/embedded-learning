#ifndef DAY02_CLAMP_H
#define DAY02_CLAMP_H

#include <stdint.h>

/* Precondition: lower <= upper. */
int32_t clamp_i32(int32_t value, int32_t lower, int32_t upper);

#endif
