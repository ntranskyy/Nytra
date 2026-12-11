/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * paging.c - identity paging
 */

#include <nytra/types.h>
#include <nytra/mm/paging.h>

#define pdcount 1024
#define ptcount 1024
#define tables  8
#define present 0x1
#define rw      0x2
#define pgen    0x80000000

static u32 pgdir[pdcount] __attribute__((aligned(4096)));
static u32 pgtables[tables][ptcount] __attribute__((aligned(4096)));

void paginginit(void)
{
    u32 i, j, cr0;

    for (i = 0; i < tables; i++) {
        for (j = 0; j < ptcount; j++)
            pgtables[i][j] = (i * 0x400000 + j * 0x1000) | present | rw;
        pgdir[i] = (u32)pgtables[i] | present | rw;
    }

    asm volatile("mov %0, %%cr3" :: "r"((u32)pgdir));
    asm volatile("mov %%cr0, %0" : "=r"(cr0));
    cr0 |= pgen;
    asm volatile("mov %0, %%cr0" :: "r"(cr0));
}
