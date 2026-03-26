#ifndef __SYSINFO_H
#define __SYSINFO_H

#include "DSP28x_Project.h" // 关键：先包含这个，才能识别 Uint16 和 Uint32

//#define INCLKCO     1.0019
#define INCLKCO     1.00

// --- PWM 引脚定义 (GPIO 编号) ---
#define PWM1A_GPIO 0
#define PWM1B_GPIO 1
#define PWM2A_GPIO 2
#define PWM2B_GPIO 3
#define PWM3A_GPIO 4
#define PWM3B_GPIO 5
#define PWM4A_GPIO 6  // 新增：Pin 50
#define PWM4B_GPIO 7  // 新增：Pin 49

// --- 硬件保护引脚 ---
#define PWM_TZ1_GPIO 15 // 新增：Trip Zone 故障保护

#define Key1_GPIO 18
#define Key2_GPIO 17
#define Key3_GPIO 8
#define Key4_GPIO 25

/**@brief
 * ADCINB0  ADCINB0
 * ADCINB1  ADCINB1
 * ADCINB2  ADCINB2
 * ADCINB4  ADCINB4
 *
 * ADCINA4  ADCINA4
 * ADCINA2  ADCINA2
 * ADCINA1  ADCINA1
 * ADCINA0  ADCINA0
 * */

// --- 通信接口定义 ---
// SCI-A (串口)
#define SCIA_TXD_GPIO 12 // Pin 47
#define SCIA_RXD_GPIO 7  // Pin 49 (与PWM4B复用)

// I2C 接口
#define I2C1_SDA_GPIO 28 // Pin 40
#define I2C1_SCL_GPIO 29 // Pin 33
#define I2C2_SDA_GPIO 32 // 新增：Pin 2
#define I2C2_SCL_GPIO 33 // 新增：Pin 3

// --- ADC 通道定义 (ADC 采样序列索引) ---
// A组采样通道
#define ADC_CH_A0 0
#define ADC_CH_A1 1
#define ADC_CH_A2 2
#define ADC_CH_A4 4
// B组采样通道
#define ADC_CH_B0 8
#define ADC_CH_B1 9
#define ADC_CH_B2 10
#define ADC_CH_B4 12

void RuntoMem(void);

#endif  //__SYSINFO_H
