/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * gdt.c - global descriptor table
 */

#include <nytra/types.h>
#include <nytra/arch/gdt.h>

#define gdtcount 3
#define gdtcode  0x9a
#define gdtdat   0x92
#define gdtgran  0xcf

struct gdtentry {
    u16 limit;
    u16 base;
    u8 basemid;
    u8 access;
    u8 gran;
    u8 basehigh;
} __attribute__((packed));

struct gdtdesc {
    u16 limit;
    u32 base;
} __attribute__((packed));

static struct gdtentry gdt[gdtcount];
static struct gdtdesc gdtptr;

extern void gdtflush(struct gdtdesc *d);

static void gdtset(int i, u32 base, u32 limit, u8 access, u8 gran)
{
    gdt[i].limit = limit & 0xffff;
    gdt[i].base = base & 0xffff;
    gdt[i].basemid = (base >> 16) & 0xff;
    gdt[i].access = access;
    gdt[i].gran = ((limit >> 16) & 0x0f) | (gran & 0xf0);
    gdt[i].basehigh = (base >> 24) & 0xff;
}

void gdtinit(void)
{
    gdtset(0, 0, 0, 0, 0);
    gdtset(1, 0, 0xfffff, gdtcode, gdtgran);
    gdtset(2, 0, 0xfffff, gdtdat, gdtgran);
    gdtptr.limit = sizeof(gdt) - 1;
    gdtptr.base = (u32)gdt;
    gdtflush(&gdtptr);
}
