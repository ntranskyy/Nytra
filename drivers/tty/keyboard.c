/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * keyboard.c - ps2 keyboard driver
 */

#include <nytra/types.h>
#include <nytra/arch/io.h>
#include <nytra/arch/pic.h>
#include <nytra/drivers/keyboard.h>

#define kbddata 0x60
#define kbdstat 0x64
#define kbdsize 64

static const char keymap[128] = {
    [0x02] = '1', [0x03] = '2', [0x04] = '3', [0x05] = '4',
    [0x06] = '5', [0x07] = '6', [0x08] = '7', [0x09] = '8',
    [0x0a] = '9', [0x0b] = '0', [0x0c] = '-', [0x0d] = '=',
    [0x0e] = '\b', [0x10] = 'q', [0x11] = 'w', [0x12] = 'e',
    [0x13] = 'r', [0x14] = 't', [0x15] = 'y', [0x16] = 'u',
    [0x17] = 'i', [0x18] = 'o', [0x19] = 'p', [0x1a] = '[',
    [0x1b] = ']', [0x1c] = '\n', [0x1e] = 'a', [0x1f] = 's',
    [0x20] = 'd', [0x21] = 'f', [0x22] = 'g', [0x23] = 'h',
    [0x24] = 'j', [0x25] = 'k', [0x26] = 'l', [0x27] = ';',
    [0x28] = '\'', [0x29] = '`', [0x2b] = '\\', [0x2c] = 'z',
    [0x2d] = 'x', [0x2e] = 'c', [0x2f] = 'v', [0x30] = 'b',
    [0x31] = 'n', [0x32] = 'm', [0x33] = ',', [0x34] = '.',
    [0x35] = '/', [0x39] = ' ',
};

static const char shiftmap[128] = {
    [0x02] = '!', [0x03] = '@', [0x04] = '#', [0x05] = '$',
    [0x06] = '%', [0x07] = '^', [0x08] = '&', [0x09] = '*',
    [0x0a] = '(', [0x0b] = ')', [0x0c] = '_', [0x0d] = '+',
    [0x1a] = '{', [0x1b] = '}', [0x27] = ':', [0x28] = '"',
    [0x29] = '~', [0x2b] = '|', [0x33] = '<', [0x34] = '>',
    [0x35] = '?',
};

static char buf[kbdsize];
static u32 head;
static u32 tail;
static int shift;
static int extended;

void keyboardinit(void)
{
    while (inb(kbdstat) & 1)
        inb(kbddata);
    picunmask(1);
}

void keyboardhandler(void)
{
    u8 sc = inb(kbddata);
    char c;

    if (sc == 0xe0) {
        extended = 1;
        return;
    }
    if (extended) {
        extended = 0;
        return;
    }
    if (sc & 0x80) {
        u8 code = sc & 0x7f;

        if (code == 0x2a || code == 0x36)
            shift = 0;
        return;
    }
    if (sc == 0x2a || sc == 0x36) {
        shift = 1;
        return;
    }

    c = keymap[sc];
    if (shift) {
        if (c >= 'a' && c <= 'z')
            c -= 32;
        else if (shiftmap[sc])
            c = shiftmap[sc];
    }
    if (!c)
        return;

    if ((head + 1) % kbdsize == tail)
        return;
    buf[head] = c;
    head = (head + 1) % kbdsize;
}

int kbdgetc(void)
{
    char c;

    if (head == tail)
        return -1;
    c = buf[tail];
    tail = (tail + 1) % kbdsize;
    return c;
}
