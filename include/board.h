#ifndef BOARD_H
#define BOARD_H

#include "stm32f4xx_hal.h"

/* Buttons: active low (pull-up). */
#define BOARD_BTN_RIGHT_PORT GPIOA
#define BOARD_BTN_RIGHT_PIN GPIO_PIN_0
#define BOARD_BTN_LEFT_PORT GPIOA
#define BOARD_BTN_LEFT_PIN GPIO_PIN_1

/* LED outputs (active high = ON): PA2 green (right), PA3 blue (left). */
#define BOARD_LED_GREEN_PORT GPIOA
#define BOARD_LED_GREEN_PIN GPIO_PIN_2
#define BOARD_LED_BLUE_PORT GPIOA
#define BOARD_LED_BLUE_PIN GPIO_PIN_3

/* Random delay before GO (ms). */
#define BOARD_REACTION_DELAY_MIN_MS 800U
#define BOARD_REACTION_DELAY_MAX_MS 3500U

#endif
