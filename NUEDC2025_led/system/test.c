#include "test.h"



int LLLLL_speed=10;
bool LLLLL_flag=false;
void GlobalTest(void){
}


uint32_t clk1=0;
uint32_t clk2=0;


void handleUART0(void){

    if(!UART_0_check_ready())return;
    switch(uart0_rx_data[0]){
        case 't':{
            lc_printf("happy\r\n");
            break;
        }
        case 'p':{
           AP1=bytes_to_float(uart0_rx_data+1);
           break;
        }
        case 'i':{
           AI1=bytes_to_float(uart0_rx_data+1);
           break;
        }
        case 'd':{
           AD1=bytes_to_float(uart0_rx_data+1);
           break;
        }
        case 'P':{
           AP2=bytes_to_float(uart0_rx_data+1);
           break;
        }
        case 'I':{
           AI2=bytes_to_float(uart0_rx_data+1);
           break;
        }
        case 'D':{
           AD2=bytes_to_float(uart0_rx_data+1);
           break;
        }
    }
    UART_0_ready();
}

void handleUART1(void){

    if(!UART_1_check_ready())return;
    switch(uart1_rx_data[0]){
        case 'p':
        case 'P':{
            hc_printf("ACK-ping%d\r\n",uart1_rx_data[1]);
            break;
        }
        case 'c':
        case 'C':{
            hc_printf((char*)uart1_rx_data);
            break;
        }
        case 'r':
        case 'R':{
            lc_printf((char*)uart1_rx_data); 
            break;
        }
        case 't':
        case 'T':{
            
        }
    }
    UART_1_ready();
}