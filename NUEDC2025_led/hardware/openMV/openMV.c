#include "openMV.h"

uint8_t k230_recv[K230_LENGTH+5];

void handle_coor_data(void){
    uint16_t tmpVal;
    for(int i=0;i<=7;i++){
        if(uart1_rx_data[i]==254)return;
    }
    
    Current_posi[0]=((uint16_t)uart1_rx_data[0] << 8) | uart1_rx_data[1];
    Current_posi[1]=((uint16_t)uart1_rx_data[2] << 8) | uart1_rx_data[3];

    //Current_posi[0]=250;
    //Current_posi[1]=215;
    
    Center_posi[0]=((uint16_t)uart1_rx_data[4] << 8) | uart1_rx_data[5];
    Center_posi[1]=((uint16_t)uart1_rx_data[6] << 8) | uart1_rx_data[7];

}

uint8_t K230_cmdMap[5]={
    '1','2','3','4','5'
};

void K230_sendCmd(int ind){
    UART_1_sendChar(K230_cmdMap[ind]);
    UART_1_sendChar('\n');
}

