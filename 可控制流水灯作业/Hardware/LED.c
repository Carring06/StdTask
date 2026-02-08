#include "stm32f10x.h"                  // Device header

void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA ,ENABLE);
	
	GPIO_InitTypeDef GPIO_LEDInitStructure;
	GPIO_LEDInitStructure.GPIO_Mode =GPIO_Mode_Out_PP;
	GPIO_LEDInitStructure.GPIO_Pin =GPIO_Pin_1 | GPIO_Pin_2 |GPIO_Pin_3 |GPIO_Pin_4 |GPIO_Pin_5;
	GPIO_LEDInitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA,&GPIO_LEDInitStructure);
	
	GPIO_SetBits (GPIOA,GPIO_Pin_1 | GPIO_Pin_2 |GPIO_Pin_3 |GPIO_Pin_4 |GPIO_Pin_5);

}
	
void LED1_ON(void)
{
	GPIO_ResetBits (GPIOA,GPIO_Pin_1);
}	

void LED2_ON(void)
{
	GPIO_ResetBits (GPIOA,GPIO_Pin_2);
}	

void LED3_ON(void)
{
	GPIO_ResetBits (GPIOA,GPIO_Pin_3);
}	

void LED4_ON(void)
{
	GPIO_ResetBits (GPIOA,GPIO_Pin_4);
}	

void LED5_ON(void)
{
	GPIO_ResetBits (GPIOA,GPIO_Pin_5);
}	

void LED_AllOff(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_1 | GPIO_Pin_2 |GPIO_Pin_3 |GPIO_Pin_4 |GPIO_Pin_5);
}	
