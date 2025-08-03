#ifndef SYSTICK_H
#define SYSTICK_H

#include "bsp_system.h"
void SysTick_Handler(void);
uint32_t TIL_GetTick();//自编TI-Libary
extern volatile uint32_t uwTick;

#endif