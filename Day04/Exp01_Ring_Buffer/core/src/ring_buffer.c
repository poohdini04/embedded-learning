#include "ring_buffer.h"

void ring_buffer_init(ring_buffer_t *buffer)
{
    buffer->head = 0U;
    buffer->tail = 0U;
}

ring_buffer_result_t ring_buffer_push(ring_buffer_t *buffer, uint8_t byte)
{
    /* TODO: check space, store the byte, then publish the next head. */
    (void)buffer;
    (void)byte;
    return RING_BUFFER_TODO;
}

ring_buffer_result_t ring_buffer_pop(ring_buffer_t *buffer, uint8_t *byte)
{
    /* TODO: check for data, copy the byte, then advance tail. */
    (void)buffer;
    (void)byte;
    return RING_BUFFER_TODO;
}

size_t ring_buffer_write(ring_buffer_t *buffer, const uint8_t *source, size_t length)
{
    /* TODO: build the batch write from the single-byte push operation. */
    (void)buffer;
    (void)source;
    (void)length;
    return 0U;
}

size_t ring_buffer_read(ring_buffer_t *buffer, uint8_t *destination, size_t length)
{
    /* TODO: build the batch read from the single-byte pop operation. */
    (void)buffer;
    (void)destination;
    (void)length;
    return 0U;
}
