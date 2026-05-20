.include "m16def.inc"

.org 0x00
rjmp MAIN

MAIN:
    ; Configure ports
    ldi r16, 0x00
    out DDRC, r16        ; Port C as input (switches)

    ldi r16, 0xFF
    out DDRB, r16        ; Port B as output (LEDs)

LOOP:
    in r16, PINC         ; Read switches from Port C
    com r16              ; ?? Complement (invert all bits)
    out PORTB, r16       ; Send to Port B (LEDs)
    rjmp LOOP            ; Repeat forever