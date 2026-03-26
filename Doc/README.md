# F28035 Sync-Buck Modular Framework

这是一个基于 **TI TMS320F28035** 处理器的开源电源开发框架。本项目旨在通过“STM32 化”的函数封装，降低 C2000 系列 DSP 的开发门槛，特别针对**同步 Buck 变换器**提供了高可靠性的驱动模块。

## 🚀 项目特性

- **模块化驱动 (HAL-like)**：模仿 STM32 HAL 库风格，将复杂的寄存器操作封装为易用的结构体配置。
- **同步 Buck 优化**：内置带死区控制（Dead-band）的互补 PWM 逻辑，支持高频开关应用。
- **时钟精准补偿**：针对内部振荡器（INTOSC）引入了 $INCLKCO = 1.0019$ 的动态校准系数。
- **双模式部署**：支持 Flash 与 RAM 下载模式的无缝切换。
- **AI 协作开发**：本项目通过与 **Gemini AI** 深度协作完成，代码注释详尽，逻辑清晰。

------

## 🛠 工具链与环境

- **IDE**: Code Composer Studio (CCS) v12.8.1+
- **编译器**: TI C2000 Compiler v22.6.1.LTS (COFF ABI)
- **调试器**: XDS100v2 USB Debug Probe
- **硬件目标**: TMS320F28035 (60MHz, 3.3V)

------

## 📂 项目结构

Plaintext

```
Demo/
├── App/            # 应用层任务 (如 task.c)
├── Core/           # 底层驱动层 (类似 HAL 库)
│   ├── Epwm.c/h    # PWM 核心驱动 (互补、死区)
│   ├── Gpio.c/h    # GPIO 通用控制
│   └── device_init # 系统时钟、中断、Flash 搬移
├── mid/            # 硬件抽象层
│   └── sysinfo.c/h # PCB 引脚映射与校准系数
├── LibSrc/         # TI 官方底层库文件
├── Cmd/            # 链接脚本 (F28035.cmd)
└── user/           # 主程序入口 (main.c)
```

------

## 🔧 快速开始

### 1. 时钟配置

系统默认配置为内部时钟源，主频计算公式如下：

$$SYSCLKOUT = \frac{INTOSC (10MHz) \times PLLCR (12)}{DIVSEL (2)} = 60MHz$$

外设参数计算时请务必包含 `INCLKCO` 补偿系数。

### 2. PWM 配置示例

在 `main.c` 中通过简单的结构体即可开启同步 Buck 驱动：

C

```
Buck_PWM_Config_t Buck_PWM1;
Buck_PWM1.EPwmRegs = &EPwm1Regs;
Buck_PWM1.Frequency = 100000;  // 100kHz
Buck_PWM1.DutyCycle = 0.3f;    // 30% 占空比
Buck_PWM1.DeadBand_ns = 200;   // 200ns 死区保护
HAL_EPWM_Buck_Init(&Buck_PWM1);
```

### 3. 切换 Flash/RAM 运行

- **Flash 模式**：在 `main.h` 中设置 `#define _FLASH_DOWN_ 1`，并包含 `F28035.cmd`。
- **RAM 模式**：设置 `#define _FLASH_DOWN_ 0`，并包含 `28035_RAM_lnk.cmd`。

------

## 🔌 硬件映射 (基于原理图)

| **功能**      | **引脚 (GPIO)**      | **描述**             |
| ------------- | -------------------- | -------------------- |
| **PWM1A/B**   | GPIO0 / GPIO1        | 同步 Buck 上下管驱动 |
| **KEY1-4**    | GPIO18 / 17 / 8 / 25 | 用户按键输入         |
| **SCI-TX/RX** | GPIO12 / GPIO7       | 调试串口             |
| **TZ1**       | GPIO15               | 硬件紧急停机保护     |

------

## 🤝 协作开发说明

本项目采用 **AI-Human 协同模式**。在开发过程中，开发者通过与 AI 交流技术逻辑、审查编译错误并实时优化代码结构。

> **注意**：在同步 Buck 调试过程中，务必先在不带功率负载的情况下观测 PWM 互补波形，确认死区时间（Dead-band）后再通电。

------



### 个人开发笔记

在使用EPWM模块时需要

