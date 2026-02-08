#ifndef __Serial_H
#define __Serial_H

#include <stdio.h>
extern char Serial_RxPacket[];

void Serial_SendByte(uint8_t Byte);
void Serial_Init(void);
uint8_t Serial_GetRxFlag (void);

#endif
