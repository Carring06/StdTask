#include "stm32f10x.h"
#include "Timer.h"       
#include "OLED.h" 
#include "Key.h"
#include "Delay.h"  
#include "LED.h"
#include "CountSensor.h"

/*
	Mode代表反向
	Count表速度，越大越大快，极限7
	
	
	给中断里面的代码建个模块吧
*/

uint16_t  T1=200;
uint16_t T2=400;
uint16_t T3=600;
uint16_t T4=800;

uint8_t KeyNum;
uint8_t Mode;
uint8_t Count;

int main(void)
{	
	LED_Init();
	Key_Init ();
	OLED_Init ();
	Timer_Init();
	CountSensor_Init();
	
    while(1)
    { 
		OLED_Printf(0 ,0 ,OLED_8X16 ,"Mode:%d", Mode);
		OLED_Printf(0 ,16 ,OLED_8X16 ,"Count:%d", CountSensor_Count);
		OLED_Printf(0 ,32,OLED_8X16 ,"TI:%03d", T1);
		OLED_Update();
		
	} 
}       
        

void TIM1_UP_IRQHandler(void)
{

    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
		
		static uint16_t count;
		count ++;
		if(Mode == 0)	
		{
			if(count == T1)
			{
				GPIO_Write(GPIOA,~0x0001); //0
			}	
			if(count == T2)
			{	
				GPIO_Write(GPIOA,~0x0002);  //1
			}	
			if(count == T3)
			{
				GPIO_Write(GPIOA,~0x0004); //2
			}	
			if(count == T4)
			{
				GPIO_Write(GPIOA,~0x0008);  //3
				count = 0;
			}	
	   }
	   else if(Mode == 1)
	   {
		   
			if(count == T1)
			{
				GPIO_Write(GPIOA,~0x0008);  //3
			}	
			if(count == T2)
			{	
				GPIO_Write(GPIOA,~0x0004); //2
			}	
			if(count == T3)
			{
				GPIO_Write(GPIOA,~0x0002);  //1
			}	
			if(count == T4)
			{
				GPIO_Write(GPIOA,~0x0001); //0
				count = 0;
			}	
	   }
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}

void EXTI15_10_IRQHandler(void)
{
	
	if(EXTI_GetITStatus(EXTI_Line11)==SET )
	{
		/*如果出现数据乱跳的现象，可再次判断引脚电平，以避免抖动*/
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0)
		{
			//抖动明显的话可加加延时，不能太多，不可卡在中断太久，按按键不可太急促
			//也有其他消抖措施的，这里没采用，不过搞项目还是要的
//			Delay_ms (20);	
			Mode = !Mode ;
//			Delay_ms (20);
			EXTI_ClearITPendingBit (EXTI_Line11);
		}
	
	}
	if (EXTI_GetITStatus(EXTI_Line14) == SET)
	{
		/*如果出现数据乱跳的现象，可再次判断引脚电平，以避免抖动*/
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0)
		{
			CountSensor_Count ++;
			
			//限制最低60ms
			if(CountSensor_Count < 8)
			{
				T1 -=20;
				T2 -=20;
				T3 -=20;
				T4 -=20;
				
			}
					
		}
		EXTI_ClearITPendingBit(EXTI_Line14);
	}
}


