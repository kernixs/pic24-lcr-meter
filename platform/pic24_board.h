#ifndef LCR_PIC24_BOARD_H
#define LCR_PIC24_BOARD_H

#include <xc.h>

#pragma config FNOSC = FRCPLL
#pragma config POSCMOD = NONE
#pragma config OSCIOFNC = ON
#pragma config FCKSM = CSDCMD
#pragma config IESO = OFF
#pragma config IOL1WAY = OFF
#pragma config FWDTEN = OFF
#pragma config ICS = PGx1
#pragma config JTAGEN = OFF
#pragma config GWRP = OFF
#pragma config GCP = OFF

#define LCR_FCY_HZ 16000000UL

static inline void lcr_board_init(void)
{
    RCONbits.SWDTEN = 0;
    AD1CON1 = 0;
    CMCON = 0;
    ODCA = 0;
    ODCB = 0;
    AD1PCFG = 0xF9CC; /* Six measurement inputs analog; LCD and ICSP digital. */
    LATB = 0x0040; /* LCD CS high; reset, backlight and DC low. */
    TRISB = 0xCF9F; /* RB7 stays an input until the PLL is ready. */
    CLKDIV = 0;
    while (!OSCCONbits.LOCK || OSCCONbits.COSC != 1) {
        /* FRCPLL must be selected and locked before enabling excitation. */
    }
}

#endif
