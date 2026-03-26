#ifndef __SCI_H_
#define __SCI_H_

#include "main.h"

// --- SCI 配置结构体 (HAL 风格) ---
typedef struct {
    volatile struct SCI_REGS *SciRegs; // 寄存器基地址 (如 &SciaRegs)
    Uint32 Baudrate;                   // 波特率 (如 115200)
    // F28035 通常默认使用 8数据位, 1停止位, 无校验 (8N1)，这里为了精简暂不把格式放入结构体
} SCI_Config_t;

// --- 基础 API 声明 ---
void HAL_SCI_Init(SCI_Config_t *config);
void HAL_SCI_SendChar(volatile struct SCI_REGS *regs, char c);
void HAL_SCI_SendString(volatile struct SCI_REGS *regs, const char *str);
char HAL_SCI_ReceiveChar(volatile struct SCI_REGS *regs);

#endif //__SCI_H_
