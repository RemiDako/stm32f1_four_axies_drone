#include "user_main.h"
#include "User_Uart.h"
#include "tim.h"
#include "pid.h"
#include "user_lib.h"
#include "QMI8658.h"
#include "PWM.h"
#include "NRF24L01.h"
#include "imu.h"
#include "BatteryVolt.h"
#include "bsp_dwt.h"
#include "Store.h"
#include "Key.h"
#include "LED.h"
#include "baro.h"

#define MAX_OMEGA 40.0

static int8_t LH = 0;
static int8_t RH = 0;
static int8_t LV = 0;
static int8_t RV = 0;

// static uint8_t radio_txbuff[100];
// 期望姿态角
static float desired_roll = 0.0f;
static float desired_pitch = 0.0f;
static float desired_yaw = 0.0f;

// 期望角速度
static float desired_omegaX = 0.0f;
static float desired_omegaY = 0.0f;
static float desired_omegaZ = 0.0f;

static float desired_heightrate = -50.0f;
static float desired_height = 0.0f;

// 期望拉力和力矩
static float desired_f = 0.0f;
static float desired_tauX = 0.0f;
static float desired_tauY = 0.0f;
static float desired_tauZ = 0.0f;

// 角速度PID参数
PID_t omegaX_pid = {.Kp = 3.7f, .Ki = 0.02f, .Kd = 0.01f, .MaxIout = 5.0f, .MaxOut =100.0f};
PID_t omegaY_pid = {.Kp = 3.7f, .Ki = 0.02f, .Kd = 0.01f, .MaxIout = 5.0f, .MaxOut = 100.0f};
PID_t omegaZ_pid = {.Kp = 7.0f, .Ki = 0.0f, .Kd = 0.0f, .MaxIout = 5.0f, .MaxOut = 100.0f};
PID_t HeightRate_pid = {.Kp = 0.8f, .Ki = 0.1f, .Kd = 5.0f, .MaxIout = 5.0f, .MaxOut = 90.0f};

static uint32_t PWM1 = 0;
static uint32_t PWM2 = 0;
static uint32_t PWM3 = 0;
static uint32_t PWM4 = 0;

const static float K_theta[4] = {3.5f, 3.5f, 6.5f, 0.3f};

uint8_t flight_allowed = 0;

static uint16_t flight_count = 0;
static float* battery_volt;
static IMU_Data_t* imu_data;
static Baro_Data_t* baro_data;

static uint16_t remote_online = 0;
static uint8_t IsCalibrating = 0;

void user_Init()
{
	HAL_Delay(100);
	Store_Init(); // 初始化存储器
	__disable_irq();
	DWT_Init(72); // 初始化DWT
	imu_data = IMU_Init();
	battery_volt = BatteryVoltInit();
	baro_data = Baro_Init();
	PWM_Init();
	NRF24L01_Init();
	HAL_TIM_Base_Start_IT(&htim1);
	__enable_irq();
}


