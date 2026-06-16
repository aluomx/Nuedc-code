#ifndef __USER_CALC_H_
#define __USER_CALC_H_

#include "ti_msp_dl_config.h"
#include "userSetup.h"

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
}PIDgroup;

void PIDgroup_Init(void);
void pidCalc(PIDgroup*,float,float*);
void PIDgroupInit(void);
void CirCal(float *Ang);

extern PIDgroup anglePID;
extern PIDgroup trackPID;

#endif