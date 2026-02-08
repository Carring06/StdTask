#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Motor.h"
#include "Key.h"

uint8_t KeyNum;
int8_t Speed;

int main(void)
{
	OLED_Init();
	Motor_Init();
	Key_Init();
	
	OLED_ShowString(1, 1, "Speed:");
	
	while (1)
	{
		KeyNum = Key_GetNum();
		if (KeyNum == 1)
		{
			Speed += 10;
			if (Speed > 40)
			{
				Speed = -40;
			}
		}
		MotorA2_SetSpeed(Speed);
		MotorA9_SetSpeed(Speed);
		
		OLED_ShowSignedNum(1, 7, Speed, 3);
		OLED_ShowString(2, 7, "Max:40");
	}
}
