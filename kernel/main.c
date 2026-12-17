/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * main.c - kernel entry point
 */

#include <nytra/arch/gdt.h>
#include <nytra/arch/interrupt.h>
#include <nytra/arch/pic.h>
#include <nytra/drivers/ata.h>
#include <nytra/drivers/keyboard.h>
#include <nytra/drivers/pit.h>
#include <nytra/drivers/tty.h>
#include <nytra/drivers/vga.h>
#include <nytra/kprintf.h>
#include <nytra/mm/paging.h>
#include <nytra/mm/pmm.h>

static void banner(void)
{
    kprintf("##    ## ##    ## ######## ########     ###\n"
            "###   ##  ##  ##     ##    ##     ##   ## ##\n"
            "####  ##   ####      ##    ##     ##  ##   ##\n"
            "## ## ##    ##       ##    ########  ##     ##\n"
            "##  ####    ##       ##    ##   ##   #########\n"
            "##   ###    ##       ##    ##    ##  ##     ##\n"
            "##    ##    ##       ##    ##     ## ##     ##\n");
}

void kmain(void)
{
    vgaclear();
    banner();
    kprintf("\nnytra 0.0.1\n");

    gdtinit();
    kprintf("gdt ok\n");
    idtinit();
    kprintf("idt ok\n");
    picremap();
    kprintf("pic remapped\n");
    pitinit();
    kprintf("pit %u hz\n", 100);
    keyboardinit();
    kprintf("keyboard ok\n");
    meminit();
    kprintf("memory %u kib total, %u kib free\n", memtotal(), memfree());
    paginginit();
    kprintf("paging on\n");
    if (atainit())
        kprintf("ata ok\n");
    else
        kprintf("ata none\n");

    // shit
     // *(volatile u32 *)0x20000000 = 1;

    asm volatile("sti");
    kprintf("interrupts on\n");
    ttyrun();
}
