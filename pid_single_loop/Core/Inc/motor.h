#ifndef __MOTOR_H
#define __MOTOR_H

#include "main.h"




void Motor_Init(void);
void Motor_direction(uint8_t direction);
void Motor_speed(uint16_t pwm_duty);
void Motor_GetSpeed(int16_t *actual);

#endif /* __MOTOR_H */