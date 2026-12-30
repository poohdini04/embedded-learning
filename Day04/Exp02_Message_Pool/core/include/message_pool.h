#ifndef DAY04_MESSAGE_POOL_H
#define DAY04_MESSAGE_POOL_H

#include <stddef.h>
#include <stdint.h>

#define MESSAGE_POOL_SLOTS 4U
#define MESSAGE_PAYLOAD_SIZE 32U

typedef uint8_t message_slot_t;

typedef struct
{
    size_t length;
    uint8_t payload[MESSAGE_PAYLOAD_SIZE];
} pool_message_t;

typedef enum
{
    MESSAGE_POOL_OK = 0,
    MESSAGE_POOL_EXHAUSTED,
    MESSAGE_POOL_INVALID,
    MESSAGE_POOL_ALREADY_FREE,
    MESSAGE_POOL_TODO
} message_pool_result_t;

typedef struct
{
    pool_message_t messages[MESSAGE_POOL_SLOTS];
    uint8_t in_use_mask;
} message_pool_t;

void message_pool_init(message_pool_t *pool);
message_pool_result_t message_pool_acquire(message_pool_t *pool, message_slot_t *slot);
message_pool_result_t message_pool_release(message_pool_t *pool, message_slot_t slot);

/* The slot and returned pointer are valid only while the caller owns the slot. */
pool_message_t *message_pool_get(message_pool_t *pool, message_slot_t slot);

#endif
