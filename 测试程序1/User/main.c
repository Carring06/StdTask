/*

	Instructions:
	
	本测试代码集成化极高，代码所占空间大，不利于Debug
	需要用到哪些具体模块的时候，再去添加已完善模块即可
	
	不用的时候keil一下
*/


#include "stm32f10x.h"
#include "Timer.h"       
#include "OLED.h" 
#include "Key.h"
#include "Delay.h"  
#include "LED.h"
#include "Servo.h"
#include "AD.h"

uint8_t Mode;
uint8_t NUM;
uint16_t AD;
float Kp;

int main(void)
{	
	LED_Init();
	Key_Init ();
	OLED_Init ();
	Timer_Init();
	AD_Init ();
	
//	OLED_Printf(0 ,0 ,OLED_8X16 ,"Mode:");
//	OLED_Update();
    while(1)
    { 
		GPIO_SetBits(GPIOA, GPIO_Pin_7 | GPIO_Pin_11);
			
/*一、LED_Set函数的使用*/		
//		LED_Set(1,ON);
//		LED_Set(2,ON);
//		LED_Set(1,OFF);
//		LED_Set(2,OFF);

/*二、LEDx_Turn函数的使用*/		
//		if (Key_GetNum() == 1)	
//		{
//			LED1_Turn ();
//			LED2_Turn ();
//		}   
	
		
/*三、用MOde这个变量间接控制灯亮灭*/	
//	    OLED_Printf(40 ,0 ,OLED_8X16 ,"%d" ,Mode);
//        OLED_Update();			
//		if (Key_GetNum() == 1)	
//		{
//			Mode = !Mode;
//		}  
//		if(Mode == 1)
//		{
//			LED2_OFF ();
//			LED1_ON();
//		}
//		else
//		{
//			LED1_OFF ();
//			LED2_ON();
//		}


/*四、向下计数模式，中央对齐模式显示CNT变化*/
//		OLED_Printf(0, 0, OLED_8X16, "CNT:%05d", TIM_GetCounter(TIM1));
//		OLED_Update();
	
	
/*五、外部时钟——简单来说，外部引脚电平变化一次，增加一次CNT，当CNT=ARR，进一次中断*/	
//		OLED_Printf(0 ,0 ,OLED_8X16 ,"NUM=%05d",NUM );
//		OLED_Printf(0, 16, OLED_8X16, "CNT:%05d", TIM_GetCounter(TIM1));
//		OLED_Update();

/*六、显示浮点数*/

//	AD = AD_GetValue();
//	Kp = (float)AD / 4095 *1;	//Kp规定float,AD整形得强转
//	OLED_Printf (0, 0, OLED_8X16 , "AD=%04d",AD);
//	
//	OLED_Printf (0, 16, OLED_8X16 , "Kp=%.2f",Kp);
//	OLED_Update();
	} 
}       
        

void TIM1_UP_IRQHandler(void)
{
//	static uint16_t count;
    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
		Key_Tick();
		NUM ++;
		/*五、在TIM中断中实现LED闪烁（不在主循环延时，中断更不允许延迟。）*/	
//		count ++;
//		if(count == 100)
//		{
//			count = 0;
//			Mode = !Mode;
//			LED1_Turn ();
//			LED2_Turn ();
//		}
		
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}

