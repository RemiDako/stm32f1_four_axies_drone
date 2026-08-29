#include "imu.h"
#include "QMI8658.h"
#include "arm_math.h"
#include "bsp_dwt.h"
#include "user_lib.h"
#include "Store.h"

#define twoKp 5.5f
#define twoKi 0.01f

static QMI8658_Data_t QMI8658; // IMU原始数据
static IMU_Data_t ImuData; // IMU处理后的数据
static float roll, pitch, yaw; // IMU处理后的数据
static float AccX, AccY, AccZ, GyroX, GyroY, GyroZ; // 滤波数据
static float theta_m, phi_m;
static float dt = 0.001f;
static float q[4] = {1.0f, 0.0f, 0.0f, 0.0f}; // 四元数
static float integralFBx = 0.0f,  integralFBy = 0.0f, integralFBz = 0.0f;	// integral error terms scaled by Ki
static float gyro_offset[3] = {0};
static float acc_offset[3] = {0};


static float InvSqrt(float num)
{
	float halfx = 0.5f * num;
	float y = num;
	long i = *(long*)&y;
	i = 0x5f375a86 - (i >> 1); 
 
	y = *(float*)&i;
	y = y * (1.5f - (halfx * y * y));
	y = y * (1.5f - (halfx * y * y));
	
	return y;     
}

static void QuaternionInit(float ax, float ay, float az)
{
    // 由加速度计的值转化为Z-Y-X欧拉角
	float phi = atan2(-ax, sqrt(az * az + ay * ay));
	float theta = atan2(ay, az);
	float psi = 0;
	
	float a = psi * 0.5f, b = phi * 0.5f, g = theta * 0.5f;
	float ca = mcos(a), sa = msin(a);
	float cb = mcos(b), sb = msin(b);
	float cg = mcos(g), sg = msin(g);
	
	q[0] = ca*cb*cg + sa*sb*sg;
	q[1] = ca*cb*sg - sa*sb*cg;
	q[2] = ca*sb*cg + sa*cb*sg;
	q[3] = sa*cb*cg - ca*sb*sg;
	
	float norm = InvSqrt(q[0]*q[0] + q[1]*q[1] + q[2]*q[2] + q[3]*q[3]);
	q[0] *= norm; q[1] *= norm; q[2] *= norm; q[3] *= norm;
}

// IMU初始化
IMU_Data_t* IMU_Init(void)
{
    QMI8658_Init();
    for (uint8_t i = 0; i < 100; i++)
    {
        DWT_Delay(0.01);
        QMI8658_GetData(&QMI8658);
        gyro_offset[0] += QMI8658.GyroX;
        gyro_offset[1] += QMI8658.GyroY;
        gyro_offset[2] += QMI8658.GyroZ;
    }
    gyro_offset[0] /= 100;
    gyro_offset[1] /= 100;
    gyro_offset[2] /= 100;

    acc_offset[0] = (float)(((int16_t)Store_Data[1]) / 10000.0f);
    acc_offset[1] = (float)(((int16_t)Store_Data[2]) / 10000.0f);
    acc_offset[2] = (float)(((int16_t)Store_Data[3]) / 10000.0f);

    ImuData.AccX = QMI8658.AccX - acc_offset[0];
    ImuData.AccY = QMI8658.AccY - acc_offset[1];
    ImuData.AccZ = QMI8658.AccZ - acc_offset[2];
    QuaternionInit(AccX, AccY, AccZ);

    return &ImuData;
}

// 线性互补滤波
void linear_complementary_filter(void)
{
    QMI8658_GetData(&QMI8658); // 获取IMU原始数据

    if (QMI8658.AccX * QMI8658.AccY * QMI8658.AccZ == 0) return;

    float norm = InvSqrt(QMI8658.AccX * QMI8658.AccX + QMI8658.AccY * QMI8658.AccY + QMI8658.AccZ * QMI8658.AccZ);
    QMI8658.AccX *= norm;
    QMI8658.AccY *= norm;
    QMI8658.AccZ *= norm;

    theta_m = -asin(QMI8658.AccX); // 计算加速度计测得的角度
    phi_m = asin(QMI8658.AccY / mcos(theta_m)); // 计算加速度计测得的角度

    // 线性互补滤波
    roll = 0.98f * (roll + (QMI8658.GyroX - gyro_offset[0]) * dt) + 0.02f * phi_m;
    // roll = 0.3f * temp + 0.7f * roll;
    pitch = 0.98f * (pitch + (QMI8658.GyroY - gyro_offset[1]) * dt) + 0.02f * theta_m;
    // pitch = 0.3f * temp + 0.7f * pitch;
    yaw += (QMI8658.GyroZ - gyro_offset[2]) * dt;
}

