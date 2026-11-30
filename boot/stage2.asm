[BITS 16]
[ORG 0x8000]

start:
    XOR AX, AX
    MOV DS, AX
    MOV ES, AX
    CLD

    MOV SS, AX
    MOV SP, 0x8000

    MOV [BOOT_DRIVE], DL

    MOV SI, message
    CALL print

load_kernel:
    MOV BX, 0x55AA
    MOV AH, 0x41
    MOV DL, [BOOT_DRIVE]
    INT 0x13

    JC disk_error
    CMP BX, 0xAA55
    JNE disk_error
    TEST CX, 1
    JZ disk_error

    MOV SI, DAP
    MOV DL, [BOOT_DRIVE]
    MOV AH, 0x42
    INT 0x13

    JC disk_error

    MOV SI, success_message
    CALL print

    CLI
    IN AL, 0x92
    OR AL, 2
    OUT 0x92, AL

    LGDT [gdt_descriptor]

    MOV EAX, CR0
    OR EAX, 1
    MOV CR0, EAX

    JMP 0x08:init_pm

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

gdt_start:
    dq 0x0

gdt_code:
    dw 0xFFFF, 0x0000
    db 0x00, 10011010b, 11001111b, 0x00

gdt_data:
    dw 0xFFFF, 0x0000
    db 0x00, 10010010b, 11001111b, 0x00

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

[BITS 32]
init_pm:
    MOV AX, 0x10
    MOV DS, AX
    MOV SS, AX
    MOV ES, AX
    MOV FS, AX
    MOV GS, AX

    MOV EBP, 0x90000
    MOV ESP, EBP

    JMP 0x10000

DAP:
    db 0x10
    db 0
    dw 1
    dw 0x0000
    dw 0x1000
    dq 2

BOOT_DRIVE db 0

success_message db 'Kernel loaded at 0x10000!', 13, 10, 0
message         db 'Stage 2: Loading kernel ...', 13, 10, 0
error_message   db 'Disk read error!', 0

times 512 - ($ - $$) db 0
