#ifndef __MYCAN_H
#define __MYCAN_H

#include "stm32f10x.h"

#define GM6020_FEEDBACK_ID 0x205
#define GM6020_CURRENT_CTRL_ID 0x1FE

typedef struct {
    int16_t Angle;
    int16_t Speed;
    float Current;
    uint8_t Temp;
} Motor_Feedback_t;

extern Motor_Feedback_t M6020_Fb;
extern uint8_t CAN_Work_Status;

void MyCAN_Init(void);
void CAN_SendM6020Current(int16_t current);

#endif
