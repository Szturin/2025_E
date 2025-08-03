#include "robot_task.h"

uint8_t motor_en = 0;
uint8_t Trace_Byte_val,Trace_Byte_old,Trace_Byte_up;
uint8_t Circle_now = 0;

// 定义电机数据结构
typedef struct {
    int16_t ecd;         // 编码器数据
    int16_t speed_rpm;   // 转速（RPM）
    int16_t given_current; // 给定电流
    int16_t temperate;   // 温度
    int16_t last_ecd;    // 上次编码器值
} motor_measure_t;

typedef struct{
    int16_t actual_speed;
    int16_t set_speed;
    float actual_angle;
    float set_angle;
}chassis_motor_set;

chassis_motor_set motor_lf,motor_lb,motor_rf,motor_rb,gimbal_pitch,gimbal_yaw;

// 电机 CAN 消息 ID
#define CAN_3508_M1_ID 0x201  // 电机1
#define CAN_3508_M2_ID 0x202  // 电机2
#define CAN_3508_M3_ID 0x203  // 电机3
#define CAN_3508_M4_ID 0x204  // 电机4

static PID_TypeDef motor_PID_instance[4];
static PID_TypeDef *Chassis_motor_PID[4] = {&motor_PID_instance[0], &motor_PID_instance[1], &motor_PID_instance[2], &motor_PID_instance[3]};
static PID_TypeDef motor_PID_instance_2[2];
static PID_TypeDef *Gimbal_motor_PID[2] = {&motor_PID_instance_2[0], &motor_PID_instance_2[1]};

volatile uint32_t delay_times = 0;
volatile uint32_t gInterruptLine1Status;
volatile bool gServiceInt;

DL_MCAN_RxBufElement rxMsg;
DL_MCAN_RxFIFOStatus rxFS;

// 添加数据有效性标志
volatile bool new_motor_data_received = false;
static uint32_t last_processed_timestamp = 0;

void can_tx(int16_t motor1, int16_t motor2, int16_t motor3, int16_t motor4);
float normalize_angle(int16_t ecd_value);
float wrap_angle(float target_angle, float current_angle);
void can_tx_gimbal(int16_t motor1, int16_t motor2, int16_t motor3, int16_t motor4);
uint32_t debug_times;
int debug_rx;
int id;

void motor_struct_init(chassis_motor_set *set){
    set->actual_speed = 0;
    set->actual_angle = 0;
    set->set_angle =0;
    set->set_speed = 0;
}

void ChassisInit()
{
    motor_struct_init(&motor_lb);
    motor_struct_init(&motor_rb);
    motor_struct_init(&motor_lf);
    motor_struct_init(&motor_rf);

    PID_TypeDef motor_PID_setting = { //底盘电机速度环（增量式）
        .Kp = 0.0095f,
        .Ki = 0.00008f,
        .Kd = 0.000f,
        .Output_Max = 1500.0f,
        .DeadZone = 0.0f,
        .EIS_Max = 1500.0f,
        .EAIS_Max = 1500.0f,
        .Integral_Max = 0.0f,
        .Error = {0.0f,0.0f,0.0f},
        .Integral = 0.0f,
        .Output = 0.0f,
        .Output_Last = 0.0f,
        .Calc = &Position_PID,
        .RST = &PID_Reset,
        .SpeedStep = 0,
    };

    // 初始化电机速度 PID (4 个轮子)
    for (int i = 0; i < 4; i++)
    {
        *Chassis_motor_PID[i] = motor_PID_setting;
    }
}

void Chassis_control(float speed_rf_set, float speed_lf_set, float speed_lb_set, float speed_rb_set)
{
    int16_t current[4] = {0};                // 存储电机的电流
    static int16_t current_last[4] = {0};    // 上次电流值（用于调节）

    /* 速度环计算实际电流，使用 PID 控制器计算 */
    current[0] = (int16_t)Chassis_motor_PID[0]->Calc(Chassis_motor_PID[0], motor_rf.actual_speed, speed_rf_set);
    current[1] = (int16_t)Chassis_motor_PID[1]->Calc(Chassis_motor_PID[1], motor_lf.actual_speed, speed_lf_set);
    current[2] = (int16_t)Chassis_motor_PID[2]->Calc(Chassis_motor_PID[2], motor_lb.actual_speed, speed_lb_set);
    current[3] = (int16_t)Chassis_motor_PID[3]->Calc(Chassis_motor_PID[3], motor_rb.actual_speed, speed_rb_set);

    // 使用 can_tx 发送控制电流
    can_tx(current[0], current[1], current[2], current[3]);
}

