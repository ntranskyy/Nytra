# Nytra

A small 32 bit operating system for x86 written in C and NASM

## what works

- boot sector with E820 memory map
- GDT and IDT
- physical page allocator
- protected mode

## build

```
./build.sh
```

Needs `nasm` and `gcc`

## run

```
./build.sh run
```

## clean

```
./build.sh clean
```

## License

GPL-2.0-only, See LICENSE file
