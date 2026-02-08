#include "stm32f10x.h"
#include "Timer.h"       
#include "OLED.h" 
#include "Key.h"
#include "Delay.h"  
#include "Buzzer.h"
#include "LED.h" 

uint8_t second;
uint8_t minute;
uint8_t Mode;
uint8_t i;
uint8_t KeyNum;
uint8_t Clock;
//建个模块存放OLED显示
int main(void)
{	
	Key_Init ();
	OLED_Init ();
	Timer_Init();
	Buzzer_Init ();
//	LED_Init ();
	
	OLED_Printf (0 ,0 ,OLED_8X16 ,"Clock:");
	OLED_Printf (0 ,16 ,OLED_8X16 ,"Time:");
	OLED_Printf (56 ,16 ,OLED_8X16 ,"min");
	OLED_Printf (96 ,16 ,OLED_8X16 ,"s");
	OLED_Printf (0 ,32 ,OLED_8X16 ,"Timerun:");
	OLED_Printf(0 ,48 ,OLED_8X16 ,"Mode:");
	OLED_Update();
	
    while(1)
    { 
		OLED_Printf (48 ,0 , OLED_8X16 , "%02d", Clock);
//		OLED_Printf (40 ,16 , OLED_8X16 , "%02d", minute);
//		OLED_Printf (80 ,16 , OLED_8X16 , "%02d", second);
//		OLED_Printf (64 ,32 , OLED_8X16 , "%02d", i);
		OLED_Printf (40 ,48 , OLED_8X16 , "%02d", Mode);

		OLED_Update();
		
		KeyNum = Key_GetNum();
		if(KeyNum == 1)
		{
			Clock = !Clock;
		}	
		if(KeyNum == 2)
		{
			Mode = !Mode ;
		}	
		
		if(Clock == 1)
		{
			while(1)
			{
				
				OLED_Printf (40 ,16 , OLED_8X16 , "%02d", minute);
				OLED_Printf (80 ,16 , OLED_8X16 , "%02d", second);
				OLED_Printf (64 ,32 , OLED_8X16 , "%02d", i);
				OLED_Printf (40 ,48 , OLED_8X16 , "%02d", Mode);
				OLED_Update();
				
				if(second == 4 && minute == 1)
				{			
					for(i = 1; i<=15; i++)
					{
						OLED_Printf (40 ,16 , OLED_8X16 , "%02d", minute);
						OLED_Printf (80 ,16 , OLED_8X16 , "%02d", second);
						OLED_Printf (64 ,32 , OLED_8X16 , "%02d", i);
						OLED_Printf (40 ,48 , OLED_8X16 , "%02d", Mode);
						OLED_Update();								
						
						KeyNum = Key_GetNum();
						if(KeyNum == 1)
						{
							Clock = !Clock;
						}	
						if(KeyNum == 2)
						{
							Mode = !Mode ;
						}	
						if(Mode == 1)
						{
						Buzzer_ON ();				
						Buzzer_OFF ();
						}	
						if(Mode  == 0)
						{						
//							Mode = !Mode;
							OLED_Printf (40 ,48 , OLED_8X16 , "%02d", Mode);
							OLED_Update();
							break ;
						}
							
					}
							
				}	
				if(Mode  == 0)
				{						
					break ;
				}	
						
				
				
			}	

		}	
		OLED_Printf (64 ,32 , OLED_8X16 , "%02d", i);
					
		OLED_Update();
	}			
}       
        

void TIM1_UP_IRQHandler(void)
{

    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
		static uint16_t count;
		count ++;
		Key_Tick();
		
			if(count == 1000)
			{
				count = 0;
				second ++;
				if(second == 6)
				{
					second = 0;
					minute ++;
				}	
			}	

		
			
		
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}

