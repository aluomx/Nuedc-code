#ifndef __LED_KEY_H__

#define __LED_KEY_H__

#include"ti_msp_dl_config.h"

int scanKey(void);
void LED_switchON(int);
void LED_switchOFF(int);
void LED_inv(int);
#endif

