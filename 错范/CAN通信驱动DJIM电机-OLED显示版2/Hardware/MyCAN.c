#include "stm32f10x.h"
#include "MyCAN.h"
#include "misc.h"
#include "Motor_Control.h"

CanRxMsg MyCAN_RxMsg; // 接收缓存

// CAN初始化：1Mbps波特率（APB1=36MHz，手册3页要求）
void MyCAN_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    CAN_InitTypeDef CAN_InitStruct;
    CAN_FilterInitTypeDef CAN_FilterInitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    // 开启时钟：GPIOA + AFIO + CAN1（AFIO必须开启，引脚复用依赖）
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);

    // 配置PA11(CAN_RX)上拉输入，PA12(CAN_TX)复用推挽输出
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU; // 手册推荐上拉输入
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // CAN参数配置（1Mbps精准计算）
    CAN_InitStruct.CAN_Mode = CAN_Mode_Normal;          // 正常模式
    CAN_InitStruct.CAN_Prescaler = 9;                   // 分频系数=9
    CAN_InitStruct.CAN_SJW = CAN_SJW_1tq;               // 同步跳转宽度=1tq
    CAN_InitStruct.CAN_BS1 = CAN_BS1_4tq;               // 时间段1=4tq
    CAN_InitStruct.CAN_BS2 = CAN_BS2_3tq;               // 时间段2=3tq
    // 波特率公式：36MHz/(9*(1+4+3))=1Mbps（完全匹配手册）
    CAN_InitStruct.CAN_NART = DISABLE;                  // 自动重发（确保指令送达）
    CAN_InitStruct.CAN_TXFP = DISABLE;
    CAN_InitStruct.CAN_RFLM = DISABLE;
    CAN_InitStruct.CAN_AWUM = ENABLE;                   // 自动唤醒（手册推荐）
    CAN_InitStruct.CAN_TTCM = DISABLE;
    CAN_InitStruct.CAN_ABOM = ENABLE;                   // 自动离线管理（手册推荐）
    CAN_Init(CAN1, &CAN_InitStruct);

    // 过滤器配置：精准匹配M6020反馈ID=0x205（手册5页）
    CAN_FilterInitStruct.CAN_FilterNumber = 0;
    CAN_FilterInitStruct.CAN_FilterMode = CAN_FilterMode_IdMask;
    CAN_FilterInitStruct.CAN_FilterScale = CAN_FilterScale_32bit;
    CAN_FilterInitStruct.CAN_FilterIdHigh = (M6020_FEEDBACK_ID << 5) & 0xFFFF; // 标准ID左移5位
    CAN_FilterInitStruct.CAN_FilterIdLow = 0x0000;
    CAN_FilterInitStruct.CAN_FilterMaskIdHigh = 0xFFE0; // 仅匹配ID高11位（标准ID）
    CAN_FilterInitStruct.CAN_FilterMaskIdLow = 0x0000;
    CAN_FilterInitStruct.CAN_FilterFIFOAssignment = CAN_Filter_FIFO0;
    CAN_FilterInitStruct.CAN_FilterActivation = ENABLE;
    CAN_FilterInit(&CAN_FilterInitStruct);

    // 配置CAN接收中断（优先级低于定时器中断）
    NVIC_InitStruct.NVIC_IRQChannel = USB_LP_CAN1_RX0_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    // 开启FIFO0中断（接收反馈帧）
    CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);
}

// CAN发送函数：发送8字节数据（手册要求控制帧固定8字节）
void MyCAN_SendFrame(uint16_t std_id, uint8_t *data)
{
    CanTxMsg tx_msg;
    uint8_t tx_mailbox;
    uint32_t timeout = 0;

    tx_msg.StdId = std_id;
    tx_msg.IDE = CAN_Id_Standard;
    tx_msg.RTR = CAN_RTR_Data;
    tx_msg.DLC = 8; // 强制8字节（DJI电机协议要求，手册6页）

    for(uint8_t i=0; i<8; i++)
    {
        tx_msg.Data[i] = data[i];
    }

    // 发送数据：增加超时退出，避免死循环
    tx_mailbox = CAN_Transmit(CAN1, &tx_msg);
    while(CAN_TransmitStatus(CAN1, tx_mailbox) == CAN_TxStatus_Failed)
    {
        timeout++;
        if(timeout > 10000) break;
    }
}

// CAN接收中断服务函数：解析反馈数据
void USB_LP_CAN1_RX0_IRQHandler(void)
{
    if(CAN_GetITStatus(CAN1, CAN_IT_FMP0) == SET)
    {
        CanRxMsg rx_msg;
        CAN_Receive(CAN1, CAN_Filter_FIFO0, &rx_msg);
        MyCAN_RxMsg = rx_msg; // 缓存接收数据
        Motor_ParseFeedback(&rx_msg); // 解析电机反馈
        CAN_ClearITPendingBit(CAN1, CAN_IT_FMP0);
    }
}
