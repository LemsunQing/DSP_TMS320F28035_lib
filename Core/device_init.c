#include "main.h"  // 必须包含 main.h，因为它里面有 DSP28x_Project.h

void Device_Init(void)
{
    InitSysCtrl();     // 现在编译器能找到定义了

    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 0;
    SysCtrlRegs.PCLKCR0.bit.SCIAENCLK = 1;
    EDIS;

    InitPieCtrl();
    InitPieVectTable();

    InitEPwm1Gpio();

    EALLOW;
    GpioCtrlRegs.GPAMUX2.bit.GPIO28 = 1;
    GpioCtrlRegs.GPAMUX2.bit.GPIO29 = 1;
    EDIS;
}

void Device_Start(void)
{
    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1;
    EDIS;

    #if _FLASH_DOWN_
    RuntoMem();
    #endif
}
