#include "stm32f10x.h"
#include "Motor_Control.h"
#include "MyCAN.h"
#include "stddef.h"

// 全局电机状态
Motor_State Motor_GlobalState[MOTOR_NUM] = {0};

// 电流控制：发送电流指令（手册6页电流控制协议）
void Motor_SendCurrent(uint8_t motor_type, float current)
{
    if(motor_type >= MOTOR_NUM) return;

    uint8_t can_data[8] = {0};
    int16_t current_encode = 0;
    uint16_t ctrl_id = M6020_CURRENT_CTRL_ID;

    // 电流限幅（手册10页额定电流1.62A，留余量）
    if(current > 1.5f) current = 1.5f;
    if(current < -1.5f) current = -1.5f;

    // 电流转编码（手册6页：±16384对应±3A → 1A=5461编码）
    current_encode = (int16_t)(current * (M6020_MAX_CURRENT / 3.0f));

    // 字节序：低字节在前（手册6页协议要求）
    can_data[0] = current_encode & 0xFF;        // 低8位（ID=1电机对应Data[0-1]）
    can_data[1] = (current_encode >> 8) & 0xFF; // 高8位

    // 发送CAN指令
    MyCAN_SendFrame(ctrl_id, can_data);
    Motor_GlobalState[motor_type].given_current = current;
}

// 电压控制：发送电压指令（手册6页电压控制协议，新增）
void Motor_SendVoltage(uint8_t motor_type, int16_t voltage)
{
    if(motor_type >= MOTOR_NUM) return;

    uint8_t can_data[8] = {0};
    uint16_t ctrl_id = M6020_VOLTAGE_CTRL_ID;

    // 电压编码限幅（手册6页：±25000）
    if(voltage > M6020_MAX_VOLTAGE) voltage = M6020_MAX_VOLTAGE;
    if(voltage < -M6020_MAX_VOLTAGE) voltage = -M6020_MAX_VOLTAGE;

    // 字节序：低字节在前（手册6页协议要求）
    can_data[0] = voltage & 0xFF;        // 低8位（ID=1电机对应Data[0-1]）
    can_data[1] = (voltage >> 8) & 0xFF; // 高8位

    // 发送CAN指令
    MyCAN_SendFrame(ctrl_id, can_data);
    Motor_GlobalState[motor_type].given_voltage = voltage;
}

// 解析反馈数据（手册7页反馈协议）
void Motor_ParseFeedback(CanRxMsg *RxMsg)
{
    if(RxMsg == NULL) return;

    if(RxMsg->StdId == M6020_FEEDBACK_ID)
    {
        // 机械角度：Data[0-1]，范围0~8191（手册7页）
        Motor_GlobalState[MOTOR_M6020].angle = (RxMsg->Data[0] << 8) | RxMsg->Data[1];
        // 实际电流：Data[2-3]，单位0.1A（手册7页）
        Motor_GlobalState[MOTOR_M6020].real_current = (float)((int16_t)((RxMsg->Data[2] << 8) | RxMsg->Data[3])) / 10.0f;
        // 转速：Data[4-5]，单位rpm（手册7页）
        Motor_GlobalState[MOTOR_M6020].speed = (int16_t)((RxMsg->Data[4] << 8) | RxMsg->Data[5]);
    }
}
