#include "ring_buffer.h"

void ring_buffer_init(ring_buffer_t *buffer)
{
    buffer->head = 0U;
    buffer->tail = 0U;
}

ring_buffer_result_t ring_buffer_push(ring_buffer_t *buffer, uint8_t byte)
{
    /* TODO: check space, store the byte, then publish the next head. */
    size_t next_head = (buffer->head + 1) % RING_BUFFER_SLOTS;
    if(next_head == buffer->tail)
    {
        return RING_BUFFER_FULL;
    }
    buffer->bytes[buffer->head] = byte;
    buffer->head = next_head;
    return RING_BUFFER_OK;
}

ring_buffer_result_t ring_buffer_pop(ring_buffer_t *buffer, uint8_t *byte)
{
    /* TODO: check for data, copy the byte, then advance tail. */
    if(buffer->head == buffer->tail)
    {
        return RING_BUFFER_EMPTY;
    }
    *byte = buffer->bytes[buffer->tail];
    buffer->tail = (buffer->tail + 1) % RING_BUFFER_SLOTS;

    return RING_BUFFER_OK;
}

size_t ring_buffer_write(ring_buffer_t *buffer, const uint8_t *source, size_t length)
{
    /* TODO: build the batch write from the single-byte push operation. */
    size_t written = 0;
    if(buffer == NULL || source == NULL)
    {
        return 0;
    }
    while(written < length)
    {
        if(ring_buffer_push(buffer,source[written]) != RING_BUFFER_OK)
        {
            break;
        }
        written++;
    }

    return written;
}

size_t ring_buffer_read(ring_buffer_t *buffer, uint8_t *destination, size_t length)
{
    /* TODO: build the batch read from the single-byte pop operation. */
    size_t received = 0;
    if(buffer == NULL || destination == NULL)
    {
        return 0;
    }
    while(received < length)
    {
        if(ring_buffer_pop(buffer,&destination[received]) != RING_BUFFER_OK)
        {
            break;
        }
        received++;
    }
    return received;
}
