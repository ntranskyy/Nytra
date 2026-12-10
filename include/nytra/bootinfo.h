/*
 * license: GPL-2.0-only
 * Copyright (C) 2026, Nick Transkyy
 *
 * bootinfo.h - boot data for the kernel
 */

#pragma once

#include <nytra/types.h>

#define bootinfoaddr  0x7000
#define bootinfomagic 0x4b455354

struct e820entry {
    u64 base;
    u64 len;
    u32 type;
    u32 acpi;
};

struct bootinfo {
    u32 magic;
    u32 count;
    u32 addr;
};
