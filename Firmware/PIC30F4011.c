/********************************************************************
 *
 *				PIC30F4011.c
 *
 ********************************************************************/

#include "PIC30F4011.h"

#define __LCD_USED
//#define Debug



//volatile u8 newSamplesAvailable = 0; //ADC SAMPLE


//volatile u8 T4T5_32BitInterrupt = 0; //Used to sense Temperature


u8 buf[18]; //used to LCD out

f16 dutyCycle = 0.02; //0.02; //0.025=3~6V

//TODO: Change dutyCycle voltage step to 0.001 for 10Khz
//TODO: Change dutyCycle voltage step to 0.002 for 20Khz
const f16 stepVolt = 0.001;
const f16 stepAmp = 0.005;

f16 Voltage = 0, Ampere = 0;
f16 desireVolt = 12;//48;
f16 desireAmp = 6;//15;

s16 main(void) {

    if (PIC30F4011MainInit()) PIC30F4011Led_blank();
    //    while (1) {
    //
    //        PIC30F4011Led_blank();
    //        ;
    //
    //    }
#ifdef __LCD_USED
    //    WriteCmdXLCD(CLEAR_XLCD);
    //    WriteCmdXLCD(RETURN_CURSOR_HOME);
    PutsXLCD("201408 Designed");
    /* Set DDRam address to 0x40 to display data in the second line */
    SetDDRamAddr(0x40);
    PutsXLCD("Behzad Isfahani...");
    __delay_ms(1500);
    WriteCmdXLCD(CLEAR_XLCD);
    WriteCmdXLCD(RETURN_CURSOR_HOME);
    PutsXLCD("DEMO VERSION");
    SetDDRamAddr(0x40);
    PutsXLCD("T:+98935xxxxxxx");
    __delay_ms(1500);
    if (PIC30F4011EnableLowChangeSpeed()) return 4; //to display measurements

    //    WriteCmdXLCD(CLEAR_XLCD);

    //TODO:     Wait to Input Keys
#ifdef full
    while (1) {
        //TODO:     Init desired voltage
        WriteCmdXLCD(CLEAR_XLCD);
        WriteCmdXLCD(RETURN_CURSOR_HOME);
        PutsXLCD("Desire Voltage?");
        SetDDRamAddr(0x40);
        memset(buf, 0, 18);
        sprintf(buf, "Default : %5.2f  V", desireVolt);
        PutsXLCD((u8*) buf); //show entered voltage get confirm
        __delay_ms(10000);
        //wait to press OK for 10Sec or start by default 5V
    }
    while (1) {
        //TODO:     Init desired Ampere
        WriteCmdXLCD(CLEAR_XLCD);
        WriteCmdXLCD(RETURN_CURSOR_HOME);
        PutsXLCD("OverCurrent on ");
        SetDDRamAddr(0x40);
        memset(buf, 0, 18);
        sprintf(buf, "Default : %5.2f  A", desireAmp);
        PutsXLCD((u8*) buf); //show entered Ampere get confirm
        __delay_ms(10000);
        //wait to press OK for 10Sec or start by default 1A
    }
#endif
#endif


    PIC30F4011PWMStart();

    while (1) {
        //  TODO: if (voltage > 48 ) discharge circuit will Active.
        //  TODO :        Turn on RED LED, warning
        //  TODO :        Turn on Green LED, it's OK

        PIC30F4011GetData(&Voltage, &Ampere);

        if (Ampere < 0) Ampere *= -1;
        while (Ampere - desireAmp > 0.05) {
            PIC30F4011PWMSpeedConfigure(DEC_DUTY, stepAmp);
            __delay_us(100);
            PIC30F4011GetData(&Voltage, &Ampere);
        }

        if (Voltage - desireVolt < -0.01) {
            PIC30F4011PWMSpeedConfigure(INC_DUTY, stepVolt);
            __delay_ms(10); //wait to provid true data
        } else
            if (Voltage - desireVolt > 0.01) {
            PIC30F4011PWMSpeedConfigure(DEC_DUTY, stepVolt);
            __delay_ms(10); //wait to provid true data
        }

    }
    //call stop and finish function
    while (1) {

        PIC30F4011Led_blank();
    }
}

