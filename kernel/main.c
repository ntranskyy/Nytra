/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * main.c - kernel entry point
 */

#include <nytra/arch/gdt.h>
#include <nytra/arch/interrupt.h>
#include <nytra/kprintf.h>
#include <nytra/mm/paging.h>
#include <nytra/mm/pmm.h>
#include <nytra/drivers/vga.h>

void kmain(void)
{
    vgaclear();
    kprintf("Nytra 0.0.1\n");

    gdtinit();
    idtinit();
    meminit();
    paginginit();

    // shit
     // *(volatile u32 *)0x20000000 = 1;

    kprintf("memory: %u kib total, %u kib free\n", memtotal(), memfree());

    for (;;)
        asm volatile("cli; hlt");
}
