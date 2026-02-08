#include "stm32f10x.h"                  // Device header

void PWM_Init(void)
{
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM2,ENABLE);
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	// 作用：设置GPIO模式为“复用推挽输出”
    // 原因：PA1引脚需复用为TIM2_CH2的PWM输出功能，“复用”表示引脚功能交给定时器外设，“推挽输出”确保PWM信号的驱动能力强，波形稳定

	GPIO_InitStructure.GPIO_Pin =GPIO_Pin_1;	
	// 作用：指定配置的引脚为PA1
    // 原因：TIM2的CH2通道默认映射到PA1（STM32F103C8T6引脚定义），需配置该引脚才能输出PWM波形
	
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init (GPIOA,&GPIO_InitStructure);
	
	
	TIM_InternalClockConfig(TIM2);
	// 作用：指定配置的引脚为PA1
    // 原因：TIM2的CH2通道默认映射到PA1（STM32F103C8T6引脚定义），需配置该引脚才能输出PWM波形
//为啥要配置时基单元	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	// 作用：声明定时器时基初始化结构体变量，存储时基配置参数
    // 原因：定时器时基配置包括分频系数、计数模式、自动重载值等，用结构体统一管理，便于修改和维护
	
	TIM_TimeBaseInitStructure.TIM_ClockDivision =TIM_CKD_DIV1;
	// 作用：设置时钟分频系数为1（不分频）
    // 原因：时钟分频用于调整定时器的采样时钟与计数时钟的比例，不分频时计数时钟直接等于定时器输入时钟，精度最高
	
	TIM_TimeBaseInitStructure.TIM_CounterMode =TIM_CounterMode_Up;
	// 作用：设置定时器为向上计数模式
    // 原因：向上计数是PWM生成的常用模式，计数器从0计数到自动重载值（ARR）后复位，适合生成周期性波形
	
	TIM_TimeBaseInitStructure.TIM_Period =20000 - 1;
	TIM_TimeBaseInitStructure.TIM_Prescaler =72 - 1;
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter =0;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);
	
	TIM_OCInitTypeDef TIM_OCInitStructure;
	// 作用：声明定时器输出比较初始化结构体变量，存储PWM配置参数
    // 原因：输出比较模块用于生成PWM波形，需配置输出模式、极性、占空比等参数，用结构体统一管理
	
	TIM_OCStructInit(&TIM_OCInitStructure);
	TIM_OCInitStructure.TIM_OCMode=TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity=TIM_OCPolarity_High;
	// 作用：设置PWM输出极性为高电平有效
    // 原因：高电平有效表示PWM波形的高电平部分为有效信号（如舵机的角度控制信号），与大多数外设的控制逻辑一致

	TIM_OCInitStructure.TIM_OutputState=TIM_OutputState_Enable;
	// 作用：启用定时器通道2的输出功能
    // 原因：需开启通道输出才能在PA1引脚产生PWM波形，否则通道仅内部计数，无外部输出
	
	TIM_OCInitStructure.TIM_Pulse=0;
	// 作用：设置比较值（CCR）为0
    // 原因：初始占空比为0（高电平时间0μs），避免初始化后引脚输出高电平导致外设误动作，后续可通过PWM_SetCompare2函数修改占空比

	TIM_OC2Init(TIM2,&TIM_OCInitStructure);
	
	TIM_Cmd(TIM2,ENABLE);
	
}	
// 函数总结：PWM_Init
// 核心功能：初始化TIM2定时器通道2，配置PA1引脚为PWM输出，生成50Hz的PWM信号（20ms周期），初始占空比为0
// 设计逻辑：遵循“时钟开启→引脚配置→定时器时基配置→输出比较配置→定时器启用”的STM32 PWM初始化流程，
//			 参数适配舵机控制需求（50Hz周期），初始化后可通过修改比较值调整占空比

void PWM_SetCompare2(uint16_t Compare2)
{
	TIM_SetCompare2(TIM2,Compare2);
}	

// 函数总结：PWM_SetCompare2
// 核心功能：动态修改TIM2通道2的PWM占空比
// 设计逻辑：直接调用标准库函数TIM_SetCompare2，简化占空比修改操作，参数Compare2的范围为0~19999（对应0μs~20000μs高电平，即0%~100%占空比），适配50Hz PWM信号的占空比调节需求
