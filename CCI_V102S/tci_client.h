/*
|--------------------------------------------
|  TCI_CLIENT.H  -  defines for CLIENT.C
|--------------------------------------------
*/

// *** Global Values ***
// Values defined here are owned by NV.C module and
// are "extern" to other modules.
//
#ifdef  CLIENT_C
  #define   _EXTRN_          // inside  CLIENT.C
#else
  #define   _EXTRN_  extern  // all other modules
#endif

#if ENB_TCI_CLIENT   // Include Client test code? (else skip entire file)

_EXTRN_ PID   client_update_taskpid ;     // Process ID for update task 
_EXTRN_ DID   tci_client_dev;       // TCP Client Connetion Device ID 
_EXTRN_ BYTE  tci_client_run;       // 1=OK to run client task, 0=stop 
_EXTRN_ WORD  client_sock_duration; // How long to keep socket open after sending command 
                                    // 0=open/close each command
_EXTRN_ WORD  client_sock_timer;    // SOcket open timer
_EXTRN_ WORD  client_idle_period;   // How often to idle command (x0.1sec, 0=never)
_EXTRN_ WORD  client_idle_timer;    // Idle timer (x.1sec)
_EXTRN_ WORD  client_idle_cmd;      // command to send each idle period
_EXTRN_ WORD  client_idle_cmdval;   // value to send with idle command
_EXTRN_ char  client_socket[40];            // Socket number "168.192.2.11:5158"
_EXTRN_ WORD  client_tot_msg_cnt;   // total number of messages processed 

_EXTRN_ BYTE  client_di_stat[4];    // Last reported DI status
_EXTRN_ BYTE  client_do_stat;       // Last reported DO status
_EXTRN_ WORD  client_ai_stat[8];    // Last reported AI status

_EXTRN_ BYTE  client_tci_vers[10];  // Last reported TCI Version 
                                    //   [1]=MajorVers, [0]=MinorVers: X.YZ
                                    //   [2]=VersionDay (1..31), [3]=VersionMonth (1..12), [4]=VersionYear (0..99)
                                    //   [5]=HWCfg (0=ProtoPDU, 1=TealPDU)
                                    //  ** Bytes 6..9 only for Teal Version **
                                    //   [6]=UnitSerno (LSB) [7]=UnitSerno (MSB)
                                    //   [8]=reserved, [9]=reserved
_EXTRN_ SID   client_cmd_sid;       // Semaphore for client_do_cmd() routine.

#define  CLIENT_RX_BUF_SIZ   80
_EXTRN_ union  {
     BYTE b[CLIENT_RX_BUF_SIZ];
     WORD w[CLIENT_RX_BUF_SIZ/2];
     }client_rx_buf;

#define  CLIENT_TX_BUF_SIZ   80
_EXTRN_ union  {
     BYTE b[CLIENT_TX_BUF_SIZ];
     WORD w[CLIENT_TX_BUF_SIZ/2];
     }client_tx_buf;

/* NV parameters (used by client) */
_EXTRN_  char nv_rem_tci_socket[30];    
_EXTRN_  char nv_rem_tci_socket_def[30]   /* default IP for TCI connection  */
  #ifdef CLIENT_C
    = "192.168.2.100"    /*  Default IP address for TCI connection */
  #endif
  ;
_EXTRN_  WORD nv_rem_tci_port;         /* remote TCI port number */
_EXTRN_  WORD nv_client_duration;      /* default session duration (x0.1sec) */
_EXTRN_  WORD nv_client_idle_cmd;      /* default idle command */
_EXTRN_  WORD nv_client_idle_cmdval;   /* default idle command value */
_EXTRN_  WORD nv_client_idle_period;   /* default idle period (x.1sec) */
_EXTRN_  BYTE nv_client_keepalive;     /* Keepalive time (minutes) */
_EXTRN_  BYTE nv_client_verbose;       /* Verbose level (how much debug to show) */

/* Message Protocol Values */
#define  MSG_SYNC           0x1616    /* first two bytes of message */
#define  MSG_PING_CMD          101    /* Ping Command */
#define  MSG_GETSTAT_CMD       111    /* Get STatus Command */
#define  MSG_GETVERS_CMD       121    /* Get Software Version Command */
#define  MSG_SETDIGOUT_CMD     213    /* Digital Output Command */

/**** Function Prototypes ****/
void client_init(
    DID  prtdev,          /* where to print messages */
    char *rem_ip,         /* what socket to connect to "168.172.2.11" */
    WORD rem_port         /* what port to connect to" 5851 */
    );

void  client_cmd_setup(void);

COMMAND  x_pt_cmd(
    struct shvars *   Shl,
    DID     stdin,
    DID     prtdev,
    DID     stderr,
    WORD    nargs,
    char *   args[]
);

void client_shw_stat(DID prtdev);

PROCESS client_update_task(
    DID  prtdev                 /* where to print status */
    );

DID client_open_sock(
    DID prtdev
    );

void client_close_sock(
    DID prtdev
    );

SYSCALL client_do_cmd(
    DID prtdev,     /* where to show messages */
    WORD pdu_cmd,   /* command type to send */
    WORD cmd_val    /* optional command value */
    );

SYSCALL client_send_cmd(
    DID prtdev,     /* where to show messages */
    WORD pdu_cmd,   /* command type to send */
    WORD cmd_val    /* optional command value */
    );

SYSCALL client_get_resp(
    DID prtdev
    );

#endif //ENB_TCI_CLIENT   


#undef  _EXTRN_

/* end Client.H */
