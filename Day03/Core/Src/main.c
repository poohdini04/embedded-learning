#include "main.h"
#include "timers.h"

volatile uint32_t lab_ready;

int main(void)
{
    SystemCoreClockUpdate();
    if (HAL_Init() != HAL_OK)
    {
        Error_Handler();
    }

    LabTimers_Init();

    /* TODO Day 03: enable DWT before starting the timing experiment. */
    LabTimers_Start();
    lab_ready = 1U;

    while (1)
    {
        /* TODO Day 03: consume events, then compare the two sync variants. */
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *timer)
{
    if (timer->Instance == TIM2)
    {
        /* TODO Day 03: publish a TIM2 event. */
    }
    else if (timer->Instance == TIM3)
    {
        /* TODO Day 03: publish a TIM3 event. */
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}