// 标准化函数：将编码器值（0 到 8192）映射到 [-180, 180] 范围
float normalize_angle(int16_t ecd_value)
{
    float angle = ((float)ecd_value / 8192.0f) * 360.0f;  // 映射到 [0, 360] 范围
    if (angle > 180.0f) {
        angle -= 360.0f;  // 将范围转化为 [-180, 180]
    }
    return angle;
}

// 计算角度差异并标准化为 -180 到 +180 范围
float wrap_angle(float target_angle, float current_angle)
{
    // 计算角度差
    float angle_diff = target_angle - current_angle;

    // 将角度差限制在 [-180, 180] 范围内
    if (angle_diff > 180.0f) {
        angle_diff -= 360.0f;
    } else if (angle_diff < -180.0f) {
        angle_diff += 360.0f;
    }

    return angle_diff;
}

void Driver_MOTOR_ReadData(motor_measure_t *motorData, uint16_t *rx_data)
{
    motorData->ecd = (int16_t)((rx_data[0] << 8) | rx_data[1]);
    motorData->speed_rpm = (int16_t)((rx_data[2] << 8) | rx_data[3]);
    motorData->given_current = (int16_t)((rx_data[4] << 8) | rx_data[5]);
    motorData->temperate = (int16_t)rx_data[6];
}

// 修复后的电机数据处理函数
void ProcessMotorData(int motor_id, uint16_t *rx_data)
{
    motor_measure_t motorData;  // 用于存储解析后的电机数据
    bool data_updated = false;
    
    // 先验证motor_id的有效性
    if (motor_id < CAN_3508_M1_ID || motor_id > CAN_3508_M4_ID) {
        return; // 无效的motor_id，直接返回
    }
    
    // 解析电机数据
    Driver_MOTOR_ReadData(&motorData, rx_data);
    
    // 验证数据的合理性（可选，根据需要添加）
    if (motorData.speed_rpm < -32000 || motorData.speed_rpm > 32000) {
        return; // 数据异常，忽略
    }
    
    // 根据电机的 CAN ID 更新对应的电机数据
    switch (motor_id) {
        case CAN_3508_M1_ID:  // 处理电机1数据
            if (motor_rf.actual_speed != motorData.speed_rpm) {
                motor_rf.actual_speed = motorData.speed_rpm;
                data_updated = true;
            }
            break;
            
        case CAN_3508_M2_ID:  // 处理电机2数据
            if (motor_lf.actual_speed != motorData.speed_rpm) {
                motor_lf.actual_speed = motorData.speed_rpm;
                data_updated = true;
            }
            break;
            
        case CAN_3508_M3_ID:  // 处理电机3数据
            if (motor_lb.actual_speed != motorData.speed_rpm) {
                motor_lb.actual_speed = motorData.speed_rpm;
                data_updated = true;
            }
            break;
            
        case CAN_3508_M4_ID:  // 处理电机4数据
            if (motor_rb.actual_speed != motorData.speed_rpm) {
                motor_rb.actual_speed = motorData.speed_rpm;
                data_updated = true;
            }
            break;
            
        default:
            // 未知的电机ID，不处理
            return;
    }
    
    // 只有在数据真正更新时才打印和设置标志
    if (data_updated) {
        new_motor_data_received = true;
    }
}

DL_MCAN_TxBufElement txMsg0;

void can_tx(int16_t motor1, int16_t motor2, int16_t motor3, int16_t motor4)
{
    /* Initialize message0 to transmit. */
    txMsg0.id = ((uint32_t)(0x200)) << 18U;
    txMsg0.rtr = 0U;
    txMsg0.xtd = 0U;
    txMsg0.esi = 0U;
    txMsg0.dlc = 8U;
    txMsg0.brs = 0U;
    txMsg0.fdf = 0U;
    txMsg0.efc = 1U;
    txMsg0.mm = 0xAAU;
    
    /* 数据填充 - 四个电机的速度控制值 */
    txMsg0.data[0] = (uint8_t)(motor1 & 0xFF);
    txMsg0.data[1] = (uint8_t)((motor1 >> 8) & 0xFF);
    txMsg0.data[2] = (uint8_t)(motor2 & 0xFF);
    txMsg0.data[3] = (uint8_t)((motor2 >> 8) & 0xFF);
    txMsg0.data[4] = (uint8_t)(motor3 & 0xFF);
    txMsg0.data[5] = (uint8_t)((motor3 >> 8) & 0xFF);
    txMsg0.data[6] = (uint8_t)(motor4 & 0xFF);
    txMsg0.data[7] = (uint8_t)((motor4 >> 8) & 0xFF);
    
    /* 通过 CAN 控制器发送消息 */
    DL_MCAN_writeMsgRam(MCAN0_INST, DL_MCAN_MEM_TYPE_BUF, 0, &txMsg0);
    DL_MCAN_TXBufAddReq(MCAN0_INST, 0);
}

