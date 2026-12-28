#ifndef DAY03_TIMERS_H
#define DAY03_TIMERS_H

#include "stm32f4xx_hal.h"

extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;

void LabTimers_Init(void);
void LabTimers_Start(void);

#endif
