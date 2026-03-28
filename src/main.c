/*
 * Two-player reaction game (Black Pill F401).
 * PA0 = right button, PA1 = left button (active low, pull-up).
 * PA2 = green LED (right), PA3 = blue LED (left).
 * Serial: USART1 PA9 TX / PA10 RX @ 115200 (USB–TTL: adapter RX→PA9, TX→PA10, GND).
 */
#include <stdio.h>

#include "stm32f4xx_hal.h"

#include "board.h"
#include "system_clock.h"
#include "uart_board.h"

static void game_gpio_init(void)
{
    GPIO_InitTypeDef g = {0};

    g.Pin = BOARD_BTN_RIGHT_PIN | BOARD_BTN_LEFT_PIN;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_PULLUP;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BOARD_BTN_RIGHT_PORT, &g);

    g.Pin = BOARD_LED_GREEN_PIN | BOARD_LED_BLUE_PIN;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BOARD_LED_GREEN_PORT, &g);

    HAL_GPIO_WritePin(BOARD_LED_GREEN_PORT, BOARD_LED_GREEN_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(BOARD_LED_BLUE_PORT, BOARD_LED_BLUE_PIN, GPIO_PIN_RESET);
}

static void leds_go_on(void)
{
    HAL_GPIO_WritePin(BOARD_LED_GREEN_PORT, BOARD_LED_GREEN_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(BOARD_LED_BLUE_PORT, BOARD_LED_BLUE_PIN, GPIO_PIN_SET);
}

static void leds_off(void)
{
    HAL_GPIO_WritePin(BOARD_LED_GREEN_PORT, BOARD_LED_GREEN_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(BOARD_LED_BLUE_PORT, BOARD_LED_BLUE_PIN, GPIO_PIN_RESET);
}

static void led_flash_winner(uint8_t who)
{
    GPIO_TypeDef *port;
    uint16_t pin;

    if (who == 1U)
    {
        port = BOARD_LED_BLUE_PORT;
        pin = BOARD_LED_BLUE_PIN;
    }
    else
    {
        port = BOARD_LED_GREEN_PORT;
        pin = BOARD_LED_GREEN_PIN;
    }

    for (uint32_t i = 0U; i < 6U; i++)
    {
        HAL_GPIO_TogglePin(port, pin);
        HAL_Delay(120);
    }
    leds_off();
}

static uint32_t prng_next(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13U;
    x ^= x >> 17U;
    x ^= x << 5U;
    *state = x;
    return x;
}

static uint32_t random_delay_ms(uint32_t *rng)
{
    uint32_t span = BOARD_REACTION_DELAY_MAX_MS - BOARD_REACTION_DELAY_MIN_MS + 1U;
    return BOARD_REACTION_DELAY_MIN_MS + (prng_next(rng) % span);
}

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    Uart_Init();

    __HAL_RCC_GPIOA_CLK_ENABLE();

    game_gpio_init();

    uint32_t rng = HAL_GetTick() ^ 0xA5A5A5A5U;

    printf("\r\n--- Reaction game ---\r\n");
    printf("LEFT = PA1 (blue LED), RIGHT = PA0 (green LED).\r\n");
    printf("Wait for BOTH LEDs ON, then press your button first.\r\n\r\n");

    for (;;)
    {
        printf("Get ready...\r\n");
        leds_off();
        HAL_Delay(random_delay_ms(&rng));

        uint32_t t_go = HAL_GetTick();
        leds_go_on();

        uint8_t winner = 0U;
        for (;;)
        {
            uint8_t r = (HAL_GPIO_ReadPin(BOARD_BTN_RIGHT_PORT, BOARD_BTN_RIGHT_PIN) == GPIO_PIN_RESET) ? 1U : 0U;
            uint8_t l = (HAL_GPIO_ReadPin(BOARD_BTN_LEFT_PORT, BOARD_BTN_LEFT_PIN) == GPIO_PIN_RESET) ? 1U : 0U;

            if (r != 0U && l != 0U)
            {
                winner = 3U;
                break;
            }
            if (r != 0U)
            {
                winner = 2U;
                break;
            }
            if (l != 0U)
            {
                winner = 1U;
                break;
            }
        }

        uint32_t reaction_ms = HAL_GetTick() - t_go;
        leds_off();

        if (winner == 1U)
        {
            printf("LEFT wins!  %lu ms\r\n", (unsigned long)reaction_ms);
            led_flash_winner(1U);
        }
        else if (winner == 2U)
        {
            printf("RIGHT wins!  %lu ms\r\n", (unsigned long)reaction_ms);
            led_flash_winner(2U);
        }
        else
        {
            printf("TIE (both)  %lu ms\r\n", (unsigned long)reaction_ms);
            leds_go_on();
            HAL_Delay(200);
            leds_off();
        }

        HAL_Delay(1500);
    }
}
