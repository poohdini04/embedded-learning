#ifndef DAY03_TIMER_H
#define DAY03_TIMER_H

#include "stm32f4xx_hal.h"

extern TIM_HandleTypeDef htim3;

void LabTimers_Init(void);
void LabTimers_Start(void);

#endif
