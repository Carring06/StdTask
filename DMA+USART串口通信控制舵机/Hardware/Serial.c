//现在不会乱码了，好好去注释，把每一行的作用理清楚
#include "stm32f10x.h"                  
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "Delay.h"  

#define DMA_RX_BUFFER_SIZE 6						
uint8_t DMA_RxBuffer[DMA_RX_BUFFER_SIZE];			
uint8_t Serial_RxFlag;
char Serial_RxPacket[10];
static uint8_t rx_index = 0; 

void Serial_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);	
	
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	
    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = 9600;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;		
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;				
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_Init(USART1, &USART_InitStructure);
	
    DMA_InitTypeDef DMA_InitStructure;
    DMA_DeInit(DMA1_Channel5);											
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&USART1->DR;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)DMA_RxBuffer;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_BufferSize =DMA_RX_BUFFER_SIZE;		
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;				
    DMA_Init(DMA1_Channel5, &DMA_InitStructure);
																
    DMA_Cmd(DMA1_Channel5, ENABLE);             
    USART_DMACmd(USART1, USART_DMAReq_Rx, ENABLE);
    USART_Cmd(USART1, ENABLE);                          
} 


void DMA_ParseProtocol(void)				
{
    uint8_t current_size = DMA_RX_BUFFER_SIZE - DMA_GetCurrDataCounter(DMA1_Channel5);
    uint8_t processed = 0;
	
    static uint8_t frame_state = 0;				
    static uint8_t data_cnt = 0;
	
    while (processed < current_size)
    {
        uint8_t rx_data = DMA_RxBuffer[rx_index];
        rx_index++;
        processed++;
        if (rx_index >= DMA_RX_BUFFER_SIZE) 
		{
			rx_index = 0;//1
		}	
        switch (frame_state)
        {
            case 0:
                if (rx_data == '#')
                {
                    frame_state = 1;
                    data_cnt = 0;
                    memset(Serial_RxPacket, 0, sizeof(Serial_RxPacket));
                }
                break;
            case 1:
                if (rx_data >= '0' && rx_data <= '9')
                {
                    if (data_cnt < 9)
					{
						Serial_RxPacket[data_cnt++] = rx_data;//2
					}
                }
                else if (rx_data == 'd')					
                {
                    Serial_RxPacket[data_cnt] = '\0';
                    Serial_RxFlag = 1;
                    frame_state = 0; 
                    processed = current_size;
                    data_cnt = 0;					
                }
                else if(rx_data == '!')						
                {
                    frame_state = 0;
                    data_cnt = 0;
                    memset(Serial_RxPacket, 0, sizeof(Serial_RxPacket));
                }
                break;
            default:
                frame_state = 0;
                data_cnt = 0;
                break;
        }
    }
}

uint8_t Serial_GetRxFlag(void)
{
    if (Serial_RxFlag == 1)
    {
        Serial_RxFlag = 0;
        return 1;
    }
    return 0;
}

void Serial_ClearBuffer(void)
{
    memset(Serial_RxPacket, 0, sizeof(Serial_RxPacket));
    Serial_RxFlag = 0;
    rx_index = 0;  
}


