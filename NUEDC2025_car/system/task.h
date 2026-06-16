#ifndef __USER_TASK_H_
#define __USER_TASK_H_

#include "ti_msp_dl_config.h"
#include "userSetup.h"
#include "hardware/oled/oled.h"
#include "hardware/LED_key/LED_key.h"
#include "communicate/uart.h"
#include "communicate/iic.h"
#include "system/interrupt.h"
#include "system/board.h"
#include "hardware/drive/drive.h"
#include "system/motor.h"
#include "system/encode.h"
#include "system/interrupt.h"

//6050配置
#include "hardware/MPU6050/bsp_mpu6050.h"
#include "hardware/MPU6050/inv_mpu.h"
#include "hardware/JY61P/jy61p.h"
//灰度配置
#include "hardware/grey/grey.h"
//pid配置
#include "system/calc.h"
#include "system/test.h"

void grey_open(void);
void open_grey(void);
void car_stop(void);
void setTargetLap(void);
int selectMode(void);

extern int targetLap;

#endif