// 修复后的CAN接收中断处理函数
void MCAN0_INST_IRQHandler(void)
{
    switch (DL_MCAN_getPendingInterrupt(MCAN0_INST)) {
        case DL_MCAN_IIDX_LINE1:  // CAN 接收到消息
            // 清除中断标志
            gInterruptLine1Status |= DL_MCAN_getIntrStatus(MCAN0_INST);
            DL_MCAN_clearIntrStatus(MCAN0_INST, gInterruptLine1Status,
                DL_MCAN_INTR_SRC_MCAN_LINE_1);

            // 设置服务标志，在主循环中处理
            gServiceInt = true;
            break;

        default:
            break;
    }
}

// 修复后的CAN接收任务处理函数
void CAN_Receive_task(void)
{
    if (gServiceInt == true) {
        gServiceInt = false;
        
        rxFS.fillLvl = 0;
        if ((gInterruptLine1Status & MCAN_IR_RF0N_MASK) == MCAN_IR_RF0N_MASK) {
            rxFS.num = DL_MCAN_RX_FIFO_NUM_0;

            while ((rxFS.fillLvl) == 0) {
                DL_MCAN_getRxFIFOStatus(MCAN0_INST, &rxFS);
            }

            DL_MCAN_readMsgRam(MCAN0_INST, DL_MCAN_MEM_TYPE_FIFO, 0U, rxFS.num, &rxMsg);
            DL_MCAN_writeRxFIFOAck(MCAN0_INST, rxFS.num, rxFS.getIdx);

            // 获取并处理消息ID
            id = rxMsg.id >> 18;
            ProcessMotorData(id, rxMsg.data);

            gInterruptLine1Status &= ~(MCAN_IR_RF0N_MASK);
        }
    }
}


// 添加独立的数据打印函数，只在主循环中调用
void Print_Motor_Data(void)
{
 
        my_printf(UART_0_INST,"{plotter}%d,%d,%d,%d\n",
            motor_lf.actual_speed,
            motor_lb.actual_speed,
            motor_rf.actual_speed,
            motor_rb.actual_speed);
        
        new_motor_data_received = false; // 清除标志

}

float Speed_L_set, Speed_R_set = 0;

/*循迹传感器数据刷新任务*/
void huidu_task_with_mcu(void){
    Get_TraceData(); //获取循迹数据（八路）
}

/* 运动控制任务（底盘）*/
void Chassis_Task(void){
    // 处理CAN接收
    CAN_Receive_task();
    // 打印电机数据（只在有新数据时）
    Print_Motor_Data();
}

/*全局任务逻辑*/
void Main_Task(void){
    switch(system_mode){
        case 0:
            if(start_flag[0] == 1 && Circle_now < circle_N){
                motor_en = 1;
                /*这里放循迹控制，根据循迹状态，进行PID计算*/
                Speed_L_set = Turn_hd_PID();
                Speed_R_set = -Turn_hd_PID();

                //边沿检测，判断拐角
                switch(Trace_Byte){
                    case 0B00001111:
                    case 0B00000111:
                    case 0B00011111:
                    case 0B10000111:
                    case 0B10000011:
                        Trace_Byte_val = 1;
                    break;
                    default:
                        Trace_Byte_val = 0;
                    break;
                }

                Trace_Byte_up = ~Trace_Byte_val & (Trace_Byte_old ^ Trace_Byte_val);
                Trace_Byte_old = Trace_Byte_val;

                if(Trace_Byte_up == 1){
                    Circle_now += 1;
                }
            }       
            else{
                motor_en = 0;
                Speed_L_set = 0;
                Speed_R_set = 0;
            } 
        break;
        case 1:
        break;
    }
}