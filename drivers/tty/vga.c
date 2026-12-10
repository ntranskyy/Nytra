/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * vga.c - vga text console
 */

#include <nytra/types.h>
#include <nytra/vga.h>

#define vgabase 0xb8000
#define vgacols 80
#define vgarows 25
#define vgaattr 0x07

static volatile u16 *const vga = (u16 *)vgabase;
static u32 row;
static u32 col;

static void vgascroll(void)
{
    u32 i;

    for (i = 0; i < (vgarows - 1) * vgacols; i++)
        vga[i] = vga[i + vgacols];
    for (; i < vgarows * vgacols; i++)
        vga[i] = (vgaattr << 8) | ' ';
}

void vgaclear(void)
{
    u32 i;

    for (i = 0; i < vgarows * vgacols; i++)
        vga[i] = (vgaattr << 8) | ' ';
    row = 0;
    col = 0;
}

void vgaputc(char c)
{
    if (c == '\n') {
        col = 0;
        row++;
    } else {
        vga[row * vgacols + col] = (vgaattr << 8) | (u8)c;
        col++;
        if (col == vgacols) {
            col = 0;
            row++;
        }
    }

    if (row == vgarows) {
        vgascroll();
        row = vgarows - 1;
    }
}

void vgaputs(const char *s)
{
    while (*s)
        vgaputc(*s++);
}

void vgahex(u32 v)
{
    static const char hex[] = "0123456789abcdef";
    int i;

    vgaputs("0x");
    for (i = 28; i >= 0; i -= 4)
        vgaputc(hex[(v >> i) & 0xf]);
}

void vgadec(u32 v)
{
    char tmp[10];
    int i = 0;

    if (!v) {
        vgaputc('0');
        return;
    }
    while (v) {
        tmp[i++] = '0' + v % 10;
        v /= 10;
    }
    while (i)
        vgaputc(tmp[--i]);
}
