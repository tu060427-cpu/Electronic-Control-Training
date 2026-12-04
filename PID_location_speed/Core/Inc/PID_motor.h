#ifndef __PID_MOTOR_H
#define __PID_MOTOR_H

#include "main.h"
#include "motor.h"
#include <stdint.h>

typedef struct
{
    float location_Kp;
    float Speed_Kp;
    float Speed_Ki;

    int16_t current_location_error;

    float current_Speed_error;

    float I_Speed_integral;
    float PID_output;


    float MAX_I_integral;
    float MIN_I_integral;

    float MAX_PID_output;
    float MIN_PID_output;
}PID_Motor_Typedef;


void PID_motor_Init(PID_Motor_Typedef *PID_motor);
float PID_output(PID_Motor_Typedef *PID_motor,Motor_Typedef *Motor);

#endif
