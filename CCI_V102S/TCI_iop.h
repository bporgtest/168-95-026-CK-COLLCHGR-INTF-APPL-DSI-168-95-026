/*
|-----------------------------------------
|   TCI_IOP.H - defines for TCI_IOP.C
|-----------------------------------------
*/

// *** Global Values ***
// Values defined here are owned by IOP.C module and
// are "extern" to other modules.
//
#ifdef  IOP_C
  #define   _EXTRN_          // inside IOP.C
#else
  #define   _EXTRN_  extern  // all other modules
#endif

//
//    IOP Register Map
//
//   All data read/written via the SPI link are selected via
//   a 7-bit register address.
//  
_EXTRN_  BYTE   iop_stat[128];    // local image of IOP values
#define   IOP_STAT           0x00     // IOP Status Register
#define   IOP_CNTL           0x01     // IOP Control Register
#define   IOP_DO             0x02     // DO1-DO4
#define   IOP_DI1            0x03     // DI13-DI20
#define   IOP_DI2            0x04     // DI21-DI28
#define   IOP_AI1L           0x05     // AI1 LSB
#define   IOP_AI1H           0x06     // AI1 MSB
#define   IOP_AI2L           0x07     // AI2 LSB
#define   IOP_AI2H           0x08     // AI2 MSB
#define   IOP_AI3L           0x09     // AI3 LSB
#define   IOP_AI3H           0x0A     // AI3 MSB
#define   IOP_AI4L           0x0B     // AI4 LSB
#define   IOP_AI4H           0x0C     // AI4 MSB
#define   IOP_AI5L           0x0D     // AI5 LSB
#define   IOP_AI5H           0x0E     // AI5 MSB
#define   IOP_AI6L           0x0F     // AI6 LSB
#define   IOP_AI6H           0x10     // AI6 MSB
#define   IOP_AI7L           0x11     // AI7 LSB
#define   IOP_AI7H           0x12     // AI7 MSB
#define   IOP_AI8L           0x13     // AI8 LSB
#define   IOP_AI8H           0x14     // AI8 MSB

/* 0x15 - 0x1F free */

#define   IOP_TEST_A0        0x20     // Send 0xA0
#define   IOP_TEST_0A        0x21     // Send 0x0A
#define   IOP_VER_MIN        0x22     // Code Version Minor  ".YZ" (0-99)
#define   IOP_VER_MAJ        0x23     // Code Version Major "X."   (0-9)
#define   IOP_VER_DAY        0x24     // Code Version Day (0..31)
#define   IOP_VER_MON        0x25     // Code Version Month (1..12)
#define   IOP_VER_YR         0x26     // Code Version Year (0..99, base year 2000)
#define   IOP_VER_HW         0x27     // Hardware Config Version
#define   IOP_SERNO_L        0x28     // Unit Serial Number (LSB)
#define   IOP_SERNO_H        0x29     // Unit Serial Nubmer (MSB)

/* 0x2A - 0x3F free */

#define   IOP_AI1_ADC0_L     0x40     // AI1 Low ADC pt (LSB)
#define   IOP_AI1_ADC0_H     0x41     // AI1 Low ADC pt (MSB)
#define   IOP_AI1_CAL0_L     0x42     // AI1 Low Cal pt (LSB)
#define   IOP_AI1_CAL0_H     0x43     // AI1 Low Cal pt (MSB)
#define   IOP_AI1_ADC1_L     0x44     // AI1 Hi ADC pt (LSB)
#define   IOP_AI1_ADC1_H     0x45     // AI1 Hi ADC pt (MSB)
#define   IOP_AI1_CAL1_L     0x46     // AI1 Hi Cal pt (LSB)
#define   IOP_AI1_CAL1_H     0x47     // AI1 Hi Cal pt (MSB)

