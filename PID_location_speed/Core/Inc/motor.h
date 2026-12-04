#ifndef __MOTOR_H
#define __MOTOR_H

#include "main.h"
#include <stdint.h>

typedef struct
{
    int8_t Motor_Dir;
    uint16_t Motor_duty;
    int32_t actual_location;
    int32_t target_location;
    int8_t Moror_state;
    int8_t Motor_last_Dir;
    int16_t last_cnt;
    float actual_speed;
    float target_speed;
}Motor_Typedef;



void Motor_Init(Motor_Typedef *Motor);
void Motor_Dir(Motor_Typedef *Motor);
void Motor_Set_Duty_Speed(Motor_Typedef *Motor,float PID_output);
void Motor_Updata(Motor_Typedef *Motor);
void Motor_Veer(Motor_Typedef *Motor,int8_t *oled_falg,float PID_output);


#endif
