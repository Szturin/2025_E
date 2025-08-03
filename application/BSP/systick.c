#include "systick.h"
 
volatile uint32_t uwTick;

/**
* @brief 获取系统时间戳
*/
uint32_t TIL_GetTick(){
    return uwTick;
}

//滴答定时器中断
void SysTick_Handler(void)
{
    uwTick++; // 每次中断触发时增加时间戳计数
}