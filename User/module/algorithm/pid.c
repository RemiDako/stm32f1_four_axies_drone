#include "pid.h"

/**
 * @brief          PID计算
 * @param[in]      PID结构体
 * @param[in]      测量值
 * @param[in]      期望值
 * @retval         返回空
 */
float PIDCalculate(PID_t *pid, float measure, float target)
{
    // 保存上次的测量值和误差,计算当前error
    pid->measure = measure;
    pid->target = target;
    pid->err = pid->target - pid->measure;

    
    // 基本的pid计算,使用位置式
    pid->Pout = pid->Kp * pid->err;
    pid->Iout += pid->Ki * pid->err;
    pid->Dout = pid->Kd * (pid->err - pid->last_err);

    if (pid->Iout > pid->MaxIout) pid->Iout = pid->MaxIout;
    if (pid->Iout < -(pid->MaxIout)) pid->Iout = -(pid->MaxIout);


    pid->Output = pid->Pout + pid->Iout + pid->Dout; // 计算输出

    // 输出限幅
    if (pid->Output > pid->MaxOut) pid->Output = pid->MaxOut;
    if (pid->Output < -(pid->MaxOut)) pid->Output = -(pid->MaxOut);

    // 保存当前数据,用于下次计算
    pid->last_err = pid->err;

    return pid->Output;
}