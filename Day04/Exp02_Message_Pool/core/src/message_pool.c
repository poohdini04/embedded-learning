
#include "message_pool.h"

/* Initialize message pool */
void message_pool_init(message_pool_t *pool)
{
    if (pool == NULL)
    {
        return;
    }

    pool->in_use_mask = 0U;
}

/* Acquire a free message slot */
message_pool_result_t message_pool_acquire(
    message_pool_t *pool,
    message_slot_t *slot)
{
    size_t i;
    uint8_t mask;

    if (pool == NULL || slot == NULL)
    {
        return MESSAGE_POOL_INVALID;
    }

    for (i = 0U; i < MESSAGE_POOL_SLOTS; i++)
    {
        mask = (uint8_t)(1U << i);

        /* Check whether the current slot is free */
        if ((pool->in_use_mask & mask) == 0U)
        {
            /* Mark the slot as occupied */
            pool->in_use_mask |= mask;

            /* Return slot number */
            *slot = (message_slot_t)i;

            /* Initialize message length */
            pool->messages[i].length = 0U;

            return MESSAGE_POOL_OK;
        }
    }

    return MESSAGE_POOL_EXHAUSTED;
}

/* Release a message slot */
message_pool_result_t message_pool_release(
    message_pool_t *pool,
    message_slot_t slot)
{
    uint8_t mask;

    if (pool == NULL)
    {
        return MESSAGE_POOL_INVALID;
    }

    /* Check slot validity */
    if (slot >= MESSAGE_POOL_SLOTS)
    {
        return MESSAGE_POOL_INVALID;
    }

    mask = (uint8_t)(1U << slot);

    /* Check whether the slot is already free */
    if ((pool->in_use_mask & mask) == 0U)
    {
        return MESSAGE_POOL_ALREADY_FREE;
    }

    /* Clear the occupied bit */
    pool->in_use_mask &= (uint8_t)(~mask);

    return MESSAGE_POOL_OK;
}

/* Get message address */
pool_message_t *message_pool_get(
    message_pool_t *pool,
    message_slot_t slot)
{
    if (pool == NULL)
    {
        return NULL;
    }

    if (slot >= MESSAGE_POOL_SLOTS)
    {
        return NULL;
    }

    /* Check whether the slot is occupied */
    if ((pool->in_use_mask & (uint8_t)(1U << slot)) == 0U)
    {
        return NULL;
    }

    return &pool->messages[slot];
}
