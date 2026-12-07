BUILD = build

NASM = nasm
CC = gcc
LD = ld
OBJCOPY = objcopy
AR = ar

CFLAGS = -m32 \
		 -masm=intel \
		 -ffreestanding \
		 -fno-pie \
		 -fno-stack-protector \
		 -fno-asynchronous-unwind-tables \
		 -fno-unwind-tables \
		 -Iinclude

LIBK_CFLAGS = $(CFLAGS) -fno-builtin -Wall -Wextra
LIBK_OBJECTS = \
	$(BUILD)/libk/memory.o \
	$(BUILD)/libk/string.o \
	$(BUILD)/libk/format.o

.PHONY: all run clean inspect libk

all:
	mkdir -p $(BUILD)
	$(NASM) -f bin boot/stage1.asm -o $(BUILD)/stage1.bin
	$(NASM) -f elf32 src/arch/x86/boot.asm -o $(BUILD)/boot.o
	$(NASM) -f elf32 src/arch/x86/irq.asm -o $(BUILD)/irq.o
	$(NASM) -f elf32 src/arch/x86/gdt.asm -o $(BUILD)/gdt_asm.o
	$(NASM) -f elf32 include/arch/x86/tss.asm -o $(BUILD)/tss_asm.o
	$(NASM) -f elf32 include/arch/x86/user_mode.asm -o $(BUILD)/user_mode.o
	$(NASM) -f elf32 src/arch/x86/syscall.asm -o $(BUILD)/syscall.o
	$(NASM) -f elf32 src/arch/x86/user_program.asm -o $(BUILD)/user_program.o
	$(CC) $(CFLAGS) -ffunction-sections -c src/kernel/kernel.c -o $(BUILD)/kernel.o
	$(CC) $(CFLAGS) -c src/kernel/process/user_memory.c -o $(BUILD)/user_memory.o
	$(CC) $(LIBK_CFLAGS) -c libk/memory.c -o $(BUILD)/memory.o
	$(CC) $(CFLAGS) -c src/arch/x86/gdt.c -o $(BUILD)/gdt.o
	$(CC) $(CFLAGS) -c src/arch/x86/tss.c -o $(BUILD)/tss.o
	$(CC) $(CFLAGS) -c src/arch/x86/syscall.c -o $(BUILD)/syscall_c.o
	$(CC) $(CFLAGS) -c src/kernel/heap.c -o $(BUILD)/heap.o
	$(CC) $(CFLAGS) -c src/kernel/tty.c -o $(BUILD)/tty.o
	$(CC) $(CFLAGS) -c src/kernel/logger.c -o $(BUILD)/logger.o
	$(CC) $(CFLAGS) -c src/arch/x86/pmm.c -o $(BUILD)/pmm.o
	$(CC) $(CFLAGS) -c src/arch/x86/virtual_memory.c -o $(BUILD)/virtual_memory.o
	$(CC) $(CFLAGS) -c src/drivers/vga.c -o $(BUILD)/vga.o
	$(CC) $(CFLAGS) -c src/drivers/ps2_keyboard.c -o $(BUILD)/ps2_keyboard.o
	$(CC) $(CFLAGS) -c src/arch/x86/io.c -o $(BUILD)/io.o
	$(CC) $(CFLAGS) -c src/arch/x86/idt.c -o $(BUILD)/idt.o
	$(CC) $(CFLAGS) -c src/arch/x86/exception.c -o $(BUILD)/exception.o
	$(CC) $(CFLAGS) -c src/arch/x86/irq.c -o $(BUILD)/irq_c.o
	$(CC) $(CFLAGS) -c src/arch/x86/pic.c -o $(BUILD)/pic.o
	$(CC) $(CFLAGS) -c src/arch/x86/irr.c -o $(BUILD)/irr.o
	$(CC) $(CFLAGS) -c src/arch/x86/imr.c -o $(BUILD)/imr.o
	$(CC) $(CFLAGS) -c src/arch/x86/pit.c -o $(BUILD)/pit.o
	$(LD) -m elf_i386 -T linker.ld -o $(BUILD)/kernel.elf \
		$(BUILD)/boot.o \
		$(BUILD)/gdt_asm.o \
		$(BUILD)/tss_asm.o \
		$(BUILD)/user_mode.o \
		$(BUILD)/syscall.o \
		$(BUILD)/user_program.o \
		$(BUILD)/kernel.o \
		$(BUILD)/user_memory.o \
		$(BUILD)/memory.o \
		$(BUILD)/gdt.o \
		$(BUILD)/tss.o \
		$(BUILD)/syscall_c.o \
		$(BUILD)/heap.o \
		$(BUILD)/tty.o \
		$(BUILD)/logger.o \
		$(BUILD)/pmm.o \
		$(BUILD)/virtual_memory.o \
		$(BUILD)/vga.o \
		$(BUILD)/ps2_keyboard.o \
		$(BUILD)/io.o \
		$(BUILD)/idt.o \
		$(BUILD)/exception.o \
		$(BUILD)/irq.o \
		$(BUILD)/irq_c.o \
		$(BUILD)/pic.o \
		$(BUILD)/irr.o \
		$(BUILD)/imr.o \
		$(BUILD)/pit.o
	$(OBJCOPY) -O binary $(BUILD)/kernel.elf $(BUILD)/kernel.bin
	cp $(BUILD)/kernel.bin $(BUILD)/kernel_padded.bin
	size=$$(stat -c '%s' $(BUILD)/kernel_padded.bin); \
	padded=$$(( (size + 511) / 512 * 512 )); \
	truncate -s $$padded $(BUILD)/kernel_padded.bin
	size=$$(stat -c '%s' $(BUILD)/kernel_padded.bin); \
	sectors=$$((size / 512)); \
	$(NASM) -f bin -I src/arch/x86/ -DKERNEL_SECTORS=$$sectors boot/stage2.asm -o $(BUILD)/stage2.bin
	cat $(BUILD)/stage1.bin $(BUILD)/stage2.bin $(BUILD)/kernel_padded.bin > $(BUILD)/os.img

run: all
	qemu-system-i386 -drive format=raw,file=$(BUILD)/os.img

inspect: all
	readelf -h $(BUILD)/kernel.elf
	readelf -S $(BUILD)/kernel.elf
	readelf -l $(BUILD)/kernel.elf

$(BUILD)/libk:
	mkdir -p $(BUILD)/libk

$(BUILD)/libk/memory.o: libk/memory.c | $(BUILD)/libk
	$(CC) $(LIBK_CFLAGS) -c $< -o $@

$(BUILD)/libk/string.o: libk/string.c | $(BUILD)/libk
	$(CC) $(LIBK_CFLAGS) -c $< -o $@

$(BUILD)/libk/format.o: libk/format.c | $(BUILD)/libk
	$(CC) $(LIBK_CFLAGS) -c $< -o $@

$(BUILD)/libk.a: $(LIBK_OBJECTS)
	$(AR) rcs $@ $^

libk: $(BUILD)/libk.a

clean:
	rm -rf $(BUILD)
