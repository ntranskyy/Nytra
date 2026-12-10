#!/bin/sh
set -e

if [ "$1" = clean ]; then
    rm -rf build
    exit
fi

cflags="-m32 -march=i386 -std=gnu11 -O2 -Wall -Wextra -ffreestanding
-fno-builtin -fno-pic -fno-pie -fno-stack-protector -fno-asynchronous-unwind-tables
-fno-unwind-tables -nostdlib -Iinclude"

rm -rf build
mkdir -p build

for f in kernel/main.c kernel/mm/pmm.c kernel/mm/paging.c kernel/mm/heap.c drivers/tty/vga.c \
         arch/x86/kernel/gdt.c arch/x86/kernel/idt.c arch/x86/kernel/interrupt.c; do
    gcc $cflags -c $f -o build/$(basename $f .c).o
done

for f in arch/x86/kernel/entry.asm arch/x86/kernel/gdtflush.asm arch/x86/kernel/isr.asm; do
    nasm -f elf32 $f -o build/$(basename $f .asm).o
done

ld -m elf_i386 -T arch/x86/kernel/kernel.ld --oformat binary -o build/kernel.bin build/*.o
nasm -f bin -dkernelsectors=$(( ($(stat -c%s build/kernel.bin) + 511) / 512 )) \
     -o build/bootsect.bin arch/x86/boot/bootsect.asm
cat build/bootsect.bin build/kernel.bin > build/nytra.img
truncate -s %512 build/nytra.img

if [ "$1" = run ]; then
    exec qemu-system-i386 -drive format=raw,file=build/nytra.img
fi
