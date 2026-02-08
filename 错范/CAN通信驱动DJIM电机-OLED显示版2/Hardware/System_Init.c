#include "System_Init.h"
#include "stm32f10x.h"

void System_Init_All(void)
{
    SystemInit();        // 初始化系统时钟为72MHz（标准库自带）
    __enable_irq();      // 开启全局中断
}
