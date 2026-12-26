/* 
 * File:   lcd2.h
 * Author: BehzadAsadiIsfahani
 *
 * Created on August 3, 2014, 1:19 AM
 */

#ifndef LCD2_H
#define	LCD2_H

#ifdef	__cplusplus
extern "C" {
#endif
#include "def.h"

#define ldata PORTF

#define rw PORTFbits.RF6
#define rs PORTFbits.RF5
#define en PORTFbits.RF4

void MSDelay(u16 itime) ;
void lcdcmd(u8 value) ;
void lcddata(u8 value);



#ifdef	__cplusplus
}
#endif

#endif	/* LCD2_H */

