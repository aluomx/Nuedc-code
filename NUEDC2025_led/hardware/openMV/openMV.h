#ifndef __USER_K230_H_
#define __USER_K230_H_


#include "ti_msp_dl_config.h"
#include "communicate/uart.h"
#include "system/board.h"

#define K230_LENGTH 19
extern uint8_t k230_recv[K230_LENGTH+5];

void handle_coor_data(void);

void K230_sendCmd(int);
#endif