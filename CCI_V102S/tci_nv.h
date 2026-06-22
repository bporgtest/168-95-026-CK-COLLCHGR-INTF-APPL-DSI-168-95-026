/*
|-----------------------------------------
|   TCI_NV.H - defines for TCI_NV.C
|-----------------------------------------
*/

// *** Global Values ***
// Values defined here are owned by NV.C module and
// are "extern" to other modules.
//
#ifdef  NV_C
  #define   _EXTRN_          // inside NV.C
#else
  #define   _EXTRN_  extern  // all other modules
#endif

/* Total size of NV block.
|  eZ80F91 has 512 byte information page in FLASH memory.
*/
#define   NV_SIZE    512

/*  Shadow RAM array.   NV data is first copied to here, then
|   edited in RAM.  Finally entire block is written back to
|   FLASH.   Note: Flash must be written in 256 byte blocks.
*/
_EXTRN_  BYTE nv_data[NV_SIZE];
_EXTRN_  WORD nv_cksum;        /* calculated checksum */
_EXTRN_  BYTE nv_cksum_ok;     /* checksum status: 0=bad, 1=OK */

/* This value supports automatic NVCFG default loads on startup 
|  If the old NV_DEF_VER does not match the new default value, then
|  all application defaults are automatically loaded at startup.
|  Ethernet config and hardware values in the top 64 locations are 
|  NOT updated by this automatic load.  
*/
_EXTRN_  BYTE nv_def_ver   /* NV Default Version # */
   #ifdef NV_C
   = 1                /* change this value to force autoupdate on next code load */
   #endif
   ;  


/**** NV Location Usage ****/


/*
|  Application Values start at location 0.
|  These values are unique to the particular application running.   When
|  executing a default load, these values are all updated.  
*/
#define   NV_DEF_VER               0    //NV Default version, len=1 (auto default load if different)
#define   NV_DBG_PRT               1    //Debug Print Flags, len=2

/*** TCI Server & Client parameters ***/
#define   NV_TCI_PORT              3    //TCI Port Number, len=2
#define   NV_TCI_MSG_ID            5    //TCI Message ID, len=2
#define   NV_TDS_MSG_ID            7    //TDS Message ID, len=2

#if ENB_TCI_SERVER
/*** TCI Server parameters ***/
#define   NV_TCI_SESSION_TMOUT     9    //Turn off all PWR timeout (x0.1Sec), len=2
#define   NV_RX_TMOUT             11    //RX Timeout (x0.1Sec), len=2
#define   NV_PSTAT_DB             13    //Power Status Input debounce time (x10msec), len=1
#define   NV_TCI_KEEPALIVE        14    //Keepalive Time (minutes), len=1
#define   NV_TCI_CFG              15    //TCI Server Config Flag, len=2
#define   NV_TCI_LSTNQ            17    //TCI ListenQ size, len=1
#define   NV_TCI_VERBOSE          18    //TCI Verbose Level, len=1 
#define   NV_TCI_MAX_CONN         19    //TCI Max Number of connections, len=1
#endif // ENB_TCI_SERVER

#if ENB_TCI_CLIENT   // Include Client test code? 
/*** Test Client Parameters ***/
#define   NV_REM_TCI_SOCK         20              //Remote TCI Socket IP (for client), len=4 (binary format)
#define   NV_REM_TCI_PORT         24              //Remote TCI port number (for client, len=2
#define   NV_CL_DURATION          26              //Client Session Duration (x.1sec), len=2
#define   NV_CL_IDLECMD           28              //Client Idle Command, len=2
#define   NV_CL_IDLEVAL           30              //Client Idle Command Value, len=2
#define   NV_CL_IDLEPER           32              //Client Idle command period (x.1sec), len=2
#define   NV_CL_KEEPALIVE         34              //Keepalive Time (minutes), len=1
#define   NV_CL_VERBOSE           35              //Client Verbose Level, len=1
#endif

