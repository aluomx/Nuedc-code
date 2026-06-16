#include "motor.h"

void (*opr_sendCMD[4])(uint8_t*,uint8_t)=
        {UART_2_3_sendArray,UART_2_sendArray,UART_3_sendArray,UART_0_sendArray};


void PTZ_makeCMD(uint8_t cmd[],struct stepPTZ ptz){
    cmd[0]=ptz.addr;
    cmd[1]=0xFD;
    cmd[2]=ptz.dir;
    cmd[3]=(ptz.vel>>8)&0xFF;
    cmd[4]=(ptz.vel)&0xFF;
    cmd[5]=ptz.acc;
    cmd[6]=0xFF&(ptz.clk>>24);
    cmd[7]=0xFF&(ptz.clk>>16);
    cmd[8]=0xFF&(ptz.clk>>8);
    cmd[9]=0xFF&(ptz.clk);
    cmd[10]=0;
    cmd[11]=0;
    cmd[12]=0x6B;
    return;
}

void PTZ_setMOV(uint8_t addr,uint8_t dir,uint16_t vel,uint8_t acc,uint32_t clk){
    struct stepPTZ ptz;
    uint8_t cmd[13];
    ptz.acc=acc;
    ptz.dir=dir;
    ptz.vel=vel;
    ptz.addr=0x00;
    ptz.clk=clk;
    PTZ_makeCMD(cmd,ptz);
    UART_carryToBuffer(addr,cmd,13);
    UART_2_3_sendBuffArray();
}


void PTZ_setDirMOV(uint8_t addr,int32_t clk){
    if(clk==0)return;
    PTZ_setMOV(addr,(clk>0)?1:0,PTZ_BASIC_SPEED,0,abs(clk)); 
}




//地址 + 0xF6 + 方向 + 速度 + 加速度 + 多机同步标志 + 校验字节
void PTZ_setSpeed(uint8_t addr,uint8_t dir,uint16_t speed,uint8_t acc){
    uint8_t cmd[8];
    cmd[0]=0;
    cmd[1]=0xF6;
    cmd[2]=dir;
    cmd[3]=(speed>>8)&0xFF;
    cmd[4]=(speed)&0xFF;
    cmd[5]=acc;
    cmd[6]=0;
    cmd[7]=0x6B;
    UART_carryToBuffer(addr,cmd,8);
    UART_2_3_sendBuffArray();
    return;
}
void PTZ_setDirSpeed(uint8_t addr,int32_t speed){
    PTZ_setSpeed(addr,(speed>0)?1:0,abs(speed),0);
}
void PTZ_stopSpeed(uint8_t addr){
    PTZ_setDirSpeed(addr,0);
    return;
}

uint8_t cmdMap[5][7]={
    {0x05,0x00,0x93,0x88,0x01,0x6B,0x00},
    {0x05,0x00,0x9A,0x00,0x00,0x6B,0x00},
    {0x06,0x00,0xF3,0xAB,0x01,0x00,0x6B},
    {0x06,0x00,0xF3,0xAB,0x00,0x00,0x6B},
    {0x05,0x01,0xFE,0x98,0x00,0x6B,0x00}
 };

 //索引联系实际值
void PTZ_cmd(uint8_t addr,uint8_t CMD)
{
    uint8_t sendSize=cmdMap[CMD-1][0];
    uint8_t* cmdArray=cmdMap[CMD-1]+1;
    UART_carryToBuffer(addr,cmdArray,sendSize);
    UART_2_3_sendBuffArray();
}