#include "clamp.h"

int32_t clamp_i32(int32_t value, int32_t lower, int32_t upper)
{
    if (value < lower)
    {
        return lower;
    }

    if (value > upper)
    {
        return upper;
    }

    return value;
}
