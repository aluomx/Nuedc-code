#ifndef __USER_DRIVE_H_
#define __USER_DRIVE_H_

#include "ti_msp_dl_config.h"
#include "system/userSetup.h"
#include "system/motor.h"


#define _FORWARD 1
#define _BACKWARD -1
#define _KEEP 0
/**
* @brief 单独调整某个轮子的朝向
* @param ORI_L,ORI_R分别是左右轮的方向，_FORWARD表示向前、_BACKWARD向后、_KEEP不变
*/
void setORI(short,short);

/**
* @brief 暂停与启动
* @param false暂停，true启动。有记忆
*/
void pauseORI(bool);

/**
* @brief 直接设定左右轮的比较阈值
* @param CCR_L,CCR_R 分别是左右轮的比较阈值
*/
void setPWM_CCR(uint32_t CCR_L,uint32_t CCR_R);


/**
* @brief 直接设定左右轮的比较阈值和轮子方向
* @param CCR_L,CCR_R 分别是左右轮的比较阈值，带符号
*/
void setDRIVE_CCR(int32_t CCR_L,int32_t CCR_R);


/**
* @brief 设定左右CCR之差，其基础是宏定义中的左右基础CCR
* @param diffCCR 左右轮的比较阈值之差
*/
void setPWM_diffCCR(int32_t diffCCR);
//也用duty计算？
/**
* @brief 通过占空比计算对应的CCR
* @param duty 占空比
* @return 对应CCR
*/
int32_t calcCCR_DUTY(short duty);

// 此处调用使用calcCCR_Duty(75);75%
// 然后作为返回值给setPWM_CCR应该就没问题了

#endif
