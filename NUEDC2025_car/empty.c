
#include "ti_msp_dl_config.h"
#include "system/userSetup.h"
#include "system/test.h"
#include "system/calc.h"
#include "system/encode.h"
#include "hardware/oled/oled.h"
#include "hardware/LED_key/LED_key.h"
#include "hardware/HC05/hc05.h"
#include "communicate/uart.h"
#include "communicate/iic.h"
#include "system/task.h"

//6050配置
#include "hardware/JY61P/jy61p.h"
//灰度配置
#include "hardware/grey/grey.h"



#include <string.h> // 需要 memcmp 的头文件



void setup(void){
    SYSCFG_DL_init(); 
    OLED_Init();
    UART_Init();
    I2C_HW_Init();
    jy61p_Init();
    timerInterrupt1_Init();
    timerInterrupt2_Init();
    Bluetooth_Init();
    PIDgroup_Init();
    encode_init();
}

void setup_test(void){
    SYSCFG_DL_init(); 
    OLED_Init();
    UART_Init();
    I2C_HW_Init();
    timerInterrupt1_Init();
    timerInterrupt2_Init();
    PIDgroup_Init();
    encode_init();
}

uint8_t current_question = 1;
uint8_t choice=0;
void update_question_display(void); 
void go_slash4times(void);

int main(void) {
    DISABLE_SPEED_INTERRUPT();
    setup_test();
    //setup();
    //global_test();

    while(1){
        grey_open();
    }



    // while (1) { 
    //     choice = 0;
    //     OLED_CLS();
        
    //     // 显示菜单界面
    //     OLED_ShowString(1, 1, "Question Select", 2);
    //     OLED_ShowString(3, 1, "K1:Next", 2);
    //     OLED_ShowString(5, 1, "K2:Confirm", 2);
    //     OLED_ShowString(7, 1, "K3:Global Test", 2);
    //     update_question_display();

    //     // 等待按键输入
    //     do {
    //         choice = scanKey();
    //         if (choice == 1) {  // K1按下：切换题目
    //             current_question = (current_question % 3) + 1;  // 循环1->2->3->1
    //             update_question_display();  
    //             while (scanKey() == 1);  // 等待按键释放（防抖）
    //             choice =0;
    //         }
    //     } while (!choice);
    //     OLED_CLS();

    //     // 根据选择执行操作
    //     switch (choice) {
    //         case 2:  
    //             switch (current_question) {
    //                 case 1:
    //                     go_circle1();
    //                     break;
    //                 case 2:
    //                     go_slash();
    //                     break;
    //                 case 3:
    //                     go_slash4times();
    //                     break;
    //             }
    //             break;
                
    //         case 3:  
    //             global_test();
    //             break;
    //     }
    // }
}


void update_question_display(void) {
    OLED_ShowNum(3, 9, current_question, 1, 2);  
}


void go_slash4times(void){
    PIDgroup_Init();
    set_initAngle();
    ENABLE_SCAN_INTERRUPT();
    
    for(int i=0; i<4; i++){
    rull_angle();
    do{
        OLED_ShowString(3, 1, "111", 1);
    }
    while(!(trigger_flag & 0x02));
    
    rull_grey();

    do{
        OLED_ShowString(3, 1, "222", 1);
    }
    while(!(trigger_flag & 0x01));

    anglePID.target-=102;
    if (anglePID.target > 180.0)
    {
        anglePID.target -= 360.0;
    }
    else if (anglePID.target < -180.0)
    {
        anglePID.target += 360.0;
    }

    preProcess_GREY(&CUR_GREY,true);
    rull_angle();
    
    do{
        OLED_ShowString(3, 1, "333", 1);
    }
    while(!(trigger_flag & 0x02));

    preProcess_GREY(&CUR_GREY,true);
    rull_grey();

    do{
        OLED_ShowString(3, 1, "444", 1);
    }
    while(!(trigger_flag & 0x01));
    }
};