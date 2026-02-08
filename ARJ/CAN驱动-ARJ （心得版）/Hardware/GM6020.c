#include "stm32f10x.h"                  // Device header

void GM6020_SetVoltage(uint16_t ID, float Voltage)
{
    CanTxMsg TxMsg;
    int16_t Voltage_SetPoint = Voltage * 25000.0 / 24.0;
    if (ID == 0x201)
    {
        TxMsg.StdId = 0x1FF;
        TxMsg.Data[0] = Voltage_SetPoint >> 8;
        TxMsg.Data[1] = Voltage_SetPoint & 0xFF;
        TxMsg.Data[2] = 0x00;
        TxMsg.Data[3] = 0x00;
        TxMsg.Data[4] = 0x00;
        TxMsg.Data[5] = 0x00;
        TxMsg.Data[6] = 0x00;
        TxMsg.Data[7] = 0x00;
    }
    else if (ID == 0x202)
    {
        TxMsg.StdId = 0x1FF;
        TxMsg.Data[0] = 0x00;
        TxMsg.Data[1] = 0x00;
        TxMsg.Data[2] = Voltage_SetPoint >> 8;
        TxMsg.Data[3] = Voltage_SetPoint & 0xFF;
        TxMsg.Data[4] = 0x00;
        TxMsg.Data[5] = 0x00;
        TxMsg.Data[6] = 0x00;
        TxMsg.Data[7] = 0x00;
    }
    else if (ID == 0x203)
    {
        TxMsg.StdId = 0x1FF;
        TxMsg.Data[0] = 0x00;
        TxMsg.Data[1] = 0x00;
        TxMsg.Data[2] = 0x00;
        TxMsg.Data[3] = 0x00;
        TxMsg.Data[4] = Voltage_SetPoint >> 8;
        TxMsg.Data[5] = Voltage_SetPoint & 0xFF;
        TxMsg.Data[6] = 0x00;
        TxMsg.Data[7] = 0x00;
    }
    else if (ID == 0x204)
    {
        TxMsg.StdId = 0x1FF;
        TxMsg.Data[0] = 0x00;
        TxMsg.Data[1] = 0x00;
        TxMsg.Data[2] = 0x00;
        TxMsg.Data[3] = 0x00;
        TxMsg.Data[4] = 0x00;
        TxMsg.Data[5] = 0x00;
        TxMsg.Data[6] = Voltage_SetPoint >> 8;
        TxMsg.Data[7] = Voltage_SetPoint & 0xFF;
    }
    else if (ID == 0x205)
    {
        TxMsg.StdId = 0x2FF;
        TxMsg.Data[0] = Voltage_SetPoint >> 8;
        TxMsg.Data[1] = Voltage_SetPoint & 0xFF;
        TxMsg.Data[2] = 0x00;
        TxMsg.Data[3] = 0x00;
        TxMsg.Data[4] = 0x00;
        TxMsg.Data[5] = 0x00;
        TxMsg.Data[6] = 0x00;
        TxMsg.Data[7] = 0x00;
    }
    else if (ID == 0x206)
    {
        TxMsg.StdId = 0x2FF;
        TxMsg.Data[0] = 0x00;
        TxMsg.Data[1] = 0x00;
        TxMsg.Data[2] = Voltage_SetPoint >> 8;
        TxMsg.Data[3] = Voltage_SetPoint & 0xFF;
        TxMsg.Data[4] = 0x00;
        TxMsg.Data[5] = 0x00;
        TxMsg.Data[6] = 0x00;
        TxMsg.Data[7] = 0x00;
    }
    else if (ID == 0x207)
    {
        TxMsg.StdId = 0x2FF;
        TxMsg.Data[0] = 0x00;
        TxMsg.Data[1] = 0x00;
        TxMsg.Data[2] = 0x00;
        TxMsg.Data[3] = 0x00;
        TxMsg.Data[4] = Voltage_SetPoint >> 8;
        TxMsg.Data[5] = Voltage_SetPoint & 0xFF;
        TxMsg.Data[6] = 0x00;
        TxMsg.Data[7] = 0x00;
    }
    TxMsg.ExtId = 0x00000000;
    TxMsg.IDE = CAN_Id_Standard;
    TxMsg.RTR = CAN_RTR_Data;
    TxMsg.DLC = 8;
    uint8_t TransmitMailbox = CAN_Transmit(CAN1, &TxMsg);
/*	CAN_Transmit(CAN1, &TxMsg)
	返回值是 “被使用的发送邮箱编号”（STM32 的 CAN 有 3 个发送邮箱，
	编号是CAN_TxMailbox0/CAN_TxMailbox0/CAN_TxMailbox1/CAN_TxMailbox2，对应数值 0/1/2）。
*/
	uint32_t Timeout = 0;     
	while (CAN_TransmitStatus(CAN1, TransmitMailbox) != CAN_TxStatus_Ok) //等待发送成功
	{
		Timeout ++;
		if (Timeout > 100000)
		{
			break;
		}
	}
}
