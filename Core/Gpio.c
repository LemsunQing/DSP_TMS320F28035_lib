#include "Gpio.h"

/**
 * @brief 初始化 ePWM1
 * @param freq PWM频率 (Hz)
 * @param duty 占空比 (0.0~1.0)
 */
void PWM1_Init(float freq, float duty)
{
    Uint32 sysclk = 60000000;  // SYSCLKOUT = 60MHz
    Uint16 clkdiv = TB_DIV1;   // 时基分频
    Uint16 hspclkdiv = TB_DIV1;

    Uint32 tbclk = sysclk / ((1 << clkdiv) * (hspclkdiv+1)); // TBCLK频率
    Uint16 tbprd = (Uint16)(tbclk / freq) - 1; // 周期寄存器值

    EPwm1Regs.TBCTL.bit.CTRMODE = TB_COUNT_UP; // 向上计数模式
    EPwm1Regs.TBCTL.bit.PHSEN = TB_DISABLE;    // 禁止相位同步
    EPwm1Regs.TBCTL.bit.HSPCLKDIV = hspclkdiv;
    EPwm1Regs.TBCTL.bit.CLKDIV = clkdiv;
    EPwm1Regs.TBPRD = tbprd;                   // 设置周期

    // 设置比较器
    EPwm1Regs.CMPA.half.CMPA = (Uint16)(tbprd * duty);

    // 动作限定：计数到0置位，计数到CMPA清零
    EPwm1Regs.AQCTLA.bit.ZRO = AQ_SET;
    EPwm1Regs.AQCTLA.bit.CAU = AQ_CLEAR;
}

/**
 * @brief 动态修改 ePWM1 的频率与占空比
 * @param freq PWM频率 (Hz)
 * @param duty 占空比 (0.0~1.0)
 */
void PWM1_Set(float freq, float duty)
{
    Uint32 sysclk = 60000000;  // SYSCLKOUT = 60MHz
    Uint16 clkdiv = TB_DIV1;   // 时基分频
    Uint16 hspclkdiv = TB_DIV1;

    Uint32 tbclk = sysclk / ((1 << clkdiv) * (hspclkdiv+1)); // TBCLK频率
    Uint16 tbprd = (Uint16)(tbclk / freq) - 1; // 周期寄存器值

    EPwm1Regs.TBPRD = tbprd;
    EPwm1Regs.CMPA.half.CMPA = (Uint16)(tbprd * duty);
}

/**
 * @brief 配置 GPIO 的方向和复用功能（默认设置为普通 IO）
 */
void GPIO_Setup(Uint16 gpio_num, Uint16 direction)
{
    EALLOW;
    if (gpio_num < 32) // Group A
    {
        // 1. 设置复用为普通 GPIO (MUX = 0)
        if (gpio_num < 16) GpioCtrlRegs.GPAMUX1.all &= ~(3L << (gpio_num * 2));
        else               GpioCtrlRegs.GPAMUX2.all &= ~(3L << ((gpio_num - 16) * 2));

        // 2. 设置方向
        if (direction == GPIO_OUTPUT) GpioCtrlRegs.GPADIR.all |= (1L << gpio_num);
        else                          GpioCtrlRegs.GPADIR.all &= ~(1L << gpio_num);
    }
    else if (gpio_num < 45) // Group B (32-44)
    {
        Uint16 pin = gpio_num - 32;
        GpioCtrlRegs.GPBMUX1.all &= ~(3L << (pin * 2));

        if (direction == GPIO_OUTPUT) GpioCtrlRegs.GPBDIR.all |= (1L << pin);
        else                          GpioCtrlRegs.GPBDIR.all &= ~(1L << pin);
    }
    EDIS;
}

/**
 * @brief 写入电平 (1 为高, 0 为低)
 */
void GPIO_Write(Uint16 gpio_num, Uint16 level)
{
    if (gpio_num < 32)
    {
        if (level) GpioDataRegs.GPASET.all = (1L << gpio_num);
        else       GpioDataRegs.GPACLEAR.all = (1L << gpio_num);
    }
    else
    {
        Uint16 pin = gpio_num - 32;
        if (level) GpioDataRegs.GPBSET.all = (1L << pin);
        else       GpioDataRegs.GPBCLEAR.all = (1L << pin);
    }
}

/**
 * @brief 翻转电平
 */
void GPIO_Toggle(Uint16 gpio_num)
{
    if (gpio_num < 32) GpioDataRegs.GPATOGGLE.all = (1L << gpio_num);
    else               GpioDataRegs.GPBTOGGLE.all = (1L << (gpio_num - 32));
}

/**
 * @brief 读取电平
 */
Uint16 GPIO_Read(Uint16 gpio_num)
{
    if (gpio_num < 32) return (GpioDataRegs.GPADAT.all >> gpio_num) & 1L;
    else               return (GpioDataRegs.GPBDAT.all >> (gpio_num - 32)) & 1L;
}
