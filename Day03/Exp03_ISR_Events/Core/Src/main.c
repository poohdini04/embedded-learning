#include "main.h"
#include "timers.h"

volatile uint32_t lab_ready;
volatile uint32_t irq_hits,pending,handled;
volatile uint32_t dropped;
volatile uint32_t pending_after_pause;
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
		
		HAL_Delay(5);
		pending_after_pause = pending;

    while (1)
    {
        uint32_t saved_primask = __get_PRIMASK();
				__disable_irq();
				uint32_t event_ready = pending;
				if(event_ready != 0)
				{
					pending--;
				}
				__set_PRIMASK(saved_primask);
				if(event_ready != 0)
				{
					handled++;
				}
			/* TODO: take pending events and run business logic in the main loop. */
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *timer)
{
    if (timer->Instance == TIM3)
    {
        irq_hits++;
				if(pending < 8)
				{
					pending++;
				}
				else
				{
					dropped++;
				}
					/* TODO: publish a timer event and update posting statistics. */
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}
