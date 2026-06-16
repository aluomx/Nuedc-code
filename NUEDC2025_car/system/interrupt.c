#include "interrupt.h"

void trial(void){
    return;
}

int test1=0;

int32_t encoderA_cnt,PWMA,encoderB_cnt,PWMB;

float MA_RPM=0,MB_RPM=0;



//10ms定时中断
void TIMER_SPEED_INST_IRQHandler(void)
{
    NVIC_ClearPendingIRQ(TIMER_SPEED_INST_INT_IRQN);

    MA_RPM=Calculate_Motor_RPM(Get_Encoder_countA, 10);//计算当前A电机轴的转速     单位:转每分钟
    MB_RPM=Calculate_Motor_RPM(-Get_Encoder_countB, 10);//计算当前B电机轴的转速      单位:转每分钟
    
    Get_Encoder_countA=Get_Encoder_countB=0;

    PWMA = Velocity_A(speedL,MA_RPM);//PID闭环控制转速,单位:转每分钟
    PWMB = Velocity_B(speedR,MB_RPM);//PID闭环控制转速,单位:转每分钟

    Set_PWM(PWMA,PWMB);//PWM波驱动电机
    
}

int grey_turn_flag = 0; // 拐弯计数
uint8_t grey_left_flag = 0;

void TIMER_SCAN_INST_IRQHandler(void){
    NVIC_ClearPendingIRQ(TIMER_SCAN_INST_INT_IRQN);  //清除中断挂起标志，什么是中断挂起
 
    float cur_CCR;

    //测试模式
    // if(interrupt_testMode){
    //     interrupt_testFlag++;
    //     return;
    // }

    //阶段1，扫描阶段
    
    //灰度扫描
    int GREYstatus=0;
    if(CUR_GREY_readStrategy){
        GREYstatus=preProcess_GREY(&CUR_GREY,false);
    }

    switch(CUR_GREY_readStrategy){
        case _GREY_DISABLE:  // 灰度传感器禁用模式
        case _GREY_SCAN:{
            break;
        };     // 仅扫描模式（不触发任何动作）
        // 直接跳出，不做任何处理

        // 在灰度策略2分支中这样写
        case _GREY_SCAN_DISAPPEAR_TRIGGER: {//进行策略2，拐弯计数
            test1++;
            
            if(((GREYstatus == 3)||(grey_left_flag == 1))&& (test1 >= 200)) { // 检测到特征位置//从有到无并且大于2秒
            
                //grey_turn_flag++; // 拐弯计数+1
                test1=0; 
            }
            break;
        }
    }

    //阶段2. 行驶处理,
    //不安全！！！！！！因为在pause的时候不能对下一次重启的值做调整,同时每次到这里都要判断并不优雅
    if(run_DISABLE){
        Set_PWM(0,0);
        return;
    }
    pidCalc(&trackPID,CUR_GREY,&cur_CCR);
   if(flag_turn==0){
    setPWM_diffCCR((uint16_t)cur_CCR);
    }
   else{
    Set_Speed_control(0, 0);
   }
}


// void TIMER_SCAN_INST_IRQHandler(void){
//     NVIC_ClearPendingIRQ(TIMER_SCAN_INST_INT_IRQN);  //清除中断挂起标志，什么是中断挂起
//     float yawTemp=0;  
//     float cur_CCR;


//     //测试模式
//     if(interrupt_testMode){
//         interrupt_testFlag++;
//         return;
//     }

//     //阶段1，扫描阶段
    
//         //mpu扫描  6050扫描，后续更改为维特方案
//         if(CUR_MPU_readStrategy)
//         {
//             if(!get_angle_Z(&yawTemp))CUR_YAW=yawTemp;
//         }
//         //灰度扫描
//         int GREYstatus=0;
//         if(CUR_GREY_readStrategy){
//             GREYstatus=preProcess_GREY(&CUR_GREY,false);
//         }

//         switch(CUR_GREY_readStrategy){
//             case _GREY_DISABLE:  // 灰度传感器禁用模式
//             case _GREY_SCAN:{
//                 break;
//             };     // 仅扫描模式（不触发任何动作）
//            // 直接跳出，不做任何处理

//             case _GREY_SCAN_DISAPPEAR_TRIGGER: {  //预计进行策略2，修改CUR_GREY_readStrategy
//             //一直运行2，从有到无，停车，trigger_flag最低位取1 
//                 test1++;
//                 if((GREYstatus == 3)&(test1>=16)) {             // 
//                 run_DISABLE=run_DISABLE | 0x01;         // 设置 run_DISABLE 的第0位（暂停运行）
//                 trigger_flag=trigger_flag | 0x01;         // 最低位取1  
//                 test1=0;                                   
//                 }
//                 break;  
//             }

//             case _GREY_SCAN_APPEAR_TRIGGER: {     // 目标出现触发模式 从无到有
//                 test1++;
//             if((GREYstatus != 0 && GREYstatus != -1)&(test1>=25)) {  // 如果灰度状态有效（非0且非-1）
//                 run_DISABLE=run_DISABLE | 0x01;          // 设置 run_DISABLE 的第0位（暂停运行）取1，所以要置零
//                 trigger_flag=trigger_flag | 0x02;         // 设置 trigger_flag 的第1位 取1
//                 test1=0;
//                 }
//                 break;
//             }
//         }

//     //阶段2. 行驶处理,

//     //不安全！！！！！！因为在pause的时候不能对下一次重启的值做调整,同时每次到这里都要判断并不优雅
//     if(run_DISABLE){
//         setPWM_CCR(0,0);
//         return;
//     }

//     switch(move_MODE){
//         case 0x01:{
//             pidCalc(&anglePID,CUR_YAW,&cur_CCR);
//             break;
//         }
//         case 0x02:{
//             pidCalc(&trackPID,CUR_GREY,&cur_CCR);
//             break;
//         }
//         default:return;
//     }

//     setPWM_diffCCR((uint16_t)cur_CCR);
// }
