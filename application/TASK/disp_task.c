#include "disp_task.h"


void oled_proc(){
    switch(system_mode){
        case 0:
            //OLED_Sprintf(1,"    MODE 1"); // 问题一 自定义循迹路线
            OLED_ShowBinNum(8, 0, Trace_Byte, 8, OLED_6X8);

            OLED_Sprintf(1,"tick:%d",uwTick); // 问题一 自定义循迹路线
            OLED_Sprintf(2,"set:%d-now:%d",circle_N,Circle_now);
            OLED_Sprintf(3,"State:%s ",(start_flag[0] == 1)?"en":"off");
            break;
        case 1:
            OLED_Sprintf(0,"    MODE 2"); // 问题二 自定义瞄准
            OLED_Sprintf(2,"I Slect");
            OLED_Sprintf(3,"State:%s ",(start_flag[1] == 1)?"en":"off");
            break;
        case 2:
            OLED_Sprintf(0,"    MODE 3"); // 问题三 指定瞄准
            OLED_Sprintf(2,"Refree Slected");
            OLED_Sprintf(3,"State:%s ",(start_flag[2] == 1)?"en":"off");
            break;
        case 3:
            OLED_Sprintf(0,"    MODE 4"); // 发挥一 跟随靶心
            OLED_Sprintf(2,"Fllow laser");
            OLED_Sprintf(3,"State:%s ",(start_flag[3] == 1)?"en":"off");
            break;
        case 4:
            OLED_Sprintf(0,"    MODE 5"); // 发挥二 跟随画圆
            OLED_Sprintf(2,"Draw Circle");
            OLED_Sprintf(3,"State:%s ",(start_flag[4] == 1)?"en":"off");
            break;
    }
    OLED_Update();  

   // OLED_Sprintf(0, "Mode: %d ", System_Mode + 1); // 显示模式

/*
    OLED_Sprintf(1, "LX State: %08X", Trace_Byte);  // 显示 LX_state 的二进制形式

    OLED_Sprintf(2,"N:%d",circle_N);

    //OLED_Sprintf(2, "Tick: %d", (int)TIL_GetTick()); // 显示 TIL_GetTick()
    OLED_Sprintf(3, "Yaw: %d", Yaw); // 显示 Yaw 值
    
    */
  
}

void disp_proc(){
    oled_proc();
}