定义PWM结构体

初始化系统底层，

系统函数初始化EPWM

使用自定义结构体

调用自封装库函数初始化

开启电闸，配置Flash搬移

进入死循环

以下为主函数

```c
#include "main.h"

// 定义 PWM 配置结构体
Buck_PWM_Config_t Buck_PWM1;
Buck_PWM_Config_t Buck_PWM2;

void main(void)
{
    // 1. 系统底层初始化 (关闭电闸 TBCLKSYNC = 0)
    Device_Init();
    Device_Start();
    
    // 2. 配置引脚：将 GPIO0/1 切换为 PWM 模式
    // 该函数在 TI 提供的 DSP2803x_Gpio.c 中
    InitEPwm1Gpio();
    InitEPwm2Gpio();

    // 3. 配置同步 Buck 核心参数
    Buck_PWM1.EPwmRegs = &EPwm1Regs;    // 使用 EPWM1 模块
    Buck_PWM1.Frequency = 100000;       // 频率 100kHz
    Buck_PWM1.DutyCycle = 0.3f;         // 初始占空比 30% (安全值)
    Buck_PWM1.DeadBand_ns = 200;        // 死区 200ns (保护功率管)

    Buck_PWM2.EPwmRegs = &EPwm2Regs;    // 使用 EPWM2 模块
    Buck_PWM2.Frequency = 200000;       // 频率 100kHz
    Buck_PWM2.DutyCycle = 0.5f;         // 初始占空比 30% (安全值)
    Buck_PWM2.DeadBand_ns = 200;        // 死区 200ns (保护功率管)

    // 4. 调用你封装的库函数进行初始化
    HAL_EPWM_Buck_Init(&Buck_PWM1);
    HAL_EPWM_Buck_Init(&Buck_PWM2);

    // 5. 开启电闸 (TBCLKSYNC = 1) 并根据配置执行 Flash 搬移
    Device_Start();

    // 6. 进入死循环
    for(;;)
    {
        // 测试：每隔一段时间微调一下占空比，观察波形变化
        // HAL_EPWM_UpdateDuty(&EPwm1Regs, 0.4f);
        DELAY_US(1000);
    }
}

```

优化PWM初始化函数后，能使用两组PWM输出设置主从模式，能够控制两者之间的相位

```c
#include "main.h"

Buck_PWM_Config_t Buck_PWM1;
Buck_PWM_Config_t Buck_PWM2;

void main(void)
{
    Device_Init();
    Device_Start();
    InitEPwm1Gpio();
    InitEPwm2Gpio();

    // ----------------------------------------------------
    // 配置 PWM1 为主机 (Master) - 0度相位
    // ----------------------------------------------------
    Buck_PWM1.EPwmRegs = &EPwm1Regs;
    Buck_PWM1.Frequency = 100000;
    Buck_PWM1.DutyCycle = 0.3f;
    Buck_PWM1.DeadBand_ns = 200;
    Buck_PWM1.SyncMode = EPWM_SYNC_MASTER; // 作为主时钟源发出同步信号
    Buck_PWM1.PhaseDegree = 0.0f;          // 相位 0度
    HAL_EPWM_Buck_Init(&Buck_PWM1);

    // ----------------------------------------------------
    // 配置 PWM2 为从机 (Slave) - 交错 180度相位
    // ----------------------------------------------------
    Buck_PWM2.EPwmRegs = &EPwm2Regs;
    Buck_PWM2.Frequency = 100000;       // 从机频率必须与主机一致
    Buck_PWM2.DutyCycle = 0.3f;
    Buck_PWM2.DeadBand_ns = 200;
    Buck_PWM2.SyncMode = EPWM_SYNC_SLAVE;  // 接收 PWM1 的同步信号
    Buck_PWM2.PhaseDegree = 60.0f;        // 错开 180度运行
    HAL_EPWM_Buck_Init(&Buck_PWM2);

    Device_Start(); // 开启总闸 TBCLKSYNC = 1，两路 PWM 瞬间同步

    for(;;)
    {
        // 如果你需要动态调整占空比，两路通常一起调
        // float new_duty = 0.4f;
        // HAL_EPWM_UpdateDuty(&EPwm1Regs, new_duty);
        // HAL_EPWM_UpdateDuty(&EPwm2Regs, new_duty);
        DELAY_US(1000);
    }
}

```

