; Assembly file for context (registers) actions

READ_PERIPHERAL_REG:
    MOV R0, #0    ; init read reg
    MOV R1, #0x1234  ; reg address
    LD R2, [R1]