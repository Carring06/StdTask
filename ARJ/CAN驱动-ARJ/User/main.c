#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"
#include "MyCAN.h"
#include "GM6020.h"

uint8_t Mode = 0;
CanRxMsg RxMsg;

int main(void)
{
	OLED_Init();
	Key_Init();
	MyCAN_Init();
	OLED_ShowString(1, 1, "Angle:");
	OLED_ShowString(2, 1, "RPM:");
	OLED_ShowString(3, 1, "Current:");
	OLED_ShowString(4, 1, "Temperature:");
	
	while (1)
	{
		if (Key_GetNum() == 1)
		{
			if (Mode == 0)
			{
				Mode = 1;
			}
			else
			{
				Mode = 0;
			}
		}
		if (Mode == 0)
		{
			GM6020_SetVoltage(0x201, 0.0);
		}
		else
		{
			GM6020_SetVoltage(0x201, 15.0);
		}
		if (MyCAN_ReceiveFlag() == 1)
		{
			CAN_Receive(CAN1, CAN_FIFO0, &RxMsg);
			OLED_ShowNum(1, 7, ((RxMsg.Data[0] << 8) | RxMsg.Data[1]) * 360 / 8192, 3);
			OLED_ShowNum(2, 5, (RxMsg.Data[2] << 8) | RxMsg.Data[3], 5);
			OLED_ShowSignedNum(3, 9, (RxMsg.Data[4] << 8) | RxMsg.Data[5], 5);
			OLED_ShowNum(4, 13, RxMsg.Data[6], 3);
		}
	}
}
