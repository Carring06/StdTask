#include "stm32f10x.h"                  // Device header
#include "Delay.h"

void Buzzer_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_BuzzerInitStructure;
	
	GPIO_BuzzerInitStructure.GPIO_Mode =GPIO_Mode_Out_PP;		//引脚默认低电平
	// 作用：将PB12配置为“推挽输出模式”
    // 原因：
    // 1. 蜂鸣器需要通过GPIO输出高低电平来控制启停（高电平响/低电平停，或反之，取决于硬件接线）；
    // 2. 推挽输出（Out_PP）的驱动能力强（可直接驱动小功率蜂鸣器），输出电平清晰（高电平=VCC，低电平=GND），适合控制外设；
    // 3. 注释中“引脚默认低电平”是补充说明，实际默认电平由初始化后的GPIO状态决定，而非模式本身
	
	GPIO_BuzzerInitStructure.GPIO_Pin =GPIO_Pin_12;
	
	GPIO_BuzzerInitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOB,&GPIO_BuzzerInitStructure);
	
	GPIO_SetBits(GPIOB, GPIO_Pin_12);

}

void Buzzer_ON(void)
{
	GPIO_ResetBits (GPIOB,GPIO_Pin_12);							//将引脚设置成高电平，则响	
//	Delay_ms (500);
}	

void Buzzer_OFF(void)
{
	GPIO_SetBits (GPIOB,GPIO_Pin_12);	
//	Delay_ms (500);
}	
