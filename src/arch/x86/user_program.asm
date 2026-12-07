BITS 32

section .text

global user_program_start
global user_program_end
global user_program_code_write_fault
global user_program_after_code_write
global user_program_kernel_read_fault
global user_program_after_kernel_read

%define USER_CODE_VADDR 0x40000000
%define USER_SYSCALL_PING 1
%define USER_SYSCALL_REPORT 2

user_program_start:
    mov eax, USER_SYSCALL_PING
    int 0x80

user_program_code_write_fault:
    mov byte [USER_CODE_VADDR], 0x90

user_program_after_code_write:
user_program_kernel_read_fault:
    mov eax, [0x00010000]

user_program_after_kernel_read:
    mov eax, USER_SYSCALL_REPORT
    int 0x80

.spin:
    jmp .spin

user_program_end:
