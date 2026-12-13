/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * interrupt.c - cpu exception and irq dispatch
 */

#include <nytra/arch/interrupt.h>
#include <nytra/arch/pic.h>
#include <nytra/drivers/keyboard.h>
#include <nytra/drivers/pit.h>
#include <nytra/kprintf.h>

static const char *exname(u32 n)
{
    switch (n) {
    case 0:  return "divide error";
    case 1:  return "debug";
    case 2:  return "nmi";
    case 3:  return "breakpoint";
    case 4:  return "overflow";
    case 5:  return "bound range";
    case 6:  return "invalid opcode";
    case 7:  return "device not available";
    case 8:  return "double fault";
    case 9:  return "coprocessor";
    case 10: return "invalid tss";
    case 11: return "segment not present";
    case 12: return "stack fault";
    case 13: return "general protection";
    case 14: return "page fault";
    case 16: return "x87 fpu";
    case 17: return "alignment";
    case 18: return "machine check";
    case 19: return "simd fpu";
    case 20: return "virtualization";
    case 21: return "control protection";
    }
    return "reserved";
}

static void exhandler(struct regs *r)
{
    kprintf("\nexception: %s err=%x eip=%x", exname(r->intno), r->err, r->eip);
    if (r->intno == 14) {
        u32 cr2;

        asm volatile("mov %%cr2, %0" : "=r"(cr2));
        kprintf(" addr=%x", cr2);
    }
    kprintf("\n");

    for (;;)
        asm volatile("cli; hlt");
}

static void irqhandler(struct regs *r)
{
    u32 irq = r->intno - 32;

    if (irq == 0)
        pithandler();
    else if (irq == 1)
        keyboardhandler();

    piceoi(irq);
}

void isrhandler(struct regs *r)
{
    if (r->intno < 32)
        exhandler(r);
    else if (r->intno < 48)
        irqhandler(r);
}
