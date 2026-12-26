#include "JHD162A.h"

u8 lcdcounter;
u8 lcdusing1, lcdusing2;
// is LCD busy?

u8 lcd_checkbusy() {
    u8 lcdstate;
    dc = 0; // dc=1 -> data, =0 -> command
    rw = 1; // rw=1 -> read, =0 -> write
    cs = 1; // cs=1 -> selected
    __delay_ms(3);
    lcdstate = lcdbus;
    cs = 0;
    return ((u8) (lcdstate & 0x80));
}

void lcd_wrcmd(u8 lcdcmd) // write a character to LCD
{
    lcdusing1 = 1;
    while (lcd_checkbusy());
    lcdbus = lcdcmd;
    dc = 0; // dc=1 -> data, =0 -> command
    rw = 0; // rw=1 -> read, =0 -> write
    cs = 1; // cs=1 -> selected
    __delay_ms(3);
    cs = 0;
    lcdbus = 0xff;
    lcdusing1 = 0;
}

void lcd_moveto(u8 position) // move cursor to position 0-79
{
    u8 cmd = 0x80;
    lcdcounter = position;
    if (position > 59)
        position += 0x18;
    else {
        if (position > 39) position -= 0x14;
        else {
            if (position > 19) position += 0x2c;
        }
    }
    cmd = cmd | position;
    lcd_wrcmd(cmd);
}

void lcd_wrdata(u8 lcddata) // at surrent cursor write a character
{
    u8 i;
    lcdusing2 = 1;
    while (lcd_checkbusy());
    if (lcdcounter == 20) {
        lcd_moveto(20);
        while (lcd_checkbusy());
    }
    if (lcdcounter == 40) {
        lcd_moveto(40);
        while (lcd_checkbusy());
    }
    if (lcdcounter == 60) {
        lcd_moveto(60);
        while (lcd_checkbusy());
    }
    if (lcdcounter == 80) {
        lcd_moveto(0);
        while (lcd_checkbusy());
        lcdcounter = 0;
    }
    lcdcounter++;
    lcdbus = lcddata;
    dc = 1; // dc=1 -> data, =0 -> command
    rw = 0; // rw=1 -> read, =0 -> write
    cs = 1; // cs=1 -> selected
    __delay_ms(3);
    cs = 0;
    lcdbus = 0xff;
    lcdusing2 = 0;
}

void lcd_string(u8 *strpoint) // at current cursor write a string
{
    u8 i = 0;
    while (strpoint[i] != 0) {
        lcd_wrdata(strpoint[i]);
        i++;
    }
}

void lcd_init() //initialize LCD
{
    lcd_wrcmd(0x38); //8 bit data bus
    lcd_wrcmd(0x0c); //block cursor,non blink
    lcd_wrcmd(0x06); //don't move after display
    lcd_wrcmd(0x01); //Clear display
    lcdcounter = 0;
}

void lcd_cls() // clear LCD
{
    lcd_wrcmd(0x01);
    lcdcounter = 0;
}


