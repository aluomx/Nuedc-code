#include "grey.h"


uint8_t getGREY(void){
    return I2C_HW_applyData(GW_GRAY_ADDR_DEF,GW_GRAY_DIGITAL_MODE);
}

uint8_t getGREY_mcu(void){
    return I2C_HW_applyData(io_addr,0xA0);
}

uint8_t getPing(void){
    return I2C_HW_applyData(GW_GRAY_ADDR_DEF,GW_GRAY_PING);
}

uint8_t getGREY_gpio(void){
    uint8_t value = 0;
    value |= (DL_GPIO_readPins(GPIO_GREY_PIN_1_PORT, GPIO_GREY_PIN_1_PIN) ? 1 : 0) << 0;
    value |= (DL_GPIO_readPins(GPIO_GREY_PIN_2_PORT, GPIO_GREY_PIN_2_PIN) ? 1 : 0) << 1;
    value |= (DL_GPIO_readPins(GPIO_GREY_PIN_3_PORT, GPIO_GREY_PIN_3_PIN) ? 1 : 0) << 2;
    value |= (DL_GPIO_readPins(GPIO_GREY_PIN_4_PORT, GPIO_GREY_PIN_4_PIN) ? 1 : 0) << 3;
    value |= (DL_GPIO_readPins(GPIO_GREY_PIN_5_PORT, GPIO_GREY_PIN_5_PIN) ? 1 : 0) << 4;
    value |= (DL_GPIO_readPins(GPIO_GREY_PIN_6_PORT, GPIO_GREY_PIN_6_PIN) ? 1 : 0) << 5;
    value |= (DL_GPIO_readPins(GPIO_GREY_PIN_7_PORT, GPIO_GREY_PIN_7_PIN) ? 1 : 0) << 6;
    value |= (DL_GPIO_readPins(GPIO_GREY_PIN_8_PORT, GPIO_GREY_PIN_8_PIN) ? 1 : 0) << 7;
    return value;
}

int fuck,fuck_you;
bool flag_turn=0;
static int lost_count = 0;

int preProcess_GREY(int* index,bool reset)
{
    static uint8_t lastINDEX;
    static int lastSTATUS;
    fuck=lastSTATUS;//上次状态
    fuck_you=lastINDEX;
    //启用重置功能
    if(reset){
        lastSTATUS=0;
        lastINDEX=0;
        return 0;
    }

    uint8_t curGREY=getGREY_gpio();
    //curGREY=curGREY^0xFF;//i2c用反相，gpio直接读不用应该

    // 统计有多少路检测到黑色
    int black_count = 0;
    for(int i=0; i<8; i++) {
        if(curGREY & (1<<i)) black_count++;
    }

    // 1. 全部丢线
    if(black_count == 0) {
        lost_count++;
        *index = lastINDEX;
        // if(lost_count >= 20) {
        //     flag_turn = 1;
        //     *index=9;
        // }
        // 下面按原有丢线处理
        return lastSTATUS;
    } else {
        lost_count = 0; // 检测到黑线，清零
    }

    // 2. 检测到3路及以上
    if(black_count >= 3) {
        flag_turn = 1;
        *index = lastINDEX; // 或者你想要的其它处理
        return lastSTATUS;
    }

    // 3. 正常循迹（1~2路）
    if(black_count == 1 || black_count == 2) {
        // 这里写你原有的正常循迹处理
        // 例如：
        int map[]={2,3,4,5,5,6,7,8}; 
        int L_scan_index=0, R_scan_index=7;
        for(;L_scan_index<=7;L_scan_index++) if(curGREY & (1<<L_scan_index)) break;
        for(;R_scan_index>=0;R_scan_index--) if(curGREY & (1<<R_scan_index)) break;
        //这里是只有一路
        if(L_scan_index == R_scan_index) {
            lastINDEX = map[L_scan_index];
            lastSTATUS = (L_scan_index==8||L_scan_index==2)?2:1;
            *index = lastINDEX;
            return lastSTATUS;
        } 
        //两路取平均
        else {
            lastINDEX = map[(L_scan_index+R_scan_index)/2];
            lastSTATUS = (L_scan_index==7||L_scan_index==0)?2:1;
            *index = lastINDEX;
            return lastSTATUS;
        }
    }
}









