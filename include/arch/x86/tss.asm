
global tss_load

tss_load:
    mov ax, 0x18
    ltr ax
    ret
