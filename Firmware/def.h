/************************************************************
 *
 *				def.h
 *
 *************************************************************/

#ifndef _def_H
#define _def_H

/****************************
                Defenition
 *****************************/
#define     PLLx        16
#define     Fosc        4000000 * PLLx   /*4MHz * PLL8 Fosc*/
#define     FCY         Fosc/4          /*8MHz Fcpu*/
#define     PC_debug



/****************************
                Include
 *****************************/

#include <xc.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <uart.h>
#include <spi.h>
#include <libpic30.h>
#include <delay.h>
#include <time.h>


/****************************
                Data types
 *****************************/
typedef unsigned char u8;
typedef unsigned int u16;


typedef signed char s8;
typedef signed int s16;
typedef float f16;
typedef double d32;


/****************************
                type defs
 *****************************/



/****************************
                Public var
 *****************************/


/****************************
        fuctions decleration
 *****************************/



#endif		//end if def