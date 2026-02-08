#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Servo.h"
#include "Serial.h"
#include <stdlib.h>                     

uint8_t RxData;

int main(void)
{
	OLED_Init();
	Servo_Init();
	Serial_Init();
	 
	
	OLED_ShowString(1,1,"Angle:");
	
	while (1)
	{
		if(Serial_GetRxFlag() == 1)
		{
			OLED_ShowString(1,7,"   "); 
			OLED_ShowString(1,7,Serial_RxPacket); 
			int angle = atoi(Serial_RxPacket);		//不用强转了吧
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
			Servo_SetAngle(angle);
			
		}	
	}
}
