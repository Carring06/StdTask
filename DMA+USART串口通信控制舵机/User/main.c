#include "stm32f10x.h"                  // Device header          
#include "Delay.h"
#include "OLED.h"
#include "Servo.h"
#include "Serial.h"
#include <stdlib.h> 
#include <string.h>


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
            }
            Serial_ClearBuffer(); 
        }	
    }
}
