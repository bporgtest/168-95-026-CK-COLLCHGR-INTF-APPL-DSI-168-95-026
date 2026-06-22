/*
|-----------------------------------------
|   TIME.H - defines for TIME.C
|-----------------------------------------
*/

// *** Global Values ***
// Values defined here are owned by RTC.C module and
// are "extern" to other modules.
//
#ifdef  TIME_C
  #define   _EXTRN_          // inside TIME.C
#else
  #define   _EXTRN_  extern  // all other modules
#endif

#define  TIME_TEST   0    // 1=include extra test routines

#define  TIME_1970_SECS    (2208988800L)    // # of seconds from Jan 1 1900 to Jan 1 1970

typedef struct {
  int  tm_sec;     /* seconds after the minute:  0..59 */
  int  tm_min;     /* minutes after the hour:   0..59 */
  int  tm_hour;    /* hours after midnight:  0..23 */
  int  tm_mday;    /* day of month:  1..31 */
  int  tm_mon;     /* months since January:  0..11 */
  int  tm_year;    /* years since 1900: 0..136 */
} TM;

_EXTRN_ PID time_sync_taskpid;      /* Process ID for Time Sync task */
_EXTRN_ BYTE time_sync_run;         /* 1=time sync task is running, 0=stop */

/** Function Prototypes **/
int time_init(DID prtdev, WORD period);   
void time_update(DID prtdev, DWORD secs);
PROCESS  time_sync_task(DID  prtdev, WORD period);   
int time_sync(DID prtdev);
TM sec_to_tm (DWORD secs);
DWORD tm_to_sec (TM tm_val);
TM  rtc_read(void);
void rtc_write(TM time);
void  rtc_add_cmds(void);
void shw_time(DID prtdev, char *nam, DWORD secs);
void gettime(DID prtdev);
void settime(DID prtdev, DWORD time);
void time_add_cmds(void);  /* add GETTIME & SETTIME cmd */

#undef  _EXTRN_

//
// end time.h
//
