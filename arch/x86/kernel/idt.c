/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * idt.c - interrupt descriptor table
 */

#include <nytra/types.h>
#include <nytra/arch/interrupt.h>

#define idtcount 256
#define idtcode  0x08
#define idtgate  0x8e
#define excnum   32
#define irqnum   16

struct idtentry {
    u16 offsetlow;
    u16 sel;
    u8 zero;
    u8 type;
    u16 offsethigh;
} __attribute__((packed));

struct idtdesc {
    u16 limit;
    u32 base;
} __attribute__((packed));

static struct idtentry idt[idtcount];
static struct idtdesc idtptr;

extern u32 isrtable[];
extern u32 irqtable[];

static void idtset(int n, u32 handler)
{
    idt[n].offsetlow = handler & 0xffff;
    idt[n].sel = idtcode;
    idt[n].zero = 0;
    idt[n].type = idtgate;
    idt[n].offsethigh = (handler >> 16) & 0xffff;
}

void idtinit(void)
{
    int i;

    for (i = 0; i < excnum; i++)
        idtset(i, isrtable[i]);
    for (i = 0; i < irqnum; i++)
        idtset(excnum + i, irqtable[i]);

    idtptr.limit = sizeof(idt) - 1;
    idtptr.base = (u32)idt;
    asm volatile("lidt %0" :: "m"(idtptr));
}
