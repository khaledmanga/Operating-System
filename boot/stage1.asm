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

    MOV SI, message

print:
    LODSB
    CMP AL, 0
    JE load_stage2

    MOV AH, 0x0E
    MOV BH, 0x00
    MOV BL, 0x07
    INT 0x10

    JMP print

load_stage2:
    XOR AH, AH
    MOV DL, [BOOT_DRIVE]
    INT 0x13

    MOV AH, 0x02
    MOV AL, 0x01
    MOV CH, 0x00
    MOV CL, 0x02
    MOV DH, 0x00
    MOV DL, [BOOT_DRIVE]
    MOV BX, 0x8000
    INT 0x13

    JC disk_error
    MOV DL, [BOOT_DRIVE]

    JMP 0x0000:0x8000

disk_error:
    MOV SI, error_message

print_error:
    LODSB
    CMP AL, 0
    JE halt

    MOV AH, 0x0E
    INT 0x10
    JMP print_error

halt:
    CLI
    HLT
    JMP halt

BOOT_DRIVE db 0

message db 'Stage 1: Loading Stage 2...', 13, 10, 0
error_message db 'Disk read error!', 0

times 510 - ($ - $$) db 0
dw 0xAA55
