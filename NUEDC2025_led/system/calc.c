#include "system/calc.h"

PIDgroup PID_CTR1,PID_CTR2;



void PIDgroup_Init(){

	//角度PID
	PID_CTR1.circleCalc=0;
	
	PID_CTR1.P=ANGLE1_P;
	PID_CTR1.I=ANGLE1_I;
	PID_CTR1.D=ANGLE1_D;

	PID_CTR1.IntegralError=0;
	PID_CTR1.LastError=0;
	PID_CTR1.PrevError=0;
	PID_CTR1.current=0;
	PID_CTR1.target=0;
    PID_CTR1.circleCalc=false;

    	//角度PID
	PID_CTR2.circleCalc=0;
	
	PID_CTR2.P=ANGLE2_P;
	PID_CTR2.I=ANGLE2_I;
	PID_CTR2.D=ANGLE2_D;

	PID_CTR2.IntegralError=0;
	PID_CTR2.LastError=0;
	PID_CTR2.PrevError=0;
	PID_CTR2.current=0;
	PID_CTR2.target=0;
    PID_CTR2.circleCalc=false;

	for (int i = 0; i < STABLE_WINDOW_SIZE; ++i) {
        PID_CTR1.errorHistory[i] = 0.0f;
    }
    PID_CTR1.historyIndex = 0;

	for (int i = 0; i < STABLE_WINDOW_SIZE; ++i) {
        PID_CTR2.errorHistory[i] = 0.0f;
    }
    PID_CTR2.historyIndex = 0;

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

	// 保存误差历史
    G->errorHistory[G->historyIndex] = iError;
    G->historyIndex = (G->historyIndex + 1) % STABLE_WINDOW_SIZE;
	
    G->PrevError=LastError;                                      //存储误差，用于下次计算
    G->LastError=iError;
    G->IntegralError+=iError;

}
void CirCal(float *Ang)  //角度pid超过180度规避
{
	if(*Ang>180)*Ang-=360;
	if(*Ang<-180)*Ang+=360;
}

bool isStable(PIDgroup* G)
{
    for (int i = 1; i < STABLE_WINDOW_SIZE; ++i) {
        int idx1 = (G->historyIndex + i) % STABLE_WINDOW_SIZE;
        int idx0 = (G->historyIndex + i - 1) % STABLE_WINDOW_SIZE;

        float delta = fabs(G->errorHistory[idx1] - G->errorHistory[idx0]);
        if (delta > ERROR_DERIVATIVE_THRESHOLD) {
            return false;  // 有一次变化过大就不稳定
        }
    }
    return true;  // 所有差值都很小，说明稳定
}
#include "system/board.h"
bool Stab_Reach(PIDgroup* G)
{
	while(1){
		float error = G->target - G->current;
		lc_printf("err:%f\r\n",(error));
	}
    float error = G->target - G->current;
    if (fabs(error) < POSITION_TOLERANCE && isStable(G)) {
        return true;
    }
    return false;
}