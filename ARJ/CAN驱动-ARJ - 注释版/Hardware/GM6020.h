#ifndef __GM6020_H
#define __GM6020_H
// 作用：防止头文件被重复包含
// 原因：多个.c文件包含此头文件时，避免重复定义函数，导致编译错误
void GM6020_SetVoltage(uint16_t ID, float Voltage);
// 作用：声明GM6020电机电压控制函数
// 原因：告诉其他.c文件（如main.c）该函数的存在，以便跨文件调用，参数为电机ID和目标电压

#endif
// 作用：结束头文件保护宏
// 原因：与#ifndef配对使用，限定头文件的有效范围