#define   NV_TCI_TCP_DELACK       36              //tcp_delack: 0=don't change, 1=clear, 2=set, (len=1)

/*** Simulated I/O Values ***/
#define   NV_DI_0_SIM             37              //Simulated DI #1-8
#define   NV_DI_1_SIM             38              //Simulated DI #9-16
#define   NV_DI_2_SIM             39              //Simulated DI #17-23
#define   NV_DI_3_SIM             40              //Simulated DI #24-28

#define   NV_AI_1_SIM             41              //Simulated AI #1, len = 2
#define   NV_AI_2_SIM             43              //Simulated AI #1, len = 2
#define   NV_AI_3_SIM             45              //Simulated AI #1, len = 2
#define   NV_AI_4_SIM             47              //Simulated AI #1, len = 2
#define   NV_AI_5_SIM             49              //Simulated AI #1, len = 2
#define   NV_AI_6_SIM             51              //Simulated AI #1, len = 2
#define   NV_AI_7_SIM             53              //Simulated AI #1, len = 2
#define   NV_AI_8_SIM             55              //Simulated AI #1, len = 2

/* next free   57  */

#define   NV_DI_DB_CNT            57              //Digital Input Debounce count (x10msec), len=1
#define   NV_IOP_PERIOD           58              //IOP Polling period (x10msec), len=1
#define   NV_IOP_VERBOSE          59              //IOP Verbose level, len=1
#define   NV_IOP_SADDR            60              // SPI Start Addr (test mode), len=1
#define   NV_IOP_BCNT             61              // SPI Byte Count (test mode), len=1
#define   NV_SHW_DB_TIM           62              // How often to show TCI printouts (x10msec), len=1nv_shw_db_tim
#define   NV_AIN_FS_MV            63              // Analog Input Full Scale (mV), len = 2
// next 65


/* Last 64 locations are reserved for values common to all eZ80F91 projects.  Mostly this includes
|  Ethernet config items etc.    These values are NOT normally updated by a default load, for example
|  when the DEF_VER changes.   Default load level 1 or 2 will update these.
*/
#define   NV_CFG_START           448

#define   NV_IP                  448    //Client's IP, len=4 (binary format)
#define   NV_GATEWAY             452    //Gateway IP, len=4 (binary format)
#define   NV_TIMESVR             456    //TimeServer IP, len=4 (binary format)
#define   NV_FILESVR             460    //FileServer IP, len=4 (binary format)
#define   NV_NAMESVR             464    //NameServer IP, len=4 (binary format)
#define   NV_SUBNET_MASK         468    //Subnet Mask, len=4
#define   NV_DHCP_ENB            472    //DHCP mode, len=1 (0=static, 1=DHCP)
#define   NV_PHY_MODE            473    //phy mode, len=1 (0=10HD, 1=10FD, 2=100HD, 3=100FD, 4=auto)
/* next free   474 */

/* Remaining values will not be loaded with default load (except level 2) */
#define   NV_DEF_TOP             502    //Default load TOP

#define   NV_MAC_ADDR            502    //MAC Addr, len=6
#define   NV_SERNO               508    //Unit Serial Number, len=2
#define   NV_CKSUM               510    //CHSUM, len=2


// Control Parameter Structure Definition
//   Used to store control parameter definitions
// Each NV parameter is defined with the following structure.
//
typedef struct {
   char  name[16];                     // parameter name (used for brief displays)
   char  desc[40];                     // parameter description
   BYTE  size;                         // data size  - 1 = byte,
                                       //              2 = word,
                                       //              4 = double word
                                       //              N = string
   void  *ram_ptr;                     // RAM address, NULL = none
   WORD  nv_addr;                      // Non-volatile memory address
   long  min_data;                     // low limit
   long  max_data;                     // high limit
   long  def_data;                     // default value (must pt to value for size > 3)
   void  *def_val_ptr;                 // ptr to default value (non int types)
   BYTE  disp_format;                  // display format (see format types below)
   BYTE  action;                       // Special Action Flag
                                       //   0 = none
                                       //   1 = Reboot (prompt for OK)
                                       //  others TBD
} CFG_DEF;

