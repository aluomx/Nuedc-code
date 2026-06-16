#ifndef __USER_UTILITY_H_
#define __USER_UTILITY_H_

#include "ti_msp_dl_config.h"

//#define __USING_MASTER_CMD
//#define __USING_OLED_DEBUG
#define __USING_CENTER_MODE
//#define __USING_CIRCLE_MODE

extern bool circle_mode;
extern bool switch_val;

extern bool scanned;


#define _NO_TASK 0
#define _BACK_TO_ZERO 1
#define _ROUND_BORDER 2
#define _ROUND_A4 3
#define _SET_ZERO 4
//任务编号，主程序循环控制，直接作用，可供读取
//extern uint8_t Task_Num;

//子任务结束：任务流控制，直接作用，不便读取
extern uint8_t subTask_FinishFlag;

//任务结束：任务流控制，直接作用，不便读取
extern uint8_t Task_FinishFlag;

#define _MOVE_NONE 0
#define _MOVE_STATIC 1
#define _MOVE_PID 2
#define _MOVE_FREE 3
#define _MOVE_PAUSE 0x10

//暂停为0b10000按位或，主程序/中断控制？直接作用，可供读取
//模式选择为任务流控制，直接作用，可供读取
extern uint8_t MoveMode;

//----------控制常数区
#define PTZ_BASIC_SPEED 8


#define PTZ_STATIC_WAIT_MS 1000
/*
#define ANGLE1_P 0.15
#define ANGLE1_I 0.00005
#define ANGLE1_D -0.0015

#define ANGLE2_P 0.15
#define ANGLE2_I 0.00005
#define ANGLE2_D -0.0015
*/

//#define _USING_CONST_PID
#define _USING_DEBUG_PID

#ifdef _USING_CONST_PID

#define ANGLE1_P 0.1f
#define ANGLE1_I 0
#define ANGLE1_D 0

#define ANGLE2_P 0.05f
#define ANGLE2_I 0
#define ANGLE2_D 0.00

#define EDGE_PID_DIV 8
#define FINISH_ACCU_MAX 3

#endif

#ifdef _USING_DEBUG_PID

#define ANGLE1_P AP1
#define ANGLE1_I AI1
#define ANGLE1_D AD1

#define ANGLE2_P AP2
#define ANGLE2_I AI2
#define ANGLE2_D AD2

#define EDGE_PID_DIV 8
#define FINISH_ACCU_MAX 3
#endif

extern float AP1,AI1,AD1;
extern float AP2,AI2,AD2;

//----------写死区
extern uint8_t runEnable;//这里只是PID的允许，在失能情况下仍可以执行命令

extern uint16_t Target_posi[2];
extern uint16_t Current_posi[2];
extern uint16_t Center_posi[2];

extern uint16_t Graph_posi[160][2];

extern uint16_t offset[4];

void setPidBuffIndex(uint8_t);

#endif
