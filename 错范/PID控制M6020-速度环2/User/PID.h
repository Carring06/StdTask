//#ifndef __PID_H
//#define __PID_H

//typedef struct {
//	float Target;
//	float Actual;
//	float Out;
//	
//	float Kp;
//	float Ki;
//	float Kd;
//	
//	float Error0;
//	float Error1;
//	float ErrorInt;
//	
//	float OutMax;
//	float OutMin;
//} PID_t;

//void PID_Update(PID_t *p);

//#endif

#ifndef __M6020_PID_H
#define __M6020_PID_H

typedef struct {
    float Target;  // 目标转速
    float Actual;  // 实际转速
    float Out;     // 输出电流
    
    float Kp;
    float Ki;
    float Kd;
    
    float Error0;
    float Error1;
    float ErrorInt;
    
    float OutMax;
    float OutMin;
} M6020_SpeedPID_t;

void M6020_SpeedPID_Update(M6020_SpeedPID_t *pid);

#endif
