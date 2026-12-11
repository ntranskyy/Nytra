/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * pmm.c - physical page allocator
 */

#include <nytra/types.h>
#include <nytra/bootinfo.h>
#include <nytra/mm/pmm.h>

#define maxmem 0x100000000ull
#define npages (maxmem / pagesize)
#define nwords ((u32)(npages / 32))

static u32 bitmap[nwords];
static u32 maxpage;
static u32 nfree;

static void setfree(u32 p)
{
    bitmap[p / 32] &= ~(1u << (p % 32));
}

static void setused(u32 p)
{
    bitmap[p / 32] |= 1u << (p % 32);
}

static int isused(u32 p)
{
    return bitmap[p / 32] & (1u << (p % 32));
}

void meminit(void)
{
    struct bootinfo *bi = (struct bootinfo *)bootinfoaddr;
    struct e820entry *e = (struct e820entry *)bi->addr;
    u32 i;

    for (i = 0; i < nwords; i++)
        bitmap[i] = 0xffffffff;
    maxpage = 0;
    nfree = 0;

    if (bi->magic != bootinfomagic)
        return;

    for (i = 0; i < bi->count; i++) {
        u64 base = e[i].base;
        u64 end = base + e[i].len;
        u64 p;

        if (e[i].type != 1)
            continue;
        if (base < 0x100000)
            base = 0x100000;
        if (end > maxmem)
            end = maxmem;

        for (p = base & ~(u64)(pagesize - 1); p + pagesize <= end; p += pagesize) {
            u32 pg = p / pagesize;

            if (pg >= npages)
                break;
            if (isused(pg)) {
                setfree(pg);
                nfree++;
            }
            if (pg + 1 > maxpage)
                maxpage = pg + 1;
        }
    }
}

u32 pagesalloc(u32 count)
{
    u32 i, j, run = 0, start = 0;

    for (i = 0; i < maxpage; i++) {
        if (isused(i)) {
            run = 0;
            continue;
        }
        if (!run)
            start = i;
        if (++run == count) {
            for (j = start; j < start + count; j++)
                setused(j);
            nfree -= count;
            return start * pagesize;
        }
    }
    return 0;
}

u32 pagealloc(void)
{
    return pagesalloc(1);
}

void pagefree(u32 addr)
{
    u32 p = addr / pagesize;

    setfree(p);
    nfree++;
}

u32 memtotal(void)
{
    return maxpage * (pagesize / 1024);
}

u32 memfree(void)
{
    return nfree * (pagesize / 1024);
}
