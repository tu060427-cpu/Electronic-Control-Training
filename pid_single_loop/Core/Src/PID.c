#include "main.h"
#include "motor.h"
#include <stdint.h>
#include "PID.h"
#include "math.h"

//初始化PID
void PID_Init(PID_Typedef *pid, float Kp, float Ki, float Kd, float Max_output, float Min_output)
{
    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;

    pid->Pout = 0.0f;
    pid->Iout = 0.0f;
    pid->Dout = 0.0f;

    pid->error = 0.0f;
    pid->last_error = 0.0f;
    pid->last_last_error = 0.0f;

    pid->Delat_output = 0.0f;

    pid->output = 0.0f;

    pid->Max_output = Max_output;
    pid->Min_output = Min_output;
}

//PID计算
float PID_Calculate(PID_Typedef *pid, float target, float actual)
{
    pid->error = target - actual;

    pid->Pout = pid->Kp * (pid->error - pid->last_error);
    pid->Iout = pid->Ki * pid->error;
    pid->Dout = pid->Kd * (pid->error - 2 * pid->last_error + pid->last_last_error);


    pid->Delat_output = pid->Pout + pid->Iout + pid->Dout;

    pid->output += pid->Delat_output;
    if (pid->output > pid->Max_output)
        pid->output = pid->Max_output;
    else if (pid->output < pid->Min_output)
        pid->output = pid->Min_output;

    if(target == 0.0f && fabsf(actual) <= 5.0f)
    {
        pid->output = 0.0f;
    }

    

    pid->last_last_error = pid->last_error;
    pid->last_error = pid->error;

    return pid->output;
}