s8 PIC30F4011MainInit(void) {
    //OSCCON = 0x3303;
    TRISD = 0x0003;

    INTCON1 &= 0x8000; /*disable nesting interrupt*/
    INTCON2 = 0x0000;
    //    {/*Init*/
    //        IPC0 |= 0x0007; /*Set INT0IP<2:0> as High periority*/
    //        IFS0 &= 0xFFFE; /*Reset INT0IF*/
    //        IEC0 |= 0x0001; /*Set INT0IE*/
    //    }
    //    {/*Init*/
    //        IPC4 |= 0x0006; /*Set INT1IP<2:0> as High periority */
    //        IFS1 &= 0xFFFE; /*Reset INT1IF*/
    //        IEC1 |= 0x0001; /*Set INT1IE*/
    //    }
    //    {/*Init*/
    //        IPC5 |= 0x6000; /*Set INT2IP<14:11> as High periority*/
    //        IFS1 &= 0xFF7F; /*Reset INT2IF*/
    //        IEC1 |= 0x0080; /*Set INT2IE*/
    //    }
#ifdef __LCD_USED
    OpenXLCD(FOUR_BIT & TWO_LINE & SEG1_50_SEG51_100 & COM1_COM16);
    /* Turn on the display */
    WriteCmdXLCD(DON & CURSOR_OFF & BLINK_OFF);
    /* Wait till LCD controller is busy */
#else
#ifdef Debug
    if (PIC30F4011UARTInit()) return 1;
#endif
#endif

    if (PIC30F4011PWMInit()) return 3;
    if (PIC30F4011ADCInit()) return 5;
    return 0; //success
}

s8 PIC30F4011Led_blank(void) {

    LATDbits.LATD2 = 1;
    //__delay32(1000000);//1sec
    __delay_ms(1000);
    LATDbits.LATD2 = 0;
    __delay_ms(1000);
    return 0; //success
}

s8 PIC30F4011UARTInit(void) {

    u16 baudrate = 103; //(u16) (FCY / 1600000) - 1; //9=(16Mhz/(16*100K))-1 // 200000) - 1; /* 39=(8Mhz/(16*12500))-1   Baud_Rate = Fcy /(16*(baudrate+1))     */
    u16 conf1 = UART_EN & UART_IDLE_CON & UART_RX_TX & UART_EN_WAKE & UART_DIS_LOOPBACK &
            UART_DIS_ABAUD & UART_NO_PAR_8BIT & UART_1STOPBIT;

    u16 conf2 = UART_TX_PIN_NORMAL & UART_TX_ENABLE &
            UART_INT_RX_3_4_FUL & UART_ADR_DETECT_DIS & UART_RX_OVERRUN_CLEAR;

    ConfigIntUART2(UART_TX_INT_DIS & UART_RX_INT_EN);
    OpenUART2(conf1, conf2, baudrate);
#ifdef Debug
    putsUART2((u16*) "\t\tUART2 Init...ed\n");
#endif
    return 0; //success
}

s8 PIC30F4011PWMSpeedConfigure(u16 conf, f16 step) {
    if (conf == DEC_DUTY) {
        dutyCycle -= step;
    }
    if (conf == INC_DUTY) {
        dutyCycle += step;
    }

    if (dutyCycle > 0.85) dutyCycle = 0.85;
    if (dutyCycle < 0.001) dutyCycle = 0.001;

    PDC1 = (PTPER + 1) * dutyCycle;

#ifdef Debug
    putsUART2((u16*) "\t\tSpeed changed\n");
#endif
}