void user_Loop()
{
	/*数据接收*/
	if (NRF24L01_Receive() == 1)
	{
		remote_online = 1000;
		uint8_t ID = NRF24L01_RxPacket[0];
		if (ID == 0x10 || ID == 0x11)
		{
			if (ID == 0x11)
			{
				NRF24L01_TxPacket[0] = 0x12;
				NRF24L01_TxPacket[1] = 1;//FlyMode;
				*(int16_t *)&NRF24L01_TxPacket[2] = (int16_t)desired_f;//Throttle;
				*(float *)&NRF24L01_TxPacket[4] = *battery_volt;
				*(float *)&NRF24L01_TxPacket[8] = imu_data->roll * 57.3f;//Roll;
				*(float *)&NRF24L01_TxPacket[12] = imu_data->pitch * 57.3f;//Pitch;
				*(float *)&NRF24L01_TxPacket[16] = imu_data->yaw * 57.3f;//Yaw;
				*(float *)&NRF24L01_TxPacket[20] = baro_data->height;//Height;
				
				NRF24L01_Send();
			}
			LH = NRF24L01_RxPacket[1];
			LV = NRF24L01_RxPacket[2];
			RH = NRF24L01_RxPacket[3];
			RV = NRF24L01_RxPacket[4];
			uint8_t KEY = NRF24L01_RxPacket[5];

			if (KEY == 2)
			{
				flight_allowed = 0;
				LED_SetMode(1, LED_OFF);
				LED_SetMode(2, LED_OFF);
				LED_SetMode(3, LED_OFF);
				LED_SetMode(4, LED_OFF);
			}
		}
	}

	if (Key_Check(KEY_1, KEY_LONG))
	{
		Key_Clear();
		IsCalibrating = 1;
		ImuAccCalibration();
		IsCalibrating = 0;
		LED_Set(1, LED_OFF);
		LED_Set(2, LED_OFF);
		LED_Set(3, LED_OFF);
		LED_Set(4, LED_OFF);
	}

	if (*battery_volt < 2.9f) {
		flight_allowed = 2;
		LED_Set(1, LED_ON);
		LED_Set(2, LED_ON);
		LED_Set(3, LED_ON);
		LED_Set(4, LED_ON);
	}
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM1)
    {
		static uint8_t count = 0;
		count %= 20;
		count++;

		Key_Tick();
		LED_Tick();

		if (remote_online > 0)
		{
			remote_online --;
		}
		else if (remote_online == 0)
		{
		    flight_allowed = 0;
			LED_SetMode(1, LED_OFF);
			LED_SetMode(2, LED_OFF);
			LED_SetMode(3, LED_OFF);
			LED_SetMode(4, LED_OFF);
		}
		
		if (count == 19)
			BatteryVoltUpdate();

		static uint16_t led_count = 0;
		if (!IsCalibrating) // 如果正在校准，则不进行姿态更新
		{
			if (count % 2 == 0)
				MahonyAHRSupdate();

			if (count % 5 == 0)
		    	Baro_Update(*imu_data);
		}
		else
		{
			// 校准过程中，LED流水灯
			led_count++;
			LED_Set(led_count / 100 + 1, LED_ON);
			LED_Set(led_count / 100, LED_OFF);
			led_count %= 400;
		}
		

		if ((LV >= 20) && !flight_allowed)
		{
			flight_count++;
			if (flight_count >= 1000)
			{
				flight_allowed = 1;
				flight_count = 0;
				LED_SetMode(1, LED_FLASH);
				LED_SetMode(2, LED_FLASH);
				LED_SetMode(3, LED_FLASH);
				LED_SetMode(4, LED_FLASH);
				desired_heightrate = 0.0f;
			}
		}
		else
		{
			flight_count = 0;
		}


		// 若倾角过大，则停止电机
		// if (imu_data->euler[0] > 0.8 || imu_data->euler[0] < -0.8 || imu_data->euler[1] > 0.8 || imu_data->euler[1] < -0.8)
		// {
		// 	flight_allowed = 0;
		// }


		if (count % 3 == 0)
		{	
			if (flight_allowed)
			{
				if (flight_allowed == 1) {
					// desired_f = 0.8f * desired_f + 0.2f * (LV + 130.0f) / 3.5f;
					desired_heightrate = 0.8f * desired_heightrate + 0.2f * LV / 2.0f;
					desired_roll = 0.8f * desired_roll + 0.2f * RH / 300.0f;
					desired_pitch = 0.8f * desired_pitch - 0.2f * RV / 300.0f;
					desired_yaw += LH * 0.00005f;
					desired_yaw = loop_float_constrain(desired_yaw, -3.14f, 3.14f);
				}
				else if (flight_allowed == 2) {
				    desired_heightrate = 10.0f;
					desired_roll = 0.0f;
					desired_pitch = 0.0f;
				}
				

				static float yaw_diff = 0.0f;
				yaw_diff = loop_float_constrain(desired_yaw - imu_data->yaw, -3.14f, 3.14f);

				desired_omegaX = float_constrain(K_theta[0] * (desired_roll - imu_data->roll), -MAX_OMEGA, MAX_OMEGA);
				desired_omegaY = float_constrain(K_theta[1] * (desired_pitch - imu_data->pitch), -MAX_OMEGA, MAX_OMEGA);
				desired_omegaZ = float_constrain(K_theta[2] * yaw_diff, -MAX_OMEGA, MAX_OMEGA);
				// desired_heightrate = float_constrain(K_theta[3] * (desired_height - baro_data->height), -30.0f, 30.0f);


				// 角速度PID控制
				desired_tauX = PIDCalculate(&omegaX_pid, imu_data->omegaX, desired_omegaX);
				desired_tauY = PIDCalculate(&omegaY_pid, imu_data->omegaY, desired_omegaY);
				desired_tauZ = PIDCalculate(&omegaZ_pid, imu_data->omegaZ, desired_omegaZ);
				desired_f = PIDCalculate(&HeightRate_pid, baro_data->vertical_speed, desired_heightrate) + 65.0f;

				// 电机控制
				PWM1 = desired_f + desired_tauX + desired_tauY + desired_tauZ;
				PWM2 = desired_f - desired_tauX + desired_tauY - desired_tauZ;
				PWM3 = desired_f + desired_tauX - desired_tauY - desired_tauZ;
				PWM4 = desired_f - desired_tauX - desired_tauY + desired_tauZ;

				if (PWM1 < 0) {PWM1 = 0;} else if (PWM1 > 100) {PWM1 = 100;}
				if (PWM2 < 0) {PWM2 = 0;} else if (PWM2 > 100) {PWM2 = 100;}
				if (PWM3 < 0) {PWM3 = 0;} else if (PWM3 > 100) {PWM3 = 100;}
				if (PWM4 < 0) {PWM4 = 0;} else if (PWM4 > 100) {PWM4 = 100;}

				PWM_SetCompare1(PWM1);
				PWM_SetCompare2(PWM2);
				PWM_SetCompare3(PWM3);
				PWM_SetCompare4(PWM4);
			}
			else
			{
				PWM1 = 0;
				PWM2 = 0;
				PWM3 = 0;
				PWM4 = 0;

				PWM_SetCompare1(PWM1);
				PWM_SetCompare2(PWM2);
				PWM_SetCompare3(PWM3);
				PWM_SetCompare4(PWM4);

				omegaX_pid.Iout = 0;
				omegaY_pid.Iout = 0;
				omegaZ_pid.Iout = 0;
				HeightRate_pid.Iout = 0;

				desired_f = 0;
				desired_roll = 0;
				desired_pitch = 0;
				desired_yaw = imu_data->yaw;
				desired_height = baro_data->height;
			}
		}
    }
}