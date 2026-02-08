#ifndef __PID_H
#define __PID_H

#include "stm32f10x.h"

typedef struct{
    float Kp;
    float Ki;
    float Kd;
    int16_t E;
    float P_Out;
    float I_Out;
    float D_Out;
    float Total_Out;
    uint16_t Last_E;
}PID_SpeedStruct;

typedef struct{
    float Kp;
    float Ki;
    float Kd;
    int16_t E;
    float P_Out;
    float I_Out;
    float D_Out;
    float Total_Out;
    uint16_t Last_E;
}PID_AngleStruct;

#endif
