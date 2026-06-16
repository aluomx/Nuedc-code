#include "utility.h"



float AP1=0.20f;
float AI1=0;
float AD1=-0.0002;

float AP2=0.17f;
float AI2=0;
float AD2=-0.0003;

float pidArray[5][2][3]={
	{{0.2,0,-0.0002},{0.17,0,-0.0003}},
    {{0.1,0,-0.0001},{0.21,0,-0.0004}},
//    {{0,0,0},{0,0,0}},
    {{0.35,0,-0.00035},{0.17,0,-0.0003}},
    {{0.1,0,-0.0002},{0.21,0,-0.0004}},
    {{0.35,0,-0.00035},{0.17,0,-0.0003}}
};

void setPidBuffIndex(uint8_t ind){
    AP1=pidArray[ind][0][0];
    AI1=pidArray[ind][0][1];
    AD1=pidArray[ind][0][2];

    AP2=pidArray[ind][1][0];
    AI2=pidArray[ind][1][1];
    AD2=pidArray[ind][1][2];
}


uint8_t runEnable=0;

uint16_t Target_posi[2]={0,0};
uint16_t Current_posi[2]={0,0};
uint16_t Center_posi[2]={0,0};
uint32_t x_tttest;

uint16_t Graph_posi[160][2];


bool circle_mode=false;
bool switch_val=false;
bool scanned=false;


uint16_t offset[4]={5,5,5,5};