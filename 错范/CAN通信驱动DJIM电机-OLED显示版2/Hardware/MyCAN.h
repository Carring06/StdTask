#ifndef __MYCAN_H
#define __MYCAN_H

#include "stm32f10x.h"

extern CanRxMsg MyCAN_RxMsg;

void MyCAN_Init(void);
void MyCAN_SendFrame(uint16_t std_id, uint8_t *data);
void USB_LP_CAN1_RX0_IRQHandler(void);

#endif
