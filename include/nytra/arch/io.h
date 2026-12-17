/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * io.h - x86 port helpers
 */

#pragma once

#include <nytra/types.h>

static inline void outb(u16 port, u8 val)
{
    asm volatile("outb %0, %1" :: "a"(val), "Nd"(port));
}

static inline u8 inb(u16 port)
{
    u8 val;

    asm volatile("inb %1, %0" : "=a"(val) : "Nd"(port));
    return val;
}

static inline void iowait(void)
{
    outb(0x80, 0);
}

static inline void outw(u16 port, u16 val)
{
    asm volatile("outw %0, %1" :: "a"(val), "Nd"(port));
}

static inline u16 inw(u16 port)
{
    u16 val;

    asm volatile("inw %1, %0" : "=a"(val) : "Nd"(port));
    return val;
}
