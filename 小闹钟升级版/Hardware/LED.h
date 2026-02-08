#ifndef __LED_H
#define __LED_H

/*用extern声明外部变量时，不需要再把初始值写出来
  extern char *ON = "ON";（×）
  extern char *OFF = "OFF";（×）
*/
extern char *ON ;
extern char *OFF ;

void LED_Init(void);
void LED1_ON(void);
void LED1_OFF(void);
void LED1_Turn(void);
void LED2_ON(void);
void LED2_OFF(void);
void LED2_Turn(void);
void LED_Set(uint8_t PIN_x,char *State);

#endif
