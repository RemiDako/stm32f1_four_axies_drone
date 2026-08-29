#ifndef __SERIAL_H
#define __SERIAL_H

#include <stdio.h>
#include "main.h"

void Serial_Init(void);
void Serial_Send(uint8_t* data, uint16_t size);
// void Serial_SendArray(uint8_t *Array, uint16_t Length);
// void Serial_SendString(char *String);
// void Serial_SendNumber(uint32_t Number, uint8_t Length);
// void Serial_Printf(char *format, ...);

// void Serial_ChangeMode(uint8_t Mode);

#endif
