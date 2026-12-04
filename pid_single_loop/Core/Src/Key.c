#include "Key.h"
#include "PID.h"
#include "stm32f103xb.h"
#include "stm32f1xx_hal_gpio.h"


void Key_augment(Key_Typedef *key, volatile float *target)
{
    key->key_signal = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12);
    static uint32_t last_time = 0;
    static uint8_t key_state = 0;//0:未按下 1:按下 2:松开
    key->current_time = HAL_GetTick();
    if(key->key_signal == GPIO_PIN_SET && key_state == 0)
    {
        key_state = 1;
        last_time = key->current_time;
    }
    else if(key->key_signal == GPIO_PIN_RESET && key_state == 1)
    {
        key_state = 2;
        last_time = key->current_time;
    }
    else if(key->key_signal == GPIO_PIN_RESET && key_state == 2)
    {
        if(key->current_time - last_time > 20)
        {
            key_state = 0;
            *target += ALTER_CNT;
            if(*target > MAX_CNT) 
            {
                *target = MAX_CNT;
            }
        }
    }
}


void Key_reduce(Key_Typedef *key, volatile float *target)
{
    key->key_signal = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13);
    static uint8_t key_state = 0;//0:未按下 1:按下 2:松开
    static uint32_t last_time = 0;
    key->current_time = HAL_GetTick();
    if(key->key_signal == GPIO_PIN_SET && key_state == 0)
    {
        key_state = 1;
        last_time = key->current_time;
    }
    else if(key->key_signal == GPIO_PIN_RESET && key_state == 1)
    {
        key_state = 2;
        last_time = key->current_time;
    }
    else if(key->key_signal == GPIO_PIN_RESET && key_state == 2)
    {
        if(key->current_time - last_time > 20)
        {
            key_state = 0;
            *target -= ALTER_CNT;
            if(*target < MIN_CNT) 
            {
                *target = MIN_CNT;
            }
        }
    }
}

