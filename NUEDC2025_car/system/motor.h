#ifndef _MOTOR_H
#define _MOTOR_H
#include "ti_msp_dl_config.h"
#include "board.h"
#include "hardware/drive/drive.h"


extern int speedL;//PID闭环控制转速,单位:转每分钟
extern int speedR;//PID闭环控制转速,单位:转每分钟

// PWM最大值（占空比最大对应的计数值），最大值8000
//占空比虽然说是7000，但其实1000都相当的快了，实测速度大概100转对应两千左右
#define PWM_MAX 4000
#define PWM_MIN -4000

#define PWM_DEADZONE 100 // 死区大小，防止小扰动导致频繁反转，但是实践证明效果一般

int Velocity_A(int TargetVelocity, int CurrentVelocity);
int Velocity_B(int TargetVelocity, int CurrentVelocity);
void Set_PWM(int pwma,int pwmb);

void Set_Speed_control(int speedA,int speedB);
#endif