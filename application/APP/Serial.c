#include "Serial.h"

#define BUFFER_SIZE 256  // 定义缓冲区大小

/*PID调试*/
float Test_Kp;//比例
float Test_Ki;//积分
float Test_Kd;//微分
float Test_Ks;//目标速度

/*系统调试串口变量*/
uint8_t Serial_RxFlag;
uint8_t RxState = 0;
uint8_t pRxState;//表示当前接收的是第几个变量
uint8_t RxData_type;

/*上位机串口变量*/
uint8_t Soc_RxFlag;
uint8_t RxState_SOC = 0;
uint8_t SOC_RxData_type;
uint8_t SOC_pRxState;//串口接收数据索引号

/*串口屏串口变量*/
uint8_t Screen_RxFlag;
uint8_t RxState_Screen;
uint8_t Screen_RxData_type;
uint8_t Screen_pRxState;//串口接收数据索引号


//系统串口初始化
void SYS_UART0_Init(void)
{
	NVIC_ClearPendingIRQ(UART_0_INST_INT_IRQN);
	NVIC_EnableIRQ(UART_0_INST_INT_IRQN);
    DL_UART_clearInterruptStatus(UART_0_INST,DL_UART_INTERRUPT_RX);//清除中断标志位
}

//SOC通信串口初始化
void SOC_UART1_Init(void)
{
	NVIC_ClearPendingIRQ(UART_SOC_INST_INT_IRQN);
	NVIC_EnableIRQ(UART_SOC_INST_INT_IRQN);
    DL_UART_clearInterruptStatus(UART_SOC_INST,DL_UART_INTERRUPT_RX);//清除中断标志位
}

//发送字符串给SOC
void SOC_SendString(char *str)
{
    while(*str != '\0')
    {
        DL_UART_Main_transmitDataBlocking(UART_SOC_INST, *str++);
    }
}

//串口屏通信串口初始化
void Screen_UART2_Init(void)
{
	NVIC_ClearPendingIRQ(UART_Screen_INST_INT_IRQN);
	NVIC_EnableIRQ(UART_Screen_INST_INT_IRQN);
    DL_UART_clearInterruptStatus(UART_Screen_INST,DL_UART_INTERRUPT_RX);//清除中断标志位
}

//发送字符串给串口屏
void Screen_SendString(char *str)
{
    while(*str != '\0')
    {
        DL_UART_Main_transmitDataBlocking(UART_Screen_INST, *str++);
    }
}

void int_to_binary_string(uint32_t value, char *binary_str, int max_bits)
{
    // 生成二进制字符串
    for (int i = max_bits - 1; i >= 0; --i)
    {
        binary_str[i] = (value & (1U << i)) ? '1' : '0';
    }
    binary_str[max_bits] = '\0'; // 确保字符串以 null 结尾
}

// 将浮点数转换为字符串
void float_to_string(float value, char *str, size_t size)
{
    snprintf(str, size, "%.2f", value); // 格式化为两位小数
}

void HMI_send_string(char *name, char *showdata)
{
    char buffer[BUFFER_SIZE];
    int length;

    // 构造要发送的字符串，确保缓冲区足够大
    length = snprintf(buffer, sizeof(buffer), "%s=\"%s\"\xff\xff\xff", name, showdata);

    // 检查是否发生了缓冲区溢出
    if (length >= sizeof(buffer))
    {
        // 缓冲区溢出处理，例如可以通过截断字符串或者增加缓冲区大小来解决
        // 这里只是简单地截断字符串以确保不会发送超出缓冲区的内容
        buffer[sizeof(buffer) - 1] = '\0'; // 确保字符串以 null 结尾
    }

    // 使用 Screen_SendString 发送构造好的字符串
    Screen_SendString(buffer);
}

void HMI_send_number(char* name, int num)
{
    char buffer[BUFFER_SIZE];
    int length = snprintf(buffer, sizeof(buffer), "%s=%d\xff\xff\xff", name, num);
    if (length >= BUFFER_SIZE)
    {
        // 缓冲区溢出处理
    }
    Screen_SendString(buffer);
}

void HMI_send_float(char* name, float num)
{
    char buffer[BUFFER_SIZE];
    int num_int = (int)(num * 100);
    int length = snprintf(buffer, sizeof(buffer), "%s=%d\xff\xff\xff", name, num_int);
    if (length >= BUFFER_SIZE)
    {
        // 缓冲区溢出处理
    }
    Screen_SendString(buffer);
}

void HMI_Wave(char* name, int ch, int val)
{
    char buffer[BUFFER_SIZE];
    int length = snprintf(buffer, sizeof(buffer), "add %s,%d,%d\xff\xff\xff", name, ch, val);
    if (length >= BUFFER_SIZE)
    {
        // 缓冲区溢出处理
    }
    Screen_SendString(buffer);
}

void HMI_Wave_Fast(char* name, int ch, int count, int* show_data)
{
    char buffer[BUFFER_SIZE];
    int length = snprintf(buffer, sizeof(buffer), "addt %s,%d,%d\xff\xff\xff", name, ch, count);
    if (length >= BUFFER_SIZE)
    {
        // 缓冲区溢出处理
    }
    Screen_SendString(buffer);

    delay_ms(100);

    for (int i = 0; i < count; i++)
    {
        // 发送每个字符
        DL_UART_Main_transmitDataBlocking(UART_Screen_INST, (char)show_data[i]);
    }
    // 发送结束标志
    Screen_SendString("\xff\xff\xff");
}

void HMI_Wave_Clear(char* name, int ch)
{
    char buffer[BUFFER_SIZE];
    int length = snprintf(buffer, sizeof(buffer), "cle %s,%d\xff\xff\xff", name, ch);
    if (length >= BUFFER_SIZE)
    {
        // 缓冲区溢出处理
    }
    Screen_SendString(buffer);
}

