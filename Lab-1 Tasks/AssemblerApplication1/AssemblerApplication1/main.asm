LDI R20, 10      ; COUNT = 10
CLR R21          ; SUM = 0
CLR R22          ; i = 0 (counter)

LOOP:
INC R22          ; i = i + 1
ADD R21, R22     ; SUM = SUM + i
CP R22, R20      ; compare i with COUNT
BRNE LOOP        ; repeat until i = COUNT

; Final SUM stored in R21