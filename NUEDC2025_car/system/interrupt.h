#ifndef __USER_INTTERRUPT_H_
#define __USER_INTTERRUPT_H_

#include "ti_msp_dl_config.h"
#include "userSetup.h"
#include "hardware/oled/oled.h"
#include "hardware/drive/drive.h"


#include "system/board.h"

//计算和决策
#include "system/calc.h"
//6050配置
#include "hardware/JY61P/jy61p.h"
//灰度配置
#include "hardware/grey/grey.h"

//计算pid速度闭环
#include "system/encode.h"
#include "system/motor.h"

extern float CUR_YAW;
extern int CUR_GREY;
extern int test1;

extern int grey_turn_flag;

#define ENABLE_SCAN_INTERRUPT() DL_TimerG_startCounter(TIMER_SCAN_INST)//函数调用，打开中断
#define DISABLE_SCAN_INTERRUPT() DL_TimerG_stopCounter(TIMER_SCAN_INST)//
#define timerInterrupt1_Init() NVIC_EnableIRQ(TIMER_SCAN_INST_INT_IRQN)


#define ENABLE_SPEED_INTERRUPT() DL_TimerA_startCounter(TIMER_SPEED_INST)//函数调用，打开中断
#define DISABLE_SPEED_INTERRUPT() DL_TimerA_stopCounter(TIMER_SPEED_INST)//
#define timerInterrupt2_Init() NVIC_EnableIRQ(TIMER_SPEED_INST_INT_IRQN)



extern uint8_t run_DISABLE;
extern bool interrupt_testMode;
extern uint8_t interrupt_testFlag;


extern float MA_RPM;
extern float MB_RPM;
extern bool flag_turn;
#endif