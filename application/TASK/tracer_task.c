/**
 * @file Task_App.c
 * @author your name void Task_OLED(void *para)
 * @brief 任务实现层
 * @version 0.1
 * @date 2025-07-12
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include "tracer_task.h"

#define INDEX 0.2f //转向调试系数
#define DIS_INTERVAL _IQ(0.01f)// 假设相邻传感器间距为0.01米（1cm）

/*Data Tracker*/
uint8_t Data_Tracker_Input[8] = {TRACK_OFF}; //循迹模块的输入值
_iq Data_Tracker_Offset = _IQ(0); //循迹偏差

// 灰度传感器模拟值、数字值、归一化值
unsigned short Gray_Anolog[8] = {0};
unsigned short Gray_Normal[8] = {0};
unsigned char Gray_Digtal = 0;
No_MCU_Sensor GraySensor;


/*Test*/
bool Flag_LED = false;

void Task_Tracker(void);
void Task_GraySensor(void);

void tracer_Init(void)
{

    // 新增：初始化灰度传感器
    No_MCU_Ganv_Sensor_Init_Frist(&GraySensor); // 首次初始化
    // 使用预设的黑白阈值初始化（来自gpio_toggle_output.c）
    unsigned short white[8] = {1800,1800,1800,1800,1800,1800,1800,1800};
    unsigned short black[8] = {300,300,300,300,300,300,300,300};
    No_MCU_Ganv_Sensor_Init(&GraySensor, white, black);
       // 新增：灰度传感器任务（20ms周期，优先级1）
}


// 灰度传感器读取、计算偏差 20ms
void Task_Tracker(void)
{
    const _iq Filter_Value = _IQ(0.7); //滤波系数
    _iq Temp = 0;

     bool res = false;
    if (GraySensor.ok) // 传感器初始化完成
    {
        // 将灰度数字值转换为循迹输入（8位）
        for (uint8_t i = 0; i < 8; i++)
        {
            Data_Tracker_Input[i] = (Gray_Digtal >> i) & 0x01; // 每位对应一个传感器
        }
        // 计算偏差（复用原有加权算法）
        _iq pos_sum = _IQ(0);
        uint8_t cnt = 0;
        for (uint8_t i = 0; i < 8; i++)
        {
            if (Data_Tracker_Input[i] == TRACK_ON)
            {
                _iq sensor_pos = _IQmpy(_IQ(i - 3.5f), DIS_INTERVAL);
                pos_sum += sensor_pos;
                cnt++;
            }
        }
        if (cnt > 0)
        {
            Temp = _IQdiv(pos_sum, _IQ(cnt));
            res = true;
        }
    }

    // 原有滤波逻辑不变
    if (res == true)
    {
        Data_Tracker_Offset = _IQmpy(Temp, Filter_Value) + _IQmpy((_IQ(1) - Filter_Value), Data_Tracker_Offset);
    }
}

//发送显示波形图 50ms
void Task_Serial()
{

        // 新增：灰度传感器数据输出
    my_printf(UART_0_INST,"Gray:%d,%d,%d,%d,%d,%d,%d,%d\r\n",
                 Gray_Anolog[0], Gray_Anolog[1], Gray_Anolog[2], Gray_Anolog[3],
                 Gray_Anolog[4], Gray_Anolog[5], Gray_Anolog[6], Gray_Digtal);
}

/**
 * @brief 灰度传感器数据读取任务（20ms）
 * 读取模拟值、数字值、归一化值并更新到全局变量
 */
void Task_GraySensor(void )
{
    // 调用传感器处理函数（无时基版本，与gpio_toggle_output.c逻辑一致）
    No_Mcu_Ganv_Sensor_Task_Without_tick(&GraySensor);

    // 获取数字值（二值化结果）
    Gray_Digtal = Get_Digtal_For_User(&GraySensor);

    // 获取模拟值（原始ADC值）
    Get_Anolog_Value(&GraySensor, Gray_Anolog);

  // Task_Serial();
    // 获取归一化值（0~4095，基于12位ADC）
    Get_Normalize_For_User(&GraySensor, Gray_Normal);

   // Task_Serial();
}