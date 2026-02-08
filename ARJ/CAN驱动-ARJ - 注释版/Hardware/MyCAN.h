#ifndef __MYCAN_H
#define __MYCAN_H
// 作用：防止头文件被重复包含
// 原因：多个.c文件包含此头文件时，避免重复定义函数和变量，导致编译错误
void MyCAN_Init(void);
// 作用：声明CAN总线初始化函数
// 原因：告诉其他.c文件（如main.c）该函数的存在，以便跨文件调用
uint8_t MyCAN_ReceiveFlag(void);
// 作用：声明CAN接收标志函数
// 原因：告诉其他.c文件该函数的存在，用于获取CAN接收数据状态

#endif
// 作用：结束头文件保护宏
// 原因：与#ifndef配对使用，限定头文件的有效范围
