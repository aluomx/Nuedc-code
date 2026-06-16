#include "uart.h"

//串口0收数据
volatile uint8_t uart0_rx_buffer[UART0_RX_MAX_LEN];   // 接收缓冲区
volatile uint8_t uart0_rx_data[UART0_RX_MAX_LEN];     // 上一次完整接收数据
volatile uint32_t uart0_rx_index = 0;                 // 当前接收位置
volatile bool uart0_rx_packet_ready = false;          // 新数据包标志
//串口0发数据
volatile bool uart0_tx_done = true;


void UART_Init(void){
    NVIC_ClearPendingIRQ(UART_0_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_0_INST_INT_IRQN);
    delay_cycles(UART_TX_DELAY);
}



void UART_0_ready(void){
    uart0_rx_packet_ready = false;
}
void UART_0_INST_IRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(UART_0_INST))
    {
        case DL_UART_MAIN_IIDX_RX:
        {
            uint8_t byte = DL_UART_Main_receiveDataBlocking(UART_0_INST);

            // 如果上一包还没处理，不接收新数据
            if (uart0_rx_packet_ready)
            {
                break; // 丢弃
            }

            // 存到缓冲区
            uart0_rx_buffer[uart0_rx_index++] = byte;

            // 判断是否是结束符或接收满
            if (byte == UART0_RX_END_CHAR || uart0_rx_index >= UART0_RX_MAX_LEN)
            {
                // 拷贝数据
                for (uint32_t i = 0; i < uart0_rx_index; i++)
                {
                    uart0_rx_data[i] = uart0_rx_buffer[i];
                }

                uart0_rx_packet_ready = true; // 设置标志
                uart0_rx_index = 0;           // 重置索引
            }
            break;
        }

        default:
            break;
    }
}

//串口0发数据
void UART0_SendPacket(uint8_t *data, uint32_t length)
{
    uart0_tx_done = false; // 标记发送开始

    for (uint32_t i = 0; i < length; i++)
    {
        // 等待TX FIFO空
        while (DL_UART_Main_isTXFIFOFull(UART_0_INST));
        // 发送一个字节
        DL_UART_Main_transmitData(UART_0_INST, data[i]);
    }

    // 最后发送结束符 '\n'
    while (DL_UART_Main_isTXFIFOFull(UART_0_INST));
    DL_UART_Main_transmitData(UART_0_INST, '\n');

    uart0_tx_done = true; // 标记发送完成
}

//发数据使用示例
//uint8_t msg[] = "Hello";
//UART0_SendPacket(msg, sizeof(msg)-1);  // 发送字符串（不含结束符）所以为什么要-1
//当定义一个字符串常量时，编译器会自动在末尾添加一个 空字符（'\0'） 作为结束符。
