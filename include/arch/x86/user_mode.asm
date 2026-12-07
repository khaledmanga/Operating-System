
global enter_user_mode

enter_user_mode:
    cli

    mov ecx, [esp + 4] ; User EIP
    mov edx, [esp + 8] ; User ESP

    mov ax, 0x2B
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    push 0x2B        ; User SS
    push edx         ; User ESP
    push dword 0x202 ; Reserved bit and IF; IOPL stays zero

    push 0x23        ; User CS
    push ecx         ; User EIP

    iretd
