#ifndef IMU_H
#define IMU_H

typedef struct
{
    float roll;
    float pitch;
    float yaw;
    float omegaX;
    float omegaY;
    float omegaZ;
    float AccX;
    float AccY;
    float AccZ;
} IMU_Data_t;

IMU_Data_t* IMU_Init(void);
void linear_complementary_filter(void);
void MahonyAHRSupdate(void);
void ImuAccCalibration(void);


#endif