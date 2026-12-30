#ifndef DAY04_UART_BOARD_H
#define DAY04_UART_BOARD_H

#include "stm32f4xx_hal.h"

extern UART_HandleTypeDef huart1;

void UartBoard_Init(void);

#endif
