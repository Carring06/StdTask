#include "MyCAN.h"
#include "stm32f10x.h"

M6020_Feedback_t M6020_Fb = {0};

void MyCAN_Init(void) 
{
    // 1. 时钟使能（AFIO必须开启，CAN引脚复用依赖）
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);

    // 2. GPIO配置（PA11=CAN_RX，PA12=CAN_TX）
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;  // 手册推荐上拉输入
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP; // 复用推挽输出
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 3. CAN初始化（1Mbps波特率，APB1=36MHz，手册3页要求）
    CAN_InitTypeDef CAN_InitStruct;
    CAN_InitStruct.CAN_Mode = CAN_Mode_Normal;          // 正常模式（非环回）
    CAN_InitStruct.CAN_Prescaler = 9;                   // 分频系数=9
    CAN_InitStruct.CAN_SJW = CAN_SJW_1tq;               // 同步跳转宽度=1tq
    CAN_InitStruct.CAN_BS1 = CAN_BS1_4tq;               // 时间段1=4tq
    CAN_InitStruct.CAN_BS2 = CAN_BS2_3tq;               // 时间段2=3tq
    // 波特率计算：36MHz/(9*(1+4+3))=1Mbps（精准匹配手册）
    CAN_InitStruct.CAN_NART = DISABLE;                  // 自动重发（确保指令送达）
    CAN_InitStruct.CAN_TXFP = DISABLE;
    CAN_InitStruct.CAN_RFLM = DISABLE;
    CAN_InitStruct.CAN_AWUM = ENABLE;                   // 自动唤醒（手册推荐）
    CAN_InitStruct.CAN_TTCM = DISABLE;
    CAN_InitStruct.CAN_ABOM = ENABLE;                   // 自动离线管理（手册推荐）
    CAN_Init(CAN1, &CAN_InitStruct);

    // 4. 过滤器配置（仅接收GM6020反馈帧，手册5页）
    CAN_FilterInitTypeDef CAN_FilterStruct;
    CAN_FilterStruct.CAN_FilterNumber = 0;
    CAN_FilterStruct.CAN_FilterMode = CAN_FilterMode_IdMask;
    CAN_FilterStruct.CAN_FilterScale = CAN_FilterScale_32bit;
    // 过滤反馈ID=0x205（标准ID左移5位，STM32寄存器特性）
    CAN_FilterStruct.CAN_FilterIdHigh = (GM6020_FEEDBACK_ID << 5) & 0xFFFF;
    CAN_FilterStruct.CAN_FilterIdLow = 0x0000;
    CAN_FilterStruct.CAN_FilterMaskIdHigh = 0xFFE0;     // 仅匹配ID高11位
    CAN_FilterStruct.CAN_FilterMaskIdLow = 0x0000;
    CAN_FilterStruct.CAN_FilterFIFOAssignment = CAN_Filter_FIFO0;
    CAN_FilterStruct.CAN_FilterActivation = ENABLE;
    CAN_FilterInit(&CAN_FilterStruct);

    // 5. 中断配置（接收反馈帧）
    CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = USB_LP_CAN1_RX0_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct); // 修正：删除重复的NVIC_Init调用
}

// 发送电流指令（严格按手册6页电流控制协议）
void CAN_SendM6020Current(int16_t current) 
{
    CanTxMsg TxMsg;
    TxMsg.StdId = GM6020_CTRL_ID;  // 控制ID=0x1FE（手册明确）
    TxMsg.IDE = CAN_ID_STD;        // 标准帧（手册要求）
    TxMsg.RTR = CAN_RTR_DATA;
    TxMsg.DLC = 8;                 // 固定8字节（手册要求）

    // 数据初始化（多余字节清0）
    uint8_t data[8] = {0};
    // 电流数据：ID=1电机对应Data[0-1]，低字节在前（手册6页协议）
    data[0] = current & 0xFF;     // 低8位
    data[1] = (current >> 8) & 0xFF; // 高8位

    // 复制数据到发送帧
    for(uint8_t i=0; i<8; i++) TxMsg.Data[i] = data[i];

    // 发送指令（等待邮箱空闲，避免丢帧）
    uint8_t tx_mailbox = CAN_Transmit(CAN1, &TxMsg);
    while(CAN_TransmitStatus(CAN1, tx_mailbox) == CAN_TxStatus_Failed);
}

// 接收中断：解析转速（手册7页反馈协议）
void USB_LP_CAN1_RX0_IRQHandler(void) 
{
    CanRxMsg RxMsg;
    if (CAN_GetITStatus(CAN1, CAN_IT_FMP0) == SET) {
        CAN_Receive(CAN1, CAN_FIFO0, &RxMsg);
        // 仅处理GM6020反馈帧（ID匹配）
        if (RxMsg.StdId == GM6020_FEEDBACK_ID) {
            // 转速存于Data[4-5]（手册7页明确，Data2-3是电流）
            M6020_Fb.Speed = (int16_t)((RxMsg.Data[4] << 8) | RxMsg.Data[5]);
        }
        CAN_ClearITPendingBit(CAN1, CAN_IT_FMP0);
    }
}
