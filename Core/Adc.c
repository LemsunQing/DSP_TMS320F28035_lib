#include "Adc.h"

/**
 * @brief 初始化 ADC 模块 (上电并执行基础配置)
 */
void HAL_ADC_Init(void)
{
    EALLOW;
    // 1. 开启 ADC 外设时钟
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 1;

    // 2. 依次唤醒 ADC 的各个内部组件
    AdcRegs.ADCCTL1.bit.ADCBGPWD  = 1;      // 开启带隙基准 (Bandgap)
    AdcRegs.ADCCTL1.bit.ADCREFPWD = 1;      // 开启参考电压
    AdcRegs.ADCCTL1.bit.ADCPWDN   = 1;      // 开启 ADC 核心模拟电路
    AdcRegs.ADCCTL1.bit.ADCENABLE = 1;      // 使能 ADC
    AdcRegs.ADCCTL1.bit.ADCREFSEL = 0;      // 默认使用内部参考电压
    EDIS;

    // 3. 必须等待 1ms，让模拟电路的电压完全稳定！
    DELAY_US(1000);
}

/**
 * @brief 配置指定的 SOC (Start of Conversion) 序列
 */
void HAL_ADC_ConfigSOC(ADC_Config_t *config)
{
    EALLOW;

    // 利用指针数组的特性，巧妙映射 16 个连续的 SOC 控制寄存器
    // 这样就不用写一长串 switch-case 语句了
    volatile union ADCSOCxCTL_REG *soc_regs = &AdcRegs.ADCSOC0CTL;

    soc_regs[config->SocNumber].bit.CHSEL   = config->Channel;
    soc_regs[config->SocNumber].bit.TRIGSEL = config->TrigSource;
    soc_regs[config->SocNumber].bit.ACQPS   = config->AcqWindow;

    EDIS;
}

/**
 * @brief 软件强制触发并阻塞读取 ADC 结果 (仅用于测试)
 * @param soc_num 你要读取的 SOC 序列号 (0~15)
 * @return 12 位采样结果 (0 ~ 4095)
 */
Uint16 HAL_ADC_Read_Software(Uint16 soc_num)
{
    EALLOW;
    // 临时将 ADCINT1 的触发源绑定到当前的 SOC 上
    AdcRegs.INTSEL1N2.bit.INT1E = 1;         // 使能 ADCINT1
    AdcRegs.INTSEL1N2.bit.INT1CONT = 0;      // 关闭连续模式
    AdcRegs.INTSEL1N2.bit.INT1SEL = soc_num; // 当前 SOC 转换结束后触发 INT1
    EDIS;

    // 清除可能遗留的中断标志位
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;

    // 软件强制启动指定的 SOC 转换
    AdcRegs.ADCSOCFRC1.all = (1 << soc_num);

    // 阻塞死等，直到转换完成 (ADC 硬件把 INT1 标志位置 1)
    while(AdcRegs.ADCINTFLG.bit.ADCINT1 == 0);

    // 再次清除标志位，为下一次做准备
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;

    // 利用指针数组提取结果 (ADCRESULT0 ~ ADCRESULT15 也是连续的)
    volatile Uint16 *result_regs = &AdcResult.ADCRESULT0;

    return result_regs[soc_num];
}
