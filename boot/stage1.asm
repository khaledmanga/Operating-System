[BITS 16]
[ORG 0x7C00]

start:
    MOV AX, 0x00
    MOV DS, AX
    MOV ES, AX
    MOV SS, AX
    MOV SP, 0x7C00
    CLD

    MOV [BOOT_DRIVE], DL
    MOV SI, message
    CALL print
    JMP load_stage_2

halt:
    CLI
    HLT
    JMP halt

load_stage_2:
    MOV SI, DAP
    MOV AH, 0x42
    MOV DL, [BOOT_DRIVE]
    INT 0x13
    JC disk_error

    MOV DL, [BOOT_DRIVE]
    JMP 0x0000:0x8000

disk_error:
    MOV SI, disk_error_msg
    CALL print
    JMP halt

print:
    LODSB
    OR AL, AL
    JZ .done

    MOV AH, 0x0E
    MOV BH, 0x00
    INT 0x10

    JMP print

.done:
    RET

DAP:
    DB 0x10
    DB 0x00
    DW 1
    DW 0x8000
    DW 0x0000
    DQ 1

BOOT_DRIVE db 0

message db 'Stage 1: Loading stage 2 ...', 13, 10, 0
disk_error_msg db 'Disk read error', 13, 10, 0

times 510 - ($ - $$) db 0
dw 0xAA55