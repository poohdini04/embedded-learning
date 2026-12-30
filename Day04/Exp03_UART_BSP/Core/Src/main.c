#include "main.h"
#include "uart_board.h"
#include "uart_bsp.h"

volatile uint32_t lab_ready;

int main(void)
{
    SystemCoreClockUpdate();
    if (HAL_Init() != HAL_OK)
    {
        Error_Handler();
    }

    UartBoard_Init();
    uart_bsp_init();
    lab_ready = 1U;

    /* TODO: start receiving through the BSP and check its return status. */

    while (1)
    {
        uart_bsp_service();
        /* TODO: consume RX bytes and submit an asynchronous response. */
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}
