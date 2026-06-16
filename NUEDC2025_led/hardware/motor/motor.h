#ifndef __USER_MOTOR_H_
#define __USER_MOTOR_H_

#include "ti_msp_dl_config.h"
#include "communicate/uart.h"
#include "system/utility.h"
#include <stdlib.h>

//方向宏定义
//方向：正对输出的方向
#define _CLOCKWISE 1
#define _ANTI_CLOCKWISE 0
#define _ShunShiZhen _CLOCKWISE
#define _NiShiZhen _ANTI_CLOCKWISE

//对机子的宏定义
#define _BROADCAST_PTZ 0
#define _BOTTOM_PTZ 1
#define _UPPER_PTZ 2
#define _TEST_PTZ 3

//地址
struct stepPTZ{
    uint8_t addr;
    uint8_t dir;
    uint16_t vel;
    uint8_t acc;
    uint32_t clk;
};

//云台时钟模式运动

/**
 * @brief 构建云台控制命令
 * @param cmd 输出的命令数组，长度为13字节
 * @param ptz 云台控制参数结构体
 * @return 无
 */
void PTZ_makeCMD(uint8_t cmd[],struct stepPTZ ptz);

/**
 * @brief 控制云台运动函数（包括串口发送）
 * @param addr 舵机地址选择
 *             - _BROADCAST_PTZ (0): 广播云台
 *             - _BOTTOM_PTZ (1): 底部云台
 *             - _UPPER_PTZ (2): 上部云台
 * @param dir 运动方向
 *            - _CLOCKWISE (1): 顺时针
 *            - _ANTI_CLOCKWISE (0): 逆时针
 *            - _ShunShiZhen: 顺时针（中文别名）
 *            - _NiShiZhen: 逆时针（中文别名）
 *            - _
 * @param vel 运动速度（0-65535）
 * @param acc 加速度（0-255）
 * @param clk 工作脉冲数（0-4294967295）
 * @return 无
 * @note 函数会自动根据addr参数选择对应的UART接口发送命令
 * @warning 请确保UART接口已正确初始化
 */
void PTZ_setMOV(uint8_t addr,uint8_t dir,uint16_t vel,uint8_t acc,uint32_t clk);

//在PTZ_setMOV的基础上自动判断正负，影响方向
void PTZ_setDirMOV(uint8_t addr,int32_t clk);


//云台速度模式运动
//地址 + 0xF6 + 方向 + 速度 + 加速度 + 多机同步标志 + 校验字节
void PTZ_setSpeed(uint8_t,uint8_t,uint16_t,uint8_t);
void PTZ_setDirSpeed(uint8_t,int32_t);
void PTZ_stopSpeed(uint8_t);

#define _PTZ_SET_ZERO 1
#define _PTZ_RETURN_ZERO 2
#define _PTZ_ENABLE 3
#define _PTZ_DISABLE 4
#define _PTZ_FORCESTOP 5
/**
 * @brief 设置云台单圈回零的零点位置
 * @param addr 舵机地址选择
 *             - _BROADCAST_PTZ (0): 广播云台
 *             - _BOTTOM_PTZ (1): 底部云台
 *             - _UPPER_PTZ (2): 上部云台
 *             - _TEST_PTZ (3): 测试云台
 * @param cmd 命令

 * @return 无
 */
void PTZ_cmd(uint8_t addr,uint8_t cmd);


#endif