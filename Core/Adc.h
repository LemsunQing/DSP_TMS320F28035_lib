#ifndef __ADC_H_
#define __ADC_H_

#include "DSP28x_Project.h"

// --- ADC 触发源定义 (TRIGSEL) ---
#define ADC_TRIG_SW         0   // 软件触发 (由 CPU 强制触发)
#define ADC_TRIG_CPU_TIM0   1   // CPU 定时器 0 触发
#define ADC_TRIG_EPWM1_SOCA 5   // EPWM1 的 SOCA 触发 (后续闭环控制的主力)
#define ADC_TRIG_EPWM2_SOCA 7   // EPWM2 的 SOCA 触发

// --- ADC 配置结构体 ---
typedef struct {
    Uint16 SocNumber;   // 转换序列号: 0~15 (对应 SOC0 ~ SOC15)
    Uint16 Channel;     // 物理通道号: 如 ADC_CH_A2 (在 sysinfo.h 中已定义)
    Uint16 TrigSource;  // 触发源: 如 ADC_TRIG_SW
    Uint16 AcqWindow;   // 采样保持窗时间 (采集窗口宽度，填 6~63，建议 15)
} ADC_Config_t;

// --- API 函数声明 ---
void HAL_ADC_Init(void);
void HAL_ADC_ConfigSOC(ADC_Config_t *config);
Uint16 HAL_ADC_Read_Software(Uint16 soc_num);

#endif // __ADC_H_