#define   IOP_AI2_ADC0_L     0x48     // AI2 Low ADC pt (LSB)
#define   IOP_AI2_ADC0_H     0x49     // AI2 Low ADC pt (MSB)
#define   IOP_AI2_CAL0_L     0x4A     // AI2 Low Cal pt (LSB)
#define   IOP_AI2_CAL0_H     0x4B     // AI2 Low Cal pt (MSB)
#define   IOP_AI2_ADC1_L     0x4C     // AI2 Hi ADC pt (LSB)
#define   IOP_AI2_ADC1_H     0x4D     // AI2 Hi ADC pt (MSB)
#define   IOP_AI2_CAL1_L     0x4E     // AI2 Hi Cal pt (LSB)
#define   IOP_AI2_CAL1_H     0x4F     // AI2 Hi Cal pt (MSB)

#define   IOP_AI3_ADC0_L     0x50     // AI3 Low ADC pt (LSB)
#define   IOP_AI3_ADC0_H     0x51     // AI3 Low ADC pt (MSB)
#define   IOP_AI3_CAL0_L     0x52     // AI3 Low Cal pt (LSB)
#define   IOP_AI3_CAL0_H     0x53     // AI3 Low Cal pt (MSB)
#define   IOP_AI3_ADC1_L     0x54     // AI3 Hi ADC pt (LSB)
#define   IOP_AI3_ADC1_H     0x55     // AI3 Hi ADC pt (MSB)
#define   IOP_AI3_CAL1_L     0x56     // AI3 Hi Cal pt (LSB)
#define   IOP_AI3_CAL1_H     0x57     // AI3 Hi Cal pt (MSB)

#define   IOP_AI4_ADC0_L     0x58     // AI4 Low ADC pt (LSB)
#define   IOP_AI4_ADC0_H     0x59     // AI4 Low ADC pt (MSB)
#define   IOP_AI4_CAL0_L     0x5A     // AI4 Low Cal pt (LSB)
#define   IOP_AI4_CAL0_H     0x5B     // AI4 Low Cal pt (MSB)
#define   IOP_AI4_ADC1_L     0x5C     // AI4 Hi ADC pt (LSB)
#define   IOP_AI4_ADC1_H     0x5D     // AI4 Hi ADC pt (MSB)
#define   IOP_AI4_CAL1_L     0x5E     // AI4 Hi Cal pt (LSB)
#define   IOP_AI4_CAL1_H     0x5F     // AI4 Hi Cal pt (MSB)

#define   IOP_AI5_ADC0_L     0x60     // AI5 Low ADC pt (LSB)
#define   IOP_AI5_ADC0_H     0x61     // AI5 Low ADC pt (MSB)
#define   IOP_AI5_CAL0_L     0x62     // AI5 Low Cal pt (LSB)
#define   IOP_AI5_CAL0_H     0x63     // AI5 Low Cal pt (MSB)
#define   IOP_AI5_ADC1_L     0x64     // AI5 Hi ADC pt (LSB)
#define   IOP_AI5_ADC1_H     0x65     // AI5 Hi ADC pt (MSB)
#define   IOP_AI5_CAL1_L     0x66     // AI5 Hi Cal pt (LSB)
#define   IOP_AI5_CAL1_H     0x67     // AI5 Hi Cal pt (MSB)

#define   IOP_AI6_ADC0_L     0x68     // AI6 Low ADC pt (LSB)
#define   IOP_AI6_ADC0_H     0x69     // AI6 Low ADC pt (MSB)
#define   IOP_AI6_CAL0_L     0x6A     // AI6 Low Cal pt (LSB)
#define   IOP_AI6_CAL0_H     0x6B     // AI6 Low Cal pt (MSB)
#define   IOP_AI6_ADC1_L     0x6C     // AI6 Hi ADC pt (LSB)
#define   IOP_AI6_ADC1_H     0x6D     // AI6 Hi ADC pt (MSB)
#define   IOP_AI6_CAL1_L     0x6E     // AI6 Hi Cal pt (LSB)
#define   IOP_AI6_CAL1_H     0x6F     // AI6 Hi Cal pt (MSB)

#define   IOP_AI7_ADC0_L     0x70     // AI7 Low ADC pt (LSB)
#define   IOP_AI7_ADC0_H     0x71     // AI7 Low ADC pt (MSB)
#define   IOP_AI7_CAL0_L     0x72     // AI7 Low Cal pt (LSB)
#define   IOP_AI7_CAL0_H     0x73     // AI7 Low Cal pt (MSB)
#define   IOP_AI7_ADC1_L     0x74     // AI7 Hi ADC pt (LSB)
#define   IOP_AI7_ADC1_H     0x75     // AI7 Hi ADC pt (MSB)
#define   IOP_AI7_CAL1_L     0x76     // AI7 Hi Cal pt (LSB)
#define   IOP_AI7_CAL1_H     0x77     // AI7 Hi Cal pt (MSB)

