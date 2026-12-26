
#include "lcd2.h"

void MSDelay(u16 itime) {
    unsigned int i, j;
    for (i = 0; i < itime; i++)
        for (j = 0; j < 135; j++);
}

void lcdcmd(u8 value) {
    en = 0;
    ldata = value; //maybe errpr because of 4bit in F
    rs = 0;
    rw = 0;
    en = 1;
    MSDelay(100);
    en = 0;
}

void lcddata(u8 value) {
    en = 0;
    ldata = value;
    rs = 1;
    rw = 0;
    en = 1;
    MSDelay(100);
    en = 0;
}
