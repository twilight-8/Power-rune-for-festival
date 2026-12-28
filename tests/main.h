#ifndef TRIAL_HOST_MAIN_H
#define TRIAL_HOST_MAIN_H
#include <stdint.h>
typedef struct { uint32_t Channel; } TIM_HandleTypeDef;
extern TIM_HandleTypeDef htim3, htim4;
#define TIM_CHANNEL_1 0u
#define TIM_CHANNEL_2 4u
#define TIM_CHANNEL_3 8u
#define TIM_CHANNEL_4 12u
#define HAL_OK 0
int HAL_TIM_PWM_Start_DMA(TIM_HandleTypeDef *, uint32_t, uint32_t *, uint16_t);
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *);
#endif
