#ifndef BARO_H
#define BARO_H

#include "main.h"
#include "imu.h"

typedef struct
{
    float height;
    float vertical_speed;
} Baro_Data_t;

Baro_Data_t* Baro_Init(void);
void Baro_Update(IMU_Data_t imu_data);

#endif // BARO_H