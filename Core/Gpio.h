#ifndef __GPIO_H_
#define __GPIO_H_

#include "main.h"

// --- GPIO 模式定义 ---
#define GPIO_INPUT  0
#define GPIO_OUTPUT 1

// --- GPIO 驱动函数声明 ---
void GPIO_Setup(Uint16 gpio_num, Uint16 direction);
void GPIO_Write(Uint16 gpio_num, Uint16 level);
void GPIO_Toggle(Uint16 gpio_num);
Uint16 GPIO_Read(Uint16 gpio_num);

void PWM1_Init(float freq, float duty);
void PWM1_Set(float freq, float duty);

#endif //__GPIO_H_
