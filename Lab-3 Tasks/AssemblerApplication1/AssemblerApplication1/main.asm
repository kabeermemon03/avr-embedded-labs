.include "m16def.inc"

.org 0x00
rjmp MAIN

MAIN:
    ; Configure port
    ldi r16, 0x04        ; 0000 0100 ? PA2 as output
    out DDRA, r16

LOOP:
    sbi PORTA, 2         ; Set PA2 HIGH (turn LED ON)
    rcall DELAY
    cbi PORTA, 2         ; Clear PA2 LOW (turn LED OFF)
    rcall DELAY
    rjmp LOOP

; Simple delay subroutine
DELAY:
    ldi r18, 250
D1: dec r18
    brne D1
    ret