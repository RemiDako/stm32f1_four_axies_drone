#include "main.h"                  // Device header
#include "LED.h"

uint8_t LED_FlashFlag[5];

void LED_Init(void)
{
	
}

void LED_SetMode(uint8_t n, uint8_t Mode)
{
	if (Mode == LED_FLASH)
	{
		LED_FlashFlag[n] = 1;
	}
	else
	{
		LED_FlashFlag[n] = 0;
		LED_Set(n, Mode);
	}
}

void LED_Set(uint8_t n, uint8_t ON_OFF)
{
	if (n == 1)
	{
		HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, (GPIO_PinState)(!ON_OFF));
	}
	else if (n == 2)
	{
		HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, (GPIO_PinState)(!ON_OFF));
	}
	else if (n == 4)
	{
		HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, (GPIO_PinState)(!ON_OFF));
	}
	else if (n == 3)
	{
		HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin, (GPIO_PinState)(!ON_OFF));
	}
}

void LED_Tick(void)
{
	static uint16_t Count;
	
	Count ++;
	Count %= 500;
	
	for (uint8_t i = 1; i <= 4; i ++)
	{
		if (LED_FlashFlag[i])
		{
			if (Count < 250)
			{
				LED_Set(i, LED_ON);
			}
			else
			{
				LED_Set(i, LED_OFF);
			}
		}
			
	}
}
