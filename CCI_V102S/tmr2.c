/*
|=================================================================
|  TMR2.C  -  Timer 2 setup routines
|
|=================================================================
*/

#include <kernel.h>
#include <network.h>

#include "pdu.h"

/*
|-----------------------------------------------------------------------
|   TMR2_INIT()  -  Initialize Timer 2 for 10msec periodic Interrupt
|
|   This routine is called once at system startup to setup Timer 2
|   to provide a 10msec periodic interrupt.   A seperate service
|   routine:  _tmr2_isr  (in itmr2_isr.asm) handles the interrupt.
|
|-----------------------------------------------------------------------
*/
extern void tmr2_isr( void );

void tmr2_init(void)
{
    
    tclk = 0;   /* global tick timer */

    KE_DisableMI();
    /*
    |  Setup Interrupt Vector to ASM service routine
    */
    set_evec(IV_TMR2, tmr2_isr );   // Install the assembly ISR

    /*
    |   Reload = SysClk * Period / ClkDivisor
    |          = 50E6 * 10E-3  /  16
    |          = 31250
    */
    TMR2_RR_L = LOWBYTE(31250);
    TMR2_RR_H = HIGHBYTE(31250);
    /*
    |   Setup Control Register:
    |      TCR_BRK_STP  0x80 -Stop Timer on Breadpoint
    |      CLKSELSYS    0x00 -Use system clock source (50mhz)
    |      TMRCLKDIV16  0x08 -Divide by 16
    |      TCR_CONT_EN  0x04 -Continuous mode
    |      TCR_PRT_EN   0x01 -Programmable Reload Timer Enabled (RUN)
    */
    TMR2_CTL = TCR_BRK_STP | CLKSELSYS | TMRCLKDIV16 | TCR_CONT_EN | TCR_PRT_EN;

    /* Enable End Of Count interrupt */
    TMR2_IER  = TIER_IRQ_EOC_EN;

    KE_EnableMI();
}

/* end tmr2.c */