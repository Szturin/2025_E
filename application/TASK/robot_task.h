#ifndef ROBOT_TASK_H
#define ROBOT_TASK_H

#include "bsp_system.h"
#define M3508_MOTOR_RPM_TO_VECTOR 0.0004158097f//0.0002098115409482972879038f

void Chassis_control(float speed_lf_set, float speed_lb_set, float speed_rf_set, float speed_rb_set);
void ChassisInit();
void GimbalInit();
void Gimbal_Control(float pitch_set,float yaw_set);
void can_receive_task();
void huidu_task_with_mcu(void);
void Chassis_Task(void);
void Main_Task(void);
void CAN_Receive_task(void);

extern uint8_t motor_en ;
extern uint8_t Trace_Byte_val,Trace_Byte_old,Trace_Byte_up;
extern uint8_t Circle_now ;

#endif