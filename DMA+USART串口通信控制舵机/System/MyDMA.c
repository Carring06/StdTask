#include "stm32f10x.h"                  // Device header

uint8_t MyDMA_Size;

void MyDMA_Init(uint32_t Addr1,uint32_t Addr2,uint16_t Size)
{
	MyDMA_Size=Size;									//赋值后，MyDMA_Size的值在全局内，均是Size
	
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
	
	DMA_InitTypeDef DMA_InitStructure;
	DMA_InitStructure.DMA_PeripheralBaseAddr =Addr1;	//源头地址，填USART1的地址 —— (uint32_t)&USART1->DR
	DMA_InitStructure.DMA_PeripheralDataSize =DMA_PeripheralDataSize_Byte;
	DMA_InitStructure.DMA_PeripheralInc =DMA_PeripheralInc_Enable;//外设地址不自增（USART-DR只有一个寄存器） DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_MemoryBaseAddr =Addr2;
	DMA_InitStructure.DMA_MemoryDataSize =DMA_MemoryDataSize_Byte;
	DMA_InitStructure.DMA_MemoryInc =DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_BufferSize =Size;				//DMA_TRANSFER_SIZE（#define DMA_TRANSFER_SIZE 1）/直接填1也行
	DMA_InitStructure.DMA_Mode =DMA_Mode_Normal;
	DMA_InitStructure.DMA_DIR =DMA_DIR_PeripheralSRC;	
	DMA_InitStructure.DMA_M2M =DMA_M2M_Enable;			//用USART应该得是Disable（硬件触发）
	DMA_InitStructure.DMA_Priority =DMA_Priority_High;
	DMA_Init(DMA1_Channel1,&DMA_InitStructure);			//留意一下，USART1_RX接在DMA1的通道5，USART1_TX接在了DMA1的通道4
	
	DMA_Cmd(DMA1_Channel1,DISABLE);  
//	USART_DMACmd(USART1,USART_DMAReq_Tx,ENABLE);————大概率是多余的
//	USART_DMACmd(USART1,USART_DMAReq_Rx,ENABLE);
}

void MyDMA_Transfer(void)
{
	DMA_Cmd(DMA1_Channel1,DISABLE);
	DMA_SetCurrDataCounter(DMA1_Channel1,MyDMA_Size);
	DMA_Cmd(DMA1_Channel1,ENABLE);	
	
	while(DMA_GetFlagStatus(DMA1_FLAG_TC1)==RESET);
	
	DMA_ClearFlag(DMA1_FLAG_TC1);
}
