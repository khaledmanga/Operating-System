BUILD = build

NASM = nasm
CC = gcc
LD = ld
OBJCOPY = objcopy

.PHONY: all run clean

all: $(BUILD)/os.img

$(BUILD):
	mkdir -p $(BUILD)

# Stage 1
$(BUILD)/stage1.bin: boot/stage1.asm | $(BUILD)
	$(NASM) -f bin $< -o $@

# Stage 2
$(BUILD)/stage2.bin: boot/stage2.asm $(BUILD)/kernel_padded.bin | $(BUILD)
	size=$$(stat -c '%s' $(BUILD)/kernel_padded.bin); \
	sectors=$$((size / 512)); \
	$(NASM) -f bin -DKERNEL_SECTORS=$$sectors $< -o $@

# Kernel object
$(BUILD)/kernel.o: kernel/kernel.c utils/print.h | $(BUILD)
	$(CC) -m32 \
		-masm=intel \
		-ffreestanding \
		-fno-pie \
		-ffunction-sections \
		-fno-stack-protector \
		-fno-asynchronous-unwind-tables \
		-fno-unwind-tables \
		-c $< -o $@

# Interrupt objects
$(BUILD)/idt.o: interrupts/idt.c interrupts/idt.h interrupts/isr.h | $(BUILD)
	$(CC) -m32 \
		-ffreestanding \
		-fno-pie \
		-fno-stack-protector \
		-fno-asynchronous-unwind-tables \
		-fno-unwind-tables \
		-c $< -o $@

$(BUILD)/exception.o: interrupts/exception.c interrupts/exception.h | $(BUILD)
	$(CC) -m32 \
		-ffreestanding \
		-fno-pie \
		-fno-stack-protector \
		-fno-asynchronous-unwind-tables \
		-fno-unwind-tables \
		-c $< -o $@

$(BUILD)/isr.o: interrupts/isr.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/logger.o: logger/logger.c logger/logger.h include/common.h | $(BUILD)
	$(CC) -m32 \
		-I. \
		-masm=intel \
		-ffreestanding \
		-fno-pie \
		-fno-stack-protector \
		-fno-asynchronous-unwind-tables \
		-fno-unwind-tables \
		-c $< -o $@

# Link kernel
$(BUILD)/kernel.elf: $(BUILD)/entry.o $(BUILD)/kernel.o $(BUILD)/idt.o $(BUILD)/exception.o $(BUILD)/isr.o $(BUILD)/logger.o kernel/linker.ld
	$(LD) -m elf_i386 \
		-T kernel/linker.ld \
		-o $@ \
		$(BUILD)/entry.o \
		$(BUILD)/kernel.o \
		$(BUILD)/idt.o \
		$(BUILD)/exception.o \
		$(BUILD)/isr.o \
		$(BUILD)/logger.o

# Convert ELF to raw binary
$(BUILD)/kernel.bin: $(BUILD)/kernel.elf
	$(OBJCOPY) -O binary $< $@

# Pad kernel to sector boundary
$(BUILD)/kernel_padded.bin: $(BUILD)/kernel.bin
	cp $< $@
	size=$$(stat -c '%s' $@); \
	padded=$$(( (size + 511) / 512 * 512 )); \
	truncate -s $$padded $@

# Kernel entry
$(BUILD)/entry.o: boot/entry.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

# Create disk image
$(BUILD)/os.img: \
	$(BUILD)/stage1.bin \
	$(BUILD)/stage2.bin \
	$(BUILD)/kernel_padded.bin
	cat $^ > $@

# Run OS
run: $(BUILD)/os.img
	qemu-system-i386 -drive format=raw,file=$(BUILD)/os.img

# Inspect kernel
inspect: $(BUILD)/kernel.elf
	readelf -h $<
	readelf -S $<
	readelf -l $<

# Clean
clean:
	rm -rf $(BUILD)
