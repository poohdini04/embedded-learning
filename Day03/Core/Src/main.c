#include "main.h"
#include "timers.h"

volatile uint32_t lab_ready;
volatile uint32_t tim2_phase;
volatile uint32_t tim3_seen_phase;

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
        if(tim2_phase == 2 && tim3_seen_phase != 0)
				{
					__NOP();
				}/* TODO Day 03: consume events, then compare the two sync variants. */
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *timer)
{
    if (timer->Instance == TIM2)
    {
        if(tim2_phase == 0)
				{
					int i;
					tim2_phase = 1;
					for(i = 0;i<32000;++i)
					{
						__NOP();
					}
					tim2_phase = 2;
				}
				/* TODO Day 03: publish a TIM2 event. */
    }
    else if (timer->Instance == TIM3)
    {
      if(tim2_phase != 0 && tim3_seen_phase == 0)
			{
				tim3_seen_phase = tim2_phase;
			}				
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
