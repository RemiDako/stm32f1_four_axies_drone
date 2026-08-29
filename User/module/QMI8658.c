#include "QMI8658.h"                  // Device header
#include "MyI2C.h"
#include "QMI8658_Reg.h"
#include "user_lib.h"

#define QMI8658_ADDRESS		0xD6

void QMI8658_Init(void)
{
	MyI2C_Init();
	
	MyI2C_WriteReg(QMI8658_ADDRESS, QMI8658_CTRL1, 0x60);		//通信接口、中断、芯片使能
	MyI2C_WriteReg(QMI8658_ADDRESS, QMI8658_CTRL2, 0x33);		//加速度计自测、满量程、速率
	MyI2C_WriteReg(QMI8658_ADDRESS, QMI8658_CTRL3, 0x73);		//陀螺仪自测，满量程，速率
	MyI2C_WriteReg(QMI8658_ADDRESS, QMI8658_CTRL5, 0x01);		//陀螺仪和加速度计滤波
	MyI2C_WriteReg(QMI8658_ADDRESS, QMI8658_CTRL7, 0x03);		//陀螺仪和加速度计使能
	MyI2C_WriteReg(QMI8658_ADDRESS, QMI8658_CTRL8, 0x00);		//运动检测
	MyI2C_WriteReg(QMI8658_ADDRESS, QMI8658_CTRL9, 0x00);		//控制命令
}

uint8_t QMI8658_GetID(void)
{
	return MyI2C_ReadReg(QMI8658_ADDRESS, QMI8658_WHO_AM_I);
}

void QMI8658_GetData(QMI8658_Data_t *data)
{
	uint8_t Data[12];
	
	MyI2C_ReadRegs(QMI8658_ADDRESS, QMI8658_AX_L, Data, 12);
	
	data->AccX = -(int16_t)((Data[3] << 8) | Data[2]) / 2048.0f;
	data->AccY = -(int16_t)((Data[1] << 8) | Data[0]) / 2048.0f;
	data->AccZ = (int16_t)((Data[5] << 8) | Data[4]) / 2048.0f;
	
	data->GyroX = (int16_t)((Data[9] << 8) | Data[8]) / 2880.0f * PI;
	data->GyroY = (int16_t)((Data[7] << 8) | Data[6]) / 2880.0f * PI;
	data->GyroZ = -(int16_t)((Data[11] << 8) | Data[10]) / 2880.0f * PI;
}
