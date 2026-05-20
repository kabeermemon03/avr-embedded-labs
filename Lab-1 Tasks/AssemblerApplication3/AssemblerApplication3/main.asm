LDI R20, 10        ; Base count = 10
LDI R21, 120       ; Roll number (120 decimal)
ANDI R21, 0x01     ; Extract LSB of roll number
ADD R20, R21       ; R20 = 10 + LSB

CLR R7             ; SUM = 0
CLR R22            ; Counter i = 0

SUM_LOOP:
    INC R22            ; i = i + 1
    ADD R7, R22        ; SUM = SUM + i
    CP R22, R20        ; Compare i with N
    BRNE SUM_LOOP      ; Repeat until i = N

LSL R7                 ; SUM = SUM * 2

HERE: RJMP HERE        ; ?? ADD THIS (infinite loop to hold result)