/* Display formatting types */
#define    INT8_FMT        0x00     // signed 8-bit decimal (+/-128)
#define    UINT8_FMT       0x81     // unsigned 8-bit (0..255)
#define    INT16_FMT       0x02     // signed 16-bit decimal (+/-32768)
#define    UINT16_FMT      0x83     // unsigned 16-bit (0..65535)
#define    INT24_FMT       0x04     // Signed 24-bit decimal Int (+/-8388608)
#define    UINT24_FMT      0x85     // unsigned 24-bit decimal int (0..16777216)
#define    INT32_FMT       0x06     // Signed 32-bit decimal Int (+/-21474836)
#define    UINT32_FMT      0x87     // unsigned 32-bit decimal int (0..4294967296)
#define    HEX8_FMT        0x88     // unsigned HEX BYTE (0x00..0xFF)
#define    HEX16_FMT       0x89     // unsigned HEX WORD  (0x0000..0xFFFF)
#define    HEX24_FMT       0x8A     // unsigned HEX UINT24 (0x000000..0xFFFFFF)
#define    HEX32_FMT       0x8B     // unsigned HEX DWORD (0x00000000..0xFFFFFFFF)
#define    STR_FMT         0x10     // null term string
#define    IP_DOT_FMT      0x11     // IP2DOT string format
#define    IP_FMT          0x12     // IP DWORD format (Big Endian)
#define    MAC_FMT         0x13     // MAC2COLON format
#define    IP_MASK_FMT     0x14     // IP DWORD format (Little Endian)
#define    UNSIGNED_FMT    0x80     // Any unsigned format
#define    SKIP_FMT        0xF0     // Don't show on menu 

/* Update ACTION types */
#define    NO_ACTION          0        // No action on update
#define    REBOOT_ACTION      1        // prompt for reboot action



