/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * pmm.h - physical memory manager
 */

#pragma once

#include <nytra/types.h>

#define pagesize 4096

void meminit(void);
u32 pagealloc(void);
u32 pagesalloc(u32 count);
void pagefree(u32 addr);
u32 memtotal(void);
u32 memfree(void);