s8 PIC30F4011PWMInit() {
    LATE = 0x0000;
    TRISE = 0x0100;
    LATB = 0x0000;
    TRISB = 0xFFFF; //as input

    /************************************************
          Fosc = 4Mhz,PLLx16
          Fcpu = 16MHz,        Tcpu = 62.5ns
          Fcy  = 16MHz,        Tcy  = 62.5ns
          Fpwm = 10KHz,        Tpwm = 99.2us

          Tpwm = Tcy*(PTPER+1)*(PTMR Prescale)
     ************************************************/

    PTCON = 0x0000; //prescale 1:1 , 0=free mode,2=up/down mode, Postscale 1:1, off
    //TODO:     Reduse frequency to 5KHz or less than 2KHz
    //    PTPER = 0x063F; //10KHz //Period value <14:0> ,Lenght of The period of a pulse
    PTPER = 0x031F; //20KHz //Period value <14:0> ,Lenght of The period of a pulse
    PTMR = 0x0005; //PWM counts PTMR to PTPER
    PDC1 = (PTPER + 1) * dutyCycle; //min=0.025,max=0.06
    PDC2 = (PTPER + 1) * 0.9;
    PDC3 = (PTPER + 1) * 0.9;

    PWMCON1 = 0x0077; // 0x0011 is Complementary mode,just PWM1H,PWM1L used
    /***********************************************************************************
        PWMCON2:
        1-Updates to the active PDC registers are immediate
        1-Output overrides via the OVDCON register are synchronized to the PWM time base
        0-Updates from duty cycle and period buffer registers are enabled
        PostScaler 1:1  0x0006, 1:8  0x0706, 1:16 0x0F06
     ***********************************************************************************/
    PWMCON2 = 0x0006;
    /**********************************
          Tdead time = DTCON1 * Tcy
     **********************************/
    DTCON1 = 0x000F; //0x00A8--0x0008

    //    FLTACON=0x000F;
    //     FBORPOR &= 0x0000FF;
    //     FLTAIF=0;
    return 0; // success
}

s8 PIC30F4011PWMStart(void) {
    PTCON |= 0x8000; // Enable PWM time base
    return 0; //success
}

s8 PIC30F4011PWMStop(void) {
    PTCON &= 0x7FFF; // disable PWM time base
    return 0; //success
}

s8 PIC30F4011ADCInit(void) {
    TRISB = 0x01FF;
    ADCSSL = 0x0000;
    /* ADPCFG -> AN0,AN1,AN2,AN3,AN4,AN5,AN6,AN7,AN8  as Analog input.*/
    ADPCFG = 0x0000;
    /* ADCON1 Options
     * Continue in IDLE mode ,Integer Data Format ,auto ends sampling
     * Simultaneous Sampling all chanels , sample enable */
    ADCON1 = 0x00E8;

    /* ADCON2
     * External Vref +,-
     * 4Chanels
     * Interrupt at completion each sample */
    ADCON2 = 0x6300;
    /* ADCON3
     * Autosample time 1TAD, Clock drived from system,
     * conversion clock 4Tcy -> Tcy/2 *(4+1)=158ns, need external ref for 600Ksps Vdd=3-5 */
    ADCON3 = 0x1F3F;
    /* ADCHS
     * Mux A just use, CH0,CH1,CH2,CH3 -> negative Input Vref- pin,
     * CH0->AN8,  CH1->AN3,  CH2->AN4,CH3->AN5 Positive Inputs */
    ADCHS = 0x0028;
    { //not useful
        ADCON1 |= 0x8000;
        __delay_ms(20);
        ADCON1 |= 0x0002;
        while (!(ADCON1 & 0x0001));
        ADCON1 &= 0x7FFF;
    }
#ifdef Debug
    putsUART2((u16*) "\t\tADC Init...ed\n");
#endif
    return 0;
}

