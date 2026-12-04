ENTRY(_start)

SECTIONS
{
    . = 0x10000;
    __kernel_start = .;

    .text :
    {
        KEEP(*(.text.entry))
        *(.text*)
    }

    .rodata :
    {
        *(.rodata*)
    }

    .data :
    {
        *(.data*)
    }

    .bss :
    {
        . = ALIGN(16);
        __bss_start = .;

        *(COMMON)
        *(.bss*)

        __bss_end = .;
    }
    
     . = ALIGN(4096);
    __kernel_end = .;

    /DISCARD/ :
    {
        *(.comment*)
        *(.eh_frame*)
        *(.note*)
    }
}
