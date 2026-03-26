#include "Sci.h"

/**
 * @brief 初始化 SCI 串口 (默认 8N1 格式，开启 FIFO)
 */
void HAL_SCI_Init(SCI_Config_t *config)
{
    EALLOW;
    // 1. 开启 SCI-A 外设时钟 (F28035 只有 SCI-A)
    SysCtrlRegs.PCLKCR0.bit.SCIAENCLK = 1;
    EDIS;

    // 2. 软件复位 SCI 状态机
    config->SciRegs->SCICTL1.bit.SWRESET = 0;

    // 3. 计算波特率 (引入 INCLKCO 补偿内部时钟误差)
    // 默认情况下，LSPCLK = SYSCLKOUT / 4 = 15MHz
    Uint32 real_lspclk = (Uint32)(15000000L * INCLKCO);
    Uint16 brr = (Uint16)(real_lspclk / (config->Baudrate * 8)) - 1;

    config->SciRegs->SCIHBAUD = (brr >> 8) & 0xFF;
    config->SciRegs->SCILBAUD = brr & 0xFF;

    // 4. 配置数据格式：1个停止位，无校验，8个数据位 (8N1)
    config->SciRegs->SCICCR.all = 0x0007;

    // 5. 配置 FIFO (F28035 FIFO 深度为 4)
    // 开启 FIFO 增强模式，并释放 TX 和 RX FIFO 的复位
    config->SciRegs->SCIFFTX.all = 0xE040;
    config->SciRegs->SCIFFRX.all = 0x2044;
    config->SciRegs->SCIFFCT.all = 0x0;

    // 6. 允许发送(TXENA)和接收(RXENA)，并释放软件复位(SWRESET)
    config->SciRegs->SCICTL1.all = 0x0023;
}

/**
 * @brief 发送单个字符 (轮询 FIFO)
 */
void HAL_SCI_SendChar(volatile struct SCI_REGS *regs, char c)
{
    // F28035 的 TX FIFO 深度为 4。
    // 如果 FIFO 满了 (>= 4)，就死等；如果不满，就塞入数据，极大节省 CPU 时间。
    while (regs->SCIFFTX.bit.TXFFST >= 4);
    regs->SCITXBUF = c;
}

/**
 * @brief 发送字符串
 */
void HAL_SCI_SendString(volatile struct SCI_REGS *regs, const char *str)
{
    while (*str)
    {
        HAL_SCI_SendChar(regs, *str++);
    }
}

/**
 * @brief 接收单个字符 (阻塞式等待)
 */
char HAL_SCI_ReceiveChar(volatile struct SCI_REGS *regs)
{
    // 等待 RX FIFO 中有数据
    while (regs->SCIFFRX.bit.RXFFST == 0);
    return (char)(regs->SCIRXBUF.all & 0x00FF);
}
