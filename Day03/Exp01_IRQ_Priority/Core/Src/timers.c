#include "main.h"
#include "timers.h"

TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;

/* APB1 timer clock is 16 MHz after reset. PSC = 15 gives a 1 MHz counter. */
static void BaseTimerInit(TIM_HandleTypeDef *timer, TIM_TypeDef *instance,
                          uint32_t reload)
{
    timer->Instance = instance;
    timer->Init.Prescaler = 15U;
    timer->Init.CounterMode = TIM_COUNTERMODE_UP;
    timer->Init.Period = reload;
    timer->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    timer->Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    if (HAL_TIM_Base_Init(timer) != HAL_OK)
    {
        Error_Handler();
    }
}

void LabTimers_Init(void)
{
    __HAL_RCC_TIM2_CLK_ENABLE();
    __HAL_RCC_TIM3_CLK_ENABLE();

    BaseTimerInit(&htim2, TIM2, 9999U);
    BaseTimerInit(&htim3, TIM3, 999U);

    HAL_NVIC_SetPriority(TIM2_IRQn, 5U, 0U);
    HAL_NVIC_SetPriority(TIM3_IRQn, 5U, 0U);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
    HAL_NVIC_EnableIRQ(TIM3_IRQn);
}

void LabTimers_Start(void)
{
    /* Base initialization can set UIF. Begin with the first timed update. */
    __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);
    __HAL_TIM_CLEAR_FLAG(&htim3, TIM_FLAG_UPDATE);

    if (HAL_TIM_Base_Start_IT(&htim2) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_TIM_Base_Start_IT(&htim3) != HAL_OK)
    {
        Error_Handler();
    }
}
