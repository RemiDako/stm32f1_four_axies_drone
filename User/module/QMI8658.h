#ifndef __QMI8658_H
#define __QMI8658_H

#include "main.h"

typedef struct
{
	float AccX;
	float AccY;
	float AccZ;
	float GyroX;
	float GyroY;
	float GyroZ;
} QMI8658_Data_t;

void QMI8658_Init(void);
uint8_t QMI8658_GetID(void);
void QMI8658_GetData(QMI8658_Data_t *data);

#endif
