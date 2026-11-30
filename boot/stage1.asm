[BITS 16]
[ORG 0x7C00]

start:
    XOR AX, AX
    MOV DS, AX
    MOV ES, AX

    MOV SS, AX
    MOV SP, 0x7C00
    CLD

    MOV [BOOT_DRIVE], DL

    MOV AX, 0x0003
    INT 0x10

    MOV SI, message
    CALL print

load_stage_2:
    MOV AH, 0x02
    MOV AL, 0x01

    ; setup CHS
    MOV CH, 0x00
    MOV DH, 0x00
    MOV CL, 0x02
    
    MOV DL, [BOOT_DRIVE]

    MOV BX, 0x8000
    INT 0x13

    JC disk_error

    JMP 0x0000:0x8000

halt:
    CLI
    HLT
    JMP halt

disk_error:
    MOV SI, error_message
    CALL print
    JMP halt

print:
    LODSB
    OR AL, AL
    JZ .done

    MOV AH, 0x0E
    XOR BH, BH
    PUSH SI
    INT 0x10
    POP SI

    JMP print

.done:
    RET

BOOT_DRIVE  db 0
message db 'Stage 1: Loading stage 2 ...', 13, 10, 0
error_message db 'Disk read error!', 0

times 510 - ($ - $$) db 0
dw 0xAA55
