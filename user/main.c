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
