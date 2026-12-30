#include "main.h"
#include "timers.h"

volatile uint32_t lab_ready;
volatile uint32_t counter;
volatile uint32_t irq_hits,counter_snapshot,irq_snapshot;
int main(void)
{
    SystemCoreClockUpdate();
    if (HAL_Init() != HAL_OK)
    {
        Error_Handler();
    }

    LabTimers_Init();
    LabTimers_Start();
    lab_ready = 1U;
		for(int i = 0;i < 100000;i++)
		{
			counter++;
		}
		uint32_t saved_primask = __get_PRIMASK(); //get_primask读出当前状态
		__disable_irq();//把primask设为1，让tim3暂时无法插进两次读取之间
		counter_snapshot = counter;
		irq_snapshot = irq_hits;
		__set_PRIMASK(saved_primask);//把保存的状态写回去
		__NOP();
    while (1)
    {
        /* TODO: run one fixed-count batch and capture the final snapshot. */
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *timer)
{
    if (timer->Instance == TIM3)
    {
        counter++;
				irq_hits++;/* TODO: update the shared counter and the TIM3-only reference count. */
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}
