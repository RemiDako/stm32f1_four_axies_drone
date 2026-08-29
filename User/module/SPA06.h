#ifndef __SPA06_H
#define __SPA06_H

#include "main.h"

typedef struct
{
    float P;
    float T;
} SPA06_Data_t;

SPA06_Data_t* SPA06_Init(void);
uint8_t SPA06_GetID(void);
void SPA06_GetData(SPA06_Data_t *data);

#endif
