#include "stm32f10x.h"                  // Device header

char *ON = "ON";
char *OFF = "OFF";

void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	GPIO_SetBits(GPIOA, GPIO_Pin_1 | GPIO_Pin_2);	
}	

void LED1_ON(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_7);
}

void LED1_OFF(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_7);
}

void LED1_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_7) == 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_7);
	}
	else
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_7);
	}
}

void LED2_ON(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_11);
}

void LED2_OFF(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_11);
}

void LED2_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_11) == 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_11);
	}
	else
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_11);
	}
}

void LED_Set(uint8_t PIN_x,char *State)
{
	if(PIN_x == 1&&State == ON)
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_7);
	}	
	else if(PIN_x == 1&&State == OFF)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_7);
	}	
	else if(PIN_x == 2&&State == ON)
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_11);
	}	
	else if(PIN_x == 2&&State == OFF)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_11);
	}	
}
	
