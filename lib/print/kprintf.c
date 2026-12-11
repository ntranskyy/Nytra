/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * kprintf.c - formatted kernel output
 */

#include <stdarg.h>
#include <nytra/types.h>
#include <nytra/drivers/vga.h>
#include <nytra/kprintf.h>

static void putnum(u32 v, u32 base)
{
    static const char digits[] = "0123456789abcdef";
    char buf[32];
    u32 i = 0;

    if (!v) {
        vgaputc('0');
        return;
    }
    while (v) {
        buf[i++] = digits[v % base];
        v /= base;
    }
    while (i)
        vgaputc(buf[--i]);
}

void kprintf(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    while (*fmt) {
        if (*fmt != '%') {
            vgaputc(*fmt++);
            continue;
        }

        fmt++;
        if (!*fmt)
            break;

        switch (*fmt) {
        case 'c':
            vgaputc((char)va_arg(ap, int));
            break;
        case 's': {
            const char *s = va_arg(ap, const char *);

            if (!s)
                s = "null";
            while (*s)
                vgaputc(*s++);
            break;
        }
        case 'u':
            putnum(va_arg(ap, u32), 10);
            break;
        case 'd': {
            i32 v = va_arg(ap, i32);

            if (v < 0) {
                vgaputc('-');
                putnum((u32)-v, 10);
            } else {
                putnum((u32)v, 10);
            }
            break;
        }
        case 'x':
            putnum(va_arg(ap, u32), 16);
            break;
        case '%':
            vgaputc('%');
            break;
        default:
            vgaputc('%');
            vgaputc(*fmt);
            break;
        }
        fmt++;
    }
    va_end(ap);
}