void MahonyAHRSupdate(void)
{
    static uint32_t count = 0;
    static float DeltaT = 0.0f;
    QMI8658_GetData(&QMI8658); // 获取IMU原始数据

    AccX = (QMI8658.AccX - acc_offset[0]) * 0.2f + ImuData.AccX * 0.8f;
    AccY = (QMI8658.AccY - acc_offset[1]) * 0.2f + ImuData.AccY * 0.8f;
    AccZ = (QMI8658.AccZ - acc_offset[2]) * 0.2f + ImuData.AccZ * 0.8f;

    ImuData.AccX = AccX;
    ImuData.AccY = AccY;
    ImuData.AccZ = AccZ;

    GyroX = (QMI8658.GyroX -gyro_offset[0]) * 0.2f + ImuData.omegaX * 0.8f;
    GyroY = (QMI8658.GyroY -gyro_offset[1]) * 0.2f + ImuData.omegaY * 0.8f;
    GyroZ = (QMI8658.GyroZ -gyro_offset[2]) * 0.2f + ImuData.omegaZ * 0.8f;

    ImuData.omegaX = GyroX;
    ImuData.omegaY = GyroY;
    ImuData.omegaZ = GyroZ;

    DeltaT = DWT_GetDeltaT(&count);

    float recipNorm;
	float halfvx, halfvy, halfvz;
	float halfex, halfey, halfez;
    float qa, qb, qc;

    if (AccX * AccY * AccZ == 0) return;

    recipNorm = InvSqrt(AccX * AccX + AccY * AccY + AccZ * AccZ);
    AccX *= recipNorm;
    AccY *= recipNorm;
    AccZ *= recipNorm;

    halfvx = q[1] * q[3] - q[0] * q[2];
    halfvy = q[0] * q[1] + q[2] * q[3];
    halfvz = q[0] * q[0] - 0.5f + q[3] * q[3];

    halfex = (AccY * halfvz - AccZ * halfvy);
    halfey = (AccZ * halfvx - AccX * halfvz);
    halfez = (AccX * halfvy - AccY * halfvx);

    if(twoKi > 0.0f) {
        // integral error scaled by Ki
        // 积分过程
        integralFBx += twoKi * halfex * DeltaT;	
        integralFBy += twoKi * halfey * DeltaT;
        integralFBz += twoKi * halfez * DeltaT;
        
        // apply integral feedback
        // 应用误差补偿中的积分项
        GyroX += integralFBx;	
        GyroY += integralFBy;
        GyroZ += integralFBz;
    }
    else {
        // prevent integral windup
        // 避免为负值的Ki时积分异常饱和
        integralFBx = 0.0f;	
        integralFBy = 0.0f;
        integralFBz = 0.0f;
    }

    // Apply proportional feedback
    // 应用误差补偿中的比例项
    GyroX += twoKp * halfex;
    GyroY += twoKp * halfey;
    GyroZ += twoKp * halfez;

    // Integrate rate of change of quaternion
    // 微分方程迭代求解
	GyroX *= (0.5f * DeltaT);		// pre-multiply common factors
	GyroY *= (0.5f * DeltaT);
	GyroZ *= (0.5f * DeltaT);
	qa = q[0];
	qb = q[1];
	qc = q[2];
	q[0] += (-qb * GyroX - qc * GyroY - q[3] * GyroZ); 
	q[1] += (qa * GyroX + qc * GyroZ - q[3] * GyroY);
	q[2] += (qa * GyroY - qb * GyroZ + q[3] * GyroX);
	q[3] += (qa * GyroZ + qb * GyroY - qc * GyroX);

    // 单位化四元数 保证四元数在迭代过程中保持单位性质
	recipNorm = InvSqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
	q[0] *= recipNorm;
	q[1] *= recipNorm;
	q[2] *= recipNorm;
	q[3] *= recipNorm;

    //四元数转欧拉角
    ImuData.roll = atan2f(2.0f * (q[2] * q[3] + q[0] * q[1]), 1.0f - 2.0f * (q[1] * q[1] + q[2] * q[2]));
	ImuData.pitch = asinf(2.0f * (q[0] * q[2] - q[1] * q[3]));
    ImuData.yaw = atan2f(2.0f * (q[1] * q[2] + q[0] * q[3]), 1.0f - 2.0f*(q[2] * q[2] + q[3] * q[3]));
}

void ImuAccCalibration(void)
{
    float acc_filter[3] = {0, 0, 0};
    for (uint8_t i = 0; i < 100; i++)
    {
        DWT_Delay(0.05);
        QMI8658_GetData(&QMI8658);
        acc_filter[0] += QMI8658.AccX;
        acc_filter[1] += QMI8658.AccY;
        acc_filter[2] += QMI8658.AccZ;
    }
    acc_offset[0] = acc_filter[0] / 100.0f;
    acc_offset[1] = acc_filter[1] / 100.0f;
    acc_offset[2] = acc_filter[2] / 100.0f - 1.0f; // 减去重力加速度

    Store_Data[1] = (uint16_t)((int16_t)lroundf(acc_offset[0] * 10000.0f));
    Store_Data[2] = (uint16_t)((int16_t)lroundf(acc_offset[1] * 10000.0f));
    Store_Data[3] = (uint16_t)((int16_t)lroundf(acc_offset[2] * 10000.0f));

    Store_Save(); // 保存数据
}