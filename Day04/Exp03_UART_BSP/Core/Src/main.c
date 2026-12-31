#include "main.h"
#include "uart_board.h"
#include "uart_bsp.h"

volatile uint32_t lab_ready;

int main(void)
{
    uint8_t rx_data[UART_BSP_TX_CAPACITY];
    size_t pending_length = 0U;

    SystemCoreClockUpdate();
    if (HAL_Init() != HAL_OK)
    {
        Error_Handler();
    }

    UartBoard_Init();
    uart_bsp_init();
    if (uart_bsp_start_rx() != UART_BSP_OK)
    {
        Error_Handler();
    }
    lab_ready = 1U;

    while (1)
    {
        uart_bsp_service();

        if (pending_length == 0U)
        {
            pending_length = uart_bsp_read(rx_data, sizeof(rx_data));
        }

        if (pending_length != 0U)
        {
            uart_bsp_result_t result = uart_bsp_send(rx_data, pending_length);

            if (result == UART_BSP_OK)
            {
                pending_length = 0U;
            }
            else if (result != UART_BSP_BUSY)
            {
                Error_Handler();
            }
            /* On BUSY, retain this batch and retry in the next iteration. */
        }
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}
