#include "PID.h"

uint8_t Trace_Byte;//循迹总状态
uint8_t Angle_PID_Flag =0;//角度环开启标志位
uint8_t CV_flag=0;//视觉循迹开启标志位
uint8_t Test_pid_flag=0;//PID调试标志位
float K_trace = 0.0615;//减速系数
float Speed_midset = 30;//预设直线速度

/*灰度GPIO口宏定义*/
#define Read_Huidu_IO1	 ((DL_GPIO_readPins(GPIO_TRACE_PIN_TRACE_0_PORT,GPIO_TRACE_PIN_TRACE_0_PIN) == GPIO_TRACE_PIN_TRACE_0_PIN)?1:0)
#define Read_Huidu_IO2	 ((DL_GPIO_readPins(GPIO_TRACE_PIN_TRACE_1_PORT,GPIO_TRACE_PIN_TRACE_1_PIN) == GPIO_TRACE_PIN_TRACE_1_PIN)?1:0)
#define Read_Huidu_IO3	 ((DL_GPIO_readPins(GPIO_TRACE_PIN_TRACE_2_PORT,GPIO_TRACE_PIN_TRACE_2_PIN) == GPIO_TRACE_PIN_TRACE_2_PIN)?1:0)
#define Read_Huidu_IO4	 ((DL_GPIO_readPins(GPIO_TRACE_PIN_TRACE_3_PORT,GPIO_TRACE_PIN_TRACE_3_PIN) == GPIO_TRACE_PIN_TRACE_3_PIN)?1:0)
#define Read_Huidu_IO5	 ((DL_GPIO_readPins(GPIO_TRACE_PIN_TRACE_4_PORT,GPIO_TRACE_PIN_TRACE_4_PIN) == GPIO_TRACE_PIN_TRACE_4_PIN)?1:0)
#define Read_Huidu_IO6	 ((DL_GPIO_readPins(GPIO_TRACE_PIN_TRACE_5_PORT,GPIO_TRACE_PIN_TRACE_5_PIN) == GPIO_TRACE_PIN_TRACE_5_PIN)?1:0)
#define Read_Huidu_IO7	 ((DL_GPIO_readPins(GPIO_TRACE_PIN_TRACE_6_PORT,GPIO_TRACE_PIN_TRACE_6_PIN) == GPIO_TRACE_PIN_TRACE_6_PIN)?1:0)
#define Read_Huidu_IO8	 ((DL_GPIO_readPins(GPIO_TRACE_PIN_TRACE_7_PORT,GPIO_TRACE_PIN_TRACE_7_PIN) == GPIO_TRACE_PIN_TRACE_7_PIN)?1:0)


/*结构体初始化*/
PID Velocity;
PID Velocity_L;
PID trace_hd;
PID Test;

/*速度环PID*/
void Velocity_PID_Init()
{
    Velocity.Kp = -0.23;
    Velocity.Kd = -0.22;
    Velocity.Ki = -0.012;   
}

void Velocity_L_PID_Init()
{
    Velocity_L.Kp = -1.34;
    Velocity_L.Kd = -0.22;
    Velocity_L.Ki = -0.012;
}

/*循迹环PID*/
void trace_hd_PID_Init()
{
    trace_hd.Kp = 0.029;
    trace_hd.Kd = 0.015;
    trace_hd.Ki = 0;
}

/*PID初始化*/
void PID_Init()
{
    Velocity_PID_Init();
    Velocity_L_PID_Init();
    trace_hd_PID_Init();
}

/*限幅函数*/
void I_amplitude_limiting(float number,float *Error_sum)
{
	if(*Error_sum > number)
	{
		*Error_sum = number;
	}
	
	if(*Error_sum <- number)
	{
		*Error_sum = -number;
	}
}

/**
  * @brief			获取灰度巡线路数
  * @param		    无
  * @retval 		识别路数			
  */
char Huidu_Counter()
{
    uint8_t hd_sum = 0;
    
	for(int i=0;i<7;i++)//灰度循迹个数统计
	{
		if(((~Trace_Byte)>>i)&0x01) hd_sum++;
	}

    return hd_sum;
}

/**
  * @brief			灰度状态读取函数
  * @param		    无
  * @retval 		无			
  */
