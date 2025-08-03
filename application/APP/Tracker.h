#ifndef __Trakcer_h
#define __Trakcer_h

#include "No_Mcu_Ganv_Grayscale_Sensor_Config.h"
#include "bsp_system.h"


#define TRACK_WIDTH 2 //循迹黑线宽度
#define TRACK_ON    1 //在黑线上
#define TRACK_OFF   0 //不在黑线

// 函数声明
bool GrayscaleTracker_Read(No_MCU_Sensor* sensor, uint8_t* tck_data, _iq* offset_ptr);

#endif
