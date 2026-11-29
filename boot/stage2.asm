[BITS 16]
[ORG 0x8000]

CODE_SEG equ 0x08
DATA_SEG equ 0x10

start:
    XOR AX, AX
    MOV DS, AX
    MOV ES, AX
    MOV SS, AX
    MOV SP, 0x7C00
    CLD

    MOV [BOOT_DRIVE], DL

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

    CLI
    LGDT [gdt_descriptor]

    MOV EAX, CR0
    OR EAX, 1
    MOV CR0, EAX

    JMP CODE_SEG:protected_mode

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

align 4

DAP:
    db 0x10
    db 0
    dw 1
    dw 0x0000
    dw 0x1000
    dq 2

gdt_start:
    dq 0x0000000000000000
    dq 0x00CF9A000000FFFF
    dq 0x00CF92000000FFFF
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

error_message db 'Kernel loading error!', 0

[BITS 32]

protected_mode:
    MOV AX, DATA_SEG
    MOV DS, AX
    MOV ES, AX
    MOV FS, AX
    MOV GS, AX
    MOV SS, AX

    MOV ESP, 0x90000

    MOV EAX, 0x10000
    JMP EAX

times 512 - ($ - $$) db 0

