#include "MyCAN.h"
#include "stm32f10x.h"

Motor_Feedback_t M6020_Fb = {0};
uint8_t CAN_Work_Status = 0;  // 全局变量定义

void MyCAN_Init(void)
{
    // 时钟使能
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);

    // GPIO配置
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // CAN初始化（极简配置）
    CAN_InitTypeDef CAN_InitStruct;
    CAN_DeInit(CAN1);
    CAN_InitStruct.CAN_Mode = CAN_Mode_Normal;
    CAN_InitStruct.CAN_Prescaler = 9;
    CAN_InitStruct.CAN_SJW = CAN_SJW_1tq;
    CAN_InitStruct.CAN_BS1 = CAN_BS1_4tq;
    CAN_InitStruct.CAN_BS2 = CAN_BS2_3tq;
    CAN_InitStruct.CAN_TTCM = DISABLE;
    CAN_InitStruct.CAN_ABOM = DISABLE;
    CAN_InitStruct.CAN_AWUM = DISABLE;
    CAN_InitStruct.CAN_NART = DISABLE;
    CAN_InitStruct.CAN_RFLM = DISABLE;
    CAN_InitStruct.CAN_TXFP = DISABLE;
    CAN_Init(CAN1, &CAN_InitStruct);

    // 过滤器配置（接收所有帧）
    CAN_FilterInitTypeDef CAN_FilterStruct;
    CAN_FilterStruct.CAN_FilterNumber = 0;
    CAN_FilterStruct.CAN_FilterMode = CAN_FilterMode_IdMask;
    CAN_FilterStruct.CAN_FilterScale = CAN_FilterScale_32bit;
    CAN_FilterStruct.CAN_FilterIdHigh = 0x0000;
    CAN_FilterStruct.CAN_FilterIdLow = 0x0000;
    CAN_FilterStruct.CAN_FilterMaskIdHigh = 0x0000;
    CAN_FilterStruct.CAN_FilterMaskIdLow = 0x0000;
    CAN_FilterStruct.CAN_FilterFIFOAssignment = CAN_Filter_FIFO0;
    CAN_FilterStruct.CAN_FilterActivation = ENABLE;
    CAN_FilterInit(&CAN_FilterStruct);

    CAN_ITConfig(CAN1, CAN_IT_FMP0, DISABLE);
}

void CAN_SendM6020Current(int16_t current) 
{
    CanTxMsg TxMsg;
    TxMsg.StdId = GM6020_CURRENT_CTRL_ID;
    TxMsg.RTR = CAN_RTR_DATA;
    TxMsg.IDE = CAN_ID_STD;
    TxMsg.DLC = 8;

    uint8_t data[8] = {0};
    data[0] = current & 0xFF;
    data[1] = (current >> 8) & 0xFF;
    for(uint8_t i=0; i<8; i++) TxMsg.Data[i] = data[i];

    uint8_t tx_mailbox = CAN_Transmit(CAN1, &TxMsg);
    while(CAN_TransmitStatus(CAN1, tx_mailbox) == CAN_TxStatus_Failed);

    CanRxMsg RxMsg;
    if(CAN_MessagePending(CAN1, CAN_FIFO0) > 0)
    {
        CAN_Receive(CAN1, CAN_FIFO0, &RxMsg);
        if(RxMsg.StdId == GM6020_CURRENT_CTRL_ID)
        {
            CAN_Work_Status = 1;
        }
        else
        {
            CAN_Work_Status = 0;
        }
    }
    else
    {
        CAN_Work_Status = 0;
    }
}

void USB_LP_CAN1_RX0_IRQHandler(void)
{
    CanRxMsg RxMsg;
    if(CAN_GetITStatus(CAN1, CAN_IT_FMP0) == SET)
    {
        CAN_Receive(CAN1, CAN_FIFO0, &RxMsg);
        if(RxMsg.StdId == GM6020_FEEDBACK_ID) {
            M6020_Fb.Angle = (RxMsg.Data[0] << 8) | RxMsg.Data[1];
            M6020_Fb.Current = (int16_t)((RxMsg.Data[2] << 8) | RxMsg.Data[3]) / 10.0f;
            M6020_Fb.Speed = (int16_t)((RxMsg.Data[4] << 8) | RxMsg.Data[5]);
            M6020_Fb.Temp = RxMsg.Data[6];
        }
        CAN_ClearITPendingBit(CAN1, CAN_IT_FMP0);
    }
}
