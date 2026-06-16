#ifndef __LED_KEY_H__

#define __LED_KEY_H__

#include"ti_msp_dl_config.h"
#include "system/utility.h"


#ifdef __USING_MASTER_CMD
#define status_readSwitch() (bool)DL_GPIO_readPins(GPIO_GRP_STA_PORT,GPIO_GRP_STA_PIN_STA1_PIN)
#define status_readMode() (bool)DL_GPIO_readPins(GPIO_GRP_STA_PORT,GPIO_GRP_STA_PIN_STA2_PIN)
#endif

#ifdef __USING_OLED_DEBUG

#define status_readSwitch() switch_val
#define status_readMode() circle_mode

#endif

#ifdef __USING_CENTER_MODE
#define status_readSwitch() true
#define status_readMode() false

#endif


#ifdef __USING_CIRCLE_MODE
#define status_readSwitch() true
#define status_readMode() true

#endif

int scanKey(void);
void LED_switchON(int);
void LED_switchOFF(int);
void LED_inv(int);

#define UV_switchON() DL_GPIO_clearPins(GPIO_GRP_LED_PORT,GPIO_GRP_LED_PIN_LED_3_PIN|GPIO_GRP_LED_PIN_LED_2_PIN)
#define UV_switchOFF() DL_GPIO_setPins(GPIO_GRP_LED_PORT,GPIO_GRP_LED_PIN_LED_3_PIN|GPIO_GRP_LED_PIN_LED_2_PIN)


#endif

