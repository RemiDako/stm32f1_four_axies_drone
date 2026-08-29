#include "baro.h"
#include "SPA06.h"
#include "user_lib.h"
#include "bsp_dwt.h"

static SPA06_Data_t SPA06;
static Baro_Data_t BaroData;
static float baro_offset = 0.0f;
float DownAcc, DownVel, DownPos;
float DownAccCor;
static float a_forward, a_right, a_down;

Baro_Data_t* Baro_Init(void)
{
    SPA06_Init();
    DWT_Delay(0.1f);
    SPA06_GetData(&SPA06);
    baro_offset = 44330.0f * (1.0f - powf((SPA06.P) / 101325.0f, 1.0f / 5.255f));;
    return &BaroData;
}

void Baro_Update(IMU_Data_t imu_data)
{
    if (imu_data.AccZ * imu_data.AccX * imu_data.AccY == 0.0f) return;

    float SinRoll = msin(imu_data.roll);
    float CosRoll = mcos(imu_data.roll);
    float SinPitch = msin(imu_data.pitch);
    float CosPitch = mcos(imu_data.pitch);
    static uint32_t count = 0;
    static float DeltaT = 0.0f;

    // a_forward = imu_data.AccX * CosPitch + imu_data.AccY * SinRoll * SinPitch + imu_data.AccZ * CosRoll * SinPitch;
    // a_right = imu_data.AccY * CosRoll - imu_data.AccZ * SinRoll;
    float a_temp = -imu_data.AccX * SinPitch + imu_data.AccY * CosPitch * SinRoll + imu_data.AccZ * CosPitch * CosRoll;
    
    // a_forward = a_forward * 9.8f * 100.0f;
    // a_right = a_right * 9.8f * 100.0f;
    a_down = (a_temp - 1.0f) * 980.0f * 0.2f + a_down * 0.8f;

    SPA06_GetData(&SPA06);

    DeltaT = DWT_GetDeltaT(&count);
    
    float BaroAlt = 44330.0f * (1.0f - powf(SPA06.P / 101325.0f, 1.0f / 5.255f));

    float height_temp = (BaroAlt - baro_offset) * 100.0f; // 转换为厘米

    float Error = height_temp - DownPos;
				
    if (Error > 40.0f) {Error = 40.0f;}
    else if (Error < -40.0f) {Error = -40.0f;}
    
    DownAccCor += 0.0256f * Error;
    DownAcc = a_down + DownAccCor;
    
    DownVel += DownAcc * DeltaT;
    DownVel += 0.032f * Error;
    
    DownPos += DownVel * DeltaT;
    DownPos += 0.04f * Error;

    BaroData.vertical_speed = DownVel; // 速度
    BaroData.height = DownPos; // 高度
}