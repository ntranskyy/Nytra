/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * tty.c - text terminal
 */

#include <nytra/types.h>
#include <nytra/drivers/ata.h>
#include <nytra/drivers/keyboard.h>
#include <nytra/drivers/pit.h>
#include <nytra/drivers/tty.h>
#include <nytra/drivers/vga.h>
#include <nytra/kprintf.h>
#include <nytra/string.h>

#define linesize 64

static void dumpsector(void)
{
    static const char hex[] = "0123456789abcdef";
    u8 buf[512];
    u32 i, j;

    if (!ataread(0, buf, 1)) {
        kprintf("ata read failed\n");
        return;
    }
    for (i = 0; i < 512; i += 16) {
        kprintf("%x:", i);
        for (j = 0; j < 16; j++) {
            u8 b = buf[i + j];

            vgaputc(' ');
            vgaputc(hex[b >> 4]);
            vgaputc(hex[b & 0xf]);
        }
        vgaputc('\n');
    }
}

static void runcmd(char *line)
{
    if (!strcmp(line, "uptime")) {
        kprintf("uptime %u s, %u ticks\n", pituptime(), pitgetticks());
    } else if (!strcmp(line, "sector")) {
        dumpsector();
    } else if (line[0]) {
        kprintf("unknown %s\n", line);
    }
}

void ttyrun(void)
{
    char line[linesize];
    u32 len = 0;
    int c;

    kprintf("# ");
    for (;;) {
        while ((c = kbdgetc()) < 0)
            asm volatile("hlt");

        if (c == '\n') {
            line[len] = 0;
            kprintf("\n");
            runcmd(line);
            len = 0;
            kprintf("# ");
        } else if (c == '\b') {
            if (len) {
                len--;
                vgaputc('\b');
            }
        } else if (c >= ' ' && len < linesize - 1) {
            line[len++] = c;
            vgaputc(c);
        }
    }
}
