;********************************************************************************
;   tmr2_isr.asm   -   Interrupt Service Routine for Timer 2
;
;   This routine implements a simple 10msec time base counter.  It executes
;   every 10msec when Timer 2 counts down to 0.   It will simply increment
;   a global memory location  unsigned int _tclk.
;
;   Note:  The entire interrupt routine is included here.  It does not
;   call back a C interrupt task.   This works because the routine is 
;   very short.
;
;********************************************************************************

	.include "kernel.inc"

	.assume ADL=1
	.extern _tclk
	.extern _portb_img

	.def	_tmr2_isr

_tmr2_isr:
	KE_EnterISR
	
	;***    Blip PB5

;    LD      A,(_portb_img)
;	OR      A,010h     ;BLIP PB5
;	OUT0	(154),A

	;***	Increment 24-bit Counter value ***
	LD	BC,(_tclk)
	INC	BC
	LD	(_tclk),BC

	;***	Disable the interrupt by reading Tmr3 IIR
	in0	a, (TMR2_IIR)

;    LD      A,(_portb_img)   ;restore
;	OUT0	(154),A        
	KE_ExitISR

;  end