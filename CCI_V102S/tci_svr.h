/*
|--------------------------------------------
|  TCI_SVR.H  -  defines for SVR.C
|--------------------------------------------
*/

// *** Global Values ***
// Values defined here are owned by PWR.C module and
// are "extern" to other modules.
//
#ifdef  SVR_C
  #define   _EXTRN_          // inside  SVR.C
#else
  #define   _EXTRN_  extern  // all other modules
#endif

#if (ENB_TCI_SERVER || ENB_TCI_CLIENT)    
_EXTRN_  WORD  nv_tds_msg_id;    // TDS Message ID 
_EXTRN_  WORD  nv_tci_msg_id;    // TCI Message ID
_EXTRN_  WORD  nv_tci_port;      // TCI IP Port
#define  RX_BUF_SIZ   80    
#define  TX_BUF_SIZ  120    
/* Message Protocol Values */
#define  MSG_SYNC           0x1616    /* first two bytes of message */
#define  MSG_PING_CMD          101    /* Ping Command */
#define  MSG_PING_RSP          102    /* Ping Response */
#define  MSG_GETSTAT_CMD       111    /* Get STatus Command */
#define  MSG_GETSTAT_RSP       112    /* Get STatus Response */
#define  MSG_GETVERS_CMD       121    /* Get Software Version Command */
#define  MSG_GETVERS_RSP       122    /* Get Software Version Response */
#define  MSG_REBOOT_CMD        131    /* Reboot Server Command */
#define  MSG_REBOOT_RSP        132    /* Reboot Server Response */
#define  MSG_SETDO_ON_CMD      213    /* Set Digital Output ON Command */
#define  MSG_SETDO_ON_RSP      214    /* Set Digital Output ON Response */
#define  MSG_SETDO_OFF_CMD     215    /* Set Digital Output OFF Command */
#define  MSG_SETDO_OFF_RSP     216    /* Set Digital Output OFF Response */
#endif

#if ENB_TCI_SERVER    // OK to include Server code? 

_EXTRN_ PID port_taskpid;      /* Process ID for server task */
_EXTRN_ PID tci_taskpid ;      /* Process ID for Pwr Update task */
_EXTRN_ BYTE tci_server_run;   /* 1=OK to run server task, 0=stop */
_EXTRN_ BYTE tci_conn_cnt;     /* 1=Number of Remote connections currently open, 0=none */
_EXTRN_ WORD tci_session_tmr;  /* Session Active Timer (x0.1sec)  */
_EXTRN_ WORD tot_msg_cnt;      /* total number of messages processed */
_EXTRN_ unsigned int tclk;     /* Time Clock - increments every 10msec in pwr_update_task() */
_EXTRN_ BYTE comm_led_cnt;     /* COMM LED on pulse timer (x10msec) */
_EXTRN_ DID tci_server_dev;    /* TCP Master server Device ID */ 
_EXTRN_ DID tci_conn_dev;      /* TCP Connection Device ID */
_EXTRN_ WORD tci_svr_port;     /* Port number current open (0=not open) */
_EXTRN_ BYTE tci_rx_msg;       /* 1=Just received valid message from client */

_EXTRN_ union  {
     BYTE b[RX_BUF_SIZ];
     WORD w[RX_BUF_SIZ/2];
     DWORD d[TX_BUF_SIZ/4];
     }rx_buf;

_EXTRN_ union  {
     BYTE b[TX_BUF_SIZ];
     WORD w[TX_BUF_SIZ/2];
     DWORD d[TX_BUF_SIZ/4];
     }tx_buf;

_EXTRN_ BYTE  digin_stat[4];      /* current Digital Input 1-32 status */
_EXTRN_ BYTE  nv_di_sim[4];       /* simulation inputs */
   #define   DI0_1     0x01             /* 1=Digital Input ON */
   #define   DI0_2     0x02             /* 1=Digital Input ON */
   #define   DI0_3     0x04             /* 1=Digital Input ON */
   #define   DI0_4     0x08             /* 1=Digital Input ON */
   #define   DI0_5     0x10             /* 1=Digital Input ON */
   #define   DI0_6     0x20             /* 1=Digital Input ON */
   #define   DI0_7     0x40             /* 1=Digital Input ON */
   #define   DI0_8     0x80             /* 1=Digital Input ON */
   #define   DI1_9     0x01             /* 1=Digital Input ON */
   #define   DI1_10    0x02             /* 1=Digital Input ON */
   #define   DI1_11    0x04             /* 1=Digital Input ON */
   #define   DI1_12    0x08             /* 1=Digital Input ON */
   #define   DI1_13    0x10             /* 1=Digital Input ON */
   #define   DI1_14    0x20             /* 1=Digital Input ON */
   #define   DI1_15    0x40             /* 1=Digital Input ON */
   #define   DI1_16    0x80             /* 1=Digital Input ON */
   #define   DI2_17    0x01             /* 1=Digital Input ON */
   #define   DI2_18    0x02             /* 1=Digital Input ON */
   #define   DI2_19    0x04             /* 1=Digital Input ON */
   #define   DI2_20    0x08             /* 1=Digital Input ON */
   #define   DI2_21    0x10             /* 1=Digital Input ON */
   #define   DI2_22    0x20             /* 1=Digital Input ON */
   #define   DI2_23    0x40             /* 1=Digital Input ON */
   #define   DI2_24    0x80             /* 1=Digital Input ON */
   #define   DI3_25    0x01             /* 1=Digital Input ON */
   #define   DI3_26    0x02             /* 1=Digital Input ON */
   #define   DI3_27    0x04             /* 1=Digital Input ON */
   #define   DI3_28    0x08             /* 1=Digital Input ON */


