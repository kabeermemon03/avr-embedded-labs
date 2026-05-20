; Task: Logical AND and OR between 0xFF and roll number 0x78

; Load values
LDI R16, 0xFF       ; Load 0xFF into R16
LDI R17, 0x78       ; Load roll number (120 decimal = 0x78) into R17

; AND operation
AND R16, R17        ; R16 = 0xFF & 0x78
MOV R5, R16         ; Store AND result in R5

; OR operation
LDI R16, 0xFF       ; Reload 0xFF
LDI R17, 0x78       ; Reload 0x78
OR  R16, R17        ; R16 = 0xFF | 0x78
MOV R6, R16         ; Store OR result in R6