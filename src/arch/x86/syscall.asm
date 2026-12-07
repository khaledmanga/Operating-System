BITS 32

section .text

extern syscall_handler
global syscall_stub

syscall_stub:
    cld
    pusha
    mov ebp, esp

    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    and esp, 0xFFFFFFF0
    sub esp, 12
    push dword [ebp + 28]
    call syscall_handler
    mov [ebp + 28], eax
    mov esp, ebp

    mov ax, 0x2B
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    popa
    iretd
