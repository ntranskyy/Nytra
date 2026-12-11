/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * interrupt.h - exception frame and idt
 */

#pragma once

#include <nytra/types.h>

struct regs {
    u32 intno;
    u32 err;
    u32 eip;
    u32 cs;
    u32 eflags;
};

void idtinit(void);
