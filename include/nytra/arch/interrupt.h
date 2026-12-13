/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * interrupt.h - exception frame and idt
 */

#pragma once

#include <nytra/types.h>

struct regs {
    u32 gs, fs, es, ds;
    u32 edi, esi, ebp, esp, ebx, edx, ecx, eax;
    u32 intno, err;
    u32 eip, cs, eflags, useresp, ss;
};

void idtinit(void);
