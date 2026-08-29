#ifndef PID_H
#define PID_H

#include "main.h"

typedef struct
{
    float Kp;
    float Ki;
    float Kd;
    float MaxOut;

    float measure;
    float target;
    float err;
    float last_err;

    float Pout;
    float Iout;
    float Dout;

    float MaxIout;

    float Output;
} PID_t;

float PIDCalculate(PID_t *pid, float measure, float target);

#endif