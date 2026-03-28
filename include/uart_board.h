#ifndef UART_BOARD_H
#define UART_BOARD_H

#include "stm32f4xx_hal.h"
#include <stddef.h>

extern UART_HandleTypeDef huart1;

void Uart_Init(void);
void Uart_Send(const uint8_t *data, size_t len);

#endif
