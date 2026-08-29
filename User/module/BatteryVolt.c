#include "BatteryVolt.h"                  // Device header
#include "adc.h"
#include "user_lib.h"

static float battery_voltage = 0.0f; // 电池电压
static float battery_voltage_buffer[10] = {0.0f}; // 电池电压缓冲区
static uint32_t adc_buffer; // ADC缓冲区 

float* BatteryVoltInit(void)
{
	HAL_ADCEx_Calibration_Start(&hadc1);
	HAL_ADC_Start_DMA(&hadc1, &adc_buffer, 1);
	return &battery_voltage;
}

void BatteryVoltUpdate(void)
{
	HAL_ADC_Start_DMA(&hadc1, &adc_buffer, 1);
}


void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	if (hadc->Instance == ADC1)
	{
		battery_voltage = AverageFilter((float)adc_buffer / 4095.0f * 3.3f * 2.0f, battery_voltage_buffer, 10);
		// HAL_ADC_Start_DMA(&hadc1, &adc_buffer, 1);
	}
}