_EXTRN_ BYTE  digout_stat;        /* current Digital Output 1-4 status */
   #define   DO_1      0x01             /* 1=Digital Output ON */
   #define   DO_2      0x02             /* 1=Digital Output ON */
   #define   DO_3      0x04             /* 1=Digital Output ON */
   #define   DO_4      0x08             /* 1=Digital Output ON */
_EXTRN_ WORD  analog_in_stat[8];  /* current Analog Input 1 status (0-4095) */
_EXTRN_ WORD  nv_ai_sim[8];      /* simulation values */


/** These values are initialized from NV_RAM **/
_EXTRN_  WORD  nv_rx_tmout;      // RX Timeout limit (x0.1Sec)
_EXTRN_  WORD  nv_tci_session_tmout;  // Session Timeout limit (x0.1sec)
_EXTRN_  WORD  nv_tci_cfg;       // TCI Config Flags
   #define   TCI_RST_SESSION_ANY_CMD   0x0001    // Reset session timer on ANY command
_EXTRN_  BYTE  nv_tci_lstnq;     // TCI Listen Queue Size
_EXTRN_  BYTE  nv_tci_keepalive; // TCI Keepalive (minutes)
_EXTRN_  BYTE  nv_tci_verbose;   // TCI Verbose level (how much debug to print) 
_EXTRN_  BYTE  nv_tci_max_conn;  // TCI Max # of connections open at once 
_EXTRN_  BYTE  nv_tci_tcp_delack; // TCP DELACK cntl, 0:default, 1:clr, 2:set
_EXTRN_  BYTE  nv_di_db_cnt;     // Digial Input Deboune Counter (x10msec)
_EXTRN_  BYTE  nv_shw_db_tim;    // How often to show Debug Printouts (x10msec)
_EXTRN_  WORD  nv_ain_fs_mv;     // Analog Input Full Scale (mV)
_EXTRN_  BYTE  tci_show_debug;   // 1=show continuous TCI debug
_EXTRN_  BYTE  tci_reboot_flag;  // 1=request a reboot


/**** Function Prototypes ****/
void tci_svr_init(
    DID  prtdev,
    WORD ip_port
    );
PROCESS  tci_port_task(
    DID  prtdev,     /* console device to print messages to */
    WORD port
    );
PROCESS  tci_conn_task(
    DID  prtdev,        /* console device to print messages to */
    DID  tcp_conn_dev   /* ID of TCP connection opened for comm */
    );
void  TC_Cmd_setup(void);
COMMAND  x_tc_cmd(
    struct shvars *   Shl,
    DID     stdin,
    DID     prtdev,
    DID     stderr,
    WORD    nargs,
    char *   args[]
);
void tci_shw_stat(DID prtdev);
void tci_shw_io(DID prtdev);
char *str_bin_byte(char *buf, BYTE val);
int atov(int adc);
int vtoa(int mv);

PROCESS  tci_update_task(
    DID  prtdev /* where to print status */
    );
// void shw_onoff(DID prtdev, int on);
char *str_onoff(char *buf, int on);
void dout_set(
    DID  prtdev, /* where to print status */
    BYTE on,    /* Cmd:  0=PWR_OFF_CMD, 1=PWR_ON_CMD */
    BYTE ch     /* Channel: 0=AUX_A, 1=AUX_B, 255=Both */
    );


#endif  // ENB_TCI_SERVER
   #define  DO_ON_CMD       1
   #define  DO_OFF_CMD      0
   #define  DO_1_CH         0
   #define  DO_2_CH         1
   #define  DO_3_CH         2
   #define  DO_4_CH         3
   #define  DO_ALL_CH     255

#undef  _EXTRN_

/* end SVR.H */
