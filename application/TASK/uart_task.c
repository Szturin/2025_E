#include "uart_task.h"

void uart_proc(){//2ms
    uart0_task();
    uart2_task();
    
    //SYS_RxPro();
    //Screen_RxPro();
    //Beep_Proc();
    //DL_GPIO_setPins(GPIO_BEEP_PORT,GPIO_BEEP_PIN_1_PIN);
    //my_printf(UART_0_INST,"running!\n");
}