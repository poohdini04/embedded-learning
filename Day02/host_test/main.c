#include "clamp.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    if (clamp_i32(-1, 0, 100) != 0 ||
        clamp_i32(25, 0, 100) != 25 ||
        clamp_i32(101, 0, 100) != 100)
    {
        fputs("Clamp boundary test failed.\n", stderr);
        return EXIT_FAILURE;
    }

    puts("Clamp boundary test passed.");
    return EXIT_SUCCESS;
}
