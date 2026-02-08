#ifndef __SERIAL_H
#define __SERIAL_H

#include "stm32f10x.h"

extern char Serial_RxPacket[10];

void Serial_Init(void);
void DMA_ParseProtocol(void);
void Serial_ClearBuffer(void);
uint8_t Serial_GetRxFlag(void);


#endif

