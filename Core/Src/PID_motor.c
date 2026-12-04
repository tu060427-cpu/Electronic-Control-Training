#include "PID_motor.h"
#include "main.h"
#include "motor.h"
#include <math.h>
#include <stdint.h>

/**
  *初始化PID
  */

void PID_motor_Init(PID_Motor_Typedef *PID_motor)
{
    PID_motor->location_Kp = Motor_location_Kp;

    PID_motor->Speed_Kp = Motor_Speed_Kp;
    PID_motor->Speed_Ki = Motor_Speed_Ki;

    PID_motor->current_location_error = 0.0f;

    PID_motor->current_Speed_error = 0.0f;

    PID_motor->PID_output = 0.0f;

    PID_motor->I_Speed_integral = 0.0f;
    PID_motor->MAX_I_integral = Motor_MAX_I_integral;
    PID_motor->MIN_I_integral = Motor_MIN_I_integral;

    PID_motor->MAX_PID_output = Motor_MAX_PID_output;
    PID_motor->MIN_PID_output = Motor_MIN_PID_output;
}



/**
  *PID计算
  */
float PID_output(PID_Motor_Typedef *PID_motor,Motor_Typedef *Motor)
{
    PID_motor->current_location_error = Motor->target_location - Motor->actual_location;

    if(PID_motor->current_location_error < -5 || PID_motor->current_location_error > 5)
    {
        Motor->target_speed = PID_motor->location_Kp * (float)PID_motor->current_location_error;
        if(Motor->target_speed > 1000.0f)Motor->target_speed = 1000.0f;
        if(Motor->target_speed < -1000.0f)Motor->target_speed = -1000.0f;
    }
    else 
    {
        Motor->target_speed = 0.0f;
        PID_motor->I_Speed_integral = 0.0f;
    }

    PID_motor->current_Speed_error = Motor->target_speed - Motor->actual_speed;

    float Speed_P_out = PID_motor->Speed_Kp * PID_motor->current_Speed_error;

    float PID_unsat = Speed_P_out + PID_motor->Speed_Ki * PID_motor->I_Speed_integral;
    if(fabsf(PID_unsat) < PID_motor->MAX_I_integral)
    {
        PID_motor->I_Speed_integral += PID_motor->current_Speed_error;
        if(PID_motor->I_Speed_integral > PID_motor->MAX_I_integral)
           PID_motor->I_Speed_integral = PID_motor->MAX_I_integral;
        if(PID_motor->I_Speed_integral < PID_motor->MIN_I_integral)
           PID_motor->I_Speed_integral = PID_motor->MIN_I_integral;
    }


    PID_motor->PID_output = Speed_P_out + PID_motor->Speed_Ki * PID_motor->I_Speed_integral;


    if(PID_motor->PID_output > PID_motor->MAX_PID_output)PID_motor->PID_output = PID_motor->MAX_PID_output;
    if(PID_motor->PID_output < PID_motor->MIN_PID_output)PID_motor->PID_output = PID_motor->MIN_PID_output;

    if(Motor->target_speed == 0.0f && fabsf(Motor->actual_speed) < 2.0f)
    {
        PID_motor->PID_output = 0.0f;
        PID_motor->I_Speed_integral = 0.0f;
    }

    return PID_motor->PID_output;

}


