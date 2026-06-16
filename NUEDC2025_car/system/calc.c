#include "system/calc.h"

PIDgroup anglePID;
PIDgroup trackPID;

void PIDgroup_Init(){

	//角度PID
	anglePID.circleCalc=0;
	
	anglePID.P=ANGLE_P;
	anglePID.I=ANGLE_I;
	anglePID.D=ANGLE_D;

	anglePID.IntegralError=0;
	anglePID.LastError=0;
	anglePID.PrevError=0;
	anglePID.current=0;
	anglePID.target=100;
    anglePID.circleCalc=true;

    //巡线PID
	trackPID.circleCalc=0;
	
	trackPID.P=GREY_P;
	trackPID.I=GREY_I;
	trackPID.D=GREY_D;

	trackPID.IntegralError=0;
	trackPID.LastError=0;
	trackPID.PrevError=0;
	trackPID.current=0;
	trackPID.target=5;
    trackPID.circleCalc=false;
}

void resetPID(PIDgroup* G){
	G->IntegralError=0;
	G->LastError=0;
	G->PrevError=0;
	G->current=0;
}

void pidCalc(PIDgroup* G,float input,float* output)  //pid计算函数
{
    G->current=input;
  float SetPoint,NextPoint;                                        //当前误差
	SetPoint=G->current;
	NextPoint=G->target;
	float LastError=G->LastError;
	float PrevError=G->PrevError;
	float IntegralError=G->IntegralError;
	
    float iError=NextPoint-SetPoint;   	//增量计算
	if(G->circleCalc)CirCal(&iError);
	*output=G->P*iError+G->I*IntegralError+G->D*(iError-LastError);
	
    G->PrevError=LastError;                                      //存储误差，用于下次计算
    G->LastError=iError;
    G->IntegralError+=iError;

}
void CirCal(float *Ang)  //角度pid超过180度规避
{
	if(*Ang>180)*Ang-=360;
	if(*Ang<-180)*Ang+=360;
}