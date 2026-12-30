#include "main.h"
#include "timers.h"

#define WORK_IN_ISR 0

volatile uint32_t lab_ready;
volatile uint32_t dwt_ready;

static const volatile uint32_t input[8] = {
	1,2,3,4,5,6,7,8
};

volatile uint32_t work_result,handled,pending,dropped;

static void DoWork(void)
{
	uint32_t sum = 0;
	for(int i = 0;i < 8;++i)
	{
		sum += input[i];
	}
	work_result = sum;
	handled++;
}

static uint32_t DWT_Init(void)
{
    uint32_t start;

    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    if ((DWT->CTRL & DWT_CTRL_NOCYCCNT_Msk) != 0U)
    {
        return 0U;
    }

    DWT->CYCCNT = 0U;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    __DSB();
    __ISB();
    start = DWT->CYCCNT;
    __NOP();
    __NOP();
    __NOP();
    return DWT->CYCCNT != start;
}

int main(void)
{
    SystemCoreClockUpdate();
    if (HAL_Init() != HAL_OK)
    {
        Error_Handler();
    }

    LabTimers_Init();
    dwt_ready = DWT_Init();
    if (dwt_ready == 0U)
    {
        Error_Handler();
    }

    LabTimers_Start();
    lab_ready = 1U;

    while (1)
    {
       #if !WORK_IN_ISR
    uint32_t saved = __get_PRIMASK();
    __disable_irq();

    uint32_t event_ready = pending;
    if (event_ready != 0U)
    {
        pending--;
    }

    __set_PRIMASK(saved);

    if (event_ready != 0U)
    {
        DoWork();
    }
#endif /* TODO: run the deferred workload and display or snapshot measurements. */
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *timer)
{
    if (timer->Instance == TIM3)
    {
#if WORK_IN_ISR
					DoWork();
#else 
				if(pending < 8)
				{
					pending++;
				}
				else
				{
					dropped++;
				}
#endif
			/* TODO: run the direct workload or post the same workload for the main loop. */
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}
