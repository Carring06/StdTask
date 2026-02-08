#ifndef __PWM_H
#define __PWM_H

void PWM_LEDInit(void);
void PWM_ServoInit(void);
void PWM_MotorInit(void);
void PWM_SetCompare1(uint16_t Compare);
void PWM_SetCompare2(uint16_t Compare);
void PWM_SetCompare3(uint16_t Compare);

#endif
