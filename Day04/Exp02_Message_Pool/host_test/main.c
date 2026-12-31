
#include "message_pool.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition, message)                 \
    do                                            \
    {                                             \
        if (!(condition))                         \
        {                                         \
            fprintf(stderr, "FAIL: %s\n", message); \
            return EXIT_FAILURE;                  \
        }                                         \
        printf("PASS: %s\n", message);            \
    } while (0)

int main(void)
{
    message_pool_t pool;
    message_slot_t slots[MESSAGE_POOL_SLOTS];
    message_slot_t extra_slot;
    message_pool_result_t result;
    pool_message_t *message;
    size_t i;

    /* 1. 初始化消息池 */
    message_pool_init(&pool);

    CHECK(pool.in_use_mask == 0U,
          "Message pool initialization");

    /* 2. 依次借出4个消息槽位 */
    for (i = 0U; i < MESSAGE_POOL_SLOTS; i++)
    {
        result = message_pool_acquire(&pool, &slots[i]);

        CHECK(result == MESSAGE_POOL_OK,
              "Acquire message slot");

        CHECK(slots[i] == i,
              "Acquire expected slot number");
    }

    /* 3. 测试借满 */
    result = message_pool_acquire(&pool, &extra_slot);

    CHECK(result == MESSAGE_POOL_EXHAUSTED,
          "Pool exhaustion");

    /* 4. 测试获取消息地址 */
    message = message_pool_get(&pool, slots[0]);

    CHECK(message != NULL,
          "Get valid message address");

    /* 5. 测试消息数据读写 */
    strcpy((char *)message->payload, "Hello Embedded Linux");

    message->length = strlen((char *)message->payload);

    CHECK(strcmp((char *)message->payload,
                 "Hello Embedded Linux") == 0,
          "Message payload write and read");

    /* 6. 测试非法槽位 */
    CHECK(message_pool_get(&pool, MESSAGE_POOL_SLOTS) == NULL,
          "Invalid slot address");

    result = message_pool_release(&pool, MESSAGE_POOL_SLOTS);

    CHECK(result == MESSAGE_POOL_INVALID,
          "Invalid slot release");

    /* 7. 测试归还槽位 */
    result = message_pool_release(&pool, slots[0]);

    CHECK(result == MESSAGE_POOL_OK,
          "Release message slot");

    /* 8. 测试重复归还 */
    result = message_pool_release(&pool, slots[0]);

    CHECK(result == MESSAGE_POOL_ALREADY_FREE,
          "Double release");

    /* 9. 测试归还后重新借出 */
    result = message_pool_acquire(&pool, &extra_slot);

    CHECK(result == MESSAGE_POOL_OK,
          "Reacquire after release");

    CHECK(extra_slot == slots[0],
          "Reuse released slot");

    /* 10. 测试归还后不能继续获取地址 */
    CHECK(message_pool_get(&pool, slots[0]) != NULL,
          "Get reacquired message address");

    printf("\nAll message pool tests passed!\n");

    return EXIT_SUCCESS;
}
