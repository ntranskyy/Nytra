/* license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * kernel.ld - kernel linker script
 */

OUTPUT_FORMAT(elf32-i386)
ENTRY(entry)

SECTIONS
{
    . = 0x10000;

    .text : {
        *(.text.entry)
        *(.text*)
    }

    .rodata : { *(.rodata*) }
    .data   : { *(.data*) }

    .bss : {
        bssstart = .;
        *(.bss*)
        *(COMMON)
        bssend = .;
    }

    /DISCARD/ : {
        *(.comment)
        *(.note*)
        *(.eh_frame*)
    }
}
