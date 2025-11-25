#ifndef __AX_MOTOR_H
#define __AX_MOTOR_H


#include "stm32f10x.h"


void AX_MOTOR_Init(void); //电机PWM控制初始化

void AX_MOTOR_SetPWM(uint8_t MotorNum,int16_t PWM);//单电机控制

int myabs(int a);

#endif


