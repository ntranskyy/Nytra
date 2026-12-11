#!/bin/sh
set -e

cflags="-m32 -march=i386 -std=gnu11 -O2 -Wall -Wextra -ffreestanding
-fno-builtin -fno-pic -fno-pie -fno-stack-protector -fno-asynchronous-unwind-tables
-fno-unwind-tables -nostdlib -Iinclude"

rm -rf build
mkdir -p build

for f in $(find arch drivers kernel lib -name '*.c'); do
    o=build/${f%.c}.o
    mkdir -p ${o%/*}
    gcc $cflags -c $f -o $o
done

for f in $(find arch -name '*.asm' ! -path 'arch/x86/boot/*'); do
    o=build/${f%.asm}.o
    mkdir -p ${o%/*}
    nasm -f elf32 $f -o $o
done

ld -m elf_i386 -T arch/x86/kernel/kernel.ld --oformat binary -o build/kernel.bin $(find build -name '*.o')
nasm -f bin -dkernelsectors=$(( ($(stat -c%s build/kernel.bin) + 511) / 512 )) \
     -o build/bootsect.bin arch/x86/boot/bootsect.asm
cat build/bootsect.bin build/kernel.bin > build/nytra.img
truncate -s %512 build/nytra.img
