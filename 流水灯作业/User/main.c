#include "stm32f10x.h"                  // Device header
#include "Delay.h"

int main(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Mode= GPIO_Mode_Out_PP; 
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	
	
	while(1)
	{
		GPIO_Write(GPIOA,~0x0002);  	//A1
		Delay_ms(500);
		GPIO_Write(GPIOA,~0x0004);		//A2
		Delay_ms(500);
		GPIO_Write(GPIOA,~0x0008);		//A3
		Delay_ms(500);
		GPIO_Write(GPIOA,~0x0010);		//A4
		Delay_ms(500);
		GPIO_Write(GPIOA,~0x0020);		//A5
		Delay_ms(500);
	}
}	
