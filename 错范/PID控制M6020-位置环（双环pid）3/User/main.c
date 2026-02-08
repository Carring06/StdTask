#include "stm32f10x.h"
#include "PID.h"
#include "Key.h"
#include "MyCAN.h"
#include "OLED.h"
#include "Timer.h"
#include "Delay.h"

// 全局变量
extern uint8_t CAN_Work_Status;  // 直接声明，避免头文件引用问题
int16_t Speed;
float CurAngle;  // 实际角度（0~360°）

// PID参数
PID_t PID_Speed_6020 = {
    .Kp = 5.0f,     
    .Ki = 0.2f,     
    .Kd = 0.1f,    
    .OutMax = 8192, 
    .OutMin = -8192
};
PID_t PID_Location_6020 = {
    .Kp = 0.5f,     
    .Ki = 0.0f,     
    .Kd = 0.05f,    
    .OutMax = 50,   
    .OutMin = -50
};

uint8_t KeyNum;
float M6020_TarAngle = 30;  
int32_t M6020_RawAngleTotal = 0;
int16_t M6020_LastRawAngle = 0;

int main(void)
{
    // 直接初始化，不涉及USB引脚重映射（避免宏定义错误）
    OLED_Init();     
    Key_Init();      
    MyCAN_Init();    
    Timer_Init();     

    OLED_Printf(0,0,OLED_8X16,"TarAngle=%03.0f",M6020_TarAngle);
    OLED_Printf(0,16,OLED_8X16,"CurAngle=0");
    OLED_Printf(0,32,OLED_8X16,"Speed=0");
    OLED_Printf(0,48,OLED_8X16,"CAN:ERR");
    OLED_Update();

    while(1)
    {
        KeyNum = Key_GetNum();
        if(KeyNum == 1)
        {
            M6020_TarAngle += 30;
            if(M6020_TarAngle >= 360) M6020_TarAngle -= 360;
        }
        if(KeyNum == 2)
        {
            M6020_TarAngle -= 30;
            if(M6020_TarAngle < 0) M6020_TarAngle += 360;
        }

        static uint16_t disp_cnt = 0;
        if (disp_cnt++ % 500 == 0) {
            OLED_Printf(0,0,OLED_8X16,"TarAngle=%03.0f",M6020_TarAngle);
            OLED_Printf(0,16,OLED_8X16,"CurAngle=%03.0f",CurAngle);
            OLED_Printf(0,32,OLED_8X16,"Speed=%d",M6020_Fb.Speed);
            OLED_Printf(0,48,OLED_8X16,"CAN:%s", CAN_Work_Status ? "OK " : "ERR");
            OLED_Update();
            disp_cnt = 0;
        }
    }	
}

void TIM1_UP_IRQHandler(void)
{
    static uint16_t Count = 0;
    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
        Key_Tick();

        Count++;
        if(Count == 10)
        {
            Count = 0;
            int16_t raw_angle = M6020_Fb.Angle;
            int16_t diff = raw_angle - M6020_LastRawAngle;
            if (diff > 8192) M6020_RawAngleTotal -= 16384;
            else if (diff < -8192) M6020_RawAngleTotal += 16384;
            M6020_RawAngleTotal += raw_angle - M6020_LastRawAngle;
            M6020_LastRawAngle = raw_angle;

            CurAngle = (float)M6020_RawAngleTotal * 360.0f / 16384.0f;
            if (CurAngle >= 360) CurAngle -= 360;
            if (CurAngle < 0) CurAngle += 360;

            PID_Location_6020.Target = M6020_TarAngle;
            PID_Location_6020.Actual = CurAngle;
            PID_Update(&PID_Location_6020);

            PID_Speed_6020.Target = PID_Location_6020.Out;
            PID_Speed_6020.Actual = M6020_Fb.Speed;
            PID_Update(&PID_Speed_6020);

            int16_t send_current = (int16_t)PID_Speed_6020.Out;
            if (send_current > 8192) send_current = 8192;
            if (send_current < -8192) send_current = -8192;
            CAN_SendM6020Current(send_current);
        }

        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}
