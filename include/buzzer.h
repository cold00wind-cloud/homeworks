#pragma once
#include "stm32f4xx_hal.h"
#include <stdbool.h>

typedef struct {
    TIM_HandleTypeDef htim;
    uint32_t channel;
    GPIO_TypeDef *port;
    uint16_t pin;
    uint32_t lastOn;
} Buzzer;

void buzzer_init(Buzzer *buzzer);
void buzzer_tone(Buzzer *bz, int freq_hz);
void buzzer_off(Buzzer *bz);