实例使用F28035的仅一个串口实现对串口发送的信息的回应

```c
#include "main.h"

// 声明全局外设对象
Buck_PWM_Config_t Buck_PWM1;
SCI_Config_t      Debug_Serial;

void main(void)
{
    Device_Init();
    Device_Start();

    // 1. 初始化 GPIO 复用 (假定你在 Gpio.c 已经写了 InitSciaGpio)
    InitEPwm1Gpio();
    InitSciaGpio(); // 配置 GPIO28/29 或 GPIO12/7 为 SCI 功能

    // 2. 初始化 串口
    Debug_Serial.SciRegs = &SciaRegs;
    Debug_Serial.Baudrate = 115200;
    HAL_SCI_Init(&Debug_Serial);

    // 3. 初始化 PWM
    Buck_PWM1.EPwmRegs = &EPwm1Regs;
    Buck_PWM1.Frequency = 100000;
    Buck_PWM1.DutyCycle = 0.3f;
    Buck_PWM1.DeadBand_ns = 200;
    Buck_PWM1.SyncMode = EPWM_SYNC_MASTER;
    Buck_PWM1.PhaseDegree = 0.0f;
    HAL_EPWM_Buck_Init(&Buck_PWM1);

    Device_Start();

    // 发送开机问候语
    HAL_SCI_SendString(Debug_Serial.SciRegs, "HEELO\r\n");

    for(;;)
    {
// 将 if 改为 while：只要 FIFO 里有数据，就一直读到空为止
        while (SciaRegs.SCIFFRX.bit.RXFFST != 0)
        {
            char rx_data = HAL_SCI_ReceiveChar(Debug_Serial.SciRegs);
            HAL_SCI_SendChar(Debug_Serial.SciRegs, rx_data);
        }

    }
}

```

实例：

使用到ADCINA2采集ADC数据使用串口回传

```c
#include "main.h"
#include <stdio.h> // 为了使用 sprintf

ADC_Config_t      Buck_Vout_ADC;
SCI_Config_t      Debug_Serial;
char              PrintBuffer[64]; // 用于串口拼接字符串的缓存

void main(void)
{
    Device_Init();
    Device_Start();
    InitSciaGpio();

    // 1. 初始化串口
    Debug_Serial.SciRegs = &SciaRegs;
    Debug_Serial.Baudrate = 115200;
    HAL_SCI_Init(&Debug_Serial);

    // 2. 初始化 ADC 模块
    HAL_ADC_Init();

    // 3. 配置 ADC 采样任务
    // 假设我们要用 SOC0 来采集 ADCINA2 引脚 (Buck 的输出电压反馈)
    Buck_Vout_ADC.SocNumber  = 0;                // 使用 0 号序列
    Buck_Vout_ADC.Channel    = ADC_CH_A2;        // 采集 A2 通道
    Buck_Vout_ADC.TrigSource = ADC_TRIG_SW;      // 软件手动触发
    Buck_Vout_ADC.AcqWindow  = 15;               // 采样窗 15 (建议值)
    HAL_ADC_ConfigSOC(&Buck_Vout_ADC);

    Device_Start();

    HAL_SCI_SendString(Debug_Serial.SciRegs, "ADC Test Started!\r\n");

    for(;;)
    {
        // 软件触发，读取 ADC 原始值 (0 ~ 4095)
        Uint16 adc_raw = HAL_ADC_Read_Software(0); // 对应 SOC0

        // 将 12 位 ADC 值转换为真实电压 (假设 3.3V 满量程)
        float real_voltage = (adc_raw / 4095.0f) * 3.3f;

        // 拼接字符串并发送
        // 注意：C2000 的 sprintf 处理浮点数可能会稍微消耗几百个时钟周期，但这在 500ms 的死循环里完全没问题
        sprintf(PrintBuffer, "ADC Raw: %d, Voltage: %.2f V\r\n", adc_raw, real_voltage);
        HAL_SCI_SendString(Debug_Serial.SciRegs, PrintBuffer);

        DELAY_US(50000); // 半秒测一次
    }
}


```

