
[BITS 32]

section .text

extern exception_handler
extern irq_handler

%macro isr_err_stub 1
global isr_stub_%+%1
isr_stub_%+%1:
    PUSH DWORD %1
    JMP isr_common
%endmacro

%macro isr_no_err_stub 1
global isr_stub_%+%1
isr_stub_%+%1:
    PUSH DWORD 0
    PUSH DWORD %1
    JMP isr_common
%endmacro

isr_no_err_stub 0
isr_no_err_stub 1
isr_no_err_stub 2
isr_no_err_stub 3
isr_no_err_stub 4
isr_no_err_stub 5
isr_no_err_stub 6
isr_no_err_stub 7
isr_err_stub    8
isr_no_err_stub 9
isr_err_stub    10
isr_err_stub    11
isr_err_stub    12
isr_err_stub    13
isr_err_stub    14
isr_no_err_stub 15
isr_no_err_stub 16
isr_err_stub    17
isr_no_err_stub 18
isr_no_err_stub 19
isr_no_err_stub 20
isr_err_stub    21
isr_no_err_stub 22
isr_no_err_stub 23
isr_no_err_stub 24
isr_no_err_stub 25
isr_no_err_stub 26
isr_no_err_stub 27
isr_no_err_stub 28
isr_err_stub    29
isr_err_stub    30
isr_no_err_stub 31

%macro irq_stub 1
global irq_stub_%+%1

irq_stub_%+%1:
    PUSH DWORD 0
    PUSH DWORD %1
    JMP irq_common
%endmacro

irq_stub 0
irq_stub 1
irq_stub 2
irq_stub 3
irq_stub 4
irq_stub 5
irq_stub 6
irq_stub 7
irq_stub 8
irq_stub 9
irq_stub 10
irq_stub 11
irq_stub 12
irq_stub 13
irq_stub 14
irq_stub 15

isr_common:
    CLD
    PUSHA
    MOV EBP, ESP

    AND ESP, 0xFFFFFFF0
    SUB ESP, 8

    LEA EAX, [EBP + 40]
    PUSH EAX
    PUSH DWORD [EBP + 36]
    PUSH DWORD [EBP + 32]

    CALL exception_handler

    MOV ESP, EBP

    POPA

    ADD ESP, 8

    IRETD

irq_common:
    CLD
    PUSHA
    MOV EBP, ESP

    AND ESP, 0xFFFFFFF0
    SUB ESP, 4

    PUSH DWORD [EBP + 32]
    CALL irq_handler

    MOV ESP, EBP

    POPA
    ADD ESP, 8

    IRETD

section .rodata

global isr_stub_table

isr_stub_table:
    %assign i 0
    %rep 32
        dd isr_stub_%+i
        %assign i i+1
    %endrep

global irq_stub_table

irq_stub_table:
    %assign i 0
    %rep 16
        dd irq_stub_%+i
        %assign i i + 1
    %endrep

