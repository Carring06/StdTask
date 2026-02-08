#include "stm32f10x.h"                  // Device header

//试试定时器级联


/*
1	TIM_Prescaler是 “定时器自身的时钟分频”，
	TIM_CKD_XXX是 “输入捕获采样的额外分频”。
	信号频率高 → 选DIV1（保证采样精度）；
    信号有干扰 / 频率低 → 选DIV2（提升抗干扰）
	
2	接TIM1_CH1 → PA8 引脚
	接TIM1_CH2 → PA9 引脚
	接TIM1_CH3 → PA10 引脚
	接TIM2_CH1 → PA0 引脚
	接TIM3_CH1 → PA6 引脚
	接TIM3_CH2 → PA7 引脚
	接TIM4_CH1 → PB6 引脚
	选其中一个引脚接舵机的 PWM 线即可。
	
3	TIM_SetCompare1	设置定时器的通道 1比较寄存器（CCR1）的值	定时器 CH1
	TIM_SetCompare2	设置定时器的通道 2比较寄存器（CCR2）的值	定时器 CH2
	TIM_SetCompare3	设置定时器的通道 3比较寄存器（CCR3）的值	定时器 CH3
	TIM_SetCompare4	设置定时器的通道 4比较寄存器（CCR4）的值	定时器 CH4
	（参照引脚定义表）
	
4	TIM_OC1Init	初始化定时器的通道 1输出比较功能	定时器 CH1
	TIM_OC2Init	初始化定时器的通道 2输出比较功能	定时器 CH2
	TIM_OC3Init	初始化定时器的通道 3输出比较功能	定时器 CH3
	TIM_OC4Init	初始化定时器的通道 4输出比较功能	定时器 CH4
	（参照引脚定义表）
*/


/*
	一、基本定时——TIM1
*/
void Timer_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
	
	TIM_InternalClockConfig(TIM1);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 1000 - 1;
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;		//72MHz / (1000*72) = 1KHz => 1ms
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);
	
	TIM_ClearFlag(TIM1, TIM_FLAG_Update);
	TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_Cmd(TIM1, ENABLE);
}


/*
	
	二、外部时钟——TIM_ExtTRGPSC_DIV4  预分频为4  四次记为一次	红外计次模块
								
	TIM1	PA12	表中 PA12 的复用功能包含TIM1_ETR
	TIM2	PA0		表中 PA0 的复用功能包含TIM2_CH1_ETR
	TIM3	无独立ETR引脚	STM32F103 中 TIM3 通常不配备独立 ETR 引脚
	TIM4	无独立ETR引脚	STM32F103 中 TIM4 通常不配备独立 ETR 引脚
*/
//void Timer_Init(void)
//{
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
//	
//	GPIO_InitTypeDef GPIO_InitStructure;
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;			//TIM1,2,3,4可选用的引脚是有规定的，不能乱选
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_Init(GPIOA, &GPIO_InitStructure);
//	
//	TIM_ETRClockMode2Config(TIM1 , TIM_ExtTRGPSC_DIV4 ,TIM_ExtTRGPolarity_Inverted,0x00 );
//	
//	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
//	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
//	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
//	TIM_TimeBaseInitStructure.TIM_Period = 10 - 1;
//	TIM_TimeBaseInitStructure.TIM_Prescaler = 1 - 1;		
//	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
//	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);
//	
//	TIM_ClearFlag(TIM1, TIM_FLAG_Update);
//	TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);
//	
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
//	
//	NVIC_InitTypeDef NVIC_InitStructure;
//	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
//	NVIC_Init(&NVIC_InitStructure);
//	
//	TIM_Cmd(TIM1, ENABLE);
//}

/*
	三、中央对齐模式
*/
//void Timer_Init(void)
//{
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
//	
//	TIM_InternalClockConfig(TIM1);
//	
//	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
//	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
//	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_CenterAligned1;
//	TIM_TimeBaseInitStructure.TIM_Period = 10000 - 1;
//	TIM_TimeBaseInitStructure.TIM_Prescaler = 65536 - 1;;		//72MHz / (1000*72) = 1KHz => 1ms
//	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
//	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);
//	
//	TIM_ClearFlag(TIM1, TIM_FLAG_Update);
//	TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);
//	
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
//	
//	NVIC_InitTypeDef NVIC_InitStructure;
//	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
//	NVIC_Init(&NVIC_InitStructure);
//	
//	TIM_Cmd(TIM1, ENABLE);
//}

/*
	四、CNT递减-向下计数模式
*/
//void Timer_Init(void)
//{
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
//	
//	TIM_InternalClockConfig(TIM1);
//	
//	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
//	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
//    // ========== 关键修改：向上→向下 ==========
//	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Down;
//    // ========================================
//	TIM_TimeBaseInitStructure.TIM_Period = 10000 - 1; 			
//	TIM_TimeBaseInitStructure.TIM_Prescaler = 65536 - 1;	//两个设置大一些，CNT变化就慢些		
//	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;		
//	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);
//	
//	TIM_ClearFlag(TIM1, TIM_FLAG_Update);
//	TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);
//	
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
//	
//	NVIC_InitTypeDef NVIC_InitStructure;
//	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
//	NVIC_Init(&NVIC_InitStructure);
//	
//	TIM_Cmd(TIM1, ENABLE);
//}

/*
void TIM1_UP_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
*/
