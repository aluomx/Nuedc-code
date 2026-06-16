#ifndef __USER_TEST_H_
#define __USER_TEST_H_

#include "ti_msp_dl_config.h"
#include "communicate/uart.h"
#include "system/board.h"
#include "hardware/motor/motor.h"
#include "hardware/openMV/openMV.h"
#include "hardware/LED_KEY/led_key.h"
#include "system/interrupt.h"


void GlobalTest(void);
void handleUART0(void);
void handleUART1(void);

extern int LLLLL_speed;
extern bool LLLLL_flag;

extern int a;
#endif