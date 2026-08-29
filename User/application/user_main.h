#ifndef USER_MAIN_H
#define USER_MAIN_H

#include "main.h"
#include "pid.h"

extern PID_t omegaX_pid;
extern PID_t omegaY_pid;
extern PID_t omegaZ_pid;

void user_Init();
void user_Loop();

extern uint8_t flight_allowed;

#endif // USER_MAIN_H