#include "stm32f10x.h"
#include "PID.h"
#include "MyCAN.h"
#include "Key.h"
#include "OLED.h"
#include "Timer.h"

// 全局变量
int16_t M6020_RealSpeed = 0;  // 实际转速缓存

// M6020速度环PID（适配手册10页电机参数）
M6020_SpeedPID_t M6020_SpdPID = {
    .Kp = 5.0f, .Ki = 0.2f, .Kd = 0.1f,
    // 限幅：8192对应1.5A（接近手册额定电流1.62A，留余量）
    .OutMax = 8192, .OutMin = -8192
};

// 目标转速：50/100/200rpm（手册额定扭矩下转速132rpm，200rpm需确认负载）
float M6020_TargetSpeed = 50;
uint8_t KeyNum;

int main(void) 
{
    OLED_Init();
    Key_Init();
    MyCAN_Init();
    Timer_Init();

    // 初始显示
    OLED_Printf(0, 0, OLED_8X16, "M6020 Speed Ctrl");
    OLED_Printf(0, 16, OLED_8X16, "TarSpd:%d rpm", (int)M6020_TargetSpeed);
    OLED_Printf(0, 32, OLED_8X16, "CurSpd:0 rpm");
    OLED_Update();

    while (1) 
    {
        KeyNum = Key_GetNum();

        // 按键切换转速（50→100→200→50循环）
        if (KeyNum == 1) 
        {
            if (M6020_TargetSpeed == 50) M6020_TargetSpeed = 100;
            else if (M6020_TargetSpeed == 100) M6020_TargetSpeed = 200;
            else M6020_TargetSpeed = 50;
            OLED_Printf(0, 16, OLED_8X16, "TarSpd:%d rpm", (int)M6020_TargetSpeed);
            OLED_Update();
        }

        // 间隔刷新实际转速（减少OLED操作）
        static uint16_t disp_cnt = 0;
        if (disp_cnt++ % 50 == 0) {
            OLED_Printf(0, 32, OLED_8X16, "CurSpd:%d rpm", M6020_RealSpeed);
            OLED_Update();
            disp_cnt = 0;
        }
    }
}

void TIM1_UP_IRQHandler(void) 
{
    static uint16_t cnt = 0;
    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET) {
        Key_Tick();
        cnt++;

        if (cnt % 10 == 0) {  // 10ms更新PID（100Hz，符合电机控制频率）
            // 1. 获取实际转速
            M6020_RealSpeed = M6020_Fb.Speed;

            // 2. 更新PID
            M6020_SpdPID.Actual = M6020_RealSpeed;
            M6020_SpdPID.Target = M6020_TargetSpeed;
            M6020_SpeedPID_Update(&M6020_SpdPID);

            // 3. 发送电流指令（二次限幅，防过载）
            int16_t send_current = (int16_t)M6020_SpdPID.Out;
            if (send_current > 8192) send_current = 8192;
            if (send_current < -8192) send_current = -8192;
            CAN_SendM6020Current(send_current);
        }

        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}
