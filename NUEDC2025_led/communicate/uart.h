#ifndef __USER_UART_H__
#define __USER_UART_H__


//发现board文件的发送写的很好，为了避免重复，就把这里的发送代码悉数删除，只保留接收部分

#include "ti_msp_dl_config.h"

#include "hardware/openMV/openMV.h"
#include "hardware/motor/motor.h"
#include <stdint.h>
#include <string.h>

//************DMA手动配置,实践得为全部数据算包头-2 */
#define UART1_DMA_LENGTH 


//其他的小常数
#define PTZ_CTRL_ARRAY_LEN 32

#define UART0_RX_MAX_LEN   64      // 最大接收长度
#define UART0_RX_END_CHAR '\n'     // 接收结束符

#define UART1_RX_MAX_LEN   10      // 最大接收长度
#define UART1_RX_END_CHAR 0x0A     // 接收结束符

extern int recv;
extern volatile uint8_t uart0_rx_data[];     // 上一次完整接收数据
extern volatile uint8_t uart1_rx_data[];     // 上一次完整接收数据，现已废掉但是不删
extern volatile uint8_t uart1_dma_data[];    // DMA存放的数组
extern uint8_t PTZ1_mes_ptr[PTZ_CTRL_ARRAY_LEN];
extern uint8_t PTZ2_mes_ptr[PTZ_CTRL_ARRAY_LEN];
extern uint8_t PTZ1_mes_len;
extern uint8_t PTZ2_mes_len;
extern bool PTZ1_mes_isSend;
extern bool PTZ2_mes_isSend;
void UART_carryToBuffer(uint8_t,uint8_t*,uint8_t);
void UART_2_3_sendBuffArray();





extern uint8_t rxData;
void UART_Init(void);
void UARTdma_Init();
void UART_0_ready(void);
bool UART_0_check_ready(void);

void UART_0_sendChar(uint8_t);
void UART_0_sendArray(uint8_t*,uint8_t);
void UART_1_ready(void);
bool UART_1_check_ready(void);
void UART_1_sendChar(uint8_t);
void UART_2_sendChar(uint8_t);
void UART_2_sendArray(uint8_t*,uint8_t);
void UART_3_sendChar(uint8_t);
void UART_3_sendArray(uint8_t*,uint8_t);
void UART_2_3_sendArray(uint8_t*,uint8_t);



#endif /* #ifndef __USER_UART_H__ */

