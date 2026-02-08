#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "Key.h"
#include "Buzzer.h"

uint16_t Num=0;
uint16_t Key_ON=0;
uint8_t Clock = 0;
uint16_t minute=0;
uint16_t second=0;

int main(void)
{
	OLED_Init();
	Timer_Init();
	Key_Init();
	Buzzer_Init ();
	
	OLED_ShowString(1, 1, "Time: ");
	OLED_ShowString (1, 8,"min" );
	OLED_ShowChar(1, 13, 's');
	OLED_ShowNum(1, 6, 00, 2);
	OLED_ShowNum(1, 11, 00, 2);  
	OLED_ShowString(2,1,"Clock:");
	OLED_ShowNum(2, 7, 0, 1);
	OLED_ShowString(3,1,"(ON=1,OFF=0)");
	while (1)
	{
		OLED_ShowNum(2,7,Clock,1);
		
		if(Key_ON==1)
		{	
		 
		OLED_ShowNum(1, 6, minute , 2); 
		OLED_ShowNum(1, 11,second , 2); 
		
		
		}
		
		else
		{
			if (second != 0 ||minute != 0) 
            {
                second = 0;
								minute = 0;
								OLED_ShowNum(1, 6, 00, 2);
								OLED_ShowNum(1, 11, 00, 2);  
            }
		}
		if(minute ==1&&second ==30)
		{
			while(Key_ON==1)
			{
				Buzzer_ON ();
				Delay_ms (500);
				Buzzer_OFF();
				Delay_ms (500);
				OLED_ShowNum(2,7,Clock,1);
				OLED_ShowNum(2,7,Clock,1);
			}
		}	
	}
}

void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		if (Key_ON == 1) 
        {
            second++;
			if(second ==60)
			{
				second =0;
				minute+=1;
			}
			
        }
		 TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}

//中断标志必清除，先判后清不迷路；
//普通状态不用管，硬件自动会更新；
//软件标志自己定，1 和 0 来控流程。

void EXTI15_10_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line11) == SET)
    {
			Delay_ms (20);
//			while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0)
			Key_ON = !Key_ON;
			EXTI_ClearITPendingBit(EXTI_Line11); 
			Delay_ms (20);
	}
	
}	

void EXTI0_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line0) == SET)
	{
		Delay_ms (20);
//		while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 0)
		Clock=!Clock;
		EXTI_ClearITPendingBit(EXTI_Line0); 
		Delay_ms (20);
	}	
}	
