#include "main.h"
#include "timers.h"

TIM_HandleTypeDef htim3;

void LabTimers_Init(void)
{
    __HAL_RCC_TIM3_CLK_ENABLE();

    /* Reset-time APB1 timer clock: 16 MHz / 16 / 1000 = 1 kHz. */
    htim3.Instance = TIM3;
    htim3.Init.Prescaler = 15U;
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim3.Init.Period = 999U;
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
    {
        Error_Handler();
    }

    HAL_NVIC_SetPriority(TIM3_IRQn, 2U, 0U);
    HAL_NVIC_EnableIRQ(TIM3_IRQn);
}

void LabTimers_Start(void)
{
    __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);
    if (HAL_TIM_Base_Start_IT(&htim3) != HAL_OK)
    {
        Error_Handler();
    }
}
