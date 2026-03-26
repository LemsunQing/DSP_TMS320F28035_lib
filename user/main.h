#ifndef __MAIN_H_
#define __MAIN_H_

/*如需要改动使用Flash下载需要将其余cmd放弃到编译目录中 对应关系如下
 * Flash->F28035.cmd
 * RAM  ->28035_RAM_Ink.cmd */
#define _FLASH_DOWN_    1

#include "DSP28x_Project.h"  // F2803x
#include <stdio.h> // 为了使用 sprintf
#include "device_init.h"
#include "sysinfo.h"
#include "task.h"
#include "Gpio.h"
#include "Epwm.h"
#include "Sci.h"
#include "Adc.h"

#endif  //__MAIN_H_
