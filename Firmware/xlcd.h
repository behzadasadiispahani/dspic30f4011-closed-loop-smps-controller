


#if defined(__dsPIC30F__)
#include <p30Fxxxx.h>
#elif defined(__dsPIC33F__)
#include <p33Fxxxx.h>
#elif defined(__dsPIC33E__)
#include <p33Exxxx.h>
#elif defined(__PIC24H__)
#include <p24Hxxxx.h>
#elif defined(__PIC24E__)
#include <p24Exxxx.h>
#endif

#ifndef __XLCD_H
#define __XLCD_H

//#ifdef __dsPIC30F4011__

#include "def.h"



/* Interfa  ce type 8-bit or 4-bit
 * For 4-bit operation uncomment the #define BIT8
 */
// #define BIT8

/* When in 4-bit interface define if the data is in the upper
 * or lower nibble.  For lower nibble, uncomment the #define UPPER
 */
// #define UPPER

/* DATA_PORT defines the port to which the LCD data lines are connected */


#define RW_PIN              LATFbits.LATF1
#define RS_PIN              LATFbits.LATF0
#define E_PIN               LATFbits.LATF4
//
#define TRIS_RW             TRISFbits.TRISF1
#define TRIS_RS             TRISFbits.TRISF0
#define TRIS_E              TRISFbits.TRISF4
//
#define DATA_PIN_4          LATFbits.LATF5
#define DATA_PIN_5          LATFbits.LATF2
#define DATA_PIN_6          LATFbits.LATF3
#define DATA_PIN_7          LATFbits.LATF6

#define READ_PIN_4          LATFbits.LATF5
#define READ_PIN_5          LATFbits.LATF2
#define READ_PIN_6          LATFbits.LATF3
#define READ_PIN_7          LATFbits.LATF6

#define TRIS_DATA_PIN_4     TRISFbits.TRISF5
#define TRIS_DATA_PIN_5     TRISFbits.TRISF2
#define TRIS_DATA_PIN_6     TRISFbits.TRISF3
#define TRIS_DATA_PIN_7     TRISFbits.TRISF6




/* CTRL_PORT defines the port where the control lines are connected.
 * These are just samples, change to match your application.
 */

//#define RW_PIN              PORTFbits.RF6
//#define RS_PIN              PORTFbits.RF5
//#define E_PIN               PORTFbits.RF4
////
//#define TRIS_RW             TRISFbits.TRISF6
//#define TRIS_RS             TRISFbits.TRISF5
//#define TRIS_E              TRISFbits.TRISF4
////
//#define DATA_PIN_4          PORTFbits.RF0
//#define DATA_PIN_5          PORTFbits.RF1
//#define DATA_PIN_6          PORTFbits.RF2
//#define DATA_PIN_7          PORTFbits.RF3
//
//#define READ_PIN_4          PORTFbits.RF0
//#define READ_PIN_5          PORTFbits.RF1
//#define READ_PIN_6          PORTFbits.RF2
//#define READ_PIN_7          PORTFbits.RF3
//
//#define TRIS_DATA_PIN_4     TRISFbits.TRISF0
//#define TRIS_DATA_PIN_5     TRISFbits.TRISF1
//#define TRIS_DATA_PIN_6     TRISFbits.TRISF2
//#define TRIS_DATA_PIN_7     TRISFbits.TRISF3


#ifdef EIGHT_BIT_INTERFACE

#define DATA_PIN_3           LATDbits.LATD3
#define DATA_PIN_2           LATDbits.LATD2
#define DATA_PIN_1           LATDbits.LATD1
#define DATA_PIN_0           LATDbits.LATD0

#define READ_PIN_3		PORTDbits.RD3
#define READ_PIN_2		PORTDbits.RD2
#define READ_PIN_1		PORTDbits.RD1
#define READ_PIN_0		PORTDbits.RD0


#define TRIS_DATA_PIN_3       TRISDbits.TRISD3
#define TRIS_DATA_PIN_2       TRISDbits.TRISD2
#define TRIS_DATA_PIN_1       TRISDbits.TRISD1
#define TRIS_DATA_PIN_0       TRISDbits.TRISD0

#endif /* #ifdef EIGHT_BIT_INTERFACE */




/* Display ON/OFF Control defines */
#define DON         0x0f  /* Display on      */
#define DOFF        0x0b  /* Display off     */
#define CURSOR_ON   0x0f  /* Cursor on       */
#define CURSOR_OFF  0x0d  /* Cursor off      */
#define BLINK_ON    0x0f  /* Cursor Blink    */
#define BLINK_OFF   0x0e  /* Cursor No Blink */

