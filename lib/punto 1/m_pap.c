#include "m_pap.h"

void mPaP_Init(int IN0, int IN1, int IN2, int IN3){
       RCC->APB2ENR|=RCC_APB2ENR_IOPCEN;//habilita el puerto c
       int pines[4]={IN0,IN1,IN2, IN3};//declarion de pines
  for(int i=0; i<4;i++){
        if(pines[i]<8){
            GPIOA->CRL&=~(0XF<<(pines[i]*4));
            GPIOA->CRL|=(0x1<<(pines[i]*4));
        }
        else{
            GPIOA->CRH&=~(0xF<<((pines[i]%8)*4));
            GPIOA->CRH|=(0x1<<((pines[i]%8)*4));
        }
    }

}
    
void mPap_Steps (int IN0, int IN1, int IN2, int IN3,char mov, char pasos,int grados){

        int pines[4]={IN0,IN1,IN2, IN3};
        int mov;
        int pasos=grados/0.9;
        int estpasos1[8][4]={
            {1,0,0,0},
            {1,1,0,0},
            {0,1,0,0},
            {0,1,1,0},
            {0,0,1,0},
            {0,0,1,1},
            {0,0,0,1},
            {1,0,0,1}
        
        };
        int estpasos2[8][4]={
            {1,0,0,1},
            {0,0,0,1},
            {0,0,1,1},
            {0,0,1,0},
            {0,1,1,0},
            {0,1,0,0},
            {1,1,0,0},
            {1,0,0,0}
        
        };
    switch (mov)
    {
    case 's':
         int i;
        for(i=0; i<pasos;i++){//repetira la cant. de pasos que pongas
            for(int j=0; j<8; j++){//filas
                if(estpasos1[i%4][j]) GPIOA->BSRR|=(1<<pines[i]);
                else GPIOA->BSRR|=(1<<(pines[i]+16));
            }
        }
        break;
    case 'b':
         int i;
        for(i=0; i<pasos;i++){//repetira la cant. de pasos que pongas
            for(int j=0; j<8; j++){//filas
                if(estpasos2[i%4][j]) GPIOA->BSRR|=(1<<pines[i]);
                else GPIOA->BSRR|=(1<<(pines[i]+16));
            }
        }
        break;
    
    default:
        break;    
    }
}