void Get_TraceData()
{
    Trace_Byte = (1<<7) + (Read_Huidu_IO2 << 6) + (Read_Huidu_IO3 << 5) + (Read_Huidu_IO4 <<4) 
                 + (Read_Huidu_IO5 << 3) +(Read_Huidu_IO6 <<2) +(Read_Huidu_IO7 <<1) + 1;//8路灰度循迹状态
}


/*八路循迹环PID控制器*/
float Turn_hd_PID()
{	
    uint8_t temp_hd_sum = 0;
    
    temp_hd_sum = Huidu_Counter();


    switch(Trace_Byte)
    {
        
        //case 0xE7: // 1110 0111
        //case 0xC3: // 1100 0011
        case 0B11100111:
        case 0B11000011:
            trace_hd.error = 0;
            break;
        //case 0x00: // 0000 0000
        //case 0x0F: // 0000 1111
        //case 0x07: // 0000 0111
            //trace_hd.error = -9;
            //break;
        //case 0xF0: // 1111 0000
        //case 0xE0: // 1110 0000
            //trace_hd.error = 9;
            //break;
        case 0B11100011: // 1110 0011
        case 0B11110111: // 1111 0111
            trace_hd.error = 2;
            break;
        case 0B11000001: // 1100 0001
            trace_hd.error = 1;
            break;
        case 0B11110011: // 1111 0011
            trace_hd.error = 4;
            break;
        case 0B11110001: // 1111 0001
        case 0B11111011: // 1111 1011
            trace_hd.error = 6;
            break;
        case 0B11111001: // 1111 1001
        case 0B11111101: // 1111 1101
            trace_hd.error = 8;
            break;
        case 0B11111000: // 1111 1000
            trace_hd.error = 10;
            break;
        case 0B11111100: // 1111 1100
            trace_hd.error = 12;
            break;
        case 0B11111110: // 1111 1110
            trace_hd.error = 14;
            break;

        case 0B11000111: // 1100 0111
            trace_hd.error = -1;
            break;
        case 0B11101111: // 1110 1111
            trace_hd.error = -2;
            break;
        case 0B11001111: // 1100 1111
            trace_hd.error = -4;
            break;
        case 0B10001111: // 1000 1111
        case 0B11011111: // 1101 1111
            trace_hd.error = -6;
            break;
        case 0B10011111: // 1001 1111
        case 0B10111111: // 1011 1111
            trace_hd.error = -8;
            break;
        case 0B00011111: // 0001 1111
            trace_hd.error = -10;
            break;
        case 0B00111111: // 0011 1111
            trace_hd.error = -12;
            break;
        case 0B01111111: // 0111 1111
            trace_hd.error = -14;
            break;
        case 0B11111111: // 1111 1111
            trace_hd.error = trace_hd.last_error > 0 ? 16 : -16;
            break;
        default:
            trace_hd.error = 0;
            break;
    }        


    //my_printf(UART_0_INST,"%d",trace_hd.error);

    trace_hd.error_difference = trace_hd.error - trace_hd.last_error;
    trace_hd.last_error = trace_hd.error;

    return trace_hd.error*trace_hd.Kp  + trace_hd.error_difference * trace_hd.Kd;//PD环循迹，比例+积分
}

#include "pid.h"

void PID_Reset(PID_TypeDef *PID)
{
    PID->Error[0] = PID->Error[1] = PID->Error[2] = 0;
    PID->Integral = 0;

    PID->Output = 0;
    PID->Output_Last = 0;
}

