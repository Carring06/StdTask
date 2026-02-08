#include "stm32f10x.h"                  // Device header
// 作用：引入STM32核心头文件
// 原因：操作CAN和GPIO外设必须依赖该头文件的寄存器定义

void MyCAN_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	// 作用：使能GPIOA外设的时钟
	// 原因：STM32所有外设时钟默认关闭，PA11/PA12是CAN引脚，必须先使能GPIOA时钟才能配置引脚
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);
	// 作用：使能CAN1外设的时钟
	// 原因：CAN1挂载在APB1总线上，需单独使能时钟才能配置CAN参数
	GPIO_InitTypeDef GPIO_InitStructure;
	// 作用：定义GPIO初始化结构体变量
	// 原因：STM32的GPIO配置需通过结构体传递参数，简化配置流程
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	// 作用：配置GPIO模式为复用推挽输出
	// 原因：PA12是CAN_TX引脚，需复用为CAN外设的输出功能，推挽输出驱动能力强
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	// 作用：选择配置的GPIO引脚为PA12
	// 原因：PA12是CAN1的发送引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	// 作用：配置GPIO引脚速度为50MHz
	// 原因：CAN通信波特率较高（1Mbps），需要高速度匹配信号传输速率
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	// 作用：将上述配置参数应用到GPIOA外设
	// 原因：结构体配置完成后，需调用此函数才能生效
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	// 作用：重新配置GPIO模式为上拉输入
	// 原因：PA11是CAN_RX引脚，上拉输入可提高总线抗干扰能力，符合CAN总线电气规范
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	// 作用：选择配置的GPIO引脚为PA11
	// 原因：PA11是CAN1的接收引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	// 作用：配置引脚速度为50MHz
	// 原因：与TX引脚速度保持一致，保证通信同步
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	// 作用：将PA11的配置参数应用到GPIOA外设
    CAN_InitTypeDef CAN_InitStructure;
	// 作用：定义CAN初始化结构体变量
	// 原因：STM32的CAN配置需通过结构体传递参数
	CAN_InitStructure.CAN_Mode = CAN_Mode_Normal;
	// 作用：配置CAN工作模式为正常模式
	// 原因：正常模式下CAN可与外部设备（GM6020）通信，区别于环回自测模式
	CAN_InitStructure.CAN_Prescaler = 6;
	// 作用：配置CAN分频系数为6
	// 原因：结合APB1时钟36MHz和时间片配置，计算波特率：
	//       波特率 = 36MHz / (Prescaler * (BS1 + BS2 + SJW)) = 36/(6*(3+2+1)) = 1Mbps，匹配GM6020通信波特率
	CAN_InitStructure.CAN_BS1 = CAN_BS1_3tq;
	// 作用：配置CAN时间段1为3个时间片
	// 原因：CAN通信的位时序由BS1、BS2、SJW决定，此配置是1Mbps波特率的标准参数
	CAN_InitStructure.CAN_BS2 = CAN_BS2_2tq;
	// 作用：配置CAN时间段2为2个时间片
	// 原因：配合BS1和SJW，保证位时序正确，避免通信错误
	CAN_InitStructure.CAN_SJW = CAN_SJW_1tq;
	// 作用：配置CAN同步跳转宽度为1个时间片
	// 原因：用于CAN总线节点间的时钟同步，容错范围小，通信更稳定
	CAN_InitStructure.CAN_NART = DISABLE;
	// 作用：禁止自动重传功能（实际为开启，DISABLE表示开启）
	// 原因：CAN外设的NART位为0时，自动重传未发送成功的帧，确保指令必达GM6020
	CAN_InitStructure.CAN_TXFP = DISABLE;
	// 作用：禁止发送FIFO优先级
	// 原因：发送顺序按邮箱填充顺序，不按ID优先级，符合多电机控制需求
	CAN_InitStructure.CAN_RFLM = DISABLE;
	// 作用：禁止接收FIFO锁定模式
	// 原因：FIFO满时新数据覆盖旧数据，保证读取的始终是最新的电机反馈数据
	CAN_InitStructure.CAN_AWUM = DISABLE;
	// 作用：禁止自动唤醒模式
	// 原因：仅在主动唤醒时恢复通信，避免误唤醒
	CAN_InitStructure.CAN_TTCM = DISABLE;
	// 作用：禁止时间触发通信模式
	// 原因：使用普通数据通信模式，符合GM6020的通信协议
	CAN_InitStructure.CAN_ABOM = DISABLE;
	// 作用：禁止自动离线管理模式
	// 原因：保持CAN总线持续在线，避免意外离线导致通信中断
	CAN_Init(CAN1, &CAN_InitStructure);
	// 作用：将上述配置参数应用到CAN1外设
	// 原因：结构体配置完成后，需调用此函数才能生效，完成CAN初始化
    CAN_FilterInitTypeDef CAN_FilterInitStructure;
	// 作用：定义CAN过滤器初始化结构体变量
	// 原因：STM32的CAN过滤器需通过结构体配置，过滤无关CAN帧
	CAN_FilterInitStructure.CAN_FilterNumber = 0;
	// 作用：选择过滤器0
	// 原因：STM32F10x有14个CAN过滤器，选择过滤器0即可满足需求
	CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000;
	// 作用：配置过滤器ID高16位为0x0000
	// 原因：配合掩码0x0000，实现接收所有CAN帧的功能
	CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;
	// 作用：配置过滤器掩码高16位为0x0000
	// 原因：掩码位为0时，不限制对应ID位的值，即接收任意ID的CAN帧
	CAN_FilterInitStructure.CAN_FilterIdLow = 0x0000;
	// 作用：配置过滤器ID低16位为0x0000
	CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x0000;
	// 作用：配置过滤器掩码低16位为0x0000
	CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_16bit;
	// 作用：配置过滤器宽度为16位模式
	// 原因：16位模式可同时配置两个过滤器，提高过滤灵活性
	CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdMask;
	// 作用：配置过滤器模式为掩码模式
	// 原因：掩码模式通过ID和掩码的匹配规则过滤帧，适合接收固定范围ID的帧
	CAN_FilterInitStructure.CAN_FilterFIFOAssignment = CAN_Filter_FIFO0;
	// 作用：配置匹配的CAN帧存入FIFO0
	// 原因：与main.c中读取FIFO0的逻辑对应，确保数据读取路径一致
	CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;
	// 作用：使能CAN过滤器
	// 原因：过滤器默认关闭，需使能后才能生效，过滤无关CAN帧
	CAN_FilterInit(&CAN_FilterInitStructure);
	// 作用：将上述过滤器配置参数应用到CAN外设
	// 原因：结构体配置完成后，需调用此函数才能生效
}

uint8_t MyCAN_ReceiveFlag(void)
{
	if (CAN_MessagePending(CAN1, CAN_FIFO0) > 0)
	{
		// 作用：检查CAN1的FIFO0中是否有未读取的CAN帧
		// 原因：CAN_MessagePending函数返回FIFO中的未读帧数，大于0表示有数据
		return 1;
		// 作用：返回1，表示有数据可接收
	}
	return 0;
	// 作用：返回0，表示无数据可接收
}