/* Cursor or Display Shift defines */
#define SHIFT_CUR_LEFT    0x13  /* Cursor shifts to the left   */
#define SHIFT_CUR_RIGHT   0x17  /* Cursor shifts to the right  */
#define SHIFT_DISP_LEFT   0x1b  /* Display shifts to the left  */
#define SHIFT_DISP_RIGHT  0x1f  /* Display shifts to the right */

/* Function Set defines */
#define FOUR_BIT   0x2f  /* 4-bit Interface               */
#define EIGHT_BIT  0x3f  /* 8-bit Interface               */

/* defines for no of lines */
#define SINGLE_LINE           0x37  /* Single line display  */
#define TWO_LINE              0x3F  /* Two line display  */

/* defines for segment data transfer direction */
#define SEG1_50_SEG51_100     0x39  /* SEG1->SEG50 ,SEG51->SEG100 */
#define SEG1_50_SEG100_51     0x3d  /* SEG1->SEG50 ,SEG100->SEG51 */
#define SEG100_51_SEG50_1     0x3b  /* SEG100->SEG51,SEG50->SEG1 */
#define SEG100_51_SEG1_50     0x3f  /* SEG100->SEG51,SEG1->SEG50 */

/* Some Command Type defines							*/
#define CLEAR_XLCD		0x01		/* Clears the LCD		*/
#define RETURN_CURSOR_HOME	0x02		/* Returns the cursor to the HOME position	*/


/* Entry Mode Options	*/
#define INCR_MODE		0x07		/* Increment mode		*/
#define DECR_MODE		0x05		/* Decrement Mode	*/
#define ENTIRE_SHIFT_OFF	0x06		/* Shift Entire Display 	*/
#define ENTIRE_SHIFT_ON	0x07		/* Dont Shift Entire Display	*/


/* defines for COM data transfer direction */

#define COM1_COM16            0x3e  /* Data transfer direction is COM1 to COM16 */

#define COM16_COM1            0x3f  /* Data transfer direction is COM16 to COM1 */


/* OpenXLCD
 * Configures I/O pins for external LCD
 */
void OpenXLCD(u8) __attribute__((section(".libperi")));

/* SetCGRamAddr
 * Sets the character generator address
 */
void SetCGRamAddr(u8) __attribute__((section(".libperi")));

/* SetDDRamAddr
 * Sets the display data address
 */
void SetDDRamAddr(u8) __attribute__((section(".libperi")));

/* BusyXLCD
 * Returns the busy status of the LCD
 */
u8 BusyXLCD(void) __attribute__((section(".libperi")));

/* ReadAddrXLCD
 * Reads the current address
 */
u8 ReadAddrXLCD(void) __attribute__((section(".libperi")));

/* ReadDataXLCD
 * Reads a byte of data
 */
u8 ReadDataXLCD(void) __attribute__((section(".libperi")));

/* WriteCmdXLCD
 * Writes a command to the LCD
 */
void WriteCmdXLCD(u8) __attribute__((section(".libperi")));

/* WriteDataXLCD
 * Writes a data byte to the LCD
 */
void WriteDataXLCD(u8) __attribute__((section(".libperi")));

/* putsXLCD
 * Writes a string of characters to the LCD
 */
void PutsXLCD(u8 *) __attribute__((section(".libperi")));

#define putrsXLCD   putsXLCD
#define getcXLCD    ReadDataXLCD
#define putcXLCD    WriteDataXLCD


/* definition of typical duration of loop containg clear watchdog */
/* given in TCYs */
#define TCY_CNT_PER_LOOP 4

/* prototypes of delay routines used in XLCD functions */
/*
    1. DelayRSSetupTime - Delay btw RS/RW signal to E signal
    2. DelayEPulseWidthLow - min E pulse low width
    3. DelayEPulseWidthLow - min E pulse high width
    4. DelayDBOutput - Data Output delay from E signal rise
    5. DelayPORXLCD - Delay for atleast 15msec - Power On Reset
 */
void DelayRSSetupTime() __attribute__((section(".libperi")));
void DelayEPulseWidthLow() __attribute__((section(".libperi")));
void DelayEPulseWidthHigh() __attribute__((section(".libperi")));
void DelayDBOutput() __attribute__((section(".libperi")));
void DelayPORXLCD() __attribute__((section(".libperi")));

/* general purpose delay functions */
/* kept for backwards compatibility & test purposes*/
void DelayXLCD() __attribute__((section(".libperi")));
void DelayEPulseWidth() __attribute__((section(".libperi")));
void Delay600nsXLCD() __attribute__((section(".libperi")));
void Delay200usXLCD(void);
#endif

//#endif