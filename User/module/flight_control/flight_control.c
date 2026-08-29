#include "flight_control.h"
#include "pid.h"
#include "imu.h"
#include "user_lib.h"

// // 期望姿态角
// static float desired_roll = 0.0f;
// static float desired_pitch = 0.0f;
// static float desired_yaw = 0.0f;

// // 期望角速度
// static float desired_omegaX = 0.0f;
// static float desired_omegaY = 0.0f;
// static float desired_omegaZ = 0.0f;

// // 期望拉力和力矩
// static float desired_f = 0.0f;
// static float desired_tauX = 0.0f;
// static float desired_tauY = 0.0f;
// static float desired_tauZ = 0.0f;

// // 角速度PID参数
// static PID_t omegaX_pid;
// static PID_t omegaY_pid;
// static PID_t omegaZ_pid;

// static float K_theta[3] = {0.0f, 0.0f, 0.0f};

// static imu_measurement_t* imu_measure;

// // 水平通道控制
// void horizontal_control()
// {

// }

// // 高度通道控制
// void vertical_control()
// {

// }

// // 姿态控制
// void attitude_control()
// {
//     desired_omegaX = float_constrain(K_theta[0] * (desired_roll - imu_measure->euler[0]), -MAX_OMEGA, MAX_OMEGA);
//     desired_omegaY = float_constrain(K_theta[1] * (desired_pitch - imu_measure->euler[1]), -MAX_OMEGA, MAX_OMEGA);
//     desired_omegaZ = float_constrain(K_theta[2] * (desired_yaw - imu_measure->euler[2]), -MAX_OMEGA, MAX_OMEGA);

//     // 角速度PID控制
//     desired_tauX = PIDCalculate(&omegaX_pid, desired_omegaX, imu_measure->gyro[0]);
//     desired_tauY = PIDCalculate(&omegaY_pid, desired_omegaY, imu_measure->gyro[1]);
//     desired_tauZ = PIDCalculate(&omegaZ_pid, desired_omegaZ, imu_measure->gyro[2]);

// }