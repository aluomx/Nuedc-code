#ifndef __USER_UART_H__
#define __USER_UART_H__

#include "ti_msp_dl_config.h"


/* Delay for 5ms to ensure UART TX is idle before starting transmission */
#define UART_TX_DELAY (160000)

#define UART0_RX_MAX_LEN   64      // 最大接收长度
#define UART0_RX_END_CHAR '\n'     // 接收结束符


extern volatile uint8_t uart0_rx_data[];     // 上一次完整接收数据



extern uint8_t rxData;
void UART_Init(void);
void UART_0_ready(void);
void UART0_SendPacket(uint8_t*, uint32_t);

#endif /* #ifndef __USER_UART_H__ */

