#ifndef __USER_GREY_H_
#define __USER_GREY_H_

#include"ti_msp_dl_config.h"
#include "communicate/iic.h"
#include "grey_reg.h"

extern uint8_t io_addr;

//void getGREY_start(void);


uint8_t getGREY_gpio(void);

uint8_t getGREY(void);
uint8_t getPing(void);
uint8_t getGREY_mcu(void);

/**
* @brief 扫描mpu6050，做出预处理  6050跟灰度不冲突吗
* @param    *index  结果传递（-4~+4）  用作pid偏移量计算
*           reset   重置输出（当重新开始扫描的时候填入true（此时index不处理），其他时候填入false）将会清除之前的状态
* @return   *index    结果
*           效验码   //灰度的状态用于全程判定
*                    0刚开始的状态，
*                    1正常输出，
*                    2正常输出但为边界，
*                    3此时未检测到且最后一次为非边界正常输出，
*                    4本次未检测到且最后一次为边界正常输出
*                    5非正常输出
*                    6本次未检测到且最后一次为非正常输出
*                    -1错误
*/
int preProcess_GREY(int*,bool);

extern int CUR_GREY;
extern uint8_t grey_left_flag;
extern int fuck,fuck_you;
extern bool flag_turn;

#endif
