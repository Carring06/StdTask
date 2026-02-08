#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"
#include "MyCAN.h"
#include "GM6020.h"
#include "PID.h"

CanRxMsg RxMsg;
uint16_t Current_Angle;
uint16_t Current_Speed;
PID_SpeedStruct PID_Speed;
uint8_t SpeedPosition = 0;

int main(void)
{
	OLED_Init();
	Key_Init();
	MyCAN_Init();
	OLED_ShowString(1, 1, "Angle:");
	OLED_ShowString(2, 1, "RPM:");
	OLED_ShowString(3, 1, "Current:");
	OLED_ShowString(4, 1, "Temperature:");
	PID_Speed.Kp = 0.03;
	PID_Speed.Ki = 0.03;
	PID_Speed.Kd = 0.0;
	PID_Speed.I_Out = 0;
	PID_Speed.Last_E = 0;
	while (1)
	{
		if (Key_GetNum() == 1)
		{
			if (SpeedPosition == 3)
			{
				PID_Speed.I_Out = 0.0;
				SpeedPosition = 0;
			}
			else
			{
				PID_Speed.I_Out = 0.0;
				SpeedPosition ++;
			}
		}
		if (SpeedPosition == 0)
		{
			GM6020_SetVoltage(0x201, 0.0);
		}
		else if (SpeedPosition == 1)
		{
			GM6020_SetSpeed(0x201, 50, Current_Speed, &PID_Speed);
		}
		else if (SpeedPosition == 2)
		{
			GM6020_SetSpeed(0x201, 100, Current_Speed, &PID_Speed);
		}
		else if (SpeedPosition == 3)
		{
			GM6020_SetSpeed(0x201, 200, Current_Speed, &PID_Speed);
		}
		if (MyCAN_ReceiveFlag() == 1)
		{
			CAN_Receive(CAN1, CAN_FIFO0, &RxMsg);
			Current_Angle = ((RxMsg.Data[0] << 8) | RxMsg.Data[1]) * 360 / 8192;
			Current_Speed = (RxMsg.Data[2] << 8) | RxMsg.Data[3];
			if (Current_Speed > 60000)
			{
				Current_Speed -= 65536;
			}
			OLED_ShowNum(1, 7, ((RxMsg.Data[2] << 8) | RxMsg.Data[3]) * 360 / 8192, 3);
			OLED_ShowSignedNum(2, 5, Current_Speed, 5);
			OLED_ShowSignedNum(3, 9, (RxMsg.Data[4] << 8) | RxMsg.Data[5], 5);
			OLED_ShowNum(4, 13, RxMsg.Data[6], 3);
		}
	}
}
