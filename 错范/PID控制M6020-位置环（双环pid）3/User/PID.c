#include "stm32f10x.h"                  // Device header
#include "PID.h"

void PID_Update(PID_t *p)
{
	p->Error1 = p->Error0;
	p->Error0 = p->Target - p->Actual;
	
	if (p->Ki != 0)
	{
		p->ErrorInt += p->Error0;
	}
	else
	{
		p->ErrorInt = 0;
	}
	
	p->Out = p->Kp * p->Error0
		   + p->Ki * p->ErrorInt
		   + p->Kd * (p->Error0 - p->Error1);
	
	if (p->Out > p->OutMax) {p->Out = p->OutMax;}
	if (p->Out < p->OutMin) {p->Out = p->OutMin;}
}

//void PID_Update(PID_t *p)
//{
//    p->Error1 = p->Error0;
//    p->Error0 = p->Target - p->Actual;
//    
//    if (p->Ki != 0)
//    {
//        p->ErrorInt += p->Error0;
//        // 新增：积分限幅，值建议为 OutMax/Kp
//        if(p->ErrorInt > p->OutMax/p->Kp) p->ErrorInt = p->OutMax/p->Kp;
//        if(p->ErrorInt < p->OutMin/p->Kp) p->ErrorInt = p->OutMin/p->Kp;
//    }
//    else
//    {
//        p->ErrorInt = 0;
//    }
//    
//    p->Out = p->Kp * p->Error0
//           + p->Ki * p->ErrorInt
//           + p->Kd * (p->Error0 - p->Error1);
//    
//    if (p->Out > p->OutMax) {p->Out = p->OutMax;}
//    if (p->Out < p->OutMin) {p->Out = p->OutMin;}
//}
