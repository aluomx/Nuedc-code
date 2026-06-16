






#include "uart.h"

//数据发送缓冲区

uint8_t PTZ1_mes_ptr[PTZ_CTRL_ARRAY_LEN];
uint8_t PTZ2_mes_ptr[PTZ_CTRL_ARRAY_LEN];
uint8_t PTZ1_mes_len;
uint8_t PTZ2_mes_len;
bool PTZ1_mes_isSend;
bool PTZ2_mes_isSend;


int recv=0;

//串口0收数据
volatile uint8_t uart0_rx_buffer[UART0_RX_MAX_LEN];   // 接收缓冲区
volatile uint8_t uart0_rx_data[UART0_RX_MAX_LEN];     // 上一次完整接收数据
volatile uint32_t uart0_rx_index = 0;                 // 当前接收位置
volatile bool uart0_rx_packet_ready = false;          // 新数据包标志

//串口1收数据现已废掉但是不善
volatile uint8_t uart1_rx_buffer[UART1_RX_MAX_LEN];   // 接收缓冲区
volatile uint8_t uart1_rx_data[UART1_RX_MAX_LEN];     // 上一次完整接收数据
volatile uint32_t uart1_rx_index = 0;                 // 当前接收位置
volatile bool uart1_rx_packet_ready = false;          // 新数据包标志




void UART_Init(void){
    NVIC_ClearPendingIRQ(UART_0_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_0_INST_INT_IRQN);
    NVIC_ClearPendingIRQ(UART_1_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_1_INST_INT_IRQN);
}


void UART_1_INST_IRQHandler(void)
{
    uint8_t err_buff[3];
    uint8_t u3_ch;

    switch (DL_UART_Main_getPendingInterrupt(UART_1_INST)) {
        static uint8_t RxState=0;
        static uint8_t pRxPacket=0;

        case DL_UART_MAIN_IIDX_RX:{
            uint8_t byte = DL_UART_Main_receiveDataBlocking(UART_1_INST);

            if (RxState == 0)
            {
                    if (byte == 0xFF)                        //如果数据确实是包头
                    {

                            RxState = 1;                        //置下一个状态
                            pRxPacket = 0;                        //数据包的位置归零
                    }
            }
            else if (RxState == 1)
            {
                    uart1_rx_buffer[pRxPacket] = byte;        //将数据存入数据包数组的指定位置
                    pRxPacket ++;                                //数据包的位置自增
                    if (pRxPacket >= 8)                        //如果收够4个数据
                    {
                            RxState = 2;                        //置下一个状态
                    }
            }

            else if (RxState == 2)
            {
                    if (byte == 0xFE)                        //如果数据确实是包尾部
                    {
                            RxState = 0;                        //状态归0
                            uart1_rx_packet_ready = true;                //接收数据包标志位置1，成功接收一个数据包
                            for(int x=0;x<=9;x++){
                                uart1_rx_data[x]=uart1_rx_buffer[x];
                            }
                            handle_coor_data();
                            scanned=true;
                    }
            }
            DL_UART_Main_clearInterruptStatus(UART_1_INST, byte);
            break;
        }

        default:
            break;
    }
}



bool UART_0_check_ready(void){
    return uart0_rx_packet_ready;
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
            if(uart0_rx_index>=UART0_RX_MAX_LEN)uart0_rx_index=0;
            uart0_rx_buffer[uart0_rx_index] = byte;
            uart0_rx_index++;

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
                //handleUART0();
            }
            break;
        }

        default:
            break;
    }
}


bool UART_1_check_ready(void){
    return uart1_rx_packet_ready;
}
void UART_1_ready(void){
    uart1_rx_packet_ready = false;
}



void UART_0_sendChar(uint8_t dat)
{
    //当串口0忙的时候等待，不忙的时候再发送传进来的字符
    while( DL_UART_isBusy(UART_0_INST) == true );

    //发送单个字符
    DL_UART_Main_transmitData(UART_0_INST, dat);
}


void UART_0_sendArray(uint8_t* str,uint8_t len)
{
    for(int i=0;i<len;i++)UART_0_sendChar(str[i]);
}

void UART_1_sendChar(uint8_t dat)
{
    //当串口0忙的时候等待，不忙的时候再发送传进来的字符
    while( DL_UART_isBusy(UART_1_INST) == true );

    //发送单个字符
    DL_UART_Main_transmitData(UART_1_INST, dat);
}


void UART_2_sendChar(uint8_t dat)
{
    //当串口0忙的时候等待，不忙的时候再发送传进来的字符
    while( DL_UART_isBusy(UART_2_INST) == true );

    //发送单个字符
    DL_UART_Main_transmitData(UART_2_INST, dat);
}


void UART_2_sendArray(uint8_t* str,uint8_t len)
{
    for(int i=0;i<len;i++)UART_2_sendChar(str[i]);
}


void UART_3_sendChar(uint8_t dat)
{
    //当串口0忙的时候等待，不忙的时候再发送传进来的字符
    while( DL_UART_isBusy(UART_3_INST) == true );

    //发送单个字符
    DL_UART_Main_transmitData(UART_3_INST, dat);
}


void UART_3_sendArray(uint8_t* str,uint8_t len)
{
    for(int i=0;i<len;i++)UART_3_sendChar(str[i]);
}
void UART_2_3_sendArray(uint8_t* str,uint8_t len){
    UART_2_sendArray(str,len);
    UART_3_sendArray(str,len);
}




void UART_carryToBuffer(uint8_t dest,uint8_t* head,uint8_t len){
    switch(dest){
        case _BROADCAST_PTZ:{
            memcpy(PTZ1_mes_ptr,head,len);
            memcpy(PTZ2_mes_ptr,head,len);
            PTZ1_mes_len=len;
            PTZ2_mes_len=len;
            PTZ1_mes_isSend=false;
            PTZ2_mes_isSend=false;
            break;
        }
        case _BOTTOM_PTZ:{
            memcpy(PTZ1_mes_ptr,head,len);
            PTZ1_mes_len=len;
            PTZ1_mes_isSend=false;
            break;
        }
        case _UPPER_PTZ:{
            memcpy(PTZ2_mes_ptr,head,len);
            PTZ2_mes_len=len;
            PTZ2_mes_isSend=false;
            break;
        }
    }
}


void UART_2_3_sendBuffArray(){
    if(!PTZ1_mes_isSend)UART_2_sendArray(PTZ1_mes_ptr,PTZ1_mes_len);
    if(!PTZ2_mes_isSend)UART_3_sendArray(PTZ2_mes_ptr,PTZ2_mes_len);
    PTZ1_mes_isSend=true;
    PTZ2_mes_isSend=true;
}
