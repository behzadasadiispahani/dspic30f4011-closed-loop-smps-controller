/* 
 * File:   JHD162A.h
 * Author: BehzadAsadiIsfahani
 *
 * Created on August 3, 2014, 12:01 PM
 */

#ifndef JHD162A_H
#define	JHD162A_H

#ifdef	__cplusplus
extern "C" {
#endif

#define lcdbus PORTF
#define rw PORTFbits.RF6
#define dc PORTFbits.RF5
#define cs PORTFbits.RF4
#include "def.h"


    u8 lcd_checkbusy();
    void lcd_wrcmd(u8 lcdcmd);
    void lcd_moveto(u8 position);
    void lcd_wrdata(u8 lcddata);
    void lcd_string(u8 *strpoint);
    void lcd_init();
    void lcd_cls() ;


#ifdef	__cplusplus
}
#endif

#endif	/* JHD162A_H */

