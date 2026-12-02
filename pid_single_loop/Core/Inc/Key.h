#ifndef __KEY_H
#define __KEY_H

#include "main.h"

#define MAX_CNT 70.0f
#define MIN_CNT -70.0f
#define ALTER_CNT 10.0f

typedef struct
{
    uint8_t key_signal;
    uint32_t current_time;
} Key_Typedef;

void Key_augment(Key_Typedef *key, volatile float *target);
void Key_reduce(Key_Typedef *key, volatile float *target);

#endif 