// int preProcess_GREY(int* index,bool reset){
//     static uint8_t lastINDEX;
//     static int lastSTATUS;
//     fuck=lastSTATUS;//上次状态
//     fuck_you=lastINDEX;
//     //启用重置功能
//     if(reset){
//         lastSTATUS=0;
//         lastINDEX=0;
//         return 0;
//     }

//     uint8_t curGREY=getGREY();

//     if(0)return -1;//读取错误
    
//     curGREY=curGREY^0xFF;//i2c用反相，gpio直接读不用应该

//     // 新增：最低位为1则置位全局标志，否则清零
//     extern uint8_t grey_left_flag;
//     if(curGREY & 0x80) {
//         grey_left_flag = 1;
//         flag_turn=1;
//     } else {
//         grey_left_flag = 0;
//     }


//     //反相    反相后黑1白0未检出黑色 反相后全0，这里有点疑问，为什么要反相，不是本来就是黑色高电平吗
//     //如果未检测到黑色，那么value的值应该为0000000，反相后为11111111，再判断，故应该不需要反相


//     //情况1：未检测到黑色
//         //注意：读懂内部逻辑之前不要随便改
//     if(!curGREY){
//         switch(lastSTATUS){
//             //情况1.0：还没有过检测内容，保持未检测状态，以5的姿态输出
//             case 0:{
//                 *index=5;
//                 return 0;
//             }
//             //情况1.1：上次正常输出本次突然消失--@hdr仅改变输出状态位，注意这里没有break
//             case 1:
//             {
//                 *index=lastINDEX;
//                 lastSTATUS=3;
//                 return lastSTATUS;
//             }
//             //情况1.3：此时未检测到，上次也没有，到且最后一次为非边界正常输出//直接打满
//             case 3:{
//                 *index=lastINDEX;
//                 flag_turn=1;
//                 return lastSTATUS;
//             }

//             //情况1.2：上次检测到边界，输出正常--@hdr保持上次的符号不变、拉满输出，注意，case2没有break
//             //拉满输出即偏移量为9或1

//             //情况1.4：上次已经为未检测到且最后一次为正常输出——@hdr保持符号不变，保持上次输出即4，直到有输出为止
//             case 2:{
//                 lastINDEX=(lastINDEX>5)?7:3;
//                 lastSTATUS=4;
//             }
//             case 4:{
//                 *index=lastINDEX;//继续拉满输出
//                 return lastSTATUS;
//             }

//             //情况1.5和1.6：疑似错误处理，暂不加入
//             case 5:lastSTATUS=6;
//             case 6:{
//                 *index=lastINDEX;//错误的处理，视具体情况更改
//                 return lastSTATUS;
//             }
//         }
//     }

//     int map[]={2,3,4,5,5,6,7,8}; 
//     //将8个可能的检测位置映射到-3到3的值，可能是表示相对于中心的偏移量。
//     //因为修改正值，二次更改

//     //情况2，检测到
//     //检查是否为正常输出
//     int L_scan_index=0,R_scan_index=7;
//     for(;L_scan_index<=7;L_scan_index++)if(curGREY&0x01<<L_scan_index)break;
//     for(;R_scan_index>=0;R_scan_index--)if(curGREY&0x01<<R_scan_index)break;


//         //情况2.1只扫到一个
//     if(L_scan_index==R_scan_index){
//         lastINDEX=map[L_scan_index];
//         lastSTATUS=(L_scan_index==8||L_scan_index==2)?2:1;
//         *index=lastINDEX;
//         return lastSTATUS;
//     }


        
//     //情况2.2扫到多个

//         //检测有无空缺的循环索引
//         int mutiScan_index;
//         for(mutiScan_index=L_scan_index;mutiScan_index<R_scan_index;mutiScan_index++){
//             //情况2.2.1中间有空缺——@hdr保持输出
//             if(!(curGREY&0x01<<mutiScan_index)){
//                 lastSTATUS=5;
//                 *index=lastINDEX;
//                 return lastSTATUS;
//             }
//         }

//             //情况2.2.2其他，取平均//疑似错误处理？
//             if(L_scan_index+R_scan_index==7){
//                 lastSTATUS=1;
//                 lastINDEX=5;
//                 *index=lastINDEX;
//                 return lastSTATUS;
//             }
//             else{
//                 lastINDEX=map[(int)((L_scan_index+R_scan_index)/2)];

//                 lastSTATUS=(L_scan_index==7|L_scan_index==0)?2:1;
//                 *index=lastINDEX;
//                 return lastSTATUS;
//             }
// }