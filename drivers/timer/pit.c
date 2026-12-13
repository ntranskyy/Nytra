/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * pit.c - 8253 timer at 100 hz
 */

#include <nytra/types.h>
#include <nytra/arch/io.h>
#include <nytra/arch/pic.h>
#include <nytra/drivers/pit.h>

#define pitcmd   0x43
#define pitchan0 0x40
#define pitfreq  1193182
#define pithz    100

static volatile u32 ticks;

void pitinit(void)
{
    u32 div = pitfreq / pithz;

    outb(pitcmd, 0x36);
    outb(pitchan0, div & 0xff);
    outb(pitchan0, (div >> 8) & 0xff);
    picunmask(0);
}

void pithandler(void)
{
    ticks++;
}

u32 pitgetticks(void)
{
    return ticks;
}

u32 pituptime(void)
{
    return ticks / pithz;
}

void pitsleep(u32 ms)
{
    u32 end = ticks + (ms + 9) / 10;

    while (ticks < end)
        asm volatile("hlt");
}
