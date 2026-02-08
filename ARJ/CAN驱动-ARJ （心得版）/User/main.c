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
/*
		状态切换
*/		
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
//      可用以下代码替代		
/*    
		if (Key_GetNum() == 1)			
		{
			Mode = !Mode;
		}
		
*/		
		
		
/*
		状态0，电机静止
		状态1，电机转动（电压给定值范围：-25000~0~25000,对应最大转矩电压范围 -24V~0~24V。）
		【
		手册中默认 “数字指令值 = 目标电压 × (25000 ÷ 24)”
		因为额定电源是 24V，协议规定 24V 对应的数字指令是 25000）
		】
		重新去读手册，别懒
*/		
		if (Mode == 0)
		{
			GM6020_SetVoltage(0x201, 0.0);
		}
		else
		{
			GM6020_SetVoltage(0x201, 15.0);
		}
		
/*
		接收CAN总线上存在的数据并进行解析，这些数据其实是6020自主发送的
		数据域 DATA[0] DATA[1] DATA[2] DATA[3] DATA[4] DATA[5] DATA[6]   DATA[7]
		内容       机械角度			转速        实际转矩电流   电机温度  Null
			   高8位   低8位   高8位   低8位   高8位   低8位


*/		
		if (MyCAN_ReceiveFlag() == 1)
		{
			CAN_Receive(CAN1, CAN_FIFO0, &RxMsg);
			//用 | 实现对高低字节的拼接
			OLED_ShowNum(1, 7, ((RxMsg.Data[0] << 8) | RxMsg.Data[1]) * 360 / 8192, 3);
			OLED_ShowNum(2, 5, (RxMsg.Data[2] << 8) | RxMsg.Data[3], 5);
			OLED_ShowSignedNum(3, 9, (RxMsg.Data[4] << 8) | RxMsg.Data[5], 5);
			OLED_ShowNum(4, 13, RxMsg.Data[6], 3);
		}
	}
}
