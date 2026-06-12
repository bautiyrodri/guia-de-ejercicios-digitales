#ifndef m_pap_h
#define m_pap_h
#include <stdint.h> //para mas tipos de variables
#include "stm32f103xb.h"
#include "ctype.h"
#include "stdbool.h"

void mPaP_Init(int IN0, int IN1, int IN2, int IN3);
void mPap_Steps(int IN0, int IN1, int IN2, int IN3, char mov);

#endif
