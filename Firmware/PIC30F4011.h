/********************************************************************
 *
 *				PIC30F4011.h
 *
 ********************************************************************/

#ifndef _PIC30F4011_H
#define _PIC30F4011_H


/****************************
                Include
 *****************************/
#include "def.h"
#include "p30F4011.h"
#include "xlcd.h"


_FOSC(CSW_FSCM_OFF & PRI & XT_PLL16);
_FWDT(WDT_OFF & WDTPSB_16 & WDTPSA_512);
_FBORPOR(PBOR_ON & BORV20 & PWRT_64 & RST_PWMPIN & MCLR_EN);
_FGS(CODE_PROT_OFF & GWRP_OFF);
_FICD(ICS_PGD);


#define MC_SPEED_SET                 0xF0
#define INC_DUTY                     0xF1
#define DEC_DUTY                     0xF2




/**
 *     public variable should be define in c files instead of h files.
 *     After that, can redefine it as extern variable in any h files.
       Can't assign any values while redefining it with extern key.
 */
//extern  u8 cw_flag;
//extern  u8 ccw_flag;



s8 PIC30F4011MainInit(void);
s8 PIC30F4011Led_blank(void);
s8 PIC30F4011SPIInit(void);
s8 PIC30F4011UARTInit(void);
s8 PIC30F4011PWMStop(void);
s8 PIC30F4011PWMStart(void);
s8 PIC30F4011PWMInit(void);
s8 PIC30F4011PWMSpeedConfigure(u16 conf, f16 step);
s8 PIC30F4011ADCInit(void);
s8 PIC30F4011DisableLowChangeSpeed();
s8 PIC30F4011EnableLowChangeSpeed();
u8 PIC30F4011GetData(f16* X, f16* Y);


#endif		//end if def