#include "stm32f10x.h"
#include "MyCAN.h"
#include "Motor_Control.h"
#include "misc.h"
#include "Timer.h"       // 引用你的TIM封装头文件
#include "OLED.h"        // 引用OLED头文件
#include "System_Init.h" // 引用系统初始化头文件
#include "Delay.h"       // 引用延时头文件

int main(void)
{
    // 按你的显示模板初始化：系统→CAN→OLED（保留原有顺序）
    System_Init_All();
    MyCAN_Init();
    OLED_Init();
    OLED_Clear();
    
    // 显示标题（复用你的OLED显示格式，仅保留6020相关）
    OLED_Printf(0, 0,  OLED_8X16, "            6020");
    OLED_Printf(0, 16,  OLED_8X16, "Speed=%d", 0);
    OLED_Printf(0, 32,  OLED_8X16, "Angle=%d", 0);
    OLED_Printf(0, 48,  OLED_8X16, "real_cur=%.2f", 0.0f);
    OLED_Update();
    
    // 初始化你的TIM模块（使用封装好的Timer_Init，不额外新增TIM函数）
    Timer_Init();
    
    while(1)
    { 
        // 实时更新OLED显示（复用你的坐标和格式，读取Motor_GlobalState反馈值）
        OLED_Printf(48, 16,  OLED_8X16, "%d",  Motor_GlobalState[MOTOR_M6020].speed);    // 转速
        OLED_Printf(48, 32,  OLED_8X16, "%d",  Motor_GlobalState[MOTOR_M6020].angle);    // 角度
        OLED_Printf(72, 48,  OLED_8X16, "%.2f", Motor_GlobalState[MOTOR_M6020].real_current); // 实际电流
        OLED_Update();
        
        Delay_ms(100); // 保持你的延时节奏，避免OLED刷新过快
    }
}

// 定时器1中断服务函数：复用你的TIM中断，仅保留发送电流指令逻辑
void TIM1_UP_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
        // 发送1.2A电流指令（手册10页额定1.62A，安全可靠，不修改电流值）
        Motor_SendCurrent(MOTOR_M6020, 1.2f);
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}
