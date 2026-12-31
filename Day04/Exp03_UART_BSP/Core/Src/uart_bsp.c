#include "ring_buffer.h"
#include "uart_board.h"
#include "uart_bsp.h"

#include <string.h>

static ring_buffer_t rx_buffer;
static uint8_t rx_byte;
static uint8_t tx_buffer[UART_BSP_TX_CAPACITY];
static volatile uint8_t tx_busy;
static volatile uint8_t rx_recovery_pending;

/* Counters are available in the Keil Watch window. */
static volatile uint32_t rx_accepted_count;
static volatile uint32_t rx_drop_count;
static volatile uint32_t rx_rearm_fail_count;
static volatile uint32_t uart_error_count;
static volatile uint32_t rx_ore_count;
static volatile uint32_t tx_busy_count;
static volatile uint32_t tx_complete_count;

static uart_bsp_result_t bsp_result(HAL_StatusTypeDef status)
{
    if (status == HAL_OK)
    {
        return UART_BSP_OK;
    }
    if (status == HAL_BUSY)
    {
        return UART_BSP_BUSY;
    }
    return UART_BSP_ERROR;
}

void uart_bsp_init(void)
{
    ring_buffer_init(&rx_buffer);
    tx_busy = 0U;
    rx_recovery_pending = 0U;

    rx_accepted_count = 0U;
    rx_drop_count = 0U;
    rx_rearm_fail_count = 0U;
    uart_error_count = 0U;
    rx_ore_count = 0U;
    tx_busy_count = 0U;
    tx_complete_count = 0U;
}

uart_bsp_result_t uart_bsp_start_rx(void)
{
    uint32_t primask = __get_PRIMASK();
    HAL_StatusTypeDef status;

    __disable_irq();
    status = HAL_UART_Receive_IT(&huart1, &rx_byte, 1U);
    if (status == HAL_OK)
    {
        rx_recovery_pending = 0U;
    }
    __set_PRIMASK(primask);

    return bsp_result(status);
}

size_t uart_bsp_read(uint8_t *destination, size_t capacity)
{
    size_t received = 0U;

    if (destination == NULL)
    {
        return 0U;
    }

    while (received < capacity)
    {
        uint32_t primask = __get_PRIMASK();
        ring_buffer_result_t result;

        __disable_irq();
        result = ring_buffer_pop(&rx_buffer, &destination[received]);
        __set_PRIMASK(primask);

        if (result != RING_BUFFER_OK)
        {
            break;
        }
        ++received;
    }

    return received;
}

uart_bsp_result_t uart_bsp_send(const uint8_t *source, size_t length)
{
    HAL_StatusTypeDef status;
    uint32_t primask;

    if (source == NULL || length == 0U || length > UART_BSP_TX_CAPACITY)
    {
        return UART_BSP_INVALID;
    }

    if (tx_busy != 0U)
    {
        ++tx_busy_count;
        return UART_BSP_BUSY;
    }

    tx_busy = 1U;
    memcpy(tx_buffer, source, length);

    /* Serialize HAL startup with the RX callback's use of the HAL handle. */
    primask = __get_PRIMASK();
    __disable_irq();
    status = HAL_UART_Transmit_IT(&huart1, tx_buffer, (uint16_t)length);
    if (status != HAL_OK)
    {
        tx_busy = 0U;
        if (status == HAL_BUSY)
        {
            ++tx_busy_count;
        }
    }
    __set_PRIMASK(primask);

    return bsp_result(status);
}

void uart_bsp_service(void)
{
    uint32_t primask;

    if (rx_recovery_pending == 0U)
    {
        return;
    }

    primask = __get_PRIMASK();
    __disable_irq();
    if (huart1.RxState == HAL_UART_STATE_READY)
    {
        /* Reading SR then DR clears stale RX error flags on the F411. */
        if ((huart1.Instance->SR & (USART_SR_ORE | USART_SR_FE |
                                    USART_SR_NE | USART_SR_PE)) != 0U)
        {
            __HAL_UART_CLEAR_OREFLAG(&huart1);
        }

        if (HAL_UART_Receive_IT(&huart1, &rx_byte, 1U) == HAL_OK)
        {
            rx_recovery_pending = 0U;
        }
        else
        {
            ++rx_rearm_fail_count;
        }
    }
    __set_PRIMASK(primask);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *uart)
{
    if (uart != &huart1)
    {
        return;
    }

    /* HAL can report an error after RX completion in the same IRQ.
       Rearming here would clear the error before HAL handles it. */
    if (HAL_UART_GetError(uart) != HAL_UART_ERROR_NONE)
    {
        return;
    }

    if (ring_buffer_push(&rx_buffer, rx_byte) == RING_BUFFER_OK)
    {
        ++rx_accepted_count;
    }
    else
    {
        ++rx_drop_count;
    }

    if (HAL_UART_Receive_IT(uart, &rx_byte, 1U) != HAL_OK)
    {
        ++rx_rearm_fail_count;
        rx_recovery_pending = 1U;
    }
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *uart)
{
    if (uart == &huart1)
    {
        ++tx_complete_count;
        tx_busy = 0U;
    }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *uart)
{
    if (uart != &huart1)
    {
        return;
    }

    ++uart_error_count;
    if ((HAL_UART_GetError(uart) & HAL_UART_ERROR_ORE) != 0U)
    {
        ++rx_ore_count;
    }

    if (uart->RxState == HAL_UART_STATE_READY)
    {
        rx_recovery_pending = 1U;
    }
}
