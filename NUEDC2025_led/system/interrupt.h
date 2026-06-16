#ifndef __USER_INTERRUPT_H_
#define __USER_INTERRUPT_H_

#include "ti_msp_dl_config.h"
#include "system/task.h"
#include "system/board.h"
#include "system/utility.h"

#define ENABLE_SCAN_INTERRUPT() DL_TimerG_startCounter(TIMER_SCAN_INST)//函数调用，打开中断
#define DISABLE_SCAN_INTERRUPT() DL_TimerG_stopCounter(TIMER_SCAN_INST)//


void timerInterrupt_Init(void);

extern volatile uint8_t startFlag;
extern volatile uint8_t turnFlag;  // 初始值为1
extern uint8_t turnHandled;
#define startFlagRead() DL_GPIO_readPins(GPIO_GRP_STA_PORT,GPIO_GRP_STA_PIN_STA1_PIN)

#endif