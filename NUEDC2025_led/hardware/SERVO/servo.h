#ifndef __USER_SERVO_H_
#define __USER_SERVO_H_
#include "ti_msp_dl_config.h"

//舵机宏定义
#define _SERVO_1 0
#define _SERVO_2 1

//PWM参数宏定义
#define _SERVO_PWM_PERIOD 640000    // PWM周期 20ms (50Hz)


#define _SERVO_PWM_MIN_PULSE 11800  // 最小脉宽 1ms (0度)
#define _SERVO_PWM_MID_PULSE  37900 // 最大脉宽 2ms (180度)
#define _SERVO_PWM_MAX_PULSE 64000  // 中间脉宽 1.5ms (90度)


//角度宏定义
#define _SERVO_ANGLE_MIN 0     // 最小角度
#define _SERVO_ANGLE_MAX 180   // 最大角度
#define _SERVO_ANGLE_MID 90    // 中间角度

/**
 * @brief 舵机初始化函数
 * @return 无
 * @note 初始化PWM模块和相关GPIO
 */
void SERVO_Init(void);

/**
 * @brief 设置指定舵机的CCR值
 * @param servo_id 舵机ID选择
 *                 - _SERVO_1 (1): 舵机1
 *                 - _SERVO_2 (2): 舵机2
 * @param ccr_value CCR寄存器值 (0-PWM_PERIOD)
 * @return 无
 * @warning 请确保ccr_value不超过PWM周期值
 */
void SERVO_setCCR(uint8_t servo_id, uint32_t ccr_value);

//面向人工控制的程序员：
//通过调整变化来调整CCR值，当周期性重复那么diff_ccr可以视作速度
void SERVO_setDiffCCR(uint8_t servo_id,int32_t dirr_ccr);




#endif
