#ifndef _VOFA_H_
#define _VOFA_H_
#include "main.h"
#include "usart.h"
typedef struct {
    float ch1;
    float ch2;
    float ch3;
    uint32_t tail;   // 结束符：0x7F800000
} VofaData_obj;


extern VofaData_obj VofaData;

void DEBUG_VofaInitDMA(void);
void DEBUG_VofaSendData(float ch1,float ch2,float ch3);


#endif