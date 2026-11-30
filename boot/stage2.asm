[BITS 16]
[ORG 0x8000]

start:
    XOR AX, AX
    MOV DS, AX
    MOV ES, AX
    CLD

    MOV SS, AX
    MOV SP, 0x8000

    MOV SI, message
    CALL print

halt:
    CLI
    HLT
    JMP halt

print:
    LODSB 
    OR AL, AL
    JZ .done

    MOV AH, 0x0E
    INT 0x10

    JMP print

.done:
    RET


message db 'Stage 2: Loading kernel ...', 13, 10, 0

times 512 - ($ - $$) db 0
