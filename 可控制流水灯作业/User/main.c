#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "Key.h"

uint8_t State=0;

int main(void)
{
	LED_Init ();
	Key_Init ();
	while(1)
	{
		while(State==0)
		{
			LED_AllOff ();
		}	
		LED1_ON();
		Delay_ms(100);
		GPIO_SetBits (GPIOA,GPIO_Pin_1);
		Delay_ms (100);
		//GPIO_Write(GPIOA, ~0x0002);     
		/*
		M32 标准库环境下，GPIO_Write(GPIOA, ~0x0002)能 “碰巧” 实现 
		“PA1 置低、其他置高”，但这是32 位取反的 “副作用”，属于不规范写法
		*/
		
		while(State==0)
		{
			LED_AllOff ();
		}	
		LED2_ON();
		Delay_ms(100);
		GPIO_SetBits (GPIOA,GPIO_Pin_2);
		Delay_ms (100);
		//GPIO_Write(GPIOA, ~0x0004);
		while(State==0)
		{
			LED_AllOff ();
		}	
		LED3_ON();
		Delay_ms(100);
		GPIO_SetBits (GPIOA,GPIO_Pin_3);
		Delay_ms (100);
		//GPIO_Write(GPIOA, ~0x0008);
		while(State==0)
		{
			LED_AllOff ();
		}	
		LED4_ON();
		Delay_ms(100);
		GPIO_SetBits (GPIOA,GPIO_Pin_4);
		Delay_ms (100);
		//GPIO_Write(GPIOA, ~0x0010);
		while(State==0)
		{
			LED_AllOff ();
		}	
		LED5_ON();
		Delay_ms(100);
		GPIO_SetBits (GPIOA,GPIO_Pin_5);
		Delay_ms (100);
		//GPIO_Write(GPIOA, ~0x0020);
	}
}	


void EXTI15_10_IRQHandler(void)
{
	
	if(EXTI_GetITStatus(EXTI_Line11)==SET )
	{
		if(State==0)
		{
			State=1;
		}
		else
		{
			State=0;
		}
		EXTI_ClearITPendingBit (EXTI_Line11);
	}
}	


//Pin0	0000 0000 0000 0001		0x0001	
//Pin1	0000 0000 0000 0010		0x0002	
//Pin2	0000 0000 0000 0100		0x0004	
//Pin3	0000 0000 0000 1000		0x0008	 
//Pin4	0000 0000 0001 0000		0x0010	 
//Pin5	0000 0000 0010 0000		0x0020	 
//Pin6	0000 0000 0100 0000		0x0040	 
//Pin7	0000 0000 1000 0000		0x0080	 
//Pin8	0000 0001 0000 0000		0x0100	 
//Pin9	0000 0010 0000 0000		0x0200	 
//Pin10	0000 0100 0000 0000		0x0400	 
//Pin11	0000 1000 0000 0000		0x0800	 
//Pin12	0001 0000 0000 0000		0x1000	 
//Pin13	0010 0000 0000 0000		0x2000	 
//Pin14	0100 0000 0000 0000		0x4000	 
//Pin15	1000 0000 0000 0000		0x8000	 
    
