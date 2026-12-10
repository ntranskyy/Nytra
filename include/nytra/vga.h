/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * vga.h - vga text console
 */

#pragma once

#include <nytra/types.h>

void vgaclear(void);
void vgaputc(char c);
void vgaputs(const char *s);
void vgahex(u32 v);
void vgadec(u32 v);