_EXTRN_ const CFG_DEF  cfg_param[]
  #ifdef NV_C
   = {


#if (ENB_TCI_SERVER || ENB_TCI_CLIENT)

#if DEMO_PDU
   /* Simulation I/O Values */
   "DI0_SIM",                          /* variable name (15 char max) */
   "Simulated Digital Inputs 1-8  ",   /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_di_sim[0],                      /* RAM location */
   NV_DI_0_SIM,                        /* NV Address */
   0,    0xFF,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   HEX8_FMT,                           /* display format */
   NO_ACTION,                          /* Action on update */

   "DI1_SIM",                          /* variable name (15 char max) */
   "Simulated Digital Inputs 9-16  ",   /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_di_sim[1],                      /* RAM location */
   NV_DI_1_SIM,                        /* NV Address */
   0,    0xFF,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   HEX8_FMT,                           /* display format */
   NO_ACTION,                          /* Action on update */

   "DI2_SIM",                          /* variable name (15 char max) */
   "Simulated Digital Inputs 17-23  ",   /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_di_sim[2],                       /* RAM location */
   NV_DI_2_SIM,                        /* NV Address */
   0,    0xFF,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   HEX8_FMT,                           /* display format */
   NO_ACTION,                          /* Action on update */

   "DI3_SIM",                          /* variable name (15 char max) */
   "Simulated Digital Inputs 24-28  ",   /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_di_sim[3],                       /* RAM location */
   NV_DI_3_SIM,                        /* NV Address */
   0,    0x0F,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   HEX8_FMT,                           /* display format */
   NO_ACTION,                          /* Action on update */

   "AI1_SIM",                          /* variable name (15 char max) */
   "Simulated Analog Inputs 1  ",      /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_ai_sim[0],                       /* RAM location */
   NV_AI_1_SIM,                        /* NV Address */
   0,    4095,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   "AI2_SIM",                          /* variable name (15 char max) */
   "Simulated Analog Inputs 2  ",      /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_ai_sim[1],                       /* RAM location */
   NV_AI_2_SIM,                        /* NV Address */
   0,    4095,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   "AI3_SIM",                          /* variable name (15 char max) */
   "Simulated Analog Inputs 3  ",      /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_ai_sim[2],                       /* RAM location */
   NV_AI_3_SIM,                        /* NV Address */
   0,    4095,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   "AI4_SIM",                          /* variable name (15 char max) */
   "Simulated Analog Inputs 4  ",      /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_ai_sim[3],                       /* RAM location */
   NV_AI_4_SIM,                        /* NV Address */
   0,    4095,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   "AI5_SIM",                          /* variable name (15 char max) */
   "Simulated Analog Inputs 5  ",      /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_ai_sim[4],                       /* RAM location */
   NV_AI_5_SIM,                        /* NV Address */
   0,    4095,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   "AI6_SIM",                          /* variable name (15 char max) */
   "Simulated Analog Inputs 6  ",      /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_ai_sim[5],                       /* RAM location */
   NV_AI_6_SIM,                        /* NV Address */
   0,    4095,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   "AI7_SIM",                          /* variable name (15 char max) */
   "Simulated Analog Inputs 7  ",      /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_ai_sim[6],                       /* RAM location */
   NV_AI_7_SIM,                        /* NV Address */
   0,    4095,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   "AI8_SIM",                          /* variable name (15 char max) */
   "Simulated Analog Inputs 8  ",      /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_ai_sim[7],                      /* RAM location */
   NV_AI_8_SIM,                        /* NV Address */
   0,    4095,                         /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */
#else   // not DEMO_PDU
#define   NV_DI_DB_CNT            57              //Digital Input Debounce count (x10msec) nv_di_db_cnt

   /* IOP Poll Period  */
   "IOP_PERIOD",                       /* variable name (15 char max) */
   "IOP Polling Period (x10msec)",     /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_iop_period,                     /* RAM location */
   NV_IOP_PERIOD,                      /* NV Address */
   0,    65535,                        /* allowable data min, max */
   5,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   NO_ACTION,                          /* Action on update */

   /* IOP Verbose Level */
   "IOP_VERBOSE",                      /* variable name (15 char max) */
   "IOP Debug Verbose Level (0-5) ",   /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_iop_verbose,                    /* RAM location */
   NV_IOP_VERBOSE,                     /* NV Address */
   0,    255,                          /* allowable data min, max */
   1,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   NO_ACTION,                          /* Action on update */

   /* DI Debounce Count  */
   "DI_DB_CNT",                        /* variable name (15 char max) */
   "Dig In Debounce Count (x10msec) ", /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_di_db_cnt,                      /* RAM location */
   NV_DI_DB_CNT,                       /* NV Address */
   0,    65535,                        /* allowable data min, max */
   10,                                 /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   NO_ACTION,                          /* Action on update */

   /* Continuous Debug Printout Period */
   "SHW_DB_TIM",                       /* variable name (15 char max) */
   "CCI Debug Print Period (x10msec) ",  /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_shw_db_tim,                     /* RAM location */
   NV_SHW_DB_TIM,                      /* NV Address */
   0,    255,                          /* allowable data min, max */
   50,                                 /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   NO_ACTION,                          /* Action on update */


   /* Analog Input Full Scale (mV) */
   "AIFSMV",                           /* variable name (15 char max) */
   "Analog Input Full Scale (mV) ",  /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_ain_fs_mv,                      /* RAM location */
   NV_AIN_FS_MV,                       /* NV Address */
   0,    65535,                        /* allowable data min, max */
   10000,                              /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */
   
   /* IOP Starting SPI Addr (test mode) */
   "IOP_SADDR",                        /* variable name (15 char max) */
   "IOP Starting SPI Test Addr ",      /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_iop_saddr,                      /* RAM location */
   NV_IOP_SADDR,                       /* NV Address */
   0,    255,                          /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   HEX8_FMT,                           /* display format */
   NO_ACTION,                          /* Action on update */

   /* IOP SPI Test Byte Count (test mode) */
   "IOP_BCNT",                         /* variable name (15 char max) */
   "IOP SPI Test Byte Count ",         /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_iop_bcnt,                       /* RAM location */
   NV_IOP_BCNT,                        /* NV Address */
   0,    255,                          /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   NO_ACTION,                          /* Action on update */

#endif // DEMO_PDU


   /* TCI Port Number */
   "TCI_PORT",                         /* variable name (15 char max) */
   "CCI Svr IP Port (0=disable Auto) ",  /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_tci_port,                       /* RAM location */
   NV_TCI_PORT,                        /* NV Address */
   0,    65535,                        /* allowable data min, max */
   3931,                               /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   REBOOT_ACTION,                      /* Action on update */
   
   /* TCI Message ID */
   "TCI_MSG_ID",                       /* variable name (15 char max) */
   "CCI ID Number (def 8001)",         /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_tci_msg_id,                     /* RAM location */
   NV_TCI_MSG_ID,                      /* NV Address */
   0,    65535,                        /* allowable data min, max */
   7001,                               /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */
   
   /* TDS Message ID */
   "TDS_MSG_ID",                       /* variable name (15 char max) */
   "TDS ID Number (def 1001) ",        /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_tds_msg_id,                     /* RAM location */
   NV_TDS_MSG_ID,                      /* NV Address */
   0,    65535,                        /* allowable data min, max */
   1001,                               /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */
#endif
   
#if ENB_TCI_SERVER
   /* TCI Verbose Level */
   "TCI_VERBOSE",                      /* variable name (15 char max) */
   "CCI Debug Verbose Level (0-5) ",   /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_tci_verbose,                    /* RAM location */
   NV_TCI_VERBOSE,                     /* NV Address */
   0,    255,                          /* allowable data min, max */
   1,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   NO_ACTION,                          /* Action on update */

   /* Power Timeout */
   "TCI_TMOUT",                        /* variable name (15 char max) */
   "Session Timeout (x0.1Sec) ",       /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_tci_session_tmout,              /* RAM location */
   NV_TCI_SESSION_TMOUT,               /* NV Address */
   0,    65535,                        /* allowable data min, max */
   (15*60*10),                         /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */
   
   /* TCI Server Config Flags */
   "TCI_CFG",                          /* variable name (15 char max) */
   "CCI Config Flags (bit mask) ",     /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_tci_cfg,                        /* RAM location */
   NV_TCI_CFG,                         /* NV Address */
   0,    0xFFFF,                       /* allowable data min, max */
   0x0001,                             /* default data */
   NULL,                               /* Default value */
   HEX16_FMT,                          /* display format */
   NO_ACTION,                          /* Action on update */

#if 0  // not currently used
   /* RX Comm Timeout */
   "RX_TMOUT",                         /* variable name (15 char max) */
   "RX Comm Timeout (x0.1Sec) ",       /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_rx_tmout,                       /* RAM location */
   NV_RX_TMOUT,                        /* NV Address */
   0,    65535,                        /* allowable data min, max */
   (1*60*10),                          /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */
#endif


   /* Max Connection count */
   "MX_CONN",                          /* variable name (15 char max) */
   "CCI Max # of Connections (1..5) ", /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_tci_max_conn,                   /* RAM location */
   NV_TCI_MAX_CONN,                    /* NV Address */
   0,    5,                            /* allowable data min, max */
   1,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   NO_ACTION,                          /* Action on update */
   
   /* TCP_DELACK control  */
   "DELACK",                           /* variable name (15 char max) */
   "TCP DELACK 0:default, 1:clr 2:set ", /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_tci_tcp_delack,                 /* RAM location */
   NV_TCI_TCP_DELACK,                  /* NV Address */
   0,    2,                            /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   NO_ACTION,                          /* Action on update */

   /* TCI KeepAlive Time */
   "TCI_KEEPALIVE",                         /* variable name (15 char max) */
   "CCI KeepAlive Time (0-255 min) ",  /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_tci_keepalive,                  /* RAM location */
   NV_TCI_KEEPALIVE,                   /* NV Address */
   0,    255,                          /* allowable data min, max */
   1,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   REBOOT_ACTION,                      /* Action on update */
   
   /* TCI Listen Queue Length */
   "TCI_LISTNQ",                       /* variable name (15 char max) */
   "CCI Listen Queue Size (0-255) ",   /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_tci_lstnq,                      /* RAM location */
   NV_TCI_LSTNQ,                       /* NV Address */
   0,    255,                          /* allowable data min, max */
   1,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   REBOOT_ACTION,                      /* Action on update */
#endif  // ENB_TCI_SERVER
   

#if ENB_TCI_CLIENT   // Include Client test code? 
   /**** Test Client Values ****/
   /* Client Verbose Level */
   "CLI_VERBOSE",                      /* variable name (15 char max) */
   "Client Debug Verbose Level (0-5) ",  /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_client_verbose,                 /* RAM location */
   NV_CL_VERBOSE,                      /* NV Address */
   0,    255,                          /* allowable data min, max */
   1,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   NO_ACTION,                          /* Action on update */
   
   /* remote TCI Socket IP Address (for test client) */
   "REM_TCI_SOCK",                     /* variable name (15 char max) */
   "Rem TCI Socket IP (for client) ", /* Desc: (34 char max) */
   4,                                  /* data size */
   nv_rem_tci_socket,                  /* RAM location */
   NV_REM_TCI_SOCK,                    /* NV Address */
   0,    0,                            /* allowable data min, max (internal units) */
   0,                                  /* default data (internal units) */
   nv_rem_tci_socket_def,              /* Default value */
   IP_DOT_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   /* Remote TCI Port Number (for client) */
   "REM_TCI_PORT",                     /* variable name (15 char max) */
   "Rem TCI Port (for client) ",       /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_rem_tci_port,                   /* RAM location */
   NV_REM_TCI_PORT,                    /* NV Address */
   0,    65535,                        /* allowable data min, max */
   5851,                               /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */
  
   /* CLient Session Duration */
   "CL_DURATION",                      /* variable name (15 char max) */
   "Client Session Duration (x10msec) ",       /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_client_duration,                /* RAM location */
   NV_CL_DURATION,                     /* NV Address */
   0,    65535,                        /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   /* Client Idle Command */
   "CL_IDLECMD",                       /* variable name (15 char max) */
   "Client IDLE Command ",             /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_client_idle_cmd,                /* RAM location */
   NV_CL_IDLECMD,                      /* NV Address */
   0,    65535,                        /* allowable data min, max */
   111,                                /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   /* Client Idle Command Value */
   "CL_IDLEVAL",                       /* variable name (15 char max) */
   "Client IDLE Command Value ",       /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_client_idle_cmdval,             /* RAM location */
   NV_CL_IDLEVAL,                      /* NV Address */
   0,    65535,                        /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   /* Client Idle Period */
   "CL_IDLEPER",                       /* variable name (15 char max) */
   "Client IDLE Period (x0.1Sec) ",    /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_client_idle_period,             /* RAM location */
   NV_CL_IDLEPER,                      /* NV Address */
   0,    65535,                        /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   /* Client KeepAlive Time */
   "CL_KEEPALIVE",                     /* variable name (15 char max) */
   "Client KeepAlive Time (0-255 min) ",  /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_client_keepalive,               /* RAM location */
   NV_CL_KEEPALIVE,                    /* NV Address */
   0,    255,                          /* allowable data min, max */
   1,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   REBOOT_ACTION,                      /* Action on update */
#endif // ENB_TCI_CLIENT
   
   /*** General Parameters ***/
   
   /* Debug Print Enables */
   "DBG_PRT",                          /* variable name (15 char max) */
   "Debug Print Enables (bit mask) ",  /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_dbg_prt,                        /* RAM location */
   NV_DBG_PRT,                         /* NV Address */
   0,    0xFFFF,                       /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   HEX16_FMT,                          /* display format */
   NO_ACTION,                          /* Action on update */

   /*** IP BOOT Parameters ***/
   /* DHCP Enable */
   "DHCP_ENB",                         /* variable name (15 char max) */
   "DHCP Enable ",                     /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_dhcp_enable,                    /* RAM location */
   NV_DHCP_ENB,                        /* NV Address */
   0,    1,                            /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   REBOOT_ACTION,                      /* Action on update */

   /* PHY Mode */
   "PHY_MODE",                         /* variable name (15 char max) */
   "PHY Mode (0..4) ",                 /* Desc: (34 char max) */
   1,                                  /* data size */
   &nv_phy_mode,                       /* RAM location */
   NV_PHY_MODE,                        /* NV Address */
   0,    4,                            /* allowable data min, max */
   4,                                  /* default data */
   NULL,                               /* Default value */
   UINT8_FMT,                          /* display format */
   REBOOT_ACTION,                      /* Action on update */

   /* IP Address */
   "IP_ADDR",                          /* variable name (15 char max) */
   "IP Address ",                      /* Desc: (34 char max) */
   4,                                  /* data size */
   nv_Bootrecord.myip,                 /* RAM location */
   NV_IP,                              /* NV Address */
   0,    0,                            /* allowable data min, max (internal units) */
   0,                                  /* default data (internal units) */
   tci_boot_def.myip,                  /* Default value */
   IP_DOT_FMT,                         /* display format */
   REBOOT_ACTION,                      /* Action on update */

   /* Gateway IP Address */
   "GATEWAY",                          /* variable name (15 char max) */
   "Gateway IP Address ",              /* Desc: (34 char max) */
   4,                                  /* data size */
   nv_Bootrecord.defaultroute,         /* RAM location */
   NV_GATEWAY,                         /* NV Address */
   0,    0,                            /* allowable data min, max (internal units) */
   0,                                  /* default data (internal units) */
   tci_boot_def.defaultroute,          /* Default value */
   IP_DOT_FMT,                         /* display format */
   REBOOT_ACTION,                      /* Action on update */

   /* Time Server IP Address */
   "TIME_SVR",                         /* variable name (15 char max) */
   "Time Server IP Address ",          /* Desc: (34 char max) */
   4,                                  /* data size */
   nv_Bootrecord.timeserver,           /* RAM location */
   NV_TIMESVR,                         /* NV Address */
   0,    0,                            /* allowable data min, max (internal units) */
   0,                                  /* default data (internal units) */
   tci_boot_def.timeserver,            /* Default value */
   IP_DOT_FMT,                         /* display format */
   REBOOT_ACTION,                      /* Action on update */

   /* File Server IP Address */
   "FILE_SVR",                         /* variable name (15 char max) */
   "File Server IP Address ",          /* Desc: (34 char max) */
   4,                                  /* data size */
   nv_Bootrecord.rfserver,             /* RAM location */
   NV_FILESVR,                         /* NV Address */
   0,    0,                            /* allowable data min, max (internal units) */
   0,                                  /* default data (internal units) */
   tci_boot_def.rfserver,              /* Default value */
   IP_DOT_FMT,                         /* display format */
   REBOOT_ACTION,                      /* Action on update */

   /* Name Server IP Address */
   "NAME_SVR",                         /* variable name (15 char max) */
   "Name Server IP Address ",          /* Desc: (34 char max) */
   4,                                  /* data size */
   nv_Bootrecord.dnsserver,            /* RAM location */
   NV_NAMESVR,                         /* NV Address */
   0,    0,                            /* allowable data min, max (internal units) */
   0,                                  /* default data (internal units) */
   tci_boot_def.dnsserver,             /* Default value */
   IP_DOT_FMT,                         /* display format */
   REBOOT_ACTION,                      /* Action on update */

   /* Subnet Mask */
   "SUBNET_MASK",                      /* variable name (15 char max) */
   "Subnet Mask ",                     /* Desc: (34 char max) */
   4,                                  /* data size */
   &nv_Bootrecord.subnetmask,          /* RAM location */
   NV_SUBNET_MASK,                     /* NV Address */
   0,    0,                            /* allowable data min, max (internal units) */
   0,                                  /* default data (internal units) */
   &tci_boot_def.subnetmask,           /* Default value */
   IP_FMT,                             /* display format */
   REBOOT_ACTION,                      /* Action on update */

   /* Unit Serial Number */
   "UNIT_SERNO",                       /* variable name (15 char max) */
   "Unit Serial Number ",              /* Desc: (34 char max) */
   2,                                  /* data size */
   &nv_serno,                          /* RAM location */
   NV_SERNO,                           /* NV Address */
   0,    0xFFFF,                       /* allowable data min, max */
   0,                                  /* default data */
   NULL,                               /* Default value */
   UINT16_FMT,                         /* display format */
   NO_ACTION,                          /* Action on update */

   /* MAC Hardware Address */
   "MAC_ADDR",                         /* variable name (15 char max) */
   "MAC Hardware Address ",            /* Desc: (34 char max) */
   6,                                  /* data size */
   &nv_emac_addr[0],                   /* RAM location */
   NV_MAC_ADDR,                        /* NV Address */
   0,    0,                            /* allowable data min, max (internal units) */
   0,                                  /* default data (internal units) */
   &tci_mac_def[0],                    /* Default value */
   MAC_FMT,                            /* display format */
   REBOOT_ACTION,                      /* Action on update */

   /* NV Default Version */
   "NV_DEF_VER",                       /* variable name (15 char max) */
   "NV Default Version ",              /* Desc: (34 char max) */
   1,                                  /* data size */
   NULL,                               /* RAM location (don't copy) */
   NV_DEF_VER,                         /* NV Address */
   0,    0xFF,                         /* allowable data min, max */
   0,                                  /* default data (not used) */
   &nv_def_ver,                        /* Default value */
   SKIP_FMT,                           /* display format */
   NO_ACTION,                          /* Action on update */
   
   }

   #endif
   ;

