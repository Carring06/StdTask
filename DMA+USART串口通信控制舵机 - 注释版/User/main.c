#include "stm32f10x.h"                  // Device header          
#include "Delay.h"
#include "OLED.h"
#include "Servo.h"
#include "Serial.h"
#include <stdlib.h> 
// 作用：引入C语言标准库头文件
// 原因：使用 `atoi()` 函数（字符串转整数），该函数属于标准库，需包含此头文件才能调用
#include <string.h>
// 作用：引入字符串操作库头文件
// 原因：为后续可能的字符串处理（如指令校验）提供支持，此处虽未直接调用，但保留兼容性

int main(void)
{
    OLED_Init();
    Servo_Init();
    Serial_Init();
    OLED_ShowString(1, 1, "Angle:");
    static int last_angle = -1;
	
    while (1)
    {
        DMA_ParseProtocol(); 
   
        if(Serial_GetRxFlag() == 1)
        {
//			OLED_ShowString(1,7,"   "); 
//			OLED_ShowString(1,7,Serial_RxPacket); 
            int angle = atoi(Serial_RxPacket);
            if (angle < 0)
			{
				angle = 0;  
			} 
			else if (angle > 180) 
			{
				angle = 180;
			}
			else 
			{
				angle = angle;  
			}
            
            if(angle != last_angle)
            {
                Servo_SetAngle(angle);
                OLED_ShowString(1, 7, "    ");
                OLED_ShowNum(1, 7, angle, 3);
                last_angle = angle;
				// 作用：更新上一次的角度值为当前角度
                // 原因：为下一次循环的角度对比做准备，避免重复刷新OLED
            }
            Serial_ClearBuffer(); 
			// 作用：清空串口指令缓冲区、重置接收标志位和DMA读指针
            // 原因：处理完一条指令后，清除残留数据和标志位，避免旧指令干扰下一次解析（关键！防止重复处理）
        }	
    }
}
