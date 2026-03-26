#include "sysinfo.h"
#include "DSP28x_Project.h"


/**@brief   使得DSP的程序下载到flash中运行
 * @note    需要依赖F28035.c的源文件，并需要在ramfunc中添加"LOAD_END(_RamfuncsLoadEnd),"
 *          需要依赖DSP2833x_MemCopy.c文件来使用MemCopy函数
 *
 *          切记要注意函数的放置位置，上次放置在for死循环之前
 * */
void RuntoMem(void)
{
    // 复制在RAM中运行的函数段
    MemCopy(&RamfuncsLoadStart,&RamfuncsLoadEnd, &RamfuncsRunStart);
    InitFlash();
}



