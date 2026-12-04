#include "stm32f4xx_hal.h"
#include <stdbool.h>
#include "buzzer.h"
#include "config.h"

void buzzer_init(Buzzer *bz){
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_TIM2_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};
    TIM_OC_InitTypeDef oc = {0};

    g.Pin = bz->pin;
    g.Mode = GPIO_MODE_AF_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    g.Alternate = GPIO_AF1_TIM2;
    HAL_GPIO_Init(bz->port, &g);

    bz->htim.Instance = TIM2;
    bz->htim.Init.Prescaler = PWM_PSC - 1; /* 16 MHz / 16 = 1 MHz */
    bz->htim.Init.CounterMode = TIM_COUNTERMODE_UP;
    bz->htim.Init.Period = PWM_ARR; /* 1 MHz / 1000 = 1 kHz */
    bz->htim.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    bz->htim.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    HAL_TIM_PWM_Init(&bz->htim);

    oc.OCMode = TIM_OCMODE_PWM1;
    oc.Pulse = 0;
    oc.OCPolarity = TIM_OCPOLARITY_HIGH;
    oc.OCFastMode = DISABLE;
    HAL_TIM_PWM_ConfigChannel(&bz->htim, &oc, bz->channel);

    __HAL_TIM_CLEAR_FLAG(&bz->htim, TIM_FLAG_UPDATE);
    HAL_TIM_PWM_Start(&bz->htim, bz->channel);
}

void buzzer_tone(Buzzer *bz, int freq_hz){
    if (0 == freq_hz)
    {
        HAL_TIM_PWM_Stop(&bz->htim, bz->channel);
        return;
    }

    uint32_t f_clk = TIM_FREQ_HZ;
    uint32_t psc = PWM_PSC - 1;
    uint32_t arr = (f_clk / (psc + 1)) / freq_hz - 1;

    __HAL_TIM_SET_AUTORELOAD(&bz->htim, arr);
    __HAL_TIM_SET_COMPARE(&bz->htim, bz->channel, arr / 2);
    __HAL_TIM_SET_COUNTER(&bz->htim, 0);
    HAL_TIM_PWM_Start(&bz->htim, bz->channel);
}


void buzzer_off(Buzzer *bz){
    buzzer_tone(bz, 0);
}