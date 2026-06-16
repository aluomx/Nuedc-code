#include "task.h"
#include <stdio.h> 


int targetLap = 1; // 初始目标圈数

void setTargetLap(void)
{
    targetLap = 1; 
    OLED_CLS();
    OLED_ShowString(1, 1, "Set Lap:", 2);

    while (1) {
        OLED_ShowNum(3, 1, targetLap, 3, 2); // 显示当前圈数
        uint8_t key = scanKey(); // 扫描按键
        if (key == 2) { // 按下KEY1，圈数+1
            targetLap++;
        }
        if (key == 3) { // 按下KEY4，圈数-1
            if (targetLap > 1) targetLap--;
        }
        if (key == 4) { // 按下KEY2，确认退出
            break;
        }
        delay_ms(150); // 防抖
    }
    OLED_CLS();
}



void grey_open(void){
    PIDgroup_Init();
    ENABLE_SPEED_INTERRUPT();
    OLED_CLS();

    while(!scanKey()){
        //灰度传感器
        OLED_ShowBinNum(3,1,getGREY_gpio(),8,2);
        delay_ms(10);
    }
    
    int mode = selectMode();
    //int mode =1;
    setTargetLap(); 

    targetLap=targetLap*4;
    int a=0;
    

    if(mode ==1){
        ENABLE_SCAN_INTERRUPT();
        preProcess_GREY(&CUR_GREY,true);
        open_grey();
        while(!(grey_turn_flag==targetLap)){
            if(flag_turn==1){
                DISABLE_SCAN_INTERRUPT();
                Set_Speed_control(10, 90);
                delay_ms(650);
                Set_Speed_control(0, 0);
                delay_ms(500);
                //uint8_t grey = getGREY();
                flag_turn=0;
                grey_turn_flag++;
                preProcess_GREY(&CUR_GREY,true);
                ENABLE_SCAN_INTERRUPT();
                // if( ((grey & (1 << 3)) == 0) || ((grey & (1 << 4)) == 0) ) {
                //     preProcess_GREY(&CUR_GREY,true);
                //     flag_turn=0;
                //     }
            } 
            a=a+flag_turn;
            OLED_ShowNum(3, 1, grey_turn_flag, 3,2);
            OLED_ShowNum(5, 1, targetLap, 3,2);
            //OLED_ShowNum(7, 1, grey_left_flag, 3,2);
            OLED_ShowNum(7, 1, a, 3,2);
        };//这里加入对中断数值进行判断
        //car_stop();
    }
    else if(mode == 2){
        DL_GPIO_setPins(GPIO_flag_flag_start_PORT,GPIO_flag_flag_start_PIN);
        //targetLap=targetLap-1;
        DISABLE_SCAN_INTERRUPT();
        Set_Speed_control(90, 90);
        delay_ms(100);
        DL_GPIO_clearPins(GPIO_flag_flag_turn_PORT,GPIO_flag_flag_turn_PIN);
        delay_ms(5);
        DL_GPIO_setPins(GPIO_flag_flag_turn_PORT,GPIO_flag_flag_turn_PIN); 
        Set_Speed_control(10, 90);
        delay_ms(700);
        Set_Speed_control(0, 0);
        delay_ms(500);
        DL_GPIO_clearPins(GPIO_flag_flag_turn_PORT,GPIO_flag_flag_turn_PIN);
        ENABLE_SCAN_INTERRUPT();
        preProcess_GREY(&CUR_GREY,true);
        open_grey();
        OLED_ShowString(3, 1, "fuck",  2);
        while(!(grey_turn_flag==targetLap)){
            
            if(flag_turn==1){
            DISABLE_SCAN_INTERRUPT();
            flag_turn=0;
            grey_turn_flag++;
            DL_GPIO_clearPins(GPIO_flag_flag_turn_PORT,GPIO_flag_flag_turn_PIN);
        delay_ms(5);
            DL_GPIO_setPins(GPIO_flag_flag_turn_PORT,GPIO_flag_flag_turn_PIN); 
            if(grey_turn_flag==targetLap){
                        OLED_ShowString(5, 1, "fuck2",  2);
                break;
            };
            Set_Speed_control(10, 90);
            delay_ms(650);
            Set_Speed_control(0, 0);
            delay_ms(500);
            //uint8_t grey = getGREY();

            preProcess_GREY(&CUR_GREY,true);
            ENABLE_SCAN_INTERRUPT();
            DL_GPIO_clearPins(GPIO_flag_flag_turn_PORT,GPIO_flag_flag_turn_PIN); 
            // if( ((grey & (1 << 3)) == 0) || ((grey & (1 << 4)) == 0) ) {
            //     preProcess_GREY(&CUR_GREY,true);
            //     flag_turn=0;
            //     }                           
            }
            OLED_ShowNum(5, 1, targetLap, 3,2);
            OLED_ShowNum(3, 1, grey_turn_flag, 3,2);
        }
        //car_stop();
    }
    else {
        // 标志位
        uint8_t start_flag = 0;
        uint8_t turn_flag = 0;
        OLED_CLS();
        while(1) {
            uint8_t key = scanKey();
            if(key == 2) { // 按钮2，置start标志
                start_flag = 1;
                DL_GPIO_setPins(GPIO_flag_flag_start_PORT, GPIO_flag_flag_start_PIN);
                OLED_ShowString(3, 1, "start_flag", 2);
                delay_ms(1000);
                start_flag = 0;
                DL_GPIO_clearPins(GPIO_flag_flag_start_PORT, GPIO_flag_flag_start_PIN);
                
            }
            if(key == 3) { // 按钮3，置turn标志
                turn_flag = 1;
                DL_GPIO_clearPins(GPIO_flag_flag_turn_PORT,GPIO_flag_flag_turn_PIN);
        delay_ms(5);
                DL_GPIO_setPins(GPIO_flag_flag_turn_PORT, GPIO_flag_flag_turn_PIN);
                OLED_ShowString(3, 1, "turn_flag", 2);
                delay_ms(1000);
                turn_flag = 0;
                DL_GPIO_clearPins(GPIO_flag_flag_turn_PORT, GPIO_flag_flag_turn_PIN);
            }
            // 实时显示两个标志位
            //OLED_ShowNum(3, 1, start_flag, 1, 2);
            //OLED_ShowNum(5, 1, turn_flag, 1, 2);
            delay_ms(50);
            // 可加退出条件
            if(key == 4) break;
        }
    }
    OLED_ShowNum(5, 1, targetLap, 3,2);
    car_stop();
}

void open_grey()
{
    run_DISABLE=0x00;
    CUR_GREY_readStrategy=2; 
}

void car_stop()
{
   run_DISABLE=0x01;
   Set_Speed_control(0, 0);
   DISABLE_SPEED_INTERRUPT();
   DISABLE_SCAN_INTERRUPT();
   Set_PWM(0,0);
    while(1)(
     OLED_ShowString(1, 1, "stop", 2)
    );
}

int selectMode(void)
{
    int mode = 1; // 初始为模式1
    OLED_CLS();
    OLED_ShowString(1, 1, "Select Mode:", 2);

    while (1) {
        // 显示当前模式
        OLED_ShowString(3, 1, "Mode:", 2);
        OLED_ShowNum(3, 7, mode, 1, 2);

        uint8_t key = scanKey();
        if (key == 2) { // 按下按钮2，切换模式
            // mode = (mode == 1) ? 2 : 1;
            // delay_ms(150); // 防抖
            mode++;
            if(mode > 3) mode = 1;
            delay_ms(150); // 防抖
        }
        if (key == 4) { // 按下按钮4，确认
            break;
        }
        delay_ms(50);
    }
    OLED_CLS();
    return mode;
}