//位置式PID
float Position_PID(PID_TypeDef *PID, float CurrentValue, float TargetValue)
{

    if(PID->SpeedStep != 0){
        if (TargetValue > PID->TargetValue) {
            PID->TargetValue += PID->SpeedStep;
            if (PID->TargetValue > TargetValue) {
                PID->TargetValue = TargetValue;
            }
        } else if (TargetValue < PID->TargetValue) {
            PID->TargetValue -= PID->SpeedStep;
            if (PID->TargetValue < TargetValue) {
                PID->TargetValue = TargetValue;
            }
        }
    }else{
        PID->TargetValue = TargetValue;
    }

    PID->Error[0] = PID->TargetValue - CurrentValue;

    /************************根据偏差对PID参数进行调整***************************/
    //死区计算，设为0则取消效果
    if ((PID->Error[0] <= PID->DeadZone) && (PID->Error[0] >= -PID->DeadZone)) //在死区内
    {
        PID->Error[0] = 0.0f;
    }

    //积分分离，误差值超过限制则取消积分效果，防止超调
    if ((PID->EIS_Max == 0) || ((PID->Error[0] <= PID->EIS_Max) && (PID->Error[0] >= -PID->EIS_Max)))
    {
        PID->Integral += PID->Error[0] * PID->Ki;
    }

    //积分限幅，设为一个足够大的数则取消效果
    if (PID->Integral >= PID->Integral_Max)
    {
        PID->Integral = PID->Integral_Max;
    }
    else if (PID->Integral <= -PID->Integral_Max)
    {
        PID->Integral = -PID->Integral_Max;
    }

    /********************************PID计算***************************************/
    PID->Output = PID->Kp * PID->Error[0] + PID->Integral + PID->Kd * (PID->Error[0] - PID->Error[1]);

    /****************************为下次PID计算做准备********************************/
    PID->Error[1] = PID->Error[0];

    /************************************输出限幅***********************************/
    if (PID->Output >= PID->Output_Max)
    {
        PID->Output = PID->Output_Max;
    }
    else if (PID->Output <= -PID->Output_Max)
    {
        PID->Output = -PID->Output_Max;
    }

    return PID->Output;
}

//增量式PID
float Incremental_PID(PID_TypeDef *PID, float CurrentValue, float TargetValue)
{
    float A0 = PID->Kp + PID->Kd;
    float A1 = -PID->Kp - 2 * PID->Kd;
    float A2 = PID->Kd;
    char KL = 1;

    // 阶梯变速控制：逐步逼近目标值

    if(PID->SpeedStep != 0){
        if (TargetValue > PID->TargetValue) {
            PID->TargetValue += PID->SpeedStep;
            if (PID->TargetValue > TargetValue) {
                PID->TargetValue = TargetValue;
            }
        } else if (TargetValue < PID->TargetValue) {
            PID->TargetValue -= PID->SpeedStep;
            if (PID->TargetValue < TargetValue) {
                PID->TargetValue = TargetValue;
            }
        }
    }else{
        PID->TargetValue = TargetValue;
    }


    PID->Error[0] = PID->TargetValue - CurrentValue;

    /************************根据偏差对PID参数进行调整***************************/
    // 死区计算，设为0则取消效果
    if ((PID->Error[0] <= PID->DeadZone) && (PID->Error[0] >= -PID->DeadZone)) {
        PID->Error[0] = 0.0;
    }

    // 积分分离，超过积分分离限幅取消效果
    if ((PID->Error[0] <= PID->EIS_Max) && (PID->Error[0] >= -PID->EIS_Max)) {
        KL = 1;
    } else {
        KL = 0;
    }

    // 抗积分饱和，设为一个足够大的数则取消效果
    if ((PID->Output_Last >= PID->EAIS_Max && PID->Error[0] >= 0) || (PID->Output_Last <= -PID->EAIS_Max && PID->Error[0] <= 0)) {
        KL = 0;
    }

    // 计算最终A0，包含积分的影响
    A0 = PID->Kp + PID->Kd + (PID->Ki * KL);

    /********************************PID计算***************************************/
    PID->Output = PID->Output_Last + A0 * PID->Error[0] + A1 * PID->Error[1] + A2 * PID->Error[2];

    /************************************输出限幅***********************************/
    if (PID->Output >= PID->Output_Max) {
        PID->Output = PID->Output_Max;
    } else if (PID->Output <= -PID->Output_Max) {
        PID->Output = -PID->Output_Max;
    }

    /****************************为下次PID计算做准备********************************/
    PID->Error[2] = PID->Error[1];
    PID->Error[1] = PID->Error[0];
    PID->Output_Last = PID->Output;

    return PID->Output;
}

/* 前馈（角度）计算 */
float feedforward_control_angle(float target,float target_last,float K)
{
    float feed_value = K * error_angle_calc(target ,target_last);//前馈，同理要计算最小差角，否则一定会出现角度突变的情况
    return feed_value;
}