#include "timers.h"

void TIM2_IRQHandler(void)
{
    /* TODO Day 03: measure the ISR duration around the HAL dispatch. */
    HAL_TIM_IRQHandler(&htim2);
}

void TIM3_IRQHandler(void)
{
    /* TODO Day 03: record timing for the higher-priority timer. */
    HAL_TIM_IRQHandler(&htim3);
}
