.include "m16def.inc"

.org 0x00
rjmp MAIN

MAIN:
    ldi r16, 0x00
    out DDRC, r16         ; Port C input

    ldi r16, 0xFF
    out DDRB, r16         ; Port B output

LOOP:
    in r16, PINC          ; Read Port C
    com r16               ; ?? Fix: invert active LOW inputs
    andi r16, 0x0F        ; Keep lower nibble
    lsl r16               ; Shift left 4 times
    lsl r16
    lsl r16
    lsl r16
    out PORTB, r16
    rjmp LOOP