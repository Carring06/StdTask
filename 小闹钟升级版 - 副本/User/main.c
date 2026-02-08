#include "stm32f10x.h"
#include "Timer.h"       
#include "OLED.h" 
#include "Key.h"
#include "Delay.h"  
#include "Buzzer.h"

uint8_t second;
uint8_t minute;
uint8_t Mode;

int main(void)
{	
	Key_Init ();
	OLED_Init ();
	Timer_Init();
	Buzzer_Init ();
	
	OLED_Printf(0 ,0 ,OLED_8X16 ,"Mode:");
	OLED_Update();

    while(1)
    { 
		OLED_Printf(40 ,0 ,OLED_8X16 ,"%d" ,Mode);
        OLED_Update();			
		if (Key_GetNum() == 1)	
		{
			Mode = !Mode;
		}  
		
	} 
}       
        

void TIM1_UP_IRQHandler(void)
{

    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
		Key_Tick();
		
		
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}

