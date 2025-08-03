#ifndef __Task_App_h
#define __Task_App_h

#include "bsp_system.h"

extern int16_t Data_MotorEncoder[2];

void tracer_Init(void);
void Task_Tracker(void);
void Task_GraySensor(void);
#endif