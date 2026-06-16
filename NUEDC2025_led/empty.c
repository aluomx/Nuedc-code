#include "ti_msp_dl_config.h"

#include "communicate/uart.h"

#include "system/board.h"
#include "system/test.h"
#include "system/task.h"
#include "system/utility.h"
#include "system/calc.h"
#include "system/interrupt.h"

#include "hardware/motor/motor.h"
#include "hardware/LED_KEY/led_key.h"
#include "hardware/OLED/oled.h"


void Setup(void){
    SYSCFG_DL_init();
    UART_Init();
    runEnable=0;
    timerInterrupt_Init();
    ENABLE_SCAN_INTERRUPT();
    setPidBuffIndex(0);
    PIDgroup_Init();
}
void scanPoint(int ch){
    while(!scanned){

        delay_1ms(2);
        PTZ_setDirMOV(_BOTTOM_PTZ,(ch==4)?2:-2);
    }
}
int16_t Rspeed=23;
int main(void)
{
    Setup();
    UV_switchOFF();
    GlobalTest(); 
    
    while (1) {
        runEnable=0;
        UV_switchOFF();

        DISABLE_SCAN_INTERRUPT();

        //PTZ_cmd(_BROADCAST_PTZ,_PTZ_ENABLE);
        PTZ_cmd(_BROADCAST_PTZ,_PTZ_DISABLE);
        while(!scanKey()){
            /*
            PTZ_setDirSpeed(_BOTTOM_PTZ,Rspeed);
            delay_1ms(650);
            PTZ_setDirSpeed(_BOTTOM_PTZ,0);
            delay_1ms(2000);
            */
        }
        int ch4;
        do{
            ch4=scanKey();
        }while(!ch4);

        PTZ_cmd(_BROADCAST_PTZ,_PTZ_ENABLE);
        scanPoint(ch4);
        ENABLE_SCAN_INTERRUPT();

        PID_CTR1.target=(Center_posi[0]);
        PID_CTR2.target=((status_readMode())?(float)(Center_posi[1]):(float)(Graph_posi[0][1]));
        while((abs(Center_posi[0]-Current_posi[0])>=4)||(abs(Center_posi[1]-Current_posi[1])>=5)){ 
            handle_followCenter();
        }
        UV_switchON();
        while(1){
            handle_followCenter();
            if(turnHandled){
                LED_inv(0);
                DISABLE_SCAN_INTERRUPT();
                PTZ_cmd(_BROADCAST_PTZ,_PTZ_FORCESTOP);
                delay_1ms(3);
                PTZ_setDirSpeed(_BOTTOM_PTZ,6);//xxx;38++
                delay_1ms(250);
                PTZ_setDirSpeed(_BOTTOM_PTZ,24);//xxx;38++
                delay_1ms(10);
                PTZ_setDirSpeed(_BOTTOM_PTZ,0);//xxx;
                PIDgroup_Init();
                ENABLE_SCAN_INTERRUPT();
                turnHandled=false;
            }
            //拐角处停车等待逻辑未加
        }
    }
}

void Task_Choose(){
    #ifdef __USING_OLED_DEBUG
    OLED_Init();
    int ch;
    OLED_ShowString(1,1,"1-circle,e-center",2);
    do{
        ch=scanKey();
    }while(!ch);
    circle_mode=(ch==1);
    switch_val=true;
    OLED_ShowNum(3,1,(circle_mode),1,2);
    #endif
}
