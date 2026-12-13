/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * pic.c - 8259 pic remap mask and eoi
 */

#include <nytra/types.h>
#include <nytra/arch/io.h>
#include <nytra/arch/pic.h>

#define pic1cmd  0x20
#define pic1data 0x21
#define pic2cmd  0xa0
#define pic2data 0xa1
#define pic1vec  0x20
#define pic2vec  0x28
#define eoicmd   0x20

void picremap(void)
{
    outb(pic1cmd, 0x11);
    iowait();
    outb(pic2cmd, 0x11);
    iowait();
    outb(pic1data, pic1vec);
    iowait();
    outb(pic2data, pic2vec);
    iowait();
    outb(pic1data, 0x04);
    iowait();
    outb(pic2data, 0x02);
    iowait();
    outb(pic1data, 0x01);
    iowait();
    outb(pic2data, 0x01);
    iowait();

    outb(pic1data, 0xff);
    outb(pic2data, 0xff);
}

void picunmask(u8 irq)
{
    u16 port = irq < 8 ? pic1data : pic2data;
    u8 bit = irq < 8 ? irq : irq - 8;
    u8 mask = inb(port);

    outb(port, mask & ~(1 << bit));
}

void piceoi(u8 irq)
{
    if (irq >= 8)
        outb(pic2cmd, eoicmd);
    outb(pic1cmd, eoicmd);
}
