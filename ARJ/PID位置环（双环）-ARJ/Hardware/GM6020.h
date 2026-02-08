#ifndef __GM6020_H
#define __GM6020_H

#include "PID.h"

void GM6020_SetVoltage(uint16_t ID, float Voltage);
void GM6020_SetSpeed(uint16_t ID, uint16_t Target_Speed, uint16_t Current_Speed, PID_SpeedStruct* PID_Speed);
void GM6020_SetAngle(uint16_t ID, uint16_t Target_Angle, uint16_t Current_Angle, uint16_t Current_Speed, PID_AngleStruct* PID_Angle, PID_SpeedStruct* PID_Speed);

#endif
