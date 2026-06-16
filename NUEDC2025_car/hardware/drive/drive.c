#include "hardware/drive/drive.h"


#include <stdio.h>
#include <stdlib.h>

void setDRIVE_CCR(int32_t CCR_L,int32_t CCR_R){
    setORI((CCR_L>=0)?1:-1,(CCR_R>=0)?1:-1);
    setPWM_CCR(abs(CCR_L),abs(CCR_R));
}
void setPWM_CCR(uint32_t CCR_L,uint32_t CCR_R){
    DL_TimerG_setCaptureCompareValue(TIMG0,CCR_L,DL_TIMER_CC_0_INDEX);
    DL_TimerG_setCaptureCompareValue(TIMG0,CCR_R,DL_TIMER_CC_1_INDEX);
}
int32_t calcCCR_Duty(short duty){

    uint32_t period = DL_TimerG_getLoadValue(TIMG0);
    uint32_t compareValue = period / 100;
    return compareValue*duty;
}


void pauseORI(bool cmd){
    if(cmd)DL_GPIO_clearPins(GPIO_GRP_MOTOR_PORT,GPIO_GRP_MOTOR_PIN_STBY_PIN);
    else DL_GPIO_setPins(GPIO_GRP_MOTOR_PORT,GPIO_GRP_MOTOR_PIN_STBY_PIN);
}



void setORI(short ORI_L,short ORI_R){
    if(ORI_L!=_KEEP){
        DL_GPIO_clearPins(GPIO_GRP_MOTOR_PORT, GPIO_GRP_MOTOR_PIN_A1_PIN|GPIO_GRP_MOTOR_PIN_A2_PIN);
        DL_GPIO_setPins(GPIO_GRP_MOTOR_PORT,(ORI_L==_FORWARD)?GPIO_GRP_MOTOR_PIN_A1_PIN:GPIO_GRP_MOTOR_PIN_A2_PIN);
    }
    if(ORI_R!=_KEEP){
        DL_GPIO_clearPins(GPIO_GRP_MOTOR_PORT, GPIO_GRP_MOTOR_PIN_B1_PIN|GPIO_GRP_MOTOR_PIN_B2_PIN);
        DL_GPIO_setPins(GPIO_GRP_MOTOR_PORT,(ORI_R==_FORWARD)?GPIO_GRP_MOTOR_PIN_B1_PIN:GPIO_GRP_MOTOR_PIN_B2_PIN);
    }
}
// 用于设置方向
// setORI(_FORWARD, _BACKWARD);  // 左电机正转，右电机反转
// setORI(_KEEP, _FORWARD);      // 左电机保持，右电机正转


void setPWM_diffCCR(int32_t diffCCR){
    int32_t CCR1=BASIC_SPEED_L+diffCCR;
    int32_t CCR2=BASIC_SPEED_R-diffCCR;
    Set_Speed_control(CCR1,CCR2);
}

