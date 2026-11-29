Build Assembly for stage1 and stage2
```bash
nasm -f bin boot/stage1.asm -o build/stage1.bin
nasm -f bin boot/stage2.asm -o build/stage2.bin
```

Build C file to Object file
```bash
gcc -m32 \
    -ffreestanding \
    -fno-pie \
    -fno-stack-protector \
    -fno-asynchronous-unwind-tables \
    -fno-unwind-tables \
    -c kernel/kernel.c \
    -o build/kernel.o
```

Build object file to ELF file
```bash
ld -m elf_i386 \
   -T kernel/linker.ld \
   -o build/kernel.elf \
   build/kernel.o
```

Transfer ELF file to binary file
```bash
objcopy -O binary build/kernel.elf build/kernel.bin
```

Padding kernel thành bội số 512 bytes
```bash
cp build/kernel.bin build/kernel_padded.bin

truncate -s 512 build/kernel_padded.bin
```

Ghép thành disk image
```bash
cat \
    build/stage1.bin \
    build/stage2.bin \
    build/kernel_padded.bin \
    > build/os.img
```

Chạy OS bằng QEMU
```bash
qemu-system-i386 -drive format=raw,file=build/os.img
```
