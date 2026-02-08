#include "stm32f10x.h"                  // Device header
// 作用：引入STM32核心头文件
// 原因：操作CAN发送外设必须依赖该头文件的寄存器和结构体定义

void GM6020_SetVoltage(uint16_t ID, float Voltage)
{
    CanTxMsg TxMsg;
	// 作用：定义CAN发送数据结构体变量
	// 原因：STM32的CAN发送数据需通过该结构体组织，包含ID、数据、帧类型等信息
    int16_t Voltage_SetPoint = Voltage * 25000.0 / 24.0;
	// 作用：将用户输入的电压值（V）换算为GM6020识别的指令值
	// 原因：① GM6020的电压指令范围是-25000~+25000，对应电机电源电压24V；
	//       ② 换算公式：指令值 = 目标电压 * 25000 / 24，实现电压到指令值的线性转换
    if (ID == 0x201)
    {
        TxMsg.StdId = 0x1FF;
		// 作用：配置CAN发送帧的标准ID为0x1FF
		// 原因：GM6020协议规定，ID=0x201~0x204的电机由0x1FF的CAN帧控制
        TxMsg.Data[0] = Voltage_SetPoint >> 8;
		// 作用：将电压指令值的高8位存入Data[0]
		// 原因：GM6020协议规定，ID=0x201的电机指令存储在CAN帧的Data0~Data1
        TxMsg.Data[1] = Voltage_SetPoint & 0xFF;
		// 作用：将电压指令值的低8位存入Data[1]
        TxMsg.Data[2] = 0x00;
        TxMsg.Data[3] = 0x00;
        TxMsg.Data[4] = 0x00;
        TxMsg.Data[5] = 0x00;
        TxMsg.Data[6] = 0x00;
        TxMsg.Data[7] = 0x00;
		// 作用：其他数据位填充0
		// 原因：仅控制ID=0x201的电机，无需配置其他数据位
    }
    else if (ID == 0x202)
    {
        TxMsg.StdId = 0x1FF;
        TxMsg.Data[0] = 0x00;
        TxMsg.Data[1] = 0x00;
        TxMsg.Data[2] = Voltage_SetPoint >> 8;
		// 作用：将电压指令值高8位存入Data[2]
		// 原因：GM6020协议规定，ID=0x202的电机指令存储在Data2~Data3
        TxMsg.Data[3] = Voltage_SetPoint & 0xFF;
		// 作用：将电压指令值低8位存入Data[3]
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
		// 作用：将电压指令值高8位存入Data[4]
		// 原因：GM6020协议规定，ID=0x203的电机指令存储在Data4~Data5
        TxMsg.Data[5] = Voltage_SetPoint & 0xFF;
		// 作用：将电压指令值低8位存入Data[5]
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
		// 作用：将电压指令值高8位存入Data[6]
		// 原因：GM6020协议规定，ID=0x204的电机指令存储在Data6~Data7
        TxMsg.Data[7] = Voltage_SetPoint & 0xFF;
		// 作用：将电压指令值低8位存入Data[7]
    }
    else if (ID == 0x205)
    {
        TxMsg.StdId = 0x2FF;
		// 作用：配置CAN发送帧的标准ID为0x2FF
		// 原因：GM6020协议规定，ID=0x205~0x207的电机由0x2FF的CAN帧控制
        TxMsg.Data[0] = Voltage_SetPoint >> 8;
		// 作用：将电压指令值高8位存入Data[0]
		// 原因：GM6020协议规定，ID=0x205的电机指令存储在Data0~Data1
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
		// 作用：将电压指令值高8位存入Data[2]
		// 原因：GM6020协议规定，ID=0x206的电机指令存储在Data2~Data3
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
		// 作用：将电压指令值高8位存入Data[4]
		// 原因：GM6020协议规定，ID=0x207的电机指令存储在Data4~Data5
        TxMsg.Data[5] = Voltage_SetPoint & 0xFF;
        TxMsg.Data[6] = 0x00;
        TxMsg.Data[7] = 0x00;
    }
    TxMsg.ExtId = 0x00000000;
	// 作用：配置CAN发送帧的扩展ID为0
	// 原因：GM6020使用标准ID（11位）通信，无需配置扩展ID（29位）
    TxMsg.IDE = CAN_Id_Standard;
	// 作用：配置CAN帧类型为标准ID帧
	// 原因：与GM6020的通信协议一致，标准ID帧满足通信需求
    TxMsg.RTR = CAN_RTR_Data;
	// 作用：配置CAN帧类型为数据帧
	// 原因：向电机发送的是电压指令数据，需使用数据帧；远程帧用于请求数据，不适用
    TxMsg.DLC = 8;
	// 作用：配置CAN帧的数据长度为8字节
	// 原因：GM6020协议规定，控制帧固定为8字节长度
    uint8_t TransmitMailbox = CAN_Transmit(CAN1, &TxMsg);
	// 作用：将TxMsg中的数据发送到CAN1总线，返回发送使用的邮箱编号
	// 原因：STM32的CAN有3个发送邮箱，需调用此函数将数据写入邮箱并发送
	uint32_t Timeout = 0;
	// 作用：定义超时计数器变量
	// 原因：防止CAN发送超时导致程序卡死
	while (CAN_TransmitStatus(CAN1, TransmitMailbox) != CAN_TxStatus_Ok)
	{
		// 作用：等待CAN发送完成，检查发送邮箱的状态
		// 原因：确保数据成功发送到CAN总线，避免指令丢失
		Timeout ++;
		// 作用：超时计数器自增
		if (Timeout > 100000)
		{
			break;
			// 作用：超时后强制跳出循环
			// 原因：避免无限等待，提高程序健壮性
		}
	}
}
