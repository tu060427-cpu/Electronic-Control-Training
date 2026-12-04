#ifndef __PID_H
#define __PID_H

#include "main.h"
#include "stdint.h"

typedef struct
{
    float Kp;
    float Ki;
    float Kd;

    float Pout;
    float Iout;
    float Dout;

    float error;
    float last_error;
    float last_last_error;

    float Delat_output;

    float output;

    float Max_output;
    float Min_output;
} PID_Typedef;


void PID_Init(PID_Typedef *pid, float Kp, float Ki, float Kd, float Max_output, float Min_output);
float PID_Calculate(PID_Typedef *pid, float target, float actual);

#endif