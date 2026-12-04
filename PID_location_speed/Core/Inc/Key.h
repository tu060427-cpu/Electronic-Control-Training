#ifndef __KEY_H
#define __KEY_H

#include "main.h"
#include <stdint.h>
#include "motor.h"

#define SET 1
#define RESET 0

typedef struct
{
    uint8_t Key_state_jia;//0:未按下  1:按下  2:松开
    uint8_t Key_state_jian;
    int8_t Key_signal_jia;
    int8_t key_signal_jian;
    int32_t current_time_jia;
    int32_t current_time_jian;
    int32_t last_time_jia;
    int32_t last_time_jian;
}Key_Typedef;

void Key_Init(Key_Typedef *Key);
void Key_scan_jia(Key_Typedef *Key,Motor_Typedef *Motor);
void Key_scan_jian(Key_Typedef *Key,Motor_Typedef *Motor);

#endif
