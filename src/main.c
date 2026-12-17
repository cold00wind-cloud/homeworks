#include "stm32f4xx_hal.h"
#include <stdio.h>

volatile uint8_t button_pressed = 0;   // флаг: ISR ставить, main читає
volatile uint32_t press_time = 0;      // момент останнього натискання (ISR пише)

UART_HandleTypeDef huart2;

static void GPIO_Init(void);
static void UART2_Init(void);

int main(void)
{
    HAL_Init();          // SysTick, групи пріоритетів NVIC
    GPIO_Init();
    UART2_Init();

    uint32_t prev_press = 0;

    printf("UART ready\r\n");

    while (1)
    {
        if (button_pressed)
        {
            button_pressed = 0;
            uint32_t now = press_time;
            uint32_t time_lost = now - prev_press;
            prev_press = now;
            HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);

            printf("Time from last press: %lu ms\n", (unsigned long)time_lost);
        }
        // тут може бути будь-яка інша робота
    }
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


static void GPIO_Init(void)
{
    GPIO_InitTypeDef gpio = {0};

    // 1. Подати тактування на блоки
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_SYSCFG_CLK_ENABLE();

    // 2. LED на PC13: звичайний вихід
    gpio.Pin   = GPIO_PIN_13;
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio.Pull  = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &gpio);

    // 3. Кнопка на PA0: вхід із перериванням по спадаючому фронту
    gpio.Pin  = GPIO_PIN_0;
    gpio.Mode = GPIO_MODE_IT_FALLING;
    gpio.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &gpio);

    gpio.Pin = GPIO_PIN_2; /* USART2 TX */
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_PULLUP;
    gpio.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    gpio.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &gpio);

    // 4. Дозволити це переривання в NVIC
    HAL_NVIC_SetPriority(EXTI0_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}

// 5. Обробник: ім'я має точно збігатися з таблицею векторів
void EXTI0_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}

// 6. Твоя реакція на подію
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    static uint32_t last_tick = 0;     // static: значення живе між викликами

    if (GPIO_Pin == GPIO_PIN_0)
    {
        uint32_t now = HAL_GetTick();  // мілісекунди від старту
        if (now - last_tick > 50)
        {
            button_pressed = 1;
            press_time = now;
            last_tick = now;
        }
    }
}



// Перенаправлення printf -> USART2 (newlib викликає _write для stdout)
int _write(int file, char *ptr, int len)
{
    (void)file;
    HAL_UART_Transmit(&huart2, (uint8_t *)ptr, (uint16_t)len, HAL_MAX_DELAY);
    return len;
}

// Потрібен для HAL_Delay / HAL_GetTick, якщо в тебе немає stm32f4xx_it.c
void SysTick_Handler(void)
{
    HAL_IncTick();
}