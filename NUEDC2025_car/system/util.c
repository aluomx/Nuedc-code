#include "ti_msp_dl_config.h"
#include "userSetup.h"

#include "hardware/MPU6050/inv_mpu.h"
#include "hardware/MPU6050/bsp_mpu6050.h"
#include "hardware/grey/grey.h"
#include "hardware/drive/drive.h"



//当前传感器数值
float CUR_YAW;
int CUR_GREY;

//当前读取策略
int CUR_GREY_readStrategy=0;
int CUR_MPU_readStrategy=_MPU_ENABLE;
//int CUR_DRIVE_moveStrategy=0;

//当前状态触发标志位，0001黑线消失触发，0010黑线出现触发
uint8_t trigger_flag;
//禁止行驶标志：0001为触发时的自动置位，0010为手动置位
uint8_t run_DISABLE=0x02;
//循迹方案标志位：0001为角度循迹，0010为黑线循迹
uint8_t move_MODE=0x00;

//中断测试模式，置位后，中断将只完成interrupt_testFlag自增的操作
bool interrupt_testMode=false;
uint8_t interrupt_testFlag;