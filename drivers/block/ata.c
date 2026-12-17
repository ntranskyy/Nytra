/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * ata.c - ata pio driver
 */

#include <nytra/types.h>
#include <nytra/arch/io.h>
#include <nytra/drivers/ata.h>

#define atadata   0x1f0
#define atasecc   0x1f2
#define atalba0   0x1f3
#define atalba1   0x1f4
#define atalba2   0x1f5
#define atadrive  0x1f6
#define atastat   0x1f7
#define atactl    0x3f6
#define atamaster 0xa0
#define atalba    0xe0
#define ataid     0xec
#define atareadc  0x20
#define busy      0x80
#define drq       0x08
#define errbit    0x01
#define spin      100000

static int waitdrq(void)
{
    u32 i;

    for (i = 0; i < spin; i++) {
        u8 s = inb(atastat);

        if (s & errbit)
            return 0;
        if (!(s & busy) && (s & drq))
            return 1;
    }
    return 0;
}

int atainit(void)
{
    u32 i;

    outb(atadrive, atamaster);
    iowait();
    outb(atasecc, 0);
    outb(atalba0, 0);
    outb(atalba1, 0);
    outb(atalba2, 0);
    outb(atastat, ataid);

    if (!waitdrq())
        return 0;

    for (i = 0; i < 256; i++)
        inw(atadata);
    return 1;
}

int ataread(u32 lba, u8 *buf, u32 count)
{
    u16 *p = (u16 *)buf;
    u32 i, j;

    if (!count)
        return 0;

    outb(atadrive, atalba | ((lba >> 24) & 0x0f));
    iowait();
    outb(atasecc, count);
    outb(atalba0, lba & 0xff);
    outb(atalba1, (lba >> 8) & 0xff);
    outb(atalba2, (lba >> 16) & 0xff);
    outb(atastat, atareadc);

    for (i = 0; i < count; i++) {
        if (!waitdrq())
            return 0;
        for (j = 0; j < 256; j++)
            *p++ = inw(atadata);
        inb(atactl);
    }
    return 1;
}