#define   IOP_AI8_ADC0_L     0x78     // AI8 Low ADC pt (LSB)
#define   IOP_AI8_ADC0_H     0x79     // AI8 Low ADC pt (MSB)
#define   IOP_AI8_CAL0_L     0x7A     // AI8 Low Cal pt (LSB)
#define   IOP_AI8_CAL0_H     0x7B     // AI8 Low Cal pt (MSB)
#define   IOP_AI8_ADC1_L     0x7C     // AI8 Hi ADC pt (LSB)
#define   IOP_AI8_ADC1_H     0x7D     // AI8 Hi ADC pt (MSB)
#define   IOP_AI8_CAL1_L     0x7E     // AI8 Hi Cal pt (LSB)
#define   IOP_AI8_CAL1_H     0x7F     // AI8 Hi Cal pt (MSB)




/*** SPI Global Values ***/
_EXTRN_  BYTE   iop_run;          // 1=IOP Task runs, 0=stop
_EXTRN_  PID    iop_taskpid;      // ID for IOP task
_EXTRN_  BYTE   nv_iop_period;    // How often to poll IOP (x10msec) */
_EXTRN_  BYTE   nv_iop_verbose;   // how much debug to show 0=none, 1=normal, 2=more
_EXTRN_  BYTE   nv_iop_saddr;     // SPI Start Addr (test mode)
_EXTRN_  BYTE   nv_iop_bcnt;      // SPI Byte Count (test mode)
_EXTRN_  BYTE   iop_cmd_act;      // special Cmd action (0=idle)
   #define   IOP_IDLE_CMD        0x00    // No Special cmd, get normal status
   #define   IOP_GETVER_CMD      0x01    // Get SW Version data
   #define   IOP_GETSTAT_CMD     0x02    // Get Status Reg
   #define   IOP_GETCAL_CMD      0x03    // Get CAL data 
   #define   IOP_READ_CMD        0x20    // General Read CMD
   #define   IOP_WRITE_CMD       0x21    // General Write CMD
_EXTRN_  BYTE   iop_cmd_addr;
_EXTRN_  BYTE   iop_cmd_cnt;

_EXTRN_  BYTE   iop_cal_ch;      // CAL Select 1..8
_EXTRN_  BYTE   iop_cal_sel;     // CAL 0=Low, 1=High
_EXTRN_  WORD   iop_cal_adc;     // Value to Read/Write

_EXTRN_  BYTE   spi_err;       // SPI Comm Error
   #define  SPI_ERR_OK        0      // no error
   #define  SPI_ERR_TMOUT     1      // Timeout Error

_EXTRN_ DID   iop_Ser_DID;           // Serial UART1 device ID (after open)
_EXTRN_  BYTE  iop_tty_enb;       // 1=TTY mode enabled


/*** IOP Function Prototypes ***/
int iop_init(DID prtdev);
PROCESS  iop_task(DID  prtdev,  DID  serdev);
void iop_shw_stat(DID prtdev);
void  IOP_Cmd_setup(void);
COMMAND  x_iop_cmd(
    struct shvars *   Shl,
    DID     stdin,
    DID     stdout,
    DID     stderr,
    WORD    nargs,
    char *   args[]
);
void iop_shw_ver(void);
void iop_shw_cal(void);
int iop_do_cal(
    DID prtdev,
    BYTE ch,   // Channel 1-8
    BYTE sel,  // Select 0/1
    WORD adc   // ADC 0-4095
    );
int iop_read(
    BYTE addr,
    BYTE cnt  
    );
int iop_write_byte(
    BYTE addr,
    BYTE val
    );
int iop_write_word(
    BYTE addr,
    WORD val
    );
int iop_cmd_busy(void);
void iop_shw_timeout(DID prtdev);
int iop_set_dout(BYTE val);


#undef  _EXTRN_

/* endi IOP.H */
