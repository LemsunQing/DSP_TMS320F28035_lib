#include "Epwm.h"

void HAL_EPWM_Buck_Init(Buck_PWM_Config_t *config)
{
    Uint32 sysclk = 60000000L;
    Uint16 tbprd = (Uint16)(sysclk / (config->Frequency * 2));

    EALLOW;
    config->EPwmRegs->TBPRD = tbprd;

    // -----------------------------------------------------------
    // 核心修改区：相位与同步控制 (Phase & Synchronization)
    // 增减计数模式下，360度对应 2 * TBPRD。
    // 所以 相位寄存器值 TBPHS = (PhaseDegree / 360) * (2 * TBPRD) = PhaseDegree * TBPRD / 180
    // -----------------------------------------------------------
    if(config->SyncMode == EPWM_SYNC_MASTER)
    {
        // 主模块：不接收外部同步，当计数器为 0 时向外发出同步信号
        config->EPwmRegs->TBCTL.bit.PHSEN = TB_DISABLE;
        config->EPwmRegs->TBCTL.bit.SYNCOSEL = TB_CTR_ZERO; // 产生同步脉冲
        config->EPwmRegs->TBPHS.half.TBPHS = 0x0000;
    }
    else
    {
        // 从模块：接收主模块同步信号，开启相位加载
        config->EPwmRegs->TBCTL.bit.PHSEN = TB_ENABLE;
        config->EPwmRegs->TBCTL.bit.SYNCOSEL = TB_SYNC_IN;  // 传递同步脉冲给下一级
        // 计算相位偏移值
        config->EPwmRegs->TBPHS.half.TBPHS = (Uint16)((config->PhaseDegree * tbprd) / 180.0f);
        // 如果是增减计数，需决定装载相位后是向上还是向下数 (默认向上)
        config->EPwmRegs->TBCTL.bit.PHSDIR = TB_UP;
    }
    // -----------------------------------------------------------

    config->EPwmRegs->TBCTR = 0x0000;
    config->EPwmRegs->TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;
    config->EPwmRegs->TBCTL.bit.HSPCLKDIV = TB_DIV1;
    config->EPwmRegs->TBCTL.bit.CLKDIV = TB_DIV1;

    // CC、AQ、DB 子模块保持之前的配置不变
    config->EPwmRegs->CMPCTL.bit.SHDWAMODE = CC_SHADOW;
    config->EPwmRegs->CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;
    config->EPwmRegs->CMPA.half.CMPA = (Uint16)(tbprd * (1.0f - config->DutyCycle));

    config->EPwmRegs->AQCTLA.bit.CAU = AQ_CLEAR;
    config->EPwmRegs->AQCTLA.bit.CAD = AQ_SET;

    Uint16 db_val = (Uint16)(config->DeadBand_ns * 0.06f);
    config->EPwmRegs->DBCTL.bit.OUT_MODE = DB_FULL_ENABLE;
    config->EPwmRegs->DBCTL.bit.POLSEL = DB_ACTV_HIC;
    config->EPwmRegs->DBCTL.bit.IN_MODE = DBA_ALL;
    config->EPwmRegs->DBRED = db_val;
    config->EPwmRegs->DBFED = db_val;

    EDIS;
}

// 保留原有的 HAL_EPWM_UpdateDuty
void HAL_EPWM_UpdateDuty(volatile struct EPWM_REGS *regs, float duty)
{
    if(duty > 0.95f) duty = 0.95f;
    if(duty < 0.05f) duty = 0.05f;
    Uint16 tbprd = regs->TBPRD;
    regs->CMPA.half.CMPA = (Uint16)(tbprd * (1.0f - duty));
}

/*
 * 在同步 Buck 中，当开关管导通或关断的瞬间，电感和走线会产生巨大的尖峰振铃（Noise）。
 * 如果我们用软件随便什么时间去读 ADC，很容易刚好采到这个尖峰，导致控制环路剧烈震荡。
 * 通过硬件联动，我们可以让 PWM 计数器每次数到 0（周期的正中间，开关管状态最稳定的时刻）时，
 * 悄悄给 ADC 发一个 SOCA（Start of Conversion A）脉冲。
 * */

/**
 * @brief 配置 EPWM 触发 ADC 采样 (产生 SOCA 信号)
 */
void HAL_EPWM_Config_ADC_Trigger(volatile struct EPWM_REGS *regs)
{
    EALLOW;
    // 1. 选择触发事件：当计数器等于 0 时触发 (TBCTR = 0x0000)
    // 这是对称 PWM 波形的波谷，通常此时开关管状态稳定，电磁干扰最小
    regs->ETSEL.bit.SOCASEL = ET_CTR_ZERO;

    // 2. 触发分频：每次事件发生都触发一次 (每周期采样一次)
    regs->ETPS.bit.SOCAPRD = ET_1ST;

    // 3. 使能 SOCA 脉冲输出
    regs->ETSEL.bit.SOCAEN = 1;
    EDIS;
}
