#include "Serial.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>
#include "User_Uart.h"

uint8_t Serial_RxPacket[100];
uint8_t Serial_RxFlag;

uint8_t RxData;
uint8_t RxMode;
uint8_t RxState;
uint8_t pRxPacket;

void Serial_Init(void)
{
	USARTServiceInit(&huart1, Serial_RxPacket, sizeof(Serial_RxPacket));
}

void Serial_Send(uint8_t* data, uint16_t size)
{
	USARTSend(&huart1, data, size);
}

// void Serial_SendArray(uint8_t *Array, uint16_t Length)
// {
// 	uint16_t i;
// 	for (i = 0; i < Length; i ++)
// 	{
// 		Serial_SendByte(Array[i]);
// 	}
// }

// void Serial_SendString(char *String)
// {
// 	uint8_t i;
// 	for (i = 0; String[i] != '\0'; i ++)
// 	{
// 		Serial_SendByte(String[i]);
// 	}
// }

// uint32_t Serial_Pow(uint32_t X, uint32_t Y)
// {
// 	uint32_t Result = 1;
// 	while (Y --)
// 	{
// 		Result *= X;
// 	}
// 	return Result;
// }

// void Serial_SendNumber(uint32_t Number, uint8_t Length)
// {
// 	uint8_t i;
// 	for (i = 0; i < Length; i ++)
// 	{
// 		Serial_SendByte(Number / Serial_Pow(10, Length - i - 1) % 10 + '0');
// 	}
// }

// int fputc(int ch, FILE *f)
// {
// 	Serial_SendByte(ch);
// 	return ch;
// }

// void Serial_Printf(char *format, ...)
// {
// 	char String[100];
// 	va_list arg;
// 	va_start(arg, format);
// 	vsprintf(String, format, arg);
// 	va_end(arg);
// 	Serial_SendString(String);
// }

// void Serial_ChangeMode(uint8_t Mode)
// {
// 	RxMode = Mode;
// 	RxState = 0;
// 	pRxPacket = 0;
// }

// void USART1_IRQHandler(void)
// {
// 	if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
// 	{
// 		RxData = USART_ReceiveData(USART1);
		
// 		if (RxMode == 0)
// 		{
// 			if (RxState == 0)
// 			{
// 				if (RxData == '[' && Serial_RxFlag == 0)
// 				{
// 					RxState = 1;
// 					pRxPacket = 0;
// 				}
// 			}
// 			else if (RxState == 1)
// 			{
// 				if (RxData == ']')
// 				{
// 					RxState = 0;
// 					Serial_RxPacket[pRxPacket] = '\0';
// 					Serial_RxFlag = 1;
// 				}
// 				else
// 				{
// 					Serial_RxPacket[pRxPacket] = RxData;
// 					pRxPacket ++;
// 				}
// 			}
// 		}
// 		else if (RxMode == 1)
// 		{
// 			if (RxState == 0 && Serial_RxFlag == 0)
// 			{
// 				if (RxData == '\r')
// 				{
// 					RxState = 1;
// 				}
// 				else
// 				{
// 					Serial_RxPacket[pRxPacket] = RxData;
// 					pRxPacket ++;
// 				}
// 			}
// 			else if (RxState == 1)
// 			{
// 				if (RxData == '\n')
// 				{
// 					RxState = 0;
// 					Serial_RxPacket[pRxPacket] = '\0';
// 					pRxPacket = 0;
// 					Serial_RxFlag = 1;
// 				}
// 			}
// 		}
		
// 		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
// 	}
// }
