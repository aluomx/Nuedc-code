#include "motor.h"
#include <stdlib.h> 
float Velcity_Kp=2.6f,  Velcity_Ki=1.3f,  Velcity_Kd; 

int speedL=0;//PID闭环控制转速,单位:转每分钟
int speedR=0;//PID闭环控制转速,单位:转每分钟

/***********************************************
公司：轮趣科技（东莞）有限公司
品牌：WHEELTEC
官网：wheeltec.net
淘宝店铺：shop114407458.taobao.com 
速卖通: https://minibalance.aliexpress.com/store/4455017
版本：V1.0
修改时间：2024-07-019

Brand: WHEELTEC
Website: wheeltec.net
Taobao shop: shop114407458.taobao.com 
Aliexpress: https://minibalance.aliexpress.com/store/4455017
Version: V1.0
Update：2024-07-019

All rights reserved
***********************************************/


//占空比虽然说是7000，但其实1000都相当的快了，实测速度大概100转对应两千左右

void Set_PWM(int pwmA, int pwmB)
{
    // 左电机
    if (pwmA > 0) {
        DL_GPIO_setPins(GPIO_GRP_MOTOR_PORT, GPIO_GRP_MOTOR_PIN_A1_PIN);
        DL_GPIO_clearPins(GPIO_GRP_MOTOR_PORT, GPIO_GRP_MOTOR_PIN_A2_PIN);
    } else {
        DL_GPIO_setPins(GPIO_GRP_MOTOR_PORT, GPIO_GRP_MOTOR_PIN_A2_PIN);
        DL_GPIO_clearPins(GPIO_GRP_MOTOR_PORT, GPIO_GRP_MOTOR_PIN_A1_PIN);
    }
    DL_TimerG_setCaptureCompareValue(TIMG0, abs(pwmA), DL_TIMER_CC_0_INDEX);

    // 右电机
    if (pwmB > 0) {
        DL_GPIO_setPins(GPIO_GRP_MOTOR_PORT, GPIO_GRP_MOTOR_PIN_B1_PIN);
        DL_GPIO_clearPins(GPIO_GRP_MOTOR_PORT, GPIO_GRP_MOTOR_PIN_B2_PIN);
    } else {
        DL_GPIO_setPins(GPIO_GRP_MOTOR_PORT, GPIO_GRP_MOTOR_PIN_B2_PIN);
        DL_GPIO_clearPins(GPIO_GRP_MOTOR_PORT, GPIO_GRP_MOTOR_PIN_B1_PIN);
    }
    DL_TimerG_setCaptureCompareValue(TIMG0, abs(pwmB), DL_TIMER_CC_1_INDEX);
}

void Set_Speed_control(int speedA,int speedB)
{
    speedL=speedA;//PID闭环控制转速,单位:转每分钟
    speedR=speedB;//PID闭环控制转速,单位:转每分钟
}

//不使用增量式，改为如下积分式子

int Velocity_A(int TargetVelocity, int CurrentVelocity)
{
    static float integralA = 0, lastBiasA = 0;
    float bias = TargetVelocity - CurrentVelocity;
    float derivative = bias - lastBiasA;

    integralA += bias;

    // 积分限幅
    if (integralA > 10000) integralA = 10000;
    if (integralA < -10000) integralA = -10000;

    float output = Velcity_Kp * bias + Velcity_Ki * integralA + Velcity_Kd * derivative;

    // 死区处理（适当增大）
    if (output > -PWM_DEADZONE && output < PWM_DEADZONE) output = 0;

    // 输出限幅
    if (output > PWM_MAX) output = PWM_MAX;
    if (output < PWM_MIN) output = PWM_MIN;

    lastBiasA = bias;
    return (int)output;
}


int Velocity_B(int TargetVelocity, int CurrentVelocity)
{
    static float integralB = 0, lastBiasB = 0;
    float bias = TargetVelocity - CurrentVelocity;
    float derivative = bias - lastBiasB;
    
    integralB += bias;

    // 积分限幅
    if (integralB > 10000) integralB = 10000;
    if (integralB < -10000) integralB = -10000;

    float output = Velcity_Kp * bias + Velcity_Ki * integralB + Velcity_Kd * derivative;

    // 死区处理
    if (output > -PWM_DEADZONE && output < PWM_DEADZONE) output = 0;

    // 输出限幅
    if (output > PWM_MAX) output = PWM_MAX;
    if (output < PWM_MIN) output = PWM_MIN;

    lastBiasB = bias;
    return (int)output;
}

/***************************************************************************
函数功能：电机的PID闭环控制
入口参数：左右电机的编码器值
返回值  ：电机的PWM
***************************************************************************/
// int Velocity_A(int TargetVelocity, int CurrentVelocity)
// {  
//     int Bias;  //定义相关变量
// 		static int ControlVelocityA, Last_biasA; //静态变量，函数调用结束后其值依然存在
		
// 		Bias=TargetVelocity-CurrentVelocity; //求速度偏差
		
// 		ControlVelocityA+=Velcity_Ki*(Bias-Last_biasA)+Velcity_Kp*Bias;  //增量式PI控制器
//                                                                    //Velcity_Kp*(Bias-Last_bias) 作用为限制加速度
// 	                                                                 //Velcity_Ki*Bias             速度控制值由Bias不断积分得到 偏差越大加速度越大
// 		Last_biasA=Bias;	
// 	    if(ControlVelocityA>7000) ControlVelocityA=7000;
// 	    else if(ControlVelocityA<-7000) ControlVelocityA=-7000;
// 		return ControlVelocityA; //返回速度控制值
// }

// /***************************************************************************
// 函数功能：电机的PID闭环控制
// 入口参数：左右电机的编码器值
// 返回值  ：电机的PWM
// ***************************************************************************/
// int Velocity_B(int TargetVelocity, int CurrentVelocity)
// {  
//     int Bias;  //定义相关变量
// 		static int ControlVelocityB, Last_biasB; //静态变量，函数调用结束后其值依然存在
		
// 		Bias=TargetVelocity-CurrentVelocity; //求速度偏差
		
// 		ControlVelocityB+=Velcity_Ki*(Bias-Last_biasB)+Velcity_Kp*Bias;  //增量式PI控制器
//                                                                    //Velcity_Kp*(Bias-Last_bias) 作用为限制加速度
// 	                                                                 //Velcity_Ki*Bias             速度控制值由Bias不断积分得到 偏差越大加速度越大
// 		Last_biasB=Bias;	
// 	    if(ControlVelocityB>7000) ControlVelocityB=7000;
// 	    else if(ControlVelocityB<-7000) ControlVelocityB=-7000;
// 		return ControlVelocityB; //返回速度控制值
// }