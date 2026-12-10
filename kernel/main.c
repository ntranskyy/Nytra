/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * main.c - kernel entry point
 */

#include <nytra/gdt.h>
#include <nytra/interrupt.h>
#include <nytra/paging.h>
#include <nytra/pmm.h>
#include <nytra/vga.h>

void kmain(void)
{
    vgaclear();
    vgaputs("Nytra 0.0.1\n");

    gdtinit();
    idtinit();
    meminit();
    paginginit();

    // shit
     // *(volatile u32 *)0x20000000 = 1;

    vgaputs("memory: ");
    vgadec(memtotal());
    vgaputs(" kib total, ");
    vgadec(memfree());
    vgaputs(" kib free\n");

    for (;;)
        asm volatile("cli; hlt");
}
