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
$(BUILD)/stage2.bin: boot/stage2.asm | $(BUILD)
	$(NASM) -f bin $< -o $@

# Kernel object
$(BUILD)/kernel.o: kernel/kernel.c | $(BUILD)
	$(CC) -m32 \
		-ffreestanding \
		-fno-pie \
		-ffunction-sections \
		-fno-stack-protector \
		-fno-asynchronous-unwind-tables \
		-fno-unwind-tables \
		-c $< -o $@

# Link kernel
$(BUILD)/kernel.elf: $(BUILD)/entry.o $(BUILD)/kernel.o kernel/linker.ld
	$(LD) -m elf_i386 \
		-T kernel/linker.ld \
		-o $@ \
		$(BUILD)/entry.o \
		$(BUILD)/kernel.o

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
