[BITS 16]

%define MEMORY_MAP_ADDRESS 0x5000

global memory_map_detect

memory_map_detect:
    pushad
    push ds
    push es

    xor ax, ax
    mov ds, ax
    mov es, ax

    mov dword [MEMORY_MAP_ADDRESS], 0
    mov di, MEMORY_MAP_ADDRESS + 4
    xor ebx, ebx

e820_loop:
    cmp dword [MEMORY_MAP_ADDRESS], 32
    jae .done

    mov eax, 0xE820
    mov edx, 0x534D4150
    mov ecx, 24

    mov dword [es:di + 20], 1
    int 0x15

    jc .done

    cmp eax, 0x534D4150
    jne .done

    cmp ecx, 20
    jb .done

    inc dword [MEMORY_MAP_ADDRESS]
    add di, 24

    test ebx, ebx
    jnz e820_loop

.done:
    pop es
    pop ds
    popad
    ret