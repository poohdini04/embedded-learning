#ifndef DAY04_UART_BSP_H
#define DAY04_UART_BSP_H

#include <stddef.h>
#include <stdint.h>

#define UART_BSP_TX_CAPACITY 32U

typedef enum
{
    UART_BSP_OK = 0,
    UART_BSP_BUSY,
    UART_BSP_INVALID,
    UART_BSP_ERROR
} uart_bsp_result_t;

/* Foreground API. Initialize once before arming the first receive. */
void uart_bsp_init(void);
uart_bsp_result_t uart_bsp_start_rx(void);
size_t uart_bsp_read(uint8_t *destination, size_t capacity);

/* Accept one complete message. The driver owns a copy until TX completes. */
uart_bsp_result_t uart_bsp_send(const uint8_t *source, size_t length);

/* Call from the main loop for deferred error recovery. */
void uart_bsp_service(void);

#endif
