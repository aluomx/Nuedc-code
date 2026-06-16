#ifndef __USER_TASK_H_
#define __USER_TASK_H_

#include "ti_msp_dl_config.h"
#include "hardware/motor/motor.h"
#include "hardware/openMV/openMV.h"
#include "system/utility.h"
#include "system/calc.h"
#include "hardware/LED_KEY/led_key.h"
#include "system/interrupt.h"


void handleTask(void);
void handleMove(void);
void finishJudge(void);

void handle_empty(void);
void handle_roundCircle();
void handle_followCenter();


void PID_move(void);


#endif