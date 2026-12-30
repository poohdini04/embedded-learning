#include "message_pool.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    message_pool_t pool;
    message_slot_t slot;
    message_pool_result_t result;

    message_pool_init(&pool);
    result = message_pool_acquire(&pool, &slot);
    if (result != MESSAGE_POOL_OK)
    {
        fprintf(stderr, "First acquire: expected OK, got result %d.\n", (int)result);
        return EXIT_FAILURE;
    }

    /* TODO: add exhaustion, invalid release, double release and reuse checks. */
    return EXIT_SUCCESS;
}