u8 PIC30F4011GetData(f16* X, f16 * Y) {
    //    f16 X1out = 0, Y1out = 0;
    //    f16 X2out = 0, Y2out = 0;

    //TODO:     Edit Interrupt
    //TODO:     EDIT chanels, Just need two chanel to sampling
    ADCON1 |= 0x8000;
    __delay_us(1);
    ADCON1 |= 0x0002;
    while (!(ADCON1 & 0x0001));
    ADCON1 &= 0x7FFF;
    //conversion is done
    //CH0->AN8,  CH1->AN3,  CH2->AN4,CH3->AN5 Positive Inputs
    *X = (ADCBUF0 * 0.00489 / 0.0656); //CH0   X=ADC*0.00489/0.0656---->Vout=Vin* (3.3/(47+3.3))=60V
    *Y = (ADCBUF1 * 0.00489);
    if (*Y < 0) *Y = (*Y) * -1;
    //    *Y = (*Y - 2.5) / 0.1; //CH1     Sensitivity of ACS712-20Amps = 100mV/A
    *Y = ((*Y) - 2.5) / 0.066; //CH1     Sensitivity of ACS712-30Amps = 066mV/A
    //    X2out = (ADCBUF2 * 0.00489); //CH2
    //    Y2out = (ADCBUF3 * 0.00489); //CH3

#ifdef Debug
    putsUART2((u16*) "\n\r\tGet Data...");
    u8 buf[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    //    sprintf(buf, "\tXout:%5.2f\tYout:%5.2f\tX:%5.2f\tY:%5.2f", X1out, Y1out, *X, *Y);
    sprintf(buf, "\tVX:%6.3f \tVY:%6.3f", *X, *Y);
    putsUART2((u16*) buf);
#endif

    return 0; //success
}

s8 PIC30F4011DisableLowChangeSpeed() {
    //Disable T4
    T4CON = 0x0000;
    //Disable T5 INT
    IEC1 &= 0xFFBF; //              T5IE
    //    IEC1 &= 0xFFDF; //              T4IE
    //Clear T4,T5 INT Flag
    IFS1 &= 0xFFBF; //              T5IF
    //    IFS1 &= 0xFFDF; //              T4IF
    return 0;
}

s8 PIC30F4011EnableLowChangeSpeed() {
    //INIT FOR 80000000*63nsec=5.04sec
    //INIT FOR 40000000*63nsec=2.50sec      0X02625A00
    //INIT FOR 20000000*63nsec=1.25sec      0X01312D00
    //INIT FOR 10000000*63nsec=0.625sec     0X00989680
    //INIT FOR 8000000 *63nsec=0.500sec     0X007A1200

    T4CON = 0x2008; //              32BIT TIMER,Prescaler 1:1
    PR5 = 0X007A;
    PR4 = 0X1200;

    //WRITTING...
    TMR5HLD = 0x00; // HIGH;
    TMR4 = 0x00; //LOW;

    //READING...
    //    LOW = TMR4;
    //    HIGH = TMR5HLD;

    //INTERRUPT...
    IEC1 |= 0x0060; //              T5IE
    IPC5 |= 0x0700; //             T5IP
    IFS1 &= 0xFFBF; //              T5IF


    //enableing...
    T4CON |= 0x8000;

    return 0; //success
}

void __attribute__((interrupt, no_auto_psv)) _T5Interrupt(void) { //MC left says to MM
    //    T4T5_32BitInterrupt = 1;

#ifdef __LCD_USED
    WriteCmdXLCD(CLEAR_XLCD);
    WriteCmdXLCD(RETURN_CURSOR_HOME);
    memset(buf, 0, 18);
    sprintf(buf, "%5.2fV %5.2fA", Voltage, Ampere);
    PutsXLCD((u8*) buf);
    //            __delay_us(100);
#endif

    //    T4T5_32BitInterrupt = 0;
    IFS1 &= 0xFFBF; //              T5IF
    //    IFS1 &= 0xFFDF; //              T4IF
}

void __attribute__((interrupt, no_auto_psv)) _ADCInterrupt(void) {

    //    newSamplesAvailable = 1;
    IFS0 &= 0xF7FF;
}

void __attribute__((interrupt, no_auto_psv)) _INT0Interrupt(void) {

    LATDbits.LATD2 = 0;
    //    __delay_ms(1000);
    //    IFS0 &= 0xFFFE; /*Reset INT0IF*/
    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _INT1Interrupt(void) {
    IFS1 &= 0xFFFE; /*Reset INT1IF*/
    //    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _INT2Interrupt(void) {

    LATDbits.LATD2 = 0;
    //    __delay_ms(1000);
    //    IFS1 &= 0xFF7F; /*Reset INT2IF*/
    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _OscillatorFail(void) {
    LATDbits.LATD2 = 0;

    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _AddressError(void) {
    LATDbits.LATD2 = 0;

    while (1);
}

void __attribute__((interrupt, no_auto_psv))_StackError(void) {
    LATDbits.LATD2 = 0;

    while (1);
}

void __attribute__((interrupt, no_auto_psv))_MathError(void) {
    LATDbits.LATD2 = 0;
    while (1);
}

