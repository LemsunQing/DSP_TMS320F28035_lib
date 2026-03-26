#ifndef __EPWM_H_
#define __EPWM_H_

#include "main.h"

// --- 同步模式宏定义 ---
#define EPWM_SYNC_MASTER  0  // 主模块：输出同步信号
#define EPWM_SYNC_SLAVE   1  // 从模块：接收同步信号并进行相位偏移

// --- 同步 Buck PWM 配置结构体 ---
typedef struct {
    volatile struct EPWM_REGS *EPwmRegs;
    Uint32 Frequency;
    float  DutyCycle;
    Uint16 DeadBand_ns;

    // --- 新增高级控制参数 ---
    Uint16 SyncMode;      // 同步模式 (MASTER 或 SLAVE)
    float  PhaseDegree;   // 相位偏移度数 (0.0 ~ 360.0)
} Buck_PWM_Config_t;

// --- 基础函数 ---
void HAL_EPWM_Buck_Init(Buck_PWM_Config_t *config);
void HAL_EPWM_UpdateDuty(volatile struct EPWM_REGS *regs, float duty);

// --- 高级扩展函数 ---
// 1. 配置触发 ADC 采样 (SOC)
void HAL_EPWM_Config_ADC_Trigger(volatile struct EPWM_REGS *regs);
// 2. 配置 Trip Zone (硬件过流保护)
void HAL_EPWM_Config_TripZone(volatile struct EPWM_REGS *regs);

#endif //__EPWM_H_
