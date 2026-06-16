#ifndef __USER_TEST_H_
#define __USER_TEST_H_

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

//6050配置
#include "hardware/MPU6050/bsp_mpu6050.h"
#include "hardware/MPU6050/inv_mpu.h"
#include "hardware/JY61P/jy61p.h"
//灰度配置
#include "hardware/grey/grey.h"
//pid配置
#include "system/calc.h"

void global_test(void);
void TIMER_test(void);
void setPWMwithkey(void);
void pidDebugMode(void);
void test_grey(void);
void OLED_test(void);
void pidDebugMode_angle(void);

void rull_angle(void);
void rull_grey(void);
void go_circle1(void);
void LED_PWM_KEY_test(void);
void UART_test(void);
void MPU_GREY_TIMint_test(void);
void set_initAngle(void);
void go_slash(void );



void testpwm(void);

#endif