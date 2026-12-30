#ifndef DAY04_RING_BUFFER_H
#define DAY04_RING_BUFFER_H

#include <stddef.h>
#include <stdint.h>

#define RING_BUFFER_SLOTS 8U
#define RING_BUFFER_CAPACITY (RING_BUFFER_SLOTS - 1U)

typedef enum
{
    RING_BUFFER_OK = 0,
    RING_BUFFER_EMPTY,
    RING_BUFFER_FULL,
    RING_BUFFER_INVALID,
    RING_BUFFER_TODO
} ring_buffer_result_t;

typedef struct
{
    uint8_t bytes[RING_BUFFER_SLOTS];
    size_t head;
    size_t tail;
} ring_buffer_t;

/* One producer and one consumer. The caller serializes shared-context access. */
void ring_buffer_init(ring_buffer_t *buffer);
ring_buffer_result_t ring_buffer_push(ring_buffer_t *buffer, uint8_t byte);
ring_buffer_result_t ring_buffer_pop(ring_buffer_t *buffer, uint8_t *byte);

/* Return bytes transferred. A zero-length request makes no changes. */
size_t ring_buffer_write(ring_buffer_t *buffer, const uint8_t *source, size_t length);
size_t ring_buffer_read(ring_buffer_t *buffer, uint8_t *destination, size_t length);

#endif
