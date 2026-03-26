#include "task.h"

/**
 * @brief 简单的PWM输出任务的死循环前的部分
 *
 * */
void SimplePWMTask_A(void)
{
    InitSysCtrl();      // 初始化系统时钟等
    InitEPwm1Gpio();    // 初始化 ePWM1 对应的 GPIO
    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 0; // 暂停时基时钟，配置 PWM
    EDIS;

    PWM1_Init(10000 * INCLKCO, 0.5f);  // 初始化PWM1，频率10kHz，占空比50%

    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1; // 启动时基时钟
    EDIS;

    RuntoMem();
}
