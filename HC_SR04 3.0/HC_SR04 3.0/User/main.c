#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "HC_SR04.h"
/* ----------------------------------------------------------- *
main.c
为瑞萨/普中/野火等开发板适配  // 兼容主流STM32F103开发板

HCSR04超声波驱动            // 程序核心功能：HC-SR04测距
版本：V3.00                 // 驱动版本V3.00（高精度版）

说明：
  精度优化1.00，测量精度提升至小数点后两位  // 测距精度比基础版更高，支持小数
  驱动支持多种引脚配置，通过宏定义选择定时器 // 无需改核心代码，仅改宏定义即可换引脚/定时器
  仅支持ECHO引脚映射到TIM2、TIM3、TIM4、TIM5（每个定时器的通道一或通道二） // 关键限制：禁用TIM1，避免配置复杂导致卡死
  精度优化1.00 2024年xx月xx日更新          // 版本更新时间

代码开源，欢迎第三方交流支持QAQ  // 开源声明，可自由修改

 * --------------------   By:Cheers创作   -------------------- */
HCSR04_DisTance HCSR04_distance = {0};

int main(void)
{
	OLED_Init();
	HCSR04_Init();
	HCSR04_Start();
	
	OLED_ShowString(1, 1, "Distance:");
	OLED_ShowString(2, 1, "000.0000 CM");
	
	while (1)
	{
		if (HCSR04_Status & HCSR04_GETDATASUCCESSFUL)
		{
			HCSR04_GetDistance(&HCSR04_distance);
			OLED_ShowNum(2, 1, HCSR04_distance.DistanceInt, 3);
			OLED_ShowNum(2, 5, HCSR04_distance.DistanceFloat, 4);
			
			Delay_ms(100);
			HCSR04_Start();
		}
	}
}
