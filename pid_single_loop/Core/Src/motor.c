#include "motor.h"
#include "stm32f1xx_hal_tim.h"
#include "tim.h"


void Motor_Init(void)
{
    HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_3);
    HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);
}

void Motor_direction(uint8_t direction)
{
    if(direction == 0)
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
    }
}

void Motor_speed(uint16_t pwm_duty)
{
    if(pwm_duty > 1000)
    {
        pwm_duty = 1000;
    }
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, pwm_duty);
}


void Motor_GetSpeed(int16_t *actual)//本次脉冲数
{
    static int16_t last_count = 0;
    uint16_t current_count = __HAL_TIM_GET_COUNTER(&htim2);
    *actual = (int16_t)(current_count - last_count);
    last_count = current_count;
}

