#ifndef __USER_USER_SETUP_H
#define __USER_USER_SETUP_H


#define DELAY_10DIV_SEC 3200000

#define BASIC_SPEED_L 100
#define BASIC_SPEED_R 100

//pid初值定义

#define GREY_P 5
#define GREY_I 0.00001
#define GREY_D -0.00001


//usersetup用于初步的基础数据定义

//读取策略定义
#define _GREY_DISABLE 0
#define _GREY_SCAN 1
#define _GREY_SCAN_DISAPPEAR_TRIGGER 2
#define _GREY_SCAN_APPEAR_TRIGGER 3
extern int CUR_GREY_readStrategy; //
extern uint8_t trigger_flag;

#define _MPU_DISABLE 0
#define _MPU_ENABLE 1
extern int CUR_MPU_readStrategy;

//循迹策略定义
#define _MOVE_STOP 0
#define _MOVE_TRACK 1
#define _MOVE_ANGLE 2
extern int CUR_DRIVE_moveStrategy;

//控制逻辑区
//禁止行驶标志：0001为触发时的自动置位，0010为手动置位
extern uint8_t run_DISABLE;
//循迹方案标志位：0001为角度循迹，0010为黑线循迹(有一定问题)
extern uint8_t move_MODE;

//declare the var of sensor
//当前传感器数值
extern float CUR_YAW;
extern int CUR_GREY;



//角度pid 基本舍弃
#define ANGLE_P -35
#define ANGLE_I 0
#define ANGLE_D 0
#endif