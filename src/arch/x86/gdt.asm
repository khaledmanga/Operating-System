BITS 32

section .text

global gdt_load

gdt_load:
    mov eax, [esp + 4]
    lgdt [eax]

    push dword 0x08
    push dword .reload_cs
    retf

.reload_cs:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    ret
