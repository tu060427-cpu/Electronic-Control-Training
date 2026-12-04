#include "Key.h"
#include "motor.h"
#include "stm32f103xb.h"
#include "stm32f1xx.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"



void Key_Init(Key_Typedef *Key)
{
    Key->current_time_jia = 0;
    Key->current_time_jian = 0;
    Key->last_time_jia = 0;
    Key->last_time_jian = 0;
    Key->Key_signal_jia = 0;
    Key->key_signal_jian = 0;
    Key->Key_state_jia = 0;
    Key->Key_state_jian = 0;
}

void Key_scan_jia(Key_Typedef *Key,Motor_Typedef *Motor)
{
    Key->Key_signal_jia = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_12);

    Key->current_time_jia = HAL_GetTick();

    if(Key->Key_signal_jia == SET && Key->Key_state_jia == 0)
    {
        Key->Key_state_jia = 1;
        Key->last_time_jia = Key->current_time_jia;
    }
    else if(Key->Key_signal_jia == RESET && Key->Key_state_jia == 1)
    {
        Key->Key_state_jia = 2;
        Key->last_time_jia = Key->current_time_jia;
    }
    else if(Key->Key_signal_jia == RESET && Key->Key_state_jia == 2)
    {
        if(Key->current_time_jia - Key->last_time_jia > 20)
        {
            Key->Key_state_jia = 0;
            Motor->target_location += 1000;
            if(Motor->target_location > 10000)Motor->target_location = 10000;
        }
    }
}


void Key_scan_jian(Key_Typedef *Key,Motor_Typedef *Motor)
{
    Key->key_signal_jian = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_13);

    Key->current_time_jian = HAL_GetTick();

    if(Key->key_signal_jian == SET && Key->Key_state_jian == 0)
    {
        Key->Key_state_jian = 1;
        Key->last_time_jian = Key->current_time_jian;
    }
    else if(Key->key_signal_jian == RESET && Key->Key_state_jian == 1)
    {
        Key->Key_state_jian = 2;
        Key->last_time_jian = Key->current_time_jian;
    }
    else if(Key->key_signal_jian == RESET && Key->Key_state_jian == 2)
    {
        if(Key->current_time_jian - Key->last_time_jian > 20)
        {
            Key->Key_state_jian = 0;
            Motor->target_location -= 1000;
            if(Motor->target_location < -10000)Motor->target_location = -10000;
        }
    }
}

