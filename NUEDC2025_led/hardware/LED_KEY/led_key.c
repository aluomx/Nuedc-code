#include "led_key.h"

#define DELAY_KEY 3200000

int scanKey(void){

    uint32_t key_map[]={0,GPIO_GRP_KEY_PIN_OK_PIN,GPIO_GRP_KEY_PIN_NEXT_PIN,
                            GPIO_GRP_KEY_PIN_LAST_PIN,GPIO_GRP_KEY_PIN_CANCEL_PIN};
    int length = sizeof(key_map) / sizeof(key_map[0]);
    int key_index=0;
    //全部引脚需要上拉

    for (int i = 1; (i < length); i++) {
        key_index=(DL_GPIO_readPins(GPIO_GRP_KEY_PORT,key_map[i]))?key_index:i;
    }

    if(key_index){
        delay_cycles(DELAY_KEY);
        while(!DL_GPIO_readPins(GPIO_GRP_KEY_PORT,key_map[key_index])){}
        DL_GPIO_readPins(GPIO_GRP_STA_PORT,GPIO_GRP_STA_PIN_STA1_PIN);
        delay_cycles(DELAY_KEY);
    }
    return key_index;
}

const uint32_t LED_map[]={0,GPIO_GRP_LED_PIN_LED_1_PIN,GPIO_GRP_LED_PIN_LED_2_PIN,
                        GPIO_GRP_LED_PIN_LED_3_PIN};
void LED_switchON(int ind){
    DL_GPIO_setPins(GPIO_GRP_LED_PORT, LED_map[ind]);
}
void LED_switchOFF(int ind){
    DL_GPIO_clearPins(GPIO_GRP_LED_PORT, LED_map[ind]);
}
void LED_inv(int ind){
    DL_GPIO_togglePins(GPIO_GRP_LED_PORT, LED_map[ind]);
}