// total # of parameters...
_EXTRN_  const WORD NUM_CFG_DEF
   #ifdef NV_C
   = sizeof(cfg_param) /
     sizeof(cfg_param[0])
   #endif
   ;

_EXTRN_  const WORD  CFG_DEF_SIZE
  #ifdef NV_C
   = sizeof(cfg_param)
   #endif
   ;


/*** NV Function Prototypes ***/

void nv_init(void);
void nv_blk_read(
    WORD addr,    /* NV addr 0..511 */
    WORD nbytes,  /* Number of bytes to read 0..512 */
    BYTE *buf     /* Ptr to buffer to store data */
    );
void nv_save(DID dev);
void nv_erase(DID dev);
BYTE nv_chk(DID dev);
void  NV_Cmd_setup(void);
void nv_cfg_enter(DID prtdev, DID indev);
void nv_fmt_val(char *buf,  /* string to print */
             void *val,  /* ptr to value to format */
             BYTE fmt,   /* fmt type */
             BYTE size);  /* number of bytes */
void nv_store_val(long val,
             void *ram_ptr,  /* ptr to RAM location */
             void *nv_ptr,   /* ptr to NV ram shadow array */
             BYTE size);  /* number of bytes */
void nv_cfg_init(void);
void nv_cfg_def_load(DID prtdev, BYTE full);
char * mac2str(char *buf, BYTE mac_addr[6]);
char * mask2str(char *buf, DWORD mask);
void shw_boot_cfg(DID prtdev);

#undef  _EXTRN_

/* end NV.H */


