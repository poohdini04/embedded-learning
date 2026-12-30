#include "ring_buffer.h"
#include "uart_board.h"
#include "uart_bsp.h"

static ring_buffer_t rx_buffer;

void uart_bsp_init(void)
{
    ring_buffer_init(&rx_buffer);
}

uart_bsp_result_t uart_bsp_start_rx(void)
{
    /* TODO: arm a one-byte receive using storage that outlives this call. */
    return UART_BSP_TODO;
}

size_t uart_bsp_read(uint8_t *destination, size_t capacity)
{
    /* TODO: take pending bytes with a short foreground critical section. */
    (void)destination;
    (void)capacity;
    return 0U;
}

uart_bsp_result_t uart_bsp_send(const uint8_t *source, size_t length)
{
    /* TODO: validate length, claim the TX buffer, copy data and launch TX IT. */
    (void)source;
    (void)length;
    return UART_BSP_TODO;
}

void uart_bsp_service(void)
{
    /* TODO: handle any requested RX recovery in the main loop. */
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *uart)
{
    /* TODO: push the received byte, count a full buffer and arm the next byte. */
    (void)uart;
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *uart)
{
    /* TODO: release the in-flight TX buffer. */
    (void)uart;
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *uart)
{
    /* TODO: record the error, including ORE, and request RX recovery. */
    (void)uart;
}
