#include "message_pool.h"

void message_pool_init(message_pool_t *pool)
{
    pool->in_use_mask = 0U;
}

message_pool_result_t message_pool_acquire(message_pool_t *pool, message_slot_t *slot)
{
    /* TODO: find a free bit and hand out the corresponding slot. */
    (void)pool;
    (void)slot;
    return MESSAGE_POOL_TODO;
}

message_pool_result_t message_pool_release(message_pool_t *pool, message_slot_t slot)
{
    /* TODO: validate the slot and clear its in-use bit. */
    (void)pool;
    (void)slot;
    return MESSAGE_POOL_TODO;
}

pool_message_t *message_pool_get(message_pool_t *pool, message_slot_t slot)
{
    /* TODO: return the message for a valid, currently allocated slot. */
    (void)pool;
    (void)slot;
    return NULL;
}
