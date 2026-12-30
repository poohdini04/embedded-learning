#include "timers.h"
volatile uint32_t isr_examples;
volatile uint32_t isr_max_cycles;
void TIM3_IRQHandler(void)
{
    /* TODO: capture the starting DWT cycle count. */
		uint32_t start = DWT->CYCCNT;
    HAL_TIM_IRQHandler(&htim3);
		uint32_t elapsed = DWT->CYCCNT - start;
		
		isr_examples++;
		if(elapsed > isr_max_cycles)
		{
			isr_max_cycles = elapsed;
		}
		if (isr_examples == 1000U)
    {
        __HAL_TIM_DISABLE_IT(&htim3, TIM_IT_UPDATE);
    }
    /* TODO: capture the ending count and save the elapsed cycles. */
}
