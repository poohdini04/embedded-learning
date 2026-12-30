#include "ring_buffer.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    ring_buffer_t buffer;
    ring_buffer_result_t result;

    ring_buffer_init(&buffer);
    result = ring_buffer_push(&buffer, UINT8_C(0x5A));
    if (result != RING_BUFFER_OK)
    {
        fprintf(stderr, "First push: expected OK, got result %d.\n", (int)result);
        return EXIT_FAILURE;
    }

    /* TODO: add empty, full, FIFO, wraparound and zero-length checks. */
    return EXIT_SUCCESS;
}
