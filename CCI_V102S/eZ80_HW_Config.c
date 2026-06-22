/*
 * Copyright 2003, ZiLOG Inc.
 * All Rights Reserved
 *
 * This is UNPUBLISHED PROPRIETARY SOURCE CODE of ZiLOG Inc., and might
 * contain proprietary, confidential and trade secret information of
 * ZiLOG, our partners and parties from which this code has been licensed.
 *
 * The contents of this file may not be disclosed to third parties, copied or
 * duplicated in any form, in whole or in part, without the prior written
 * permission of ZiLOG Inc.
 */
 /*
 * Copyright 2001, Metro Link, Inc.
 * All Rights Reserved
 *
 * This is UNPUBLISHED PROPRIETARY SOURCE CODE of Metro Link, Inc. and may
 * contain proprietary, confidential and trade secret information of
 * Metro Link, Inc. and/or its partners.
 *
 * The contents of this file may not be disclosed to third parties, copied or
 * duplicated in any form, in whole or in part, without the prior written
 * permission of Metro Link, Inc.
 *
 */

#include <kernel.h>
#include <ether.h>
#include <ZDS_Vars.h>
#include <network.h>

#include "tci.h"

// Modified 5/05/2005 for PDU project running on MINI board


#ifdef _EZ80F91xxxxKIT
    // ALSO:  EVB_F91_MINI
    #include "f91_emac.h"
    void
    ZTP_HW_Init
    (
        void
    )
    {


       // Note: These I/O controls are re-configured in the PDU startup code pwr_svr_init().
       //       therefore they are not critical here.
   
        /*
         * GPIO Map for the HC_HUB board:
         *
         *      Port A
         *          PA0         RSW0 input, Mode 2
         *          PA1         RSW1 input, Mode 2
         *          PA2         RSW2 input, Mode 2
         *          PA3         RSW3 input, Mode 2
         *          PA4         BLINK LED output, Mode 1
         *          PA5         COMM LED output, Mode 1
         *          PA6         ST1 LED output, Mode 1
         *          PA7         ST2 LED output, Mode 1
         */
        PA_DR   = 0xFF;     /* Data Reg: initial output state */
        PA_DDR  = 0x0F;     /* Data Direction Reg: 1=input, 0=output */
        PA_ALT1 = 0x00;     /* Alt1 Reg */
        PA_ALT2 = 0x00;     


        /*      Port B
         *          PB0         PHY Interrupt Input, Mode 2, Input
         *          PB1         MOTEN_SENS_N, Mode 2, Input
         *          PB2         ESTOP_SENS_N, Mode 2, Input
         *          PB3         MOTEN_ARM, Mode 1, Output  (0=inhibit)
         *          PB4         ESTOP_ARM, Mode 1, Output (0=inhibit)
         *          PB5         ROBOT_IN1, Mode 2, Input
         *          PB6         ROBOT_IN2, Mode 2, Input
         *          PB7         Spare, Mode 2, Input
         */
        PB_DR   = 0xE7;     /* All outputs high, except PB3, PB4 */
        PB_DDR  = 0xE7;     /* All inputs except PB4, PB3 */
        PB_ALT1 = 0x00;     
        PB_ALT2 = 0x00;

        /*      Port C
         *          PC0         UART1 TxD, Mode 7, Alternate Function
         *          PC1         UART1 RxD, Mode 7, Alternate Function
         *          PC2         BLIP_TP4, Mode 1, Output
         *          PC3         BLIP_TP3, Mode 1, Output
         *          PC4         Spare, Mode 2, Input
         *          PC5         Spare, Mode 2, Input
         *          PC6         Spare, Mode 2, Input
         *          PC7         Spare, Mode 2, Input
         */
        PC_DR   = 0xFC;     /* only enable RXD1, TXD1 */
        PC_DDR  = 0xF3;     /* PC2, PC3 outputs */
        PC_ALT1 = 0x00;
        PC_ALT2 = 0x03;

        /*      Port D
         *          PD0         Console (Uart 0) TxD, Mode 7, Alternate Function
         *          PD1         Console (Uart 0) RxD, Mode 7, Alternate Function
         *          PD2         BLIP_TP6, Mode 1, Output
         *          PD3         BLIP_TP5, Mode 1, Output
         *          PD4         Spare, Mode 2, Input
         *          PD5         Spare, Mode 2, Input
         *          PD6         Spare, Mode 2, Input
         *          PD7         Spare, Mode 2, Input
         */
        PD_DR   = 0xFC;     /* only enable RXD0, TXD0 */
        PD_DDR  = 0xF3;     /* PD3, PD4 outputs */
        PD_ALT1 = 0x00;
        PD_ALT2 = 0x03;

 

    }

//  These values are now in tci.h
#if 0
    const F91_EMAC_CONF_S   F91_emac_config =
    {
        1568,                   // Size of Mac transmit buffer
//      F91_10_HD,              // Default to 10 Mbps Half Duplex
        F91_AUTO,               // Default to AUTO
        BUF32                   // Each EMAC_RAM packet buffer is 32 bytes
    };

    const BYTE                  emac_addr[EP_ALEN] = {0x00, 0x90, 0x23, 0x02, 0x0F, 0x91};
    BYTE *                      p_mac_addr = (BYTE *) emac_addr;
#endif

#endif      // _EZ80F91xxxxKIT



