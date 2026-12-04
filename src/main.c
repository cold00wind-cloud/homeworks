#include "stm32f4xx_hal.h"
#include <stdbool.h>
#include <stdio.h>
#include "config.h"
#include "notes.h"
#include "buzzer.h"
#include "player.h"

/* ---------- globals (shared with ISR context) ---------- */

UART_HandleTypeDef huart2;

/* ---------- helpers ---------- */

static void GPIO_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};

    g.Pin = GPIO_PIN_2; /* USART2 TX */
    g.Mode = GPIO_MODE_AF_PP;
    g.Pull = GPIO_PULLUP;
    g.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    g.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &g);
}

static void UART2_Init(void)
{
    __HAL_RCC_USART2_CLK_ENABLE();

    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart2);
}

void Error_Handler(void);

int main(void)
{
    HAL_Init();
    GPIO_Init();
    UART2_Init();

    static const Note song_baby_shark_and_happy_birthday[] = {
        /* ======= BABY SHARK =============*/
        {N_C4, HALF},
        {N_D4, HALF},
        {N_F4, QUARTER},
        {N_F4, QUARTER},
        {N_F4, QUARTER},
        {N_F4, EIGHTH},
        {N_F4, EIGHTH},
        {SILEN, EIGHTH},
        {N_F4, EIGHTH},
        {N_F4, QUARTER},

        {N_C4, QUARTER},
        {N_D4, QUARTER},
        {N_F4, QUARTER},
        {N_F4, QUARTER},
        {N_F4, QUARTER},
        {N_F4, EIGHTH},
        {N_F4, EIGHTH},
        {SILEN, EIGHTH},
        {N_F4, EIGHTH},
        {N_F4, QUARTER},

        {N_C4, QUARTER},
        {N_D4, QUARTER},
        {N_F4, QUARTER},
        {N_F4, QUARTER},
        {N_F4, QUARTER},
        {N_F4, EIGHTH},
        {N_F4, EIGHTH},
        {SILEN, EIGHTH},
        {N_F4, EIGHTH},
        {N_F4, QUARTER},
        
        {N_F4, QUARTER},
        {N_F4, QUARTER},
        {N_E4, WHOLE},
        
        {SILEN, WHOLE},

        /* ======= HAPPY BIRTHDAY =============*/
        {N_G4, QUARTER_D},
        {N_G4, EIGHTH},
        {N_A4, HALF},
        {N_G4, HALF},
        {N_C5, HALF},
        {N_B4, WHOLE},
        {N_G4, QUARTER_D},
        {N_G4, EIGHTH},
        {N_A4, HALF},
        {N_G4, HALF},
        {N_D5, HALF},
        {N_C5, WHOLE},
        {N_G4, QUARTER_D},
        {N_G4, EIGHTH},
        {N_G5, HALF},
        {N_E5, HALF},
        {N_C5, HALF},
        {N_B4, HALF},
        {N_A4, HALF},
        {N_F5, QUARTER_D},
        {N_F5, EIGHTH},
        {N_E5, HALF},
        {N_C5, HALF},
        {N_D5, HALF},
        {N_C5, WHOLE_D},


    };

    Buzzer buzzer = {
        .htim = {0},
        .channel = TIM_CHANNEL_2,
        .port = GPIOA,
        .pin = LED_PIN,
        .lastOn = 0,
    };

    Player player = {
        .bz = &buzzer,
        .index = 0,
        .count = sizeof(song_baby_shark_and_happy_birthday) / sizeof(Note),
        .phase = PH_START,
        .song = song_baby_shark_and_happy_birthday};

    buzzer_init(&buzzer);

    setvbuf(stdout, NULL, _IONBF, 0); /* no buffering: text appears immediately */
    while (1)
    {
        player_update(&player, HAL_GetTick());
    }
}

/* ---------------- Interrupt handlers ---------------- */

void SysTick_Handler(void)
{
    HAL_IncTick();
}

int _write(int fd, char *ptr, int len)
{
    (void)fd;
    HAL_UART_Transmit(&huart2, (uint8_t *)ptr, (uint16_t)len, HAL_MAX_DELAY);
    return len;
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}