#define TIME_OUT_0 10 //超时时间
uint8_t uart_rx_buffer_0[UART_BUFFER_SIZE];//串口0数据池
uint8_t uart_rx_index_0;///串口0数据池索引
uint32_t uart_tick_0;//串口0时间戳

void UART_0_INST_IRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(UART_0_INST)) {//判断中断的类型，DL_UART_Main_getPendingInterrupt(UART_0_INST)调用具有清空标志位的功能？
        case DL_UART_MAIN_IIDX_RX://如果触发串口接收事件
            //存储数据
            uart_rx_buffer_0[uart_rx_index_0++] = DL_UART_Main_receiveData(UART_0_INST);
            //获取时间戳
            uart_tick_0 = uwTick;
            //防止数组越界
            if(uart_rx_index_0 >= UART_BUFFER_SIZE)
                uart_rx_index_0 = 0;
            break;
        default:
            break;
    }
}

void UART_Screen_INST_IRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(UART_Screen_INST))
    {
    
            break;
        default:
            break;
    }
}

#define TIME_OUT_2 10 //超时时间
uint8_t uart_rx_buffer_2[UART_BUFFER_SIZE];//串口0数据池
uint8_t uart_rx_index_2;///串口0数据池索引
uint32_t uart_tick_2;//串口0时间戳

void UART_SOC_INST_IRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(UART_SOC_INST))//判断中断的类型，DL_UART_Main_getPendingInterrupt(UART_0_INST)调用具有清空标志位的功能？
    {
        case DL_UART_MAIN_IIDX_RX://如果触发串口接收事件

            //存储数据
            uart_rx_buffer_2[uart_rx_index_2++] = DL_UART_Main_receiveData(UART_SOC_INST);
            //获取时间戳
            uart_tick_2 = uwTick;
            //防止数组越界
            if(uart_rx_index_2 >= UART_BUFFER_SIZE)
                uart_rx_index_2 = 0;

            break;
        default:
            break;
    }
}

void uart0_task(void)
{
    if(uart_rx_index_0 == 0) 
    return;
		if(uwTick - uart_tick_0 >= TIME_OUT_0)
    {
        //进入解析
        my_printf(UART_0_INST,"%s\r\n",uart_rx_buffer_0);
				my_printf(UART_0_INST,"uart2 work succesful!!\r\n");
        //结束解析,清空buffer,用于下一次解析
        memset(uart_rx_buffer_0,0,sizeof(uart_rx_buffer_0));
        uart_rx_index_0 = 0;
    }
}

void uart2_task(void)
{
    if(uart_rx_index_2 == 0) 
    return;
		if(uwTick - uart_tick_2 >= TIME_OUT_2)
    {
        //进入解析
        my_printf(UART_SOC_INST,"%s\r\n",uart_rx_buffer_2);
				my_printf(UART_SOC_INST,"uart2 work succesful!!\r\n");
        //结束解析,清空buffer,用于下一次解析
        memset(uart_rx_buffer_2,0,sizeof(uart_rx_buffer_2));
        uart_rx_index_2 = 0;
    }
}

void parse_uart_data(uint8_t* data)
{
    // 检查数据包的开始和结束标志
    if (uart_rx_index_2 < 4) // 最少需要 $$ 和 ##
        return; 

    // 判断帧头 $$ 和帧尾 ##
    if (data[0] == '$' && data[1] == '$' && data[uart_rx_index_2 - 2] == '#' && data[uart_rx_index_2 - 1] == '#') {
        // 数据包是完整的，开始解析
        data[uart_rx_index_2 - 2] = '\0'; // 末尾去掉帧尾标志

        // 输出接收到的完整数据包，调试用
        printf("Received data: %s\n", data);
        
        // 根据数据内容进行解析
        if (strncmp((char*)data, "R,", 2) == 0) {
            // 中心点模式数据，格式为 "R,x,y"
            int x, y;
            if (sscanf((char*)data + 2, "%d,%d", &x, &y) == 2) {
                // 解析到中心点坐标
                printf("Center coordinates: x = %d, y = %d\n", x, y);
                // 在这里可以处理获取到的坐标，做进一步的动作
            }
        }
        else if (strncmp((char*)data, "C,", 2) == 0) {
            // 圆形轨迹模式数据，格式为 "C,n,x1,y1,x2,y2,..."
            int num_points;
            if (sscanf((char*)data + 2, "C,%d", &num_points) == 1) {
                printf("Received circle data, points count: %d\n", num_points);

                // 解析每一个圆点坐标
                int x, y;
                for (int i = 0; i < num_points; i++) {
                    if (sscanf((char*)data + 2 + i * 2 * sizeof(int), "%d,%d", &x, &y) == 2) {
                        // 每个圆点坐标
                        printf("Circle point %d: x = %d, y = %d\n", i + 1, x, y);
                    }
                }
            }
        }
        else {
            // 未知的数据格式
            printf("Unknown data format\n");
        }
    }
    else {
        // 如果数据包不完整或者格式错误
        printf("Invalid data received\n");
    }
}

#include "stdarg.h"
#include "string.h"

int my_printf(UART_Regs *huart, const char *format, ...){
    char buffer[128];
    va_list arg;
    int len;
    // 初始化可变参数列表
    va_start(arg, format);
    len = vsnprintf(buffer, sizeof(buffer), format, arg);
    va_end(arg);

    for(int i =0;i<len;i++){
        DL_UART_Main_transmitDataBlocking(huart, buffer[i]);
    }
    
    return len;
}