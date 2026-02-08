#include "stm32f10x.h"                  // Device header
#include "PID.h"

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
	uint32_t Timeout = 0;
	while (CAN_TransmitStatus(CAN1, TransmitMailbox) != CAN_TxStatus_Ok)
	{
		Timeout ++;
		if (Timeout > 100000)
		{
			break;
		}
	}
}

void GM6020_SetSpeed(uint16_t ID, uint16_t Target_Speed, uint16_t Current_Speed, PID_SpeedStruct* PID_Speed)
{
    PID_Speed->E = Target_Speed - Current_Speed;
    PID_Speed->P_Out = PID_Speed->Kp * PID_Speed->E;
    PID_Speed->I_Out += PID_Speed->Ki * PID_Speed->E;
    if (PID_Speed->I_Out < -24.0)
    {
        PID_Speed->I_Out = -24.0;
    }
    if (PID_Speed->I_Out > 24.0)
    {
        PID_Speed->I_Out = 24.0;
    }
    PID_Speed->D_Out = PID_Speed->Kd * (PID_Speed->E - PID_Speed->Last_E);
    PID_Speed->Total_Out = PID_Speed->P_Out + PID_Speed->I_Out + PID_Speed->D_Out;
    PID_Speed->Last_E = PID_Speed->E;
    if (PID_Speed->Total_Out < -24.0)
    {
        PID_Speed->Total_Out = -24.0;
    }
    if (PID_Speed->Total_Out > 24.0)
    {
        PID_Speed->Total_Out = 24.0;
    }
    GM6020_SetVoltage(ID, PID_Speed->Total_Out);
}
