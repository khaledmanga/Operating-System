[BITS 32]

section .text.entry

global _start
extern kernel_main
extern __bss_start
extern __bss_end

_start:
    CLD

    MOV EDI, __bss_start
    MOV ECX, __bss_end
    SUB ECX, EDI
    XOR EAX, EAX
    REP STOSB

    CALL kernel_main

.halt:
    CLI
    HLT
    JMP .halt