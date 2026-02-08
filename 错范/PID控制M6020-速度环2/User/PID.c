//#include "stm32f10x.h"                  // Device header
//#include "PID.h"

//void PID_Update(PID_t *p)
//{
//	p->Error1 = p->Error0;
//	p->Error0 = p->Target - p->Actual;
//	
//	if (p->Ki != 0)
//	{
//		p->ErrorInt += p->Error0;
//	}
//	else
//	{
//		p->ErrorInt = 0;
//	}
//	
//	p->Out = p->Kp * p->Error0
//		   + p->Ki * p->ErrorInt
//		   + p->Kd * (p->Error0 - p->Error1);
//	
//	if (p->Out > p->OutMax) {p->Out = p->OutMax;}
//	if (p->Out < p->OutMin) {p->Out = p->OutMin;}
//}

#include "PID.h"

void M6020_SpeedPID_Update(M6020_SpeedPID_t *pid) 
{
    pid->Error1 = pid->Error0;
    pid->Error0 = pid->Target - pid->Actual;
    
    if (pid->Ki != 0) 
	{
        pid->ErrorInt += pid->Error0;
    } 
	else 
	{
        pid->ErrorInt = 0;
    }
    
    pid->Out = pid->Kp * pid->Error0
             + pid->Ki * pid->ErrorInt
             + pid->Kd * (pid->Error0 - pid->Error1);
    
    if (pid->Out > pid->OutMax) pid->Out = pid->OutMax;
    if (pid->Out < pid->OutMin) pid->Out = pid->OutMin;
}
