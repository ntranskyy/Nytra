# Nytra

A small 32 bit operating system for x86 written in C and NASM

## what works

- boot sector with E820 memory map
- GDT and IDT
- protected mode and paging
- physical page allocator and heap
- irq , pit , keyboard

## build

```
./build.sh
```

Needs `nasm` and `gcc`

## run

```
qemu-system-i386 -drive format=raw,file=build/nytra.img
```

## License

GPL-2.0-only, See LICENSE file
