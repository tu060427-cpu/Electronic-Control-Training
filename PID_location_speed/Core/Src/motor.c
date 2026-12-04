#include "motor.h"
#include "stm32f103xb.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_tim.h"
#include "tim.h"
#include <stdint.h>
#include "math.h"

/**
  *初始化电机
  */  

void Motor_Init(Motor_Typedef *Motor)
{
    HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_3);
    HAL_TIM_Encoder_Start(&htim2,TIM_CHANNEL_ALL);

    __HAL_TIM_SET_COUNTER(&htim2,0);
    __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,0);

    Motor->Motor_Dir = 1;
    Motor->Motor_last_Dir = 0;
    Motor->Motor_duty = 0; 
    Motor->actual_location = 0;
    Motor->target_location = 0;
    Motor->actual_speed = 0;
    Motor->target_speed = 0;
    Motor->Moror_state = 0;
    Motor->last_cnt = 0;
}



/**
  *设置电机转动方向
  */

void Motor_Dir(Motor_Typedef *Motor)
{
    int8_t Dir = Motor->Motor_Dir;

    if(Dir == 1)
    {
        HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,GPIO_PIN_RESET);
    }
    else 
    {
        HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,GPIO_PIN_SET);
    }
}

/**
  *设置电机转动速度
  */

void Motor_Set_Duty_Speed(Motor_Typedef *Motor,float PID_output)
{
    float duty = fabsf(PID_output);

    if(duty > 999.0f)duty = 999.0f;

    Motor->Motor_duty = (uint16_t)(duty + 0.5f);

    __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,Motor->Motor_duty);
}


/**
  *读取电机位置,速度 
  */

void Motor_Updata(Motor_Typedef *Motor)
{
    int16_t cnt = (int16_t)__HAL_TIM_GET_COUNTER(&htim2);
    int16_t delta = (int16_t)(cnt - Motor->last_cnt);
    Motor->last_cnt = cnt;

    Motor->actual_location += delta;
    Motor->actual_speed = (float)delta;
}



/**
  *电机换向
  */

void Motor_Veer(Motor_Typedef *Motor,int8_t *oled_falg,float PID_output)
{
    if(Motor->Moror_state)
    {
        Motor_Dir(Motor);
        Motor->Motor_last_Dir = Motor->Motor_Dir;
        Motor->Moror_state = 0;
        *oled_falg = 1;
        return;
    }

    int8_t Now_Dir = Motor->Motor_last_Dir;
    if(PID_output > 1.0f)Now_Dir = 1;
    if(PID_output < -1.0f)Now_Dir = -1;

    if(Now_Dir != Motor->Motor_last_Dir)
    {
        Motor_Set_Duty_Speed(Motor,0.0f);
        Motor->Motor_Dir = Now_Dir;
        Motor->Moror_state = 1;
        *oled_falg = 1;
        return;
    }

    
}

