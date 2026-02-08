#ifndef __MYCAN_H
#define __MYCAN_H

#include "stm32f10x.h"

// ------------- 严格按手册5-6页定义ID -------------
#define GM6020_DIP_ID       1       // 电机拨码ID（默认1，手册支持1-7）
#define GM6020_FEEDBACK_ID  (0x204 + GM6020_DIP_ID)  // 反馈ID=0x205（手册公式）
#define GM6020_CTRL_ID      0x1FE                     // 电流控制ID（手册明确）
// -------------------------------------------------

// 仅保留转速反馈（符合需求）
typedef struct {
    int16_t Speed;  // 实际转速(rpm)，手册7页定义
} M6020_Feedback_t;

extern M6020_Feedback_t M6020_Fb;

void MyCAN_Init(void);
void CAN_SendM6020Current(int16_t current);

#endif
