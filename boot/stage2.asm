[BITS 16]
[ORG 0x8000]

start:
    MOV AX, 0x00
    MOV DS, AX
    MOV ES, AX
    MOV SS, AX
    MOV SP, 0x8000
    CLD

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
    MOV AH, 0x42
    MOV DL, [BOOT_DRIVE]
    INT 0x13
    JC disk_error

    MOV SI, success_message
    CALL print

    CLI
    IN AL, 0x92
    OR AL, 2
    OUT 0x92, AL

    call memory_map_detect

    LGDT[gdt_descriptor]
    
    MOV EAX, CR0
    OR EAX, 1
    MOV CR0, EAX

    JMP 0x08:init_pm

halt:
    CLI
    HLT
    JMP halt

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
    JC disk_error

    JMP print

.done:
    RET

gdt_start:
    DQ 0x00
gdt_code:
    DW 0xFFFF, 0x0000
    DB 0x00, 10011010b, 11001111b, 0x00
gdt_data:
    DW 0xFFFF, 0x0000
    DB 0x00, 10010010b, 11001111b, 0x00
gdt_end:

gdt_descriptor:
    DW gdt_end - gdt_start - 1
    DD gdt_start

DAP:
    DB 0x10
    DB 0x00
    DW KERNEL_SECTORS
    DW 0x0000
    DW 0x1000
    DQ 2

[BITS 32]
init_pm:
    MOV AX, 0x10
    MOV DS, AX
    MOV ES, AX
    MOV SS, AX
    MOV FS, AX
    MOV GS, AX

    MOV EBP, 0x90000
    MOV ESP, EBP

    JMP 0x08:0x10000

BOOT_DRIVE db 0  
message db 'Stage 2: Loading kernel ...', 13, 10, 0
success_message db 'Loading kernel successfully', 13, 10, 0
disk_error_msg db 'Disk read error', 13, 10, 0

%include "memory_map.asm"

times 512 - ($ - $$) db 0