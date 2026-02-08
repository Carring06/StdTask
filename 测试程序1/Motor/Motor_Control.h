#ifndef __MOTOR_CONTROL_H
#define __MOTOR_CONTROL_H

#include "stm32f10x_can.h"

// ------------- 按手册6页定义ID和参数 -------------
#define MOTOR_M6020          0
#define MOTOR_NUM            1
#define M6020_DIP_ID         1                   // 拨码ID=1（手册5页）
#define M6020_VOLTAGE_CTRL_ID 0x1FF              // 电压控制ID（手册6页）
#define M6020_CURRENT_CTRL_ID 0x1FE              // 电流控制ID（手册6页）
#define M6020_FEEDBACK_ID    (0x204 + M6020_DIP_ID) // 反馈ID=0x205（手册5页）
#define M6020_MAX_VOLTAGE    25000                // 电压控制最大编码（手册6页）
#define M6020_MAX_CURRENT    16384                // 电流控制最大编码（手册6页，对应3A）
#define M6020_RATED_CURRENT  8192                 // 额定电流编码（1.5A，接近手册1.62A）
// -------------------------------------------------

// 电机状态结构体
typedef struct
{
    int16_t angle;         // 机械角度（0~8191，手册7页）
    int16_t speed;         // 转速（rpm，手册7页）
    float real_current;    // 实际电流（A，手册7页）
    float given_current;   // 给定电流（A）
    int16_t given_voltage; // 给定电压编码（新增，适配电压控制）
}Motor_State;

// 全局变量声明
extern Motor_State Motor_GlobalState[];

// 函数声明
void Motor_SendCurrent(uint8_t motor_type, float current); // 电流控制
void Motor_SendVoltage(uint8_t motor_type, int16_t voltage); // 新增电压控制（手册支持）
void Motor_ParseFeedback(CanRxMsg *RxMsg);

#endif
