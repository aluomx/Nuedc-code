#ifndef __USER_CALC_H_
#define __USER_CALC_H_

#include "ti_msp_dl_config.h"
#include "hardware/openMV/openMV.h"
#include "system/utility.h"
//可以修改！！！！！！！！！！！！！
#define STABLE_WINDOW_SIZE 5
#define ERROR_DERIVATIVE_THRESHOLD 0.002f
#define POSITION_TOLERANCE 4.0f

typedef struct{
	float P;
	float I;
	float D;
	
	float LastError;
	float PrevError;
	float IntegralError;
	
	float target;
	float current;
	bool circleCalc;

	float errorHistory[STABLE_WINDOW_SIZE];
	uint8_t historyIndex;
}PIDgroup;

void PIDgroup_Init(void);
void pidCalc(PIDgroup*,float,float*);
void PIDgroupInit(void);
void CirCal(float *Ang);
bool isStable(PIDgroup* G);
bool Stab_Reach(PIDgroup* G);
extern PIDgroup PID_CTR1;
extern PIDgroup PID_CTR2;

#endif
