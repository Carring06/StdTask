#include "stm32f10x.h"                  // Device header

void MyCAN_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  			
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;//Tx
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;//Rx
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
    CAN_InitTypeDef CAN_InitStructure;
	CAN_InitStructure.CAN_Mode = CAN_Mode_Normal;
	//波特率：36MHz / [6*(1+2+3)] = 1Mbps
	CAN_InitStructure.CAN_Prescaler = 6;			
	CAN_InitStructure.CAN_BS1 = CAN_BS1_3tq;
	CAN_InitStructure.CAN_BS2 = CAN_BS2_2tq;
	CAN_InitStructure.CAN_SJW = CAN_SJW_1tq;
	
/*
	禁用原因：GM6020 是 “实时控制” 场景，指令有时效性（比如 10ms 发一次新指令），
			  旧指令重发会干扰最新控制逻辑，所以禁用自动重发。
*/	
	CAN_InitStructure.CAN_NART = DISABLE;
	
/*
	禁用原因：当前只控制 GM6020，发送的指令只有 “电机控制帧” 一种，
			  没有多类型帧的优先级需求，所以禁用。
*/
	CAN_InitStructure.CAN_TXFP = DISABLE;
	
/*
	禁用原因：GM6020 反馈帧是周期性的（比如 100Hz），FIFO 满时覆盖旧数据（而非锁定），
			  能保证获取最新的电机状态，更适合实时控制，所以禁用。
*/	
	CAN_InitStructure.CAN_RFLM = DISABLE;

/*
	禁用原因：当前系统是 “持续运行” 的，不需要让 CAN 休眠，所以禁用自动唤醒
*/
	CAN_InitStructure.CAN_AWUM = DISABLE;
	
/*	
	禁用原因：当前是 “主动发送控制帧”（定时器中断触发），不需要时间触发模式，所以禁用
*/
	CAN_InitStructure.CAN_TTCM = DISABLE;
	
/*
	禁用原因：GM6020 通信要求稳定，离线后手动处理（比如重启 CAN）更可控，
			  避免自动恢复时的异常通信，所以禁用。
*/
	CAN_InitStructure.CAN_ABOM = DISABLE;
	
	CAN_Init(CAN1, &CAN_InitStructure);
	
//全通	
    CAN_FilterInitTypeDef CAN_FilterInitStructure;
	CAN_FilterInitStructure.CAN_FilterNumber = 0;
	CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000;
	CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;
	CAN_FilterInitStructure.CAN_FilterIdLow = 0x0000;
	CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x0000;
	CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_16bit;
	CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdMask;
	CAN_FilterInitStructure.CAN_FilterFIFOAssignment = CAN_Filter_FIFO0;
	CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;
	CAN_FilterInit(&CAN_FilterInitStructure);
}

uint8_t MyCAN_ReceiveFlag(void)
{
	if (CAN_MessagePending(CAN1, CAN_FIFO0) > 0) //FIFO0里面如果有信息，则条件成立
	{		//【CAN_MessagePending(CAN1, CAN_FIFO0)返回值 CAN1 外设的 FIFO0 中 “未读取的 CAN 帧数量”】	
		return 1;
	}
	return 0;
}

/*
	1. CAN_NART（自动重发）
启用（ENABLE）：场景→需要高可靠性（比如工业设备指令、数据传输）。
原因：发送失败后自动重发，确保数据能送达；
禁用（DISABLE）：场景→需要高实时性（比如电机 / 机器人控制）。
原因：旧指令重发会干扰最新控制逻辑，优先保证指令时效性。
	2. CAN_TXFP（发送 FIFO 优先级）
启用（ENABLE）：场景→多类型帧通信（比如同时发控制帧、状态帧）。
原因：可以给高优先级帧（比如紧急停止指令）分配更高优先级，优先发送；
禁用（DISABLE）：场景→单类型帧通信（比如只发电机控制帧）。
原因：只有一种帧，不需要优先级区分，简化逻辑。
	3. CAN_RFLM（接收 FIFO 锁定）
启用（ENABLE）：场景→需要保留历史数据（比如数据记录、故障溯源）。
原因：FIFO 满时拒绝新数据，避免覆盖旧数据；
禁用（DISABLE）：场景→需要实时最新数据（比如电机状态反馈）。
原因：FIFO 满时覆盖旧数据，确保获取的是最新状态。
	4. CAN_AWUM（自动唤醒）
启用（ENABLE）：场景→低功耗设备（比如电池供电的传感器）。
原因：CAN 休眠后，收到数据自动唤醒，节省功耗；
禁用（DISABLE）：场景→持续运行设备（比如电机控制器）。
原因：不需要休眠，保持 CAN 始终工作。
	5. CAN_TTCM（时间触发模式）
启用（ENABLE）：场景→同步通信（比如多设备按固定时间间隔交互）。
原因：按时间触发发送 / 接收，保证多设备通信同步；
禁用（DISABLE）：场景→主动触发通信（比如定时器 / 按键触发指令）。
原因：不需要时间同步，按需主动发送即可。
	6. CAN_ABOM（自动离线管理）
启用（ENABLE）：场景→无人值守设备（比如远程传感器）。
原因：CAN 离线后自动恢复，无需人工干预；
禁用（DISABLE）：场景→高可控性设备（比如电机 / 机器人）。
原因：离线后手动处理（比如重启 CAN、报警），避免自动恢复的异常通信。
*/
