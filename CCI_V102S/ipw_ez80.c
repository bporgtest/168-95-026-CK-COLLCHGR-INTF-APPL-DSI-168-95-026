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
#include <ipw_ez80.h>
#include <network.h>
#include "tci.h"

//
//  Modified Device Name and shell prompts for PDU project
//    (all other settings unchanged from ZTP_1.3.4)
//

BYTE                                    eZ80_name[]       = "TC_Interfacer";            // Name of the System included as option 12 in the DHCP packet. MAX = 64 Bytes
BYTE                                    xinu_prtc         = TMR0;                       // Identifies the PRTC used for the System Clock (10ms tick)
BYTE                                    xinu_prtc_iv      = IV_TMR0;                    // Interrupt vector for the system clock
WORD                                    xinu_quantum      = 10;                         // Maximum time slice for a Xinu Thread (in clock ticks)
WORD                                    xinu_min_stack    = 512;                        // Minimum stack size for any thread
BYTE                                    b_xinu_uses_uart0 = TRUE;                       // Set=FALSE if Xinu should not use UART0
BYTE                                    b_xinu_uses_uart1 = TRUE;                       // Set=FALSE if Xinu should not use UART0
DID                                     consoledev          = (DID)&SERIAL0;            // Specifies which system device is used for the console
WORD                                    NumPkts                 = 16;                           // Max number of Ethernet packets in PktPool
WORD                                    NumBigPkts          = 4;                            // Number of Big (4096 bytes) packets in BigPktPool
#if ENB_TCI_SERVER
char *                              ShellPrompt         = "CCI";                        // Default prompt used on the console
char *                              TelnetPrompt        = "CCI";                        // Prompt used over Telnet connections
#elif ENB_TCI_CLIENT
char *                              ShellPrompt         = "PTC";                        // Default prompt used on the console
char *                              TelnetPrompt        = "PTC";                        // Prompt used over Telnet connections
#else
char *                              ShellPrompt         = "ZTP";                        // Default prompt used on the console
char *                              TelnetPrompt        = "ZTP";                        // Prompt used over Telnet connections
#endif


#ifdef _EZ80190
    BYTE                                    b_uart0_iv             = IV_UZI0;
    BYTE                                    b_uart1_iv             = IV_UZI1;
    BYTE                                    b_initial_prtc_divisor = 2;
    IORegExt16                          p_emac_base               = (IORegExt16) 0x300; // IO Base address for CS8900A
    BYTE                                    xinu_eth_irq              = IV_PD4;                 // Use IV_NULL if no NIC Irq line.
    BYTE                                    b_poll_emac               = TRUE;                   // Apply CS8900A interrupt path
#endif

#ifdef _EZ80L92
    BYTE                                    b_uart0_iv             = IV_UART0;
    BYTE                                    b_uart1_iv             = IV_UART1;
    BYTE                                    b_initial_prtc_divisor = 4;
    IORegExt16                          p_emac_base           = (IORegExt16) 0x300; // IO Base address for CS8900A
    BYTE                                    xinu_eth_irq          = IV_PD4;                 // Use IV_NULL if no NIC Irq line.
    BYTE                                    b_poll_emac               = TRUE;                   // Apply CS8900A interrupt path
#endif

#ifdef _EZ80F91
    BYTE                                    b_uart0_iv             = IV_UART0;
    BYTE                                    b_uart1_iv             = IV_UART1;
    BYTE                                    b_initial_prtc_divisor = 4;
#endif

#ifdef _EZ80F92
    BYTE                                    b_uart0_iv             = IV_UART0;
    BYTE                                    b_uart1_iv             = IV_UART1;
    BYTE                                    b_initial_prtc_divisor = 4;
    IORegExt16                          p_emac_base           = (IORegExt16) 0x300; // IO Base address for CS8900A
    BYTE                                    xinu_eth_irq          = IV_PD4;                 // Use IV_NULL if no NIC Irq line.
    BYTE                                    b_poll_emac               = TRUE;                   // Apply CS8900A interrupt path
#endif

#ifdef _EZ80F93
    BYTE                                    b_uart0_iv             = IV_UART0;
    BYTE                                    b_uart1_iv             = IV_UART1;
    BYTE                                    b_initial_prtc_divisor = 4;
    IORegExt16                          p_emac_base           = (IORegExt16) 0x300; // IO Base address for CS8900A
    BYTE                                    xinu_eth_irq          = IV_PD4;                 // Use IV_NULL if no NIC Irq line.
    BYTE                                    b_poll_emac               = TRUE;                   // Apply CS8900A interrupt path
#endif

