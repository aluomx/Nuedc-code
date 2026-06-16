 #include "task.h"



//根据数组执行当前对应的函数

void handleMove(void){
    //暂停与启动
    switch(scanKey()){
        case 0:break;
        case 2:{
            PTZ_cmd(_BROADCAST_PTZ,_PTZ_DISABLE);  
            break;
        }
        case 3:{
            PTZ_cmd(_BROADCAST_PTZ,_PTZ_ENABLE);
            break;
        }
        case 1:{
            PTZ_cmd(_BROADCAST_PTZ,_PTZ_FORCESTOP);
            break;
        }
    }
    if(!runEnable){
        PIDgroup_Init();
        return;
    }
    PID_move();
}



void handle_followCenter(void){
    static int state;
    PID_CTR1.target=Center_posi[0];
    PID_CTR2.target=Center_posi[1];
    runEnable=1;
}





void PID_move(void){
    float x_ctr,y_ctr;
    if((Current_posi[0]==0)&&(Current_posi[1]==0)){
        lc_printf("error-cur\r\n");
    }
    pidCalc(&PID_CTR1,(float)Current_posi[0],&x_ctr);
    pidCalc(&PID_CTR2,(float)Current_posi[1],&y_ctr);

    lc_printf("pid:%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f,%f",
    PID_CTR1.P,PID_CTR1.I,PID_CTR1.D,PID_CTR1.target,PID_CTR1.current,x_ctr,
    PID_CTR2.P,PID_CTR2.I,PID_CTR2.D,PID_CTR2.target,PID_CTR2.current,y_ctr);

    
    if(startFlagRead()){
        x_ctr+=offset[turnFlag];
    }

    PTZ_setDirMOV(_BOTTOM_PTZ, (int32_t)x_ctr);
    PTZ_setDirMOV(_UPPER_PTZ, (int32_t)y_ctr);
}



//----------
