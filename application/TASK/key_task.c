#include "key_task.h"

uint8_t system_mode  = 0;

uint8_t Key_Val,Key_Down,Key_Up,Key_Old;
uint8_t circle_N = 1;
uint8_t start_flag[5]={0};

void key_proc(void)//按键检测程序
{
	//按键扫描部分//
	Key_Val=Key_Read();
	Key_Down=Key_Val & (Key_Old ^ Key_Val);
	Key_Up=~Key_Val & (Key_Old ^ Key_Val);
	Key_Old=Key_Val;

    switch(Key_Down)
    {
        case 1: // 模式切换键
            if(++system_mode == 5){
                system_mode = 0;
            }
            OLED_Clear();
            break;

        case 2: // 功能按键
            if(system_mode == 0){
                if(++circle_N == 5){
                    circle_N = 1;
                }                
            }
            break;

        case 3: // 确认按键
            start_flag[system_mode] = 1;
            Serial_JY61P_Zero_Yaw();    
        break;

